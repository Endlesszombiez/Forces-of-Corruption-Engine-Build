# Build only the Win32 Vulkan implementation of the game's graphics API.
# Omit DXVK's DLL entry points so Direct3DCreate9 still resolves to Windows.
include(FetchContent)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
find_package(Vulkan REQUIRED COMPONENTS glslangValidator)
FetchContent_Declare(dxvk
    URL https://codeload.github.com/doitsujin/dxvk/tar.gz/c3dd74be6baec53786d4e064a572185b70347a17
    URL_HASH SHA256=989a24f75fe2021f966099c124e7f266bb67e58a7f57ad678805398f8d477bb9)
FetchContent_Declare(display
    URL https://codeload.github.com/doitsujin/libdisplay-info/tar.gz/275e6459c7ab1ddd4b125f28d0440716e4888078
    URL_HASH SHA256=c83c3e600f90a3ac98932e9259de62ad8ad3a65dd5efb1d2abcb1e4d1c8f494a)
FetchContent_MakeAvailable(dxvk display)

set(gen "${CMAKE_CURRENT_BINARY_DIR}/vk")
set(src "${dxvk_SOURCE_DIR}/src")
configure_file("${dxvk_SOURCE_DIR}/LICENSE" "${gen}/dxvk-license.txt" COPYONLY)
configure_file("${display_SOURCE_DIR}/LICENSE" "${gen}/display-license.txt" COPYONLY)
set(VCS_TAG "v2.7.1")
set(BUILD_TARGET "x86_64")
set(BUILD_COMPILER "${CMAKE_CXX_COMPILER_ID}")
set(BUILD_COMPILER_VERSION "${CMAKE_CXX_COMPILER_VERSION}")
foreach(header version buildenv)
    configure_file("${dxvk_SOURCE_DIR}/${header}.h.in" "${gen}/${header}.h" @ONLY)
endforeach()

add_custom_command(OUTPUT "${gen}/pnp-id-table.c"
    COMMAND Python3::Interpreter -X utf8 "${display_SOURCE_DIR}/tool/gen-search-table.py"
        "${display_SOURCE_DIR}/pnp.ids" "${gen}/pnp-id-table.c" pnp_id_table
    DEPENDS "${display_SOURCE_DIR}/tool/gen-search-table.py" "${display_SOURCE_DIR}/pnp.ids"
    VERBATIM)
file(GLOB display_sources "${display_SOURCE_DIR}/*.c")
add_library(foc_display STATIC ${display_sources} "${gen}/pnp-id-table.c")
target_include_directories(foc_display PUBLIC "${display_SOURCE_DIR}/include")
target_compile_definitions(foc_display PRIVATE static_array= ssize_t=intptr_t)
target_compile_options(foc_display PRIVATE /utf-8 /std:c11)

file(GLOB_RECURSE shaders "${src}/dxvk/*.frag" "${src}/dxvk/*.vert" "${src}/dxvk/*.geom"
    "${src}/dxvk/*.comp" "${src}/d3d9/*.comp")
foreach(shader IN LISTS shaders)
    get_filename_component(name "${shader}" NAME_WE)
    add_custom_command(OUTPUT "${gen}/${name}.h"
        COMMAND Vulkan::glslangValidator --quiet --target-env vulkan1.3 --vn "${name}"
            --depfile "${gen}/${name}.d" "${shader}" -o "${gen}/${name}.h"
        DEPENDS "${shader}" DEPFILE "${gen}/${name}.d" VERBATIM)
    list(APPEND shader_headers "${gen}/${name}.h")
endforeach()

file(GLOB vk_sources "${src}/d3d9/*.cpp" "${src}/dxso/*.cpp" "${src}/dxvk/*.cpp"
    "${src}/dxvk/hud/*.cpp" "${src}/spirv/*.cpp" "${src}/vulkan/*.cpp"
    "${src}/util/*.cpp" "${src}/util/*/*.cpp" "${src}/util/sha1/sha1.c"
    "${src}/wsi/*.cpp" "${src}/wsi/win32/*.cpp")
# Extend the pinned translator in the build tree. Keep the fetched source
# (including a user-supplied FETCHCONTENT_SOURCE_DIR_DXVK) read-only.
set(compiler_source "${src}/dxso/dxso_compiler.cpp")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${compiler_source}")
file(READ "${compiler_source}" compiler_text)
set(anchor "case DxsoOpcode::TexDepth:")
if(NOT compiler_text MATCHES "${anchor}" OR compiler_text MATCHES "case DxsoOpcode::TexM3x2Depth:")
    message(FATAL_ERROR "Review the texm3x2depth extension for this DXVK version")
endif()
string(REPLACE "${anchor}" "#include \"dxvk_texm3x2depth.inl\"\n    ${anchor}" compiler_text "${compiler_text}")
file(CONFIGURE OUTPUT "${gen}/dxso_compiler.cpp" CONTENT "${compiler_text}" @ONLY)
set_source_files_properties("${gen}/dxso_compiler.cpp" PROPERTIES
    INCLUDE_DIRECTORIES "${src}/dxso;${CMAKE_CURRENT_SOURCE_DIR}/src/core")
list(REMOVE_ITEM vk_sources "${src}/d3d9/d3d9_main.cpp" "${compiler_source}")
list(APPEND vk_sources "${gen}/dxso_compiler.cpp")
# Observe the exact acquire and queue results in private replay runs. These
# are generated copies of the pinned sources, as for the shader change above.
function(foc_present_receipt unit anchor receipt)
    set(original "${src}/${unit}.cpp")
    get_filename_component(name "${unit}" NAME)
    get_filename_component(folder "${original}" DIRECTORY)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${original}")
    file(READ "${original}" body)
    string(FIND "${body}" "${anchor}" first)
    string(FIND "${body}" "${anchor}" last REVERSE)
    if(first EQUAL -1 OR NOT first EQUAL last)
        message(FATAL_ERROR "Review Vulkan presentation receipt in ${unit}")
    endif()
    string(REPLACE "${anchor}" "${anchor}\n    ${receipt}" body "${body}")
    file(CONFIGURE OUTPUT "${gen}/${name}.cpp"
        CONTENT "#include \"vulkan_present.hpp\"\n${body}" @ONLY)
    set_source_files_properties("${gen}/${name}.cpp" PROPERTIES
        INCLUDE_DIRECTORIES "${folder};${CMAKE_CURRENT_SOURCE_DIR}/src/core")
    list(REMOVE_ITEM vk_sources "${original}")
    list(APPEND vk_sources "${gen}/${name}.cpp")
    set(vk_sources "${vk_sources}" PARENT_SCOPE)
endfunction()
foc_present_receipt(d3d9/d3d9_swapchain "m_wctx->frameId += 1;"
    "  ::engine::graphics::vk_receipts::Enqueue(m_wctx->presenter.ptr(), m_wctx->frameId, status);")
foc_present_receipt(dxvk/dxvk_presenter "m_device->queues().graphics.queueHandle, &info);"
    "::engine::graphics::vk_receipts::Result(this, frameId, status);")
add_library(foc_vulkan STATIC ${vk_sources} ${shader_headers} src/core/vulkan_factory.cpp)
set_target_properties(foc_vulkan PROPERTIES CXX_STANDARD 17)
target_compile_definitions(foc_vulkan PRIVATE NOMINMAX _WIN32_WINNT=0xa00 DXVK_WSI_WIN32)
target_compile_options(foc_vulkan PRIVATE /utf-8 /bigobj)
target_include_directories(foc_vulkan PRIVATE "${gen}" "${src}" "${src}/util" "${dxvk_SOURCE_DIR}/include" ${Vulkan_INCLUDE_DIRS})
target_link_libraries(foc_vulkan PRIVATE foc_display setupapi)

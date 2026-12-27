cmake_minimum_required(VERSION 3.24)
project(enginefork LANGUAGES C CXX)

# Compile the production implementations directly into
# our executable, with no replacement DLL or external object-build dependency.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Recovered classes embed std::string/std::vector directly, so the STL must
# match the game's release layout: release CRT, no iterator debugging.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")

include(cmake/Vulkan.cmake)
enable_language(ASM_MASM)
file(GLOB_RECURSE REIMPL_GAME_SOURCES CONFIGURE_DEPENDS src/game/*.cpp src/game/*.asm)
enable_language(RC)
add_executable(starwars_engine WIN32
    src/core/vulkan_licenses.rc
    app/main.cpp
    app/image_guard.cpp
    "${CMAKE_CURRENT_BINARY_DIR}/EngineVersion.rc"
    src/core/hook.cpp
    src/core/import_table.cpp
    src/core/host_import_table.cpp
    src/core/imports.cpp
    src/core/input_record.cpp
    ${REIMPL_GAME_SOURCES})

if(REIMPL_EXCLUDE)
    message(FATAL_ERROR "EngineFork requires the complete implementation source set")
endif()
target_include_directories(starwars_engine PRIVATE src "$<$<COMPILE_LANGUAGE:RC>:${gen}>" "$<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>")
target_compile_definitions(starwars_engine PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE
    _CRT_SECURE_NO_WARNINGS _ITERATOR_DEBUG_LEVEL=0)
target_compile_options(starwars_engine PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:/W4;/permissive-;/Zc:preprocessor;/Zi;/utf-8;/wd4324>")
target_link_options(starwars_engine PRIVATE /DEBUG)
target_link_libraries(starwars_engine PRIVATE foc_vulkan ole32 oleaut32 user32 xmllite d3d9 usp10 imm32 version advapi32 dbghelp winhttp shell32)

# Tagged builds run on a clean hosted runner. Use the existing Windows font
# fallback and leave all private runtimes in the player's installation.
if(FOC_RELEASE_TAG)
    set(FOC_VERSION "${FOC_RELEASE_TAG}")
    set_source_files_properties(src/game/text/embedded_fonts.cpp PROPERTIES
        COMPILE_DEFINITIONS FOC_SYSTEM_FONTS)
else()
    target_sources(starwars_engine PRIVATE src/game/text/font_resources.rc)
    set(ENGINEFORK_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")
    include(cmake/RuntimeDeployment.cmake)
    execute_process(COMMAND git describe --tags --abbrev=0 --match "v[0-9]*"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" OUTPUT_VARIABLE FOC_VERSION
        OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
    if(NOT FOC_VERSION MATCHES "^v[0-9]+[.][0-9]+[.][0-9]+$")
        set(FOC_VERSION v0.0.0)
    endif()
endif()
if(NOT FOC_VERSION MATCHES "^v(0|[1-9][0-9]*)[.](0|[1-9][0-9]*)[.](0|[1-9][0-9]*)$"
        OR CMAKE_MATCH_1 GREATER 65535 OR CMAKE_MATCH_2 GREATER 65535 OR CMAKE_MATCH_3 GREATER 65535
        OR (FOC_RELEASE_TAG AND FOC_VERSION STREQUAL "v0.0.0"))
    message(FATAL_ERROR "Expected a stable vMAJOR.MINOR.PATCH tag with 16-bit components")
endif()
set(version_fields "${CMAKE_MATCH_1},${CMAKE_MATCH_2},${CMAKE_MATCH_3}")
# The release job restores the same icon that local builds use.
set(engine_icon "dependencies/StarWarsG.ico")
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${engine_icon}")
    if(FOC_RELEASE_TAG)
        message(FATAL_ERROR "Tagged builds require dependencies/StarWarsG.ico (FOC_ICON_BASE64 in Actions)")
    endif()
    set(engine_icon "resources/EngineFork.ico")
endif()
configure_file(cmake/EngineVersion.rc.in EngineVersion.rc @ONLY)
set_source_files_properties("${CMAKE_CURRENT_BINARY_DIR}/EngineVersion.rc" PROPERTIES
    OBJECT_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${engine_icon}")
set_source_files_properties(src/game/application/update_check.cpp PROPERTIES
    COMPILE_DEFINITIONS "FOC_VERSION_TAG=L\"${FOC_VERSION}\"")

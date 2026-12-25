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
    src/game/text/font_resources.rc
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
target_link_libraries(starwars_engine PRIVATE foc_vulkan ole32 oleaut32 user32 xmllite d3d9 usp10 imm32 version advapi32 dbghelp)
set(ENGINEFORK_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")
include(cmake/RuntimeDeployment.cmake)

# Default to locally supplied runtime files in the standalone repository.
set(STEAM_RUNTIME_DIR "${ENGINEFORK_ROOT}/dependencies" CACHE PATH "Steam SDK DLL and steam_appid.txt directory")
set(MILES_RUNTIME_DIR "${ENGINEFORK_ROOT}/dependencies" CACHE PATH "Supported Miles runtime and MSS64 directory")
set(BINK_RUNTIME_DIR "${ENGINEFORK_ROOT}/dependencies" CACHE PATH "Supported Bink runtime directory")

set(runtime_files
    "${STEAM_RUNTIME_DIR}/steam_api64.dll"
    "${STEAM_RUNTIME_DIR}/steam_appid.txt"
    "${MILES_RUNTIME_DIR}/mss64.dll"
    "${BINK_RUNTIME_DIR}/bink2w64.dll")
set(miles_providers
    mss64.dll mss64dolby.flt mss64ds3d.flt mss64dsp.flt
    mss64eax.flt mss64midi.dll mss64mp3.asi mss64srs.flt)
list(TRANSFORM miles_providers PREPEND "${MILES_RUNTIME_DIR}/MSS64/")
foreach(runtime IN LISTS runtime_files miles_providers)
    if(NOT EXISTS "${runtime}" OR IS_DIRECTORY "${runtime}")
        message(FATAL_ERROR "Missing required FoC runtime file: ${runtime}")
    endif()
endforeach()

# Run even when the executable is up to date, without forcing a relink.
add_custom_target(fork_runtime
    COMMAND "${CMAKE_COMMAND}" -E make_directory "$<TARGET_FILE_DIR:starwars_engine>/MSS64"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${runtime_files} "$<TARGET_FILE_DIR:starwars_engine>"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${miles_providers} "$<TARGET_FILE_DIR:starwars_engine>/MSS64"
    DEPENDS ${runtime_files} ${miles_providers}
    VERBATIM)
add_dependencies(starwars_engine fork_runtime)

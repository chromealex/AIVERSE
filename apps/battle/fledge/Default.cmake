include("${PROJECT_SOURCE_DIR}/apps/headless/fledge/Default.cmake")

# The native server and editor load harness can coexist with Fledge battles.
function(nemi_select_battle result)
    set(${result} OFF PARENT_SCOPE)
    option(NEMI_FLEDGE_BATTLE "Use standalone battles when the pinned checkout is available" ON)
    list(LENGTH CMAKE_OSX_ARCHITECTURES arch_count)
    if(NOT NEMI_FLEDGE_BATTLE OR NOT NEMI_DESKTOP OR CMAKE_CROSSCOMPILING OR MSVC
       OR NOT CMAKE_SYSTEM_NAME MATCHES "^(Darwin|Linux)$" OR arch_count GREATER 1
       OR NOT NEMI_NUMERIC_MODE STREQUAL "deterministic" OR NOT Python3_EXECUTABLE
       OR NEMI_PROTECTED_KEY OR NEMI_PROTECT_CONTENT OR NEMI_PROTECT_SERVER_URL
       OR NEMI_NATIVE_HOT_RELOAD OR NEMI_NATIVE_DIR OR EXISTS "${_native_dir}/CMakeLists.txt")
        return()
    endif()
    nemi_pinned_checkout(checkout)
    if(checkout)
        set(NEMI_FLEDGE_SOURCE "${checkout}" PARENT_SCOPE)
        set(${result} ON PARENT_SCOPE)
    endif()
endfunction()

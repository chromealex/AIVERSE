# Only switch fresh standard builds. A project can provide its own C++
# factories and Lua sources, neither of which the standalone compiler reads.
function(nemi_headless_default result)
    set(${result} OFF PARENT_SCOPE)
    list(LENGTH CMAKE_OSX_ARCHITECTURES arch_count)
    if(NEMI_DESKTOP AND NEMI_FLEDGE_SOURCE AND NOT CMAKE_CROSSCOMPILING AND NOT MSVC
       AND CMAKE_C_COMPILER_ID MATCHES "^(AppleClang|Clang|GNU)$" AND arch_count LESS 2
       AND NOT NEMI_NATIVE_DIR AND NOT NEMI_NATIVE_HOT_RELOAD
       AND NOT EXISTS "${_native_dir}/CMakeLists.txt"
       AND NEMI_CONTENT_DIR STREQUAL "${NEMI_TEMPLATES_DIR}/skirmish")
        set(${result} ON PARENT_SCOPE)
    endif()
endfunction()

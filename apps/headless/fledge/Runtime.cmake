include_guard(GLOBAL)

function(nemi_fledge_arch_supported result)
    list(LENGTH CMAKE_OSX_ARCHITECTURES count)
    if(count LESS 2 OR (APPLE AND CMAKE_OSX_ARCHITECTURES MATCHES "^(arm64;x86_64|x86_64;arm64)$"))
        set(${result} ON PARENT_SCOPE)
    else()
        set(${result} OFF PARENT_SCOPE)
    endif()
endfunction()

function(nemi_fledge_target_arch result)
    # Fledge may run on a different CPU than the C compiler (e.g. Rosetta).
    # Float replay IDs must describe the final executable.
    set(_headless_arch "${CMAKE_SYSTEM_PROCESSOR}")
    if(APPLE AND CMAKE_OSX_ARCHITECTURES)
        list(LENGTH CMAKE_OSX_ARCHITECTURES _headless_count)
        nemi_fledge_arch_supported(valid)
        if(NOT valid)
            message(FATAL_ERROR "Universal Fledge requires arm64 and x86_64")
        elseif(_headless_count GREATER 1)
            set(_headless_arch universal)
        else()
            set(_headless_arch "${CMAKE_OSX_ARCHITECTURES}")
        endif()
    endif()
    string(TOLOWER "${_headless_arch}" _headless_arch)
    if(_headless_arch MATCHES "^(amd64|x64)$")
        set(_headless_arch x86_64)
    elseif(_headless_arch STREQUAL "aarch64")
        set(_headless_arch arm64)
    endif()
    set(${result} "${_headless_arch}" PARENT_SCOPE)
endfunction()

# Both a fresh translation unit and a verified local kit need the same codecs.
function(nemi_add_fledge_executable name program runtime)
    find_package(Threads REQUIRED)
    set(_lib "${runtime}/std/lib")
    add_executable(${name} "${program}" "${PROJECT_SOURCE_DIR}/engine/fledge/gpu.c" ${ARGN}
        "${_lib}/jpeg.c" "${_lib}/png.c" "${_lib}/stb.c" "${_lib}/deflate.c")
    target_include_directories(${name} PRIVATE "${runtime}/vendor")
    target_compile_features(${name} PRIVATE c_std_11)
    # What `fledge build --release` gives to the C compiler (platform/cmake/Fledge.cmake). Without -fwrapv GCC takes the
    # multiplications of `unchecked` for impossible overflows, and checksums differ between places of one program.
    target_compile_options(${name} PRIVATE -fwrapv -fno-math-errno -fno-trapping-math -ffp-contract=off -fno-strict-aliasing -w)
    target_link_libraries(${name} PRIVATE Threads::Threads m ${CMAKE_DL_LIBS})
    if(WIN32)
        # MinGW retains the small PNG encoder even in unoptimized programs.
        target_sources(${name} PRIVATE "${_lib}/pngsmall.c" "${_lib}/deflate_compress.c")
        if(NEMI_PORTABLE_PATHS)
            # External kits can live outside both the source and build trees.
            target_compile_options(${name} PRIVATE "-ffile-prefix-map=${runtime}/=fledge/")
        endif()
        target_link_libraries(${name} PRIVATE ws2_32)
        target_link_options(${name} PRIVATE -Wl,--stack,8388608)
    endif()
endfunction()

# Clang preprocesses each slice separately. Keep the CPU-specific replay
# constant and the generated runtime together, even under Rosetta.
function(nemi_fledge_universal_source output arm intel)
    file(GENERATE OUTPUT "${output}.in" CONTENT
"#if defined(__arm64__) || defined(__aarch64__)
#include \"${arm}\"
#elif defined(__x86_64__)
#include \"${intel}\"
#else
#error Unsupported macOS CPU
#endif
")
    add_custom_command(OUTPUT "${output}"
        COMMAND "${CMAKE_COMMAND}" -E copy "${output}.in" "${output}"
        DEPENDS "${output}.in" ${ARGN} VERBATIM)
endfunction()

# Universal programs have independent architecture dispatchers. Their
# codecs need only match within the corresponding verified pair.
function(nemi_add_paired_kit target stem arm intel)
    set(program "${CMAKE_CURRENT_BINARY_DIR}/headless-fledge/${NEMI_NUMERIC_MODE}/universal-kit/${stem}/program.c")
    get_filename_component(root "${arm}" DIRECTORY)
    get_filename_component(dir_arm "${arm}" NAME)
    get_filename_component(dir_intel "${intel}" NAME)
    nemi_fledge_universal_source("${program}" "${dir_arm}/program.c" "${dir_intel}/program.c")
    nemi_add_fledge_executable(${target} "${program}" "${arm}")
    target_include_directories(${target} PRIVATE "${root}")
endfunction()

function(nemi_add_headless_from_kit)
    if(_headless_arch STREQUAL "universal")
        nemi_add_paired_kit(nemi_headless headless ${_nemi_headless_kit})
    else()
        nemi_add_fledge_executable(nemi_headless "${_nemi_headless_kit}/program.c" "${_nemi_headless_kit}")
    endif()
endfunction()

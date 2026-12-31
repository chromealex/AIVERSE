# The same command runs at configuration, before either slice builds and in
# CTest. A new manifest cannot authorize itself on an incremental build.
if(CMAKE_SCRIPT_MODE_FILE STREQUAL CMAKE_CURRENT_LIST_FILE)
    cmake_minimum_required(VERSION 3.22)
    set(root "${CMAKE_CURRENT_LIST_DIR}/distribution")
    foreach(arch IN ITEMS arm64 x86_64)
        set(kit "${root}/darwin-${arch}-${MODE}")
        set(pin "${PIN_${arch}}")
        if(IS_SYMLINK "${root}" OR IS_SYMLINK "${kit}" OR IS_SYMLINK "${kit}.sha256"
           OR NOT EXISTS "${kit}.sha256" OR IS_DIRECTORY "${kit}.sha256")
            message(FATAL_ERROR "Missing or linked ${arch} distribution")
        endif()
        file(READ "${kit}.sha256" current LIMIT 67)
        string(STRIP "${current}" current)
        if(NOT current STREQUAL pin)
            message(FATAL_ERROR "Changed ${arch} distribution pin")
        endif()
        execute_process(COMMAND "${PYTHON}" -B "${SOURCE}/tools/fledge/headless_kit.py" verify "${kit}"
            --arch "${arch}" --mode "${MODE}" --manifest-sha256 "${pin}"
            RESULT_VARIABLE status TIMEOUT 90 OUTPUT_QUIET)
        if(NOT status STREQUAL "0")
            message(FATAL_ERROR "Invalid ${arch} distribution")
        endif()
        # Both slices share one codec build and vendor include directory.
        # Their validated inventories may differ only in the emitted program.
        file(READ "${kit}/manifest.json" manifest)
        string(JSON files GET "${manifest}" files)
        string(JSON runtime_${arch} REMOVE "${files}" program.c)
    endforeach()
    string(JSON same EQUAL "${runtime_arm64}" "${runtime_x86_64}")
    if(NOT same)
        message(FATAL_ERROR "Universal distributions have different runtimes")
    endif()
    return()
endif()

# Generic distributions only. Never infer a sibling of an explicitly
# supplied source kit or select the host architecture for both slices.
function(nemi_universal_kit result)
    set(${result} "" PARENT_SCOPE)
    set(_nemi_kit_verify "" PARENT_SCOPE)
    list(LENGTH CMAKE_OSX_ARCHITECTURES count)
    if(NOT APPLE OR NOT CMAKE_SYSTEM_NAME STREQUAL "Darwin" OR NOT count EQUAL 2
       OR NOT "arm64" IN_LIST CMAKE_OSX_ARCHITECTURES OR NOT "x86_64" IN_LIST CMAKE_OSX_ARCHITECTURES
       OR NEMI_FLEDGE_HEADLESS_KIT OR NOT Python3_EXECUTABLE OR CMAKE_SCRIPT_MODE_FILE
       OR NEMI_NATIVE_HOT_RELOAD OR NEMI_PROTECTED_KEY OR NEMI_PROTECT_CONTENT OR NEMI_PROTECT_SERVER_URL)
        return()
    endif()
    if(_native_dir)
        file(GLOB installers CONFIGURE_DEPENDS "${_native_dir}/project_native.fdg" "${_native_dir}/project_ai.fdg")
    endif()
    set(pair)
    set(verify "${CMAKE_COMMAND}" "-DPYTHON=${Python3_EXECUTABLE}" "-DSOURCE=${PROJECT_SOURCE_DIR}"
        "-DMODE=${NEMI_NUMERIC_MODE}")
    # Reuse the single-architecture source trust and pin rules. This local
    # architecture binding does not escape into either executable target.
    foreach(arch IN ITEMS arm64 x86_64)
        set(CMAKE_OSX_ARCHITECTURES "${arch}")
        set(kit "")
        set(pin "")
        nemi_distribution_kit(kit pin)
        if(NOT kit)
            return()
        endif()
        list(APPEND pair "${kit}")
        list(APPEND verify "-DPIN_${arch}=${pin}")
    endforeach()
    set(_kit_candidate ON)
    nemi_headless_default(eligible factory)
    nemi_generic_skirmish(builtin "${factory}" "${installers}")
    if(NOT eligible OR (installers AND NOT builtin) OR (NEMI_NATIVE_DIR AND NOT factory))
        return()
    endif()
    list(APPEND verify -P "${CMAKE_CURRENT_FUNCTION_LIST_FILE}")
    execute_process(COMMAND ${verify} RESULT_VARIABLE status OUTPUT_QUIET)
    if(NOT status STREQUAL "0")
        return()
    endif()
    if(factory)
        nemi_headless_factory_guard("${factory}")
    endif()
    set(${result} "${pair}" PARENT_SCOPE)
    set(_nemi_kit_verify "${verify}" PARENT_SCOPE)
endfunction()

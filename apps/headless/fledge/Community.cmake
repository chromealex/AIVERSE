set(NEMI_FLEDGE_COMMUNITY_KIT "" CACHE PATH "Trusted Fledge community host source kit")

# Gather has its own entry point and never loads project installers.
function(nemi_add_community_kit)
    if(TARGET nemi_community_llm_host OR NOT Python3_EXECUTABLE
       OR NOT NEMI_DESKTOP OR NOT UNIX OR CMAKE_CROSSCOMPILING OR MSVC OR EMSCRIPTEN OR ANDROID OR IOS
       OR NOT CMAKE_C_COMPILER_ID MATCHES "^(Clang|AppleClang|GNU)$"
       OR NOT NEMI_NUMERIC_MODE MATCHES "^(deterministic|float)$"
       OR (NEMI_NATIVE_HOT_RELOAD AND NOT TARGET nemi_native_hot)
       OR NEMI_PROTECTED_KEY OR NEMI_PROTECT_CONTENT OR NEMI_PROTECT_SERVER_URL
       OR NOT NEMI_FLEDGE_HEADLESS OR (DEFINED NEMI_FLEDGE_COMMUNITY_HOST AND NOT NEMI_FLEDGE_COMMUNITY_HOST))
        return()
    endif()
    if(NOT APPLE AND NOT (CMAKE_SYSTEM_NAME STREQUAL "Linux" AND NEMI_FLEDGE_COMMUNITY_HOST))
        return()
    endif()
    list(LENGTH CMAKE_OSX_ARCHITECTURES count)
    if(count GREATER 1)
        include("${CMAKE_CURRENT_FUNCTION_LIST_DIR}/UniversalKit.cmake")
        nemi_universal_kit(community_pair community)
        if(NOT community_pair)
            return()
        endif()
        add_custom_target(nemi_community_kit_check COMMAND ${_nemi_kit_verify} VERBATIM)
        nemi_add_paired_kit(nemi_community_llm_host community ${community_pair})
        add_dependencies(nemi_community_llm_host nemi_community_kit_check)
        if(NEMI_BUILD_TESTS)
            add_test(NAME fledge_community_kit_verify COMMAND ${_nemi_kit_verify})
            add_test(NAME fledge_community_host COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_community_host.py" $<TARGET_FILE:nemi_community_llm_host>
                --numeric-mode "${NEMI_NUMERIC_MODE}")
            add_test(NAME fledge_community_universal COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_community_universal.py"
                $<TARGET_FILE:nemi_community_llm_host> --numeric-mode "${NEMI_NUMERIC_MODE}")
            # This fixture installs a generic Skirmish pair. A planet
            # installer must never be treated as that generic runner.
            nemi_planet_distribution(bound)
            if(NOT bound)
                add_test(NAME fledge_community_pair COMMAND "${Python3_EXECUTABLE}" -B
                    "${PROJECT_SOURCE_DIR}/tests/tools/fledge_community_pair.py"
                    ${_nemi_headless_kit} ${community_pair} --mode "${NEMI_NUMERIC_MODE}")
            endif()
        endif()
        return()
    endif()
    nemi_fledge_target_arch(arch)
    if(NOT arch MATCHES "^(arm64|x86_64)$")
        return()
    endif()
    set(pin "")
    if(NEMI_FLEDGE_COMMUNITY_KIT)
        get_filename_component(kit "${NEMI_FLEDGE_COMMUNITY_KIT}" ABSOLUTE)
    else()
        # Never search next to an explicit kit. Pair only the engine's own
        # selected generic distribution with a separately pinned Gather kit.
        if(NEMI_FLEDGE_HEADLESS_KIT OR NOT _nemi_headless_kit)
            return()
        endif()
        nemi_distribution_kit(base base_pin)
        if(NOT base OR NOT base STREQUAL _nemi_headless_kit)
            return()
        endif()
        set(kit "${base}-community")
        if(IS_SYMLINK "${kit}" OR NOT IS_DIRECTORY "${kit}" OR IS_SYMLINK "${kit}.sha256"
           OR NOT EXISTS "${kit}.sha256" OR IS_DIRECTORY "${kit}.sha256")
            return()
        endif()
        file(SIZE "${kit}.sha256" bytes)
        if(bytes LESS 64 OR bytes GREATER 66)
            return()
        endif()
        file(READ "${kit}.sha256" pin)
        string(STRIP "${pin}" pin)
        string(LENGTH "${pin}" length)
        if(NOT length EQUAL 64 OR NOT pin MATCHES "^[0-9a-f]+$")
            return()
        endif()
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${kit}.sha256")
    endif()
    set(check "${Python3_EXECUTABLE}" -B "${PROJECT_SOURCE_DIR}/tools/fledge/headless_kit.py"
        verify "${kit}" --app community --arch "${arch}" --mode "${NEMI_NUMERIC_MODE}")
    if(pin)
        list(APPEND check --manifest-sha256 "${pin}")
    endif()
    execute_process(COMMAND ${check} RESULT_VARIABLE status TIMEOUT 90 OUTPUT_QUIET)
    if(NOT status STREQUAL "0")
        return()
    endif()
    add_custom_target(nemi_community_kit_check COMMAND ${check} VERBATIM)
    nemi_add_fledge_executable(nemi_community_llm_host "${kit}/program.c" "${kit}")
    add_dependencies(nemi_community_llm_host nemi_community_kit_check)
    if(NEMI_BUILD_TESTS)
        add_test(NAME fledge_community_kit_verify COMMAND ${check})
        if(pin)
            add_test(NAME fledge_community_distribution COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_community_distribution.py" "${base}" "${kit}"
                --arch "${arch}" --mode "${NEMI_NUMERIC_MODE}")
        endif()
        add_test(NAME fledge_community_kit_auto COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_kit_auto.py" "${kit}"
            --arch "${arch}" --mode "${NEMI_NUMERIC_MODE}" --community)
        add_test(NAME fledge_community_host COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_community_host.py" $<TARGET_FILE:nemi_community_llm_host>
            --numeric-mode "${NEMI_NUMERIC_MODE}")
    endif()
endfunction()

# An empty checkout means the standalone runner already initialized the
# toolchain. A native project may supply only a validated AUTO checkout.
function(nemi_add_community checkout)
    if(NOT UNIX OR EMSCRIPTEN OR ANDROID OR IOS)
        return()
    endif()
    if(checkout)
        if(DEFINED NEMI_FLEDGE_COMMUNITY_HOST AND NOT NEMI_FLEDGE_COMMUNITY_HOST)
            return()
        endif()
        # The host installs Gather itself. Ignore the project's script index,
        # without modifying the directory scope used later by network apps.
        set(NEMI_FLEDGE_SOURCE "${checkout}")
        set(NEMI_FLEDGE_RULES "")
        set(NEMI_FLEDGE_RULES_MAP "")
        include("${CMAKE_CURRENT_FUNCTION_LIST_DIR}/Standalone.cmake")
    endif()
    # The compiler emits a separate Darwin spool ABI and replay identity per slice.
    # Each source kit above is likewise bound to exactly one architecture.
    set(_community_arch OFF)
    if(_headless_arch MATCHES "^(arm64|x86_64)$" OR (APPLE AND _headless_arch STREQUAL "universal"))
        set(_community_arch ON)
    elseif(checkout)
        return()
    endif()
    # Do not cache a platform-dependent default when reusing a build tree.
    set(_community_host OFF)
    if(DEFINED NEMI_FLEDGE_COMMUNITY_HOST)
        set(_community_host "${NEMI_FLEDGE_COMMUNITY_HOST}")
    elseif(APPLE AND _community_arch AND NEMI_NUMERIC_MODE MATCHES "^(deterministic|float)$")
        set(_community_host ON)
    endif()
    if(_community_host)
        if(NOT _community_arch OR NOT (APPLE OR CMAKE_SYSTEM_NAME STREQUAL "Linux"))
            message(FATAL_ERROR "The Fledge job spool requires macOS or Linux on arm64/x86_64")
        endif()
        nemi_fledge_standalone_program(nemi_community_llm_host community headless/community community)
        # Independent from project bindings, just like the live host. Recheck
        # any pre-existing directory on each explicit distribution build.
        set(cpus "${_headless_arch}")
        if(_headless_arch STREQUAL "universal")
            set(cpus arm64 x86_64)
        endif()
        set(commands)
        foreach(cpu IN LISTS cpus)
            list(APPEND commands COMMAND "${CMAKE_COMMAND}" -E env "FLEDGE=${_compiler}"
                "${CMAKE_COMMAND}" -DKIND=generic -DAPP=community "-DPYTHON=${Python3_EXECUTABLE}"
                "-DARCH=${cpu}" "-DMODE=${NEMI_NUMERIC_MODE}"
                "-DDESTINATION=${CMAKE_BINARY_DIR}/headless-distribution"
                -P "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/Distribution.cmake")
        endforeach()
        add_custom_target(nemi_community_distribution ${commands}
            WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}" VERBATIM)
        if(NEMI_BUILD_TESTS)
            add_test(NAME fledge_community_host COMMAND "${Python3_EXECUTABLE}"
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_community_host.py" $<TARGET_FILE:nemi_community_llm_host>
                --numeric-mode "${NEMI_NUMERIC_MODE}")
            if(APPLE)
                if(_headless_arch STREQUAL "universal")
                    add_test(NAME fledge_community_universal COMMAND "${Python3_EXECUTABLE}" -B
                        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_community_universal.py"
                        $<TARGET_FILE:nemi_community_llm_host> --numeric-mode "${NEMI_NUMERIC_MODE}")
                endif()
                add_test(NAME fledge_community_auto COMMAND "${CMAKE_COMMAND}"
                    "-DSOURCE=${NEMI_FLEDGE_SOURCE}" "-DBUILD=${CMAKE_CURRENT_BINARY_DIR}/community-auto-test"
                    -P "${PROJECT_SOURCE_DIR}/tests/tools/fledge_community_auto.cmake")
            endif()
        endif()
    endif()
endfunction()

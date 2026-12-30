set(NEMI_FLEDGE_COMMUNITY_KIT "" CACHE PATH "Trusted Fledge community host source kit")

# Gather has its own entry point and never loads project installers.
function(nemi_add_community_kit)
    if(TARGET nemi_community_llm_host OR NOT NEMI_FLEDGE_COMMUNITY_KIT OR NOT Python3_EXECUTABLE
       OR NOT NEMI_DESKTOP OR NOT UNIX OR CMAKE_CROSSCOMPILING OR MSVC OR EMSCRIPTEN OR ANDROID OR IOS
       OR NOT CMAKE_C_COMPILER_ID MATCHES "^(Clang|AppleClang|GNU)$"
       OR NOT NEMI_NUMERIC_MODE MATCHES "^(deterministic|float)$"
       OR NEMI_NATIVE_HOT_RELOAD OR NEMI_PROTECTED_KEY OR NEMI_PROTECT_CONTENT OR NEMI_PROTECT_SERVER_URL
       OR NOT NEMI_FLEDGE_HEADLESS OR (DEFINED NEMI_FLEDGE_COMMUNITY_HOST AND NOT NEMI_FLEDGE_COMMUNITY_HOST))
        return()
    endif()
    if(NOT APPLE AND NOT (CMAKE_SYSTEM_NAME STREQUAL "Linux" AND NEMI_FLEDGE_COMMUNITY_HOST))
        return()
    endif()
    list(LENGTH CMAKE_OSX_ARCHITECTURES count)
    if(count GREATER 1)
        return()
    endif()
    nemi_fledge_target_arch(arch)
    if(NOT arch MATCHES "^(arm64|x86_64)$")
        return()
    endif()
    get_filename_component(kit "${NEMI_FLEDGE_COMMUNITY_KIT}" ABSOLUTE)
    set(check "${Python3_EXECUTABLE}" -B "${PROJECT_SOURCE_DIR}/tools/fledge/headless_kit.py"
        verify "${kit}" --app community --arch "${arch}" --mode "${NEMI_NUMERIC_MODE}")
    execute_process(COMMAND ${check} RESULT_VARIABLE status TIMEOUT 90 OUTPUT_QUIET)
    if(NOT status STREQUAL "0")
        return()
    endif()
    add_custom_target(nemi_community_kit_check COMMAND ${check} VERBATIM)
    nemi_add_fledge_executable(nemi_community_llm_host "${kit}/program.c" "${kit}")
    add_dependencies(nemi_community_llm_host nemi_community_kit_check)
    if(NEMI_BUILD_TESTS)
        add_test(NAME fledge_community_kit_verify COMMAND ${check})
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
        if(NOT _headless_arch MATCHES "^(arm64|x86_64)$")
            return()
        endif()
    endif()
    # Do not cache a platform-dependent default when reusing a build tree.
    set(_community_host OFF)
    if(DEFINED NEMI_FLEDGE_COMMUNITY_HOST)
        set(_community_host "${NEMI_FLEDGE_COMMUNITY_HOST}")
    elseif(APPLE AND _headless_arch MATCHES "^(arm64|x86_64)$" AND NEMI_NUMERIC_MODE MATCHES "^(deterministic|float)$")
        set(_community_host ON)
    endif()
    if(_community_host)
        if(NOT ((APPLE AND _headless_arch MATCHES "^(arm64|x86_64)$") OR
                (CMAKE_SYSTEM_NAME STREQUAL "Linux" AND _headless_arch MATCHES "^(arm64|x86_64)$")))
            message(FATAL_ERROR "The Fledge job spool requires macOS or Linux on arm64/x86_64")
        endif()
        nemi_fledge_standalone_program(nemi_community_llm_host community headless/community community)
        if(NEMI_BUILD_TESTS)
            add_test(NAME fledge_community_host COMMAND "${Python3_EXECUTABLE}"
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_community_host.py" $<TARGET_FILE:nemi_community_llm_host>
                --numeric-mode "${NEMI_NUMERIC_MODE}")
            if(APPLE)
                add_test(NAME fledge_community_auto COMMAND "${CMAKE_COMMAND}"
                    "-DSOURCE=${NEMI_FLEDGE_SOURCE}" "-DBUILD=${CMAKE_CURRENT_BINARY_DIR}/community-auto-test"
                    -P "${PROJECT_SOURCE_DIR}/tests/tools/fledge_community_auto.cmake")
            endif()
        endif()
    endif()
endfunction()

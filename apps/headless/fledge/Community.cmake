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

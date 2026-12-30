include("${CMAKE_CURRENT_LIST_DIR}/Standalone.cmake")
set(NEMI_FLEDGE_RULES "" CACHE FILEPATH "Fledge register(s) module for the scripts in NEMI_CONTENT_DIR")
set(NEMI_FLEDGE_RULES_MAP "" CACHE STRING "Project-relative map with additional ported scripts")
if(NEMI_FLEDGE_RULES_MAP AND NOT NEMI_FLEDGE_RULES)
    message(FATAL_ERROR "NEMI_FLEDGE_RULES_MAP needs NEMI_FLEDGE_RULES")
endif()
set(_rules_args)
set(_rules_inputs)
if(NEMI_FLEDGE_RULES)
    if(NOT EXISTS "${NEMI_FLEDGE_RULES}" OR IS_DIRECTORY "${NEMI_FLEDGE_RULES}")
        message(FATAL_ERROR "NEMI_FLEDGE_RULES must name an existing Fledge file")
    endif()
    # Read the same commented game.json and custom rules path as the builder.
    execute_process(COMMAND "${Python3_EXECUTABLE}" -B -c
        "import sys, pathlib; from tools.fledge.build_battle import rules_document; print(rules_document(pathlib.Path(sys.argv[1])).as_posix())"
        "${NEMI_CONTENT_DIR}" WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
        OUTPUT_VARIABLE _rules_document OUTPUT_STRIP_TRAILING_WHITESPACE
        COMMAND_ERROR_IS_FATAL ANY)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
        "${NEMI_CONTENT_DIR}/game.json" "${_builder}" "${PROJECT_SOURCE_DIR}/tools/pkg/asset_packs.py")
    file(GLOB_RECURSE _rules_scripts CONFIGURE_DEPENDS "${NEMI_CONTENT_DIR}/scripts/*.lua")
    set(_rules_inputs "${NEMI_FLEDGE_RULES}" "${NEMI_CONTENT_DIR}/game.json"
        "${_rules_document}" "${PROJECT_SOURCE_DIR}/tools/pkg/asset_packs.py" ${_rules_scripts})
    set(_rules_args --rules "${NEMI_FLEDGE_RULES}" --rules-project "${NEMI_CONTENT_DIR}")
    if(NEMI_FLEDGE_RULES_MAP)
        get_filename_component(_rules_map "${NEMI_FLEDGE_RULES_MAP}" ABSOLUTE BASE_DIR "${NEMI_CONTENT_DIR}")
        list(APPEND _rules_args --rules-map "${_rules_map}")
        list(APPEND _rules_inputs "${_rules_map}")
    endif()
endif()
# Stage optional installers and AI policies independently. Watching both
# exact names also catches files added after the initial configuration.
set(_project_fledge)
if(_native_dir)
    foreach(_kind IN ITEMS native ai)
        file(GLOB _binding CONFIGURE_DEPENDS "${_native_dir}/project_${_kind}.fdg")
        if(_binding)
            if(IS_DIRECTORY "${_binding}")
                message(FATAL_ERROR "project_${_kind}.fdg must be a file")
            endif()
            list(APPEND _rules_args "--${_kind}" "${_binding}")
            list(APPEND _project_fledge "${_binding}")
            if(_kind STREQUAL "ai")
                file(GLOB _decisions CONFIGURE_DEPENDS "${_native_dir}/../fledge/*.fdg")
                list(APPEND _project_fledge ${_decisions})
            endif()
        endif()
    endforeach()
    list(APPEND _rules_inputs ${_project_fledge})
endif()
# Make also needs a changed prerequisite when switching modules, removing a
# script or returning to the generic build with an older source timestamp.
string(SHA256 _rules_key "${_rules_inputs}")
file(GENERATE OUTPUT "${_work}/binding.key" CONTENT "${_rules_key}\n")
nemi_fledge_program(nemi_headless headless headless/main program)
if(UNIX AND NOT EMSCRIPTEN AND NOT ANDROID AND NOT IOS)
    option(NEMI_FLEDGE_COMMUNITY_HOST "Use the Fledge Gather Lab authority and POSIX spool" OFF)
    if(NEMI_FLEDGE_COMMUNITY_HOST)
        if(NOT ((APPLE AND _headless_arch STREQUAL "arm64") OR
                (CMAKE_SYSTEM_NAME STREQUAL "Linux" AND _headless_arch MATCHES "^(arm64|x86_64)$")))
            message(FATAL_ERROR "The Fledge job spool requires macOS arm64 or Linux arm64/x86_64")
        endif()
        nemi_fledge_program(nemi_community_llm_host community headless/community community)
        if(NEMI_BUILD_TESTS)
            add_test(NAME fledge_community_host COMMAND "${Python3_EXECUTABLE}"
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_community_host.py" $<TARGET_FILE:nemi_community_llm_host>)
        endif()
    endif()
endif()
if(NEMI_BUILD_TESTS)
    add_test(NAME fledge_headless_default COMMAND "${CMAKE_COMMAND}" -P
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_default.cmake")
    if(NEMI_NUMERIC_MODE STREQUAL "deterministic")
        add_test(NAME fledge_headless_ai_staging COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_ai_staging.py")
        if(NOT NEMI_FLEDGE_RULES AND NOT _project_fledge)
            add_test(NAME fledge_headless_builtin_lab COMMAND "${Python3_EXECUTABLE}"
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_binding.py" $<TARGET_FILE:nemi_headless> --builtin)
        elseif(NEMI_FLEDGE_RULES STREQUAL "${PROJECT_SOURCE_DIR}/tests/fledge/rules/lab_rules.fdg"
           AND NEMI_CONTENT_DIR STREQUAL "${PROJECT_SOURCE_DIR}/tests/checksums/games/lua_lab")
            add_test(NAME fledge_headless_binding COMMAND "${Python3_EXECUTABLE}"
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_binding.py" $<TARGET_FILE:nemi_headless>)
        endif()
        add_test(NAME fledge_headless_modules COMMAND "${Python3_EXECUTABLE}"
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_modules.py" $<TARGET_FILE:nemi_headless>)
    endif()
    add_test(NAME fledge_headless_cli COMMAND "${Python3_EXECUTABLE}"
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_test.py" $<TARGET_FILE:nemi_headless>
        --numeric-mode "${NEMI_NUMERIC_MODE}" --target-arch "${_headless_arch}")
endif()

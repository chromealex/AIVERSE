if(NOT NEMI_DESKTOP OR NOT CMAKE_SYSTEM_NAME MATCHES "^(Darwin|Linux)$"
   OR NOT NEMI_NUMERIC_MODE STREQUAL "deterministic")
    message(FATAL_ERROR "Fledge network programs require a deterministic Linux or macOS desktop build")
endif()
include("${PROJECT_SOURCE_DIR}/apps/headless/fledge/Standalone.cmake")
set(NEMI_FLEDGE_SERVER_EXTENSIONS "" CACHE FILEPATH "Fledge project_server module for the standalone server")
if(NEMI_FLEDGE_SERVER_EXTENSIONS AND NOT EXISTS "${NEMI_FLEDGE_SERVER_EXTENSIONS}")
    message(FATAL_ERROR "NEMI_FLEDGE_SERVER_EXTENSIONS must name a Fledge file")
endif()
foreach(_app IN ITEMS server netbot battle)
    nemi_fledge_program(nemi_${_app} ${_app} ${_app}/main ${_app})
endforeach()
if(NEMI_BUILD_TESTS)
    add_test(NAME fledge_battle_cli COMMAND "${Python3_EXECUTABLE}" -B
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_battle_test.py" $<TARGET_FILE:nemi_battle>)
    add_test(NAME fledge_server_netbot COMMAND "${Python3_EXECUTABLE}" -B
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_server_netbot.py"
        $<TARGET_FILE:nemi_server> $<TARGET_FILE:nemi_netbot>)
    set_tests_properties(fledge_server_netbot PROPERTIES TIMEOUT 50)
endif()

# Preserve the acceptance name without pulling UnitBattle.cpp back into
# the standalone build. The suite stages its own locked test package.
if(NEMI_BUILD_TESTS)
    set(_battle_suite "${Python3_EXECUTABLE}" -B
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_battle_suite.py"
        --compiler "${_compiler}" --work "${_work}" --templates "${NEMI_TEMPLATES_DIR}")
    add_custom_target(nemi_battle_tests COMMAND ${_battle_suite} VERBATIM)
    add_test(NAME nemi_battle_tests COMMAND ${_battle_suite})
    set_tests_properties(nemi_battle_tests PROPERTIES RUN_SERIAL TRUE TIMEOUT 1200)
endif()

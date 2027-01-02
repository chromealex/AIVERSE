include("${PROJECT_SOURCE_DIR}/apps/headless/fledge/Standalone.cmake")
if(NEMI_BUILD_SERVER)
    nemi_fledge_standalone_program(nemi_battle battle battle/main battle)
    if(NEMI_BUILD_TESTS)
        add_test(NAME fledge_battle_cli COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_battle_test.py" $<TARGET_FILE:nemi_battle>)
    endif()
endif()

# Preserve the acceptance name without pulling UnitBattle.cpp back into
# the standalone build. The suite stages its own locked test package.
if(NEMI_BUILD_TESTS)
    add_test(NAME fledge_battle_auto COMMAND "${CMAKE_COMMAND}"
        "-DSOURCE=${NEMI_FLEDGE_SOURCE}" "-DBUILD=${_work}/battle-auto"
        -P "${PROJECT_SOURCE_DIR}/tests/tools/fledge_battle_auto.cmake")
    set(_battle_suite "${Python3_EXECUTABLE}" -B
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_battle_suite.py"
        --compiler "${_compiler}" --work "${_work}" --templates "${NEMI_TEMPLATES_DIR}")
    add_custom_target(nemi_battle_tests COMMAND ${_battle_suite} VERBATIM)
    add_test(NAME nemi_battle_tests COMMAND ${_battle_suite})
    set_tests_properties(nemi_battle_tests PROPERTIES RUN_SERIAL TRUE TIMEOUT 1200)
endif()

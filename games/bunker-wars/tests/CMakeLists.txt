# Bunker Wars computer player tests: the module sources compiled into one test executable with the engine core.
include(${CMAKE_CURRENT_LIST_DIR}/../fledge/Library.cmake)
include("${PROJECT_SOURCE_DIR}/apps/headless/fledge/Default.cmake")
nemi_pinned_checkout(_bw_source)
if(_bw_source AND Python3_EXECUTABLE AND NEMI_DESKTOP AND NOT CMAKE_CROSSCOMPILING)
    # Use the project-installed controller and the actual simulation. Native
    # AI sources still reference GameCore entry points removed in d5df4972c4.
    set(_bw_suite "${Python3_EXECUTABLE}" -B "${PROJECT_SOURCE_DIR}/tests/tools/fledge_bw_suite.py"
        --compiler "${_bw_source}/target/release/fledge${CMAKE_EXECUTABLE_SUFFIX}"
        --templates "${NEMI_TEMPLATES_DIR}" --work "${CMAKE_CURRENT_BINARY_DIR}")
    if(NEMI_NUMERIC_MODE STREQUAL "float")
        list(APPEND _bw_suite --float)
    endif()
    add_custom_target(nemi_bunker_wars_tests COMMAND ${_bw_suite} VERBATIM)
    add_test(NAME bunker_wars_ai COMMAND ${_bw_suite})
    set_tests_properties(bunker_wars_ai PROPERTIES TIMEOUT 1200 RUN_SERIAL TRUE)
else()
    add_executable(nemi_bunker_wars_tests BwAITests.cpp
        ../native/bw-ai/BwAI.cpp ../native/bw-ai/BwAIBots.cpp ../native/bw-ai/BwAIData.cpp ../native/bw-ai/BwAIScript.cpp
        ../native/bw-ai/BwAISkills.cpp ../native/bw-ai/BwAIWorld.cpp)
    target_include_directories(nemi_bunker_wars_tests PRIVATE "${PROJECT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(nemi_bunker_wars_tests PRIVATE nemi_game nemi_bunker_wars_fledge)
    target_compile_definitions(nemi_bunker_wars_tests PRIVATE NEMI_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
    add_test(NAME bunker_wars_ai COMMAND nemi_bunker_wars_tests)
endif()
add_executable(nemi_bunker_wars_mind_tests BwMindTests.cpp)
target_include_directories(nemi_bunker_wars_mind_tests PRIVATE "${PROJECT_SOURCE_DIR}")
target_link_libraries(nemi_bunker_wars_mind_tests PRIVATE nemi_engine nemi_bunker_wars_fledge)
add_test(NAME bunker_wars_mind COMMAND nemi_bunker_wars_mind_tests)

# Bunker Wars computer player tests: the module sources compiled into one test executable with the engine core.
add_executable(nemi_bunker_wars_tests BwAITests.cpp
    ../native/bw-ai/BwAI.cpp ../native/bw-ai/BwAIBots.cpp ../native/bw-ai/BwAIData.cpp ../native/bw-ai/BwAIScript.cpp
    ../native/bw-ai/BwAISkills.cpp ../native/bw-ai/BwAIWorld.cpp)
target_include_directories(nemi_bunker_wars_tests PRIVATE "${PROJECT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(nemi_bunker_wars_tests PRIVATE nemi_game)
target_compile_definitions(nemi_bunker_wars_tests PRIVATE NEMI_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
add_test(NAME bunker_wars_ai COMMAND nemi_bunker_wars_tests)

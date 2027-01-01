# Bunker Wars computer player (rules "ai": {"controller": "bw"}). A Bunker Wars project adds this directory from
# its own native/CMakeLists.txt:
#   add_subdirectory("${NEMI_NATIVE_ENGINE_ROOT}/games/bunker-wars/native/bw-ai" bw-ai)
nemi_native_module(ID bw_ai VERSION 1 ENTRY createBwAIModule SOURCES
    BwAIModule.cpp BwAI.cpp BwAIBots.cpp BwAIData.cpp BwAIScript.cpp BwAISkills.cpp BwAIWorld.cpp)
include(${CMAKE_CURRENT_LIST_DIR}/../../fledge/Library.cmake)
nemi_native_link(ID bw_ai LIBRARIES nemi_bunker_wars_fledge)

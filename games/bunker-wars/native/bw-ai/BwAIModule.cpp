// Native module entry of the Bunker Wars computer player. The module itself has no per-match state: linking it
// registers the AI controller kind "bw" (rules "ai": {"controller": "bw"}), see BwAI.cpp.
#include "engine/game/NativeSystem.h"

namespace {
struct BwAIModule {
    static void setup(nemi::Simulation&, const nemi::Json&) {}
};
}
std::unique_ptr<nemi::game::NativeModule> createBwAIModule() {
    return nemi::game::NativeSystem::installer<BwAIModule>();
}

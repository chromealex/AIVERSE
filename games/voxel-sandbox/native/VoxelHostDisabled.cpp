// Packaged client without the voxel module (game.json packaging.engineModules, CMake
// NEMI_GAME_WITH_VOXEL_SYSTEMS=OFF): a project whose rules have a "voxelGame" object is refused with the
// same message as every other optional module, instead of running without its systems. Takes the place of
// VoxelHostRegistration.cpp in that build (CMakeLists.txt here); the engine core still never names the game.
#include "engine/game/HostSystems.h"
#include <stdexcept>

namespace {
const nemi::game::HostSystemsRegistrar registrar{{
    "voxelGame",
    [](const nemi::Json& rules, const nemi::Json&) { return rules["voxelGame"].isObject(); },
    []() -> std::shared_ptr<nemi::game::HostSystems> {
        throw std::runtime_error("Voxel systems are not in this build; add voxel-systems to packaging.engineModules");
    }}};
}

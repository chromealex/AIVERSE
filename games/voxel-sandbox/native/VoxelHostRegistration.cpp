// Registers the voxel sandbox systems with the one game host (engine/game/HostSystems.h): a project whose rules
// have a "voxelGame" object runs its match on VoxelHost. Compiled into every program that links nemi_game
// (CMakeLists.txt here), so the engine core never names the voxel game.
#include "engine/game/HostSystems.h"

namespace nemi::voxelgame { std::shared_ptr<game::HostSystems> makeVoxelHost(); }

namespace {
const nemi::game::HostSystemsRegistrar registrar{{
    "voxelGame",
    [](const nemi::Json& rules, const nemi::Json&) { return rules["voxelGame"].isObject(); },
    [] { return nemi::voxelgame::makeVoxelHost(); }}};
}

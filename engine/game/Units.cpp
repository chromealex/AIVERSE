// Orders and movement: move/attack-move/patrol, gathering from nodes and fields (with harvesters,
// reclaim, upkeep), construction in walk/warp/morph modes, repair, entering garrisons, casting.
#include "DeformationCollision.h"
#include "Internal.h"
#include "engine/core/WorkerPool.h"
#include <algorithm>
#include <map>

namespace nemi::game {
using namespace detail;

// ================================================================= queries

// ================================================================= movement helpers

void GameCore::stopMoving(Simulation& sim, Entity e) {
    pathBatch_.drop(e);
    if (auto* m = sim.world().tryGet<Mobile>(e)) { m->moving = false; m->path.clear(); m->pathPos = 0; m->stuck = Real{}; m->flow = false; }
}

// ================================================================= melee surround

namespace {
// 32 unit directions (cos, sin) in 16.16 fixed point, k * 11.25 degrees.
constexpr int32_t kDir32[32][2] = {{65536, 0}, {64277, 12785}, {60547, 25080}, {54491, 36410}, {46341, 46341}, {36410, 54491}, {25080, 60547}, {12785, 64277},
    {0, 65536}, {-12785, 64277}, {-25080, 60547}, {-36410, 54491}, {-46341, 46341}, {-54491, 36410}, {-60547, 25080}, {-64277, 12785},
    {-65536, 0}, {-64277, -12785}, {-60547, -25080}, {-54491, -36410}, {-46341, -46341}, {-36410, -54491}, {-25080, -60547}, {-12785, -64277},
    {0, -65536}, {12785, -64277}, {25080, -60547}, {36410, -54491}, {46341, -46341}, {54491, -36410}, {60547, -25080}, {64277, -12785}};
} // namespace

// ================================================================= orders

// ================================================================= movement

} // namespace nemi::game

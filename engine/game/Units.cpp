#include "Internal.h"

namespace nemi::game {

void GameCore::stopMoving(Simulation& sim, Entity e) {
    if (auto* m = sim.world().tryGet<Mobile>(e)) { m->moving = false; m->path.clear(); m->pathPos = 0; m->stuck = Real{}; m->flow = false; }
}

} // namespace nemi::game

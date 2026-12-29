// Fog memory (rules fogOfWar.memory; docs/fog-of-war.md): every player keeps the last state it saw of the other
// players' and neutral objects (structures, optionally units). The view shows that record instead of the live
// object wherever the ground is out of sight, and orders may target it: an attack on a remembered object walks to
// where it was last seen and turns into a normal attack once the object is in sight again, or ends when the player
// sees that ground and the object is not there any more.
//
// Update (after each vision pass): an object in sight (vision 2 and not hidden by statuses) refreshes its record;
// a record whose cell is in sight but whose object was not seen there is dropped (destroyed, moved, hidden). Records
// are kept sorted by (entity index, generation), so the result never depends on pool order.
//
// GPU-TWIN: exempt — per-object record bookkeeping (a branchy merge over the objects of a match every 5 ticks, no
// per-cell or per-pair bulk math); the per-cell vision it reads already has its twin (GpuVisionFlat).
#include "Internal.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

namespace {
bool entityLess(const Entity& a, const Entity& b) { return a.index != b.index ? a.index < b.index : a.gen < b.gen; }
} // namespace

const FogMemoryRecord* GameCore::rememberedObject(const Simulation& sim, uint8_t player, Entity e) const {
    const auto* gs = sim.world().resourceConst<GameState>();
    if (!gs || !e.valid() || player >= game::sideCount<game::SideFogMemory>(sim.world())) return nullptr;
    const auto& mem = game::sideOf<game::SideFogMemory>(sim.world(), player).records;
    auto it = std::lower_bound(mem.begin(), mem.end(), e, [](const FogMemoryRecord& r, Entity x) { return entityLess(r.entity, x); });
    return it != mem.end() && it->entity == e ? &*it : nullptr;
}

bool GameCore::targetInSight(Simulation& sim, uint8_t player, Entity e) const {
    World& w = sim.world();
    if (!w.alive(e) || !w.has<Transform>(e)) return false;
    const GameState& gs = *w.resource<GameState>();
    if (player == 0 || player >= game::sideCount<game::SideVision>(w)) return true;
    const int32_t c = gs.grid.cellOf(w.get<Transform>(e).pos);
    return c >= 0 && size_t(c) < game::sideOf<game::SideVision>(w, player).cells.size() && game::sideOf<game::SideVision>(w, player).cells[size_t(c)] == 2 && canSee(sim, e, player);
}

} // namespace nemi::game

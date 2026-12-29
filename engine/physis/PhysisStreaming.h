// PHYSIS chunk streaming for large worlds (2026-11-22).
//
// The grid is split into square chunks (chunkCells x chunkCells). Any entity
// with an ActivityAnchor (a player, a camera rig, a vehicle, a scripted
// region — the game does not matter) keeps the chunks within its radius
// simulated; all other chunks are DORMANT: their weather, surface, fire and
// local flood are frozen until an anchor comes near again. Dormant cells act
// as walls for flood transfer (no water is lost or created at the border) and
// never ignite, but active cells still read their frozen values.
//
// Determinism: anchors and the mask are authoritative ECS data, saved and
// hashed; the mask is recomputed by the "physis.streaming" system at the
// start of every tick from anchors in ECS order, so all peers agree.
// With no anchor at all every chunk is active (old behaviour), so enabling
// streaming never freezes a world by accident.
//
// Cost: climate/surface/disaster work is done only for active cells; light
// O(cells) bookkeeping scans remain. Chunk data stays resident in memory: this
// is simulation streaming (what is updated), not paging cells to disk.
//
// Map: "physis": { "streaming": { "chunkCells": 32 },
//                  "anchors": [ { "x": 0, "z": 0, "radiusMeters": 2048 } ] }
#pragma once
#include "Physis.h"
#include "PhysisChunkMask.h"
#include "../core/Archive.h"
#include <algorithm>

namespace nemi::physis {

struct ActivityAnchor {
    Vec3 position{};                          // Fixed world metres (x/z used)
    Real radiusMeters = Real::fromInt(1024);
};

inline void io(Archive& a, ActiveChunks& v) {
    a(v.chunkCells, v.chunksX, v.chunksZ, v.all, v.revision, v.active);
}
inline void io(Archive& a, ActivityAnchor& v) { a(v.position, v.radiusMeters); }

// Creates the mask (all active). Call once after initialize().
inline void enableStreaming(World& world, std::int32_t chunkCells = 32) {
    const auto* state = world.resourceConst<State>();
    if (!state) throw std::logic_error("PHYSIS not initialized");
    if (chunkCells < 4 || chunkCells > 1024)
        throw std::invalid_argument("PHYSIS streaming chunkCells must be 4..1024");
    ActiveChunks mask;
    mask.chunkCells = chunkCells;
    mask.chunksX = (state->settings.width + chunkCells - 1) / chunkCells;
    mask.chunksZ = (state->settings.height + chunkCells - 1) / chunkCells;
    mask.active.assign(std::size_t(mask.chunksX) * std::size_t(mask.chunksZ), 1);
    world.setResource<ActiveChunks>(mask);
}

// Recompute the mask from all ActivityAnchor components. Deterministic: pure
// Fixed/integer math, chunk rectangles test circle-vs-box on the X/Z plane.
void updateActiveChunks(World& world);

std::size_t activeCellCount(const World& world);

inline Entity addActivityAnchor(World& world, Vec3 position, Real radiusMeters) {
    const Entity e = world.create();
    world.add<ActivityAnchor>(e, ActivityAnchor{position, radiusMeters});
    return e;
}

} // namespace nemi::physis

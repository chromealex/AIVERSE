// Vision / fog of war (docs/terrain.md § Vision, docs/planets.md §3). Every 5 ticks: cells lit last pass fall back
// to "explored", then every unit lights the cells it sees for its owner and the allies sharing vision.
//
// The result is defined by the brute-force reference (visionFlatRef / visionSphereRef below: every unit marches a
// line of sight to every cell of its disk, every pass). The fast path computes exactly the same cells, in the same
// order (visibleCells is saved), with derived caches that never enter the hashed / saved state:
// - per unit: the list of cells it sees, kept while its inputs stay the same (flat: cell, sight, type; planets: exact
//   position, sight, type) and no cell it read changed (16 x 16 cell tiles marked dirty when a ground / occluder /
//   cliff level / dig cell changes). Replaying a list = the reference's see() calls in the reference's order. On planets
//   the reference skips cells the owner already sees this pass before testing them; replay applies the same skip,
//   so the outcome is identical (non-visible cells never call see()). Planet units build their list on the second
//   pass at the same position (a moving unit takes the reference path: the skip makes one-off passes cheaper).
// - flat ground / occluder heights (GameState::visionBase / visionOcc) are updated incrementally from the cells whose
//   corners, levels, dig state or blockers changed instead of being rebuilt over the whole map every pass.
// Flat heights, their changes and the cells of a viewer: engine/fledge/fog_sight.fdg.
// - planets: cell centres cached per cell, distance tests on squared lengths (exact equivalent of the sqrt compare).
// The cache is tied to a GameState by a token: a snapshot restore, a loaded save or another simulation starts it
// over (full rebuild), so rollback / load can never see stale entries.
#include "Internal.h"
#include "engine/game/fledge/MatchSession.h"
#include "engine/fledge/FogSight.h"
#include "engine/fledge/PlanetSight.h"
#include "engine/core/WorkerPool.h"
#include "engine/core/FixedMath.h"
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace nemi::game {
using namespace detail;

struct VisionCache {
    static constexpr int kTile = 16;
    uint64_t token = 0;
    int W = 0, H = 0, TW = 0, TH = 0;
    bool sphere = false;
    std::vector<uint8_t> dirty;          // per tile, this pass
    std::vector<int32_t> dirtyList;
    // inputs of the last pass (flat)
    std::vector<int16_t> corner;
    std::vector<int8_t> level;
    std::vector<uint8_t> dig;
    std::vector<int64_t> raises, raisesNew;   // flat blockers, pairs: cell, height in 1/64
    // planets
    std::vector<int32_t> standCells, standCellsNew;     // blockers: cells and heights
    std::vector<Real> standHighs, standHighsNew;
    std::vector<Real> walls, places, squares;           // what stands on cells; found when needed: where cells are, how far their top is
    struct Entry {
        uint8_t state = 0;               // 0 none, 1 key known (planets: seen once), 2 cells valid
        uint16_t type = 0;
        int32_t cx = 0, cy = 0, r = 0;   // flat key
        Vec3 pos{};                      // planet key
        Real sight{};
        int32_t tx0 = 0, ty0 = 0, tx1 = -1, ty1 = -1;   // flat: tiles read
        std::vector<int32_t> cells;      // cells seen, in the reference's order
        std::vector<int32_t> tiles;      // planets: tiles read
    };
    Pool<Entry> entries;                 // detached observer rows, invalidated with the cache token

};

namespace {
std::atomic<uint64_t> gVisionToken{0};
} // namespace

void GameCore::setVisionReference(bool on) { visionRef_ = on; }

// Keep the cached and reference implementations local. Both use the same
// effective sight query (tech, effects, scripts and progression).
namespace {

// ----------------------------------------------------------------- flat maps

// ----------------------------------------------------------------- planets

// ----------------------------------------------------------------- reference (brute force)

} // namespace

void sysVision(Simulation& sim) { runMatchSystem(sim, MatchSystem::Vision); }

} // namespace nemi::game

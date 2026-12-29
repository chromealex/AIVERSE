// TerraWeave automatic observer-driven residency for large worlds.
//
// TerrainMutationCoordinator::publishVisible() and publishGrass() (and the
// one-call publishNativeTerraWeaveFrame barrier) need the HOST to say which
// terrain tiles stay pinned (render + SpatialWorld/Box3D collision) and which
// rectangle receives cosmetic grass. Until now every host had to compute that
// set itself. This planner turns any number of observers (local camera,
// players, AI agents, server interest points) into:
//   * a deterministic, bounded, priority-ordered pinned tile list with
//     enter/leave hysteresis so tiles do not thrash at a ring boundary;
//   * a snapped grass rectangle around the primary observer that only moves
//     when the observer leaves a dead zone (no per-frame GPU churn).
// Game-independent, presentation/host side only: integer centimetres, no
// floats, no ECS writes, no GPU calls. Result order never depends on the
// order observers are supplied in or on std::map iteration of foreign data.
// The plan itself is in Fledge: engine/fledge/ground_stream.fdg, engine/world/fledge/Ground.cpp.
#pragma once
#include "engine/mechanics/world/SpatialWorld.h"
#include "engine/world/TerraWeave.h"
#include "engine/spatial/IntegerCellRange.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <utility>
#include <cstdlib>
#include <span>
#include <stdexcept>
#include <vector>

namespace nemi::terraweave {

struct TerraStreamObserver {
    int64_t xCm=0, zCm=0;
    // 0 = use TerraStreamingSettings::collisionRadiusCm. Gameplay agents that
    // only need ground under their feet may pass a smaller radius.
    int32_t radiusCm=0;
    // Lower value = more important when the tile budget overflows. The
    // primary observer (grass centre) is the one with the lowest priority,
    // ties broken by position.
    uint32_t priority=0;
};

struct TerraStreamingSettings {
    int32_t tileSizeCm=12800;        // TerrainMutationCoordinator cell size * 100
    int32_t collisionRadiusCm=19200; // tiles intersecting this disc are pinned
    int32_t hysteresisCm=3200;       // pinned tiles stay until radius+hysteresis
    size_t maxPinnedTiles=64;        // <= 512 (publishVisible hard limit)
    int32_t grassRadiusCm=6400;      // half size of the grass rectangle
    int32_t grassDeadZoneCm=1600;    // grass rectangle re-centres past this
    int32_t grassSnapCm=800;         // grass centre is snapped to this grid
};

void validateTerraStreamingSettings(const TerraStreamingSettings& s);

struct TerraStreamingPlan {
    // Sorted by (best observer priority, squared distance to the nearest
    // observer, cell) - pass straight to publishVisible() so the nearest
    // tiles are uploaded first under its per-frame upload budget.
    std::vector<world::Cell> pinnedCells;
    RectCm grassArea{};
    bool grassValid=false;
    bool pinnedChanged=false;   // set differs from the previous plan
    bool grassMoved=false;      // grass rectangle differs from the previous plan
    size_t entered=0, left=0;   // tiles added / dropped versus previous plan
    size_t overflowTiles=0;     // wanted tiles dropped by maxPinnedTiles
    // Forest/Horizon hosts that stream from one camera use this observer.
    int64_t primaryXCm=0, primaryZCm=0;
};

class TerraWeaveStreamingPlanner {
public:
    explicit TerraWeaveStreamingPlanner(TerraStreamingSettings settings={})
        :settings_(settings) {validateTerraStreamingSettings(settings_);}

    const TerraStreamingSettings& settings()const{return settings_;}
    const std::vector<world::Cell>& pinned()const{return pinned_;}

    // Tile containing a world position (floor division, negative safe).
    world::Cell tileAt(int64_t xCm,int64_t zCm)const{
        return {int32_t(floorDiv(xCm,settings_.tileSizeCm)),0,
                int32_t(floorDiv(zCm,settings_.tileSizeCm))};
    }
    RectCm tileRect(world::Cell c)const{
        const int64_t s=settings_.tileSizeCm;
        return {int64_t(c.x)*s,int64_t(c.z)*s,(int64_t(c.x)+1)*s,(int64_t(c.z)+1)*s};
    }

    // Forget residency history (after a teleport/load the host wants a
    // fresh plan without hysteresis carry-over).
    void reset(){pinned_.clear();grassCentre_.reset();}

    TerraStreamingPlan update(std::span<const TerraStreamObserver> observers);

private:
    static int64_t floorDiv(int64_t a,int64_t b){
        return spatial::integerCellFloor(a,b); // positive validated span
    }
    TerraStreamingSettings settings_;
    std::vector<world::Cell> pinned_;          // sorted by Cell
    std::optional<std::pair<int64_t,int64_t>> grassCentre_;
};

} // namespace nemi::terraweave

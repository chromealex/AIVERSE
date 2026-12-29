// TerraWeave: bounded, immutable spatial wind snapshot for presentation.
// A PHYSIS/game/weather host owns simulation and publishes an entire snapshot.
// No game, renderer, wall-clock or ECS dependency. Coordinates are world cm.
// In Fledge: engine/fledge/forest_wind.fdg, engine/world/fledge/ForestView.cpp.
#pragma once
#include "engine/world/TerraWeaveWind.h"
#include <algorithm>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <vector>

namespace nemi::terraweave {

struct ForestWindSample {
    int32_t xCmPerSec=0, zCmPerSec=0;
    uint32_t gustPermille=350;
    constexpr bool operator==(const ForestWindSample&) const = default;
};

// Regular node lattice, row-major X-fastest. Outside the rectangle the
// fallback wind is used. A half-cell interior border fades into fallback,
// so published patches never create a visible step at their outer edges.
struct ForestWindField {
    int64_t originXcm=0, originZcm=0;
    int32_t spacingCm=6400;      // nodes, not tile centres
    uint32_t columns=0, rows=0;  // 0/0 means empty, otherwise 2..64 each
    std::vector<ForestWindSample> samples;

    void validate() const;
    bool anyWind() const {
        for(const auto& p:samples)
            if(p.xCmPerSec!=0 || p.zCmPerSec!=0)return true;
        return false;
    }
};

// Source state controls cycle, branch flex and lean cap. Only the velocity
// and gust fields vary spatially. This can be called per tree on the owning
// render thread; callers validate the immutable field once when publishing it.
ForestWindState sampleForestWindField(const ForestWindField* field,int64_t xCm,int64_t zCm,
                                      ForestWindState fallback);

// Blend a tree's local wind into one macro observer wind as it moves from
// near geometric LOD toward the far statistical Horizon HLOD. No abrupt
// wind direction change when a tree becomes an impostor.
ForestWindState blendForestWind(ForestWindState local,ForestWindState macro,uint32_t macroPermille);

} // namespace nemi::terraweave

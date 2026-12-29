// Game-independent bridge from read-only world-change events to GI dirty probes.
// Emit after ECS/world structural barriers, using the same world metres as the renderer.
// No ECS ownership, no simulation mutation and no references to game-module/TerraWeave types.
// The code is Fledge: engine/fledge/gi_lattice.fdg.
#pragma once
#include "GiUpdateScheduler.h"
#include <cstddef>
#include <cstdint>
#include <vector>

namespace nemi::render {

struct GiWorldChange {
    GiDirtyReason reason = GiDirtyReason::Geometry;
    GiBounds current{};
    GiBounds previous{};
    bool hasPrevious = false;
    float transportRadius = 0; // conservative light/indirect influence in metres
};

class GiWorldDirtyAccumulator {
public:
    struct Stats {
        size_t events = 0, regions = 0, probeMarks = 0;
        bool fullVolume = false;
    };
    static constexpr size_t kMaxRegions = 128;

    void submit(const GiWorldChange& event);

    size_t regionCount() const { return regions_.size(); }
    bool saturated() const { return fullBits_!=0; }
    void clear() { regions_.clear();fullBits_=0;eventCount_=0; }

    // Optionally report every marked physical probe ID so a GPU owner can
    // clear stale indirect immediately, before its budgeted relighting pass.
    Stats flush(GiUpdateScheduler& scheduler, std::vector<uint32_t>* affectedIndices = nullptr);

private:
    int append(GiBounds bounds,uint8_t bit,float radius);

    std::vector<GiDirtyRegion> regions_; // no two meet
    size_t eventCount_=0;
    uint8_t fullBits_=0;
};

} // namespace nemi::render

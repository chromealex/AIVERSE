// TerraWeave Stage 60 — deterministic mass-conserving slope failure.
// NEREID produces shoreline erosion / water saturation; TerraWeave owns
// soil movement and vegetation consequences. This is a heightfield soil
// relaxation policy, not a volumetric landslide or second water solver.
// All values are integer centimetres and no random/float state is used.
// Worked out in Fledge: engine/fledge/slopes.fdg, Slopes.cpp.
#pragma once
#include "engine/world/TerraWeaveEarthworks.h"
#include "engine/world/nereid/NereidErosion.h"
#include <cstdint>
#include <functional>
#include <vector>

namespace nemi::terraweave {

struct SlopeSoil {
    lib::nereid::ShoreSoil soil=lib::nereid::ShoreSoil::Loam;
    uint32_t waterSaturationPermille=0; // 0..1000; NEREID/PHYSIS-owned input
    uint32_t rootBindingPermille=0;     // 0..1000; saved vegetation source
};
using SlopeSoilSampler=std::function<SlopeSoil(EarthVertex)>;

struct SlopeFailureSettings {
    uint32_t maxSlidesPerTick=4096;    // <=4096, one disjoint source/target per tick
    uint32_t maxMoveCmPerSlide=40;      // <=500
    uint32_t slopeFactorPermille=1000; // 100..4000, global stability multiplier
    uint32_t waterWeakeningPermille=450; // 0..900, saturated soil weakening
    uint32_t rootStrengthPermille=600;   // 0..2000, root reinforcement
};

struct SlopeFailureSlide {
    EarthVertex from{},to{};
    uint32_t movedCm=0;
    lib::nereid::ShoreSoil soil=lib::nereid::ShoreSoil::Loam;
    uint32_t slopePermille=0;
    uint32_t criticalPermille=0;
};
struct SlopeFailurePlan {
    std::vector<EarthVertexEdit> edits; // sorted, unique, one Earthworks revision
    std::vector<SlopeFailureSlide> slides;
    uint64_t movedVolumeCm3=0;
};

// Angle-of-repose proxies by material, UINT32_MAX for rock, which is fixed unless the host
// converts fractured bedrock into loose debris by an explicit gameplay edit.
uint32_t slopeReposePermille(lib::nereid::ShoreSoil soil);
void validateSlopeFailureSettings(const SlopeFailureSettings& c); // throws
// Water weakens soil, but plant roots reinforce its effective angle of repose.
uint32_t criticalSlopePermille(SlopeSoil soil,SlopeFailureSettings c={});

// Sample ONE immutable height snapshot and stage only disjoint source/target
// pairs, so a slide cannot double-spend soil at a vertex in one tick.
// Candidates are the changed vertices and their one-cell neighbourhood,
// not every point of the map. Stable order/tie breaks by X/Z and directions.
SlopeFailurePlan planSlopeFailures(
        const EarthworksLayer& earth,
        const std::vector<EarthVertex>& affectedVertices,
        const SlopeSoilSampler& substrate,
        SlopeFailureSettings settings={});

struct SlopeFailureOutcome {
    EarthworkChange earth{};
    std::vector<SlopeFailureSlide> slides;
    uint64_t movedVolumeCm3=0;
};

// Commit uses Earthworks' one-transaction sparse edit API: collision,
// NavMesh, grass and roots receive one revision/dirty rectangle afterward.
inline SlopeFailureOutcome applySlopeFailures(
        EarthworksLayer& earth,
        const std::vector<EarthVertex>& affectedVertices,
        const SlopeSoilSampler& substrate,
        SlopeFailureSettings settings={}) {
    const auto plan=planSlopeFailures(
        earth,affectedVertices,substrate,settings);
    SlopeFailureOutcome out;
    out.slides=plan.slides;
    out.movedVolumeCm3=plan.movedVolumeCm3;
    if(!plan.edits.empty())
        out.earth=earth.applyEdits(plan.edits,earth.revision());
    return out;
}

} // namespace nemi::terraweave

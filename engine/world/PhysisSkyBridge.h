// Optional host-owned presentation bridge. Never install/advance PHYSIS here. The sums are in Fledge: engine/fledge/seen_weather.fdg.
#pragma once
#include "engine/physis/PhysisPresentation.h"
#include "engine/render/Prisma.h"

namespace nemi::world {
struct PhysisSkyPolicy {
    float dryCoverage=.15f, humidCoverage=.65f, stormCoverage=.9f;
    float stormExtinctionMultiplier=2, stormHazeMultiplier=3;
};
struct PhysisSkyFrame {
    render::PhysicalSkySettings settings;
    render::float2 displacementMeters{};
    uint64_t tick=0;
    bool hasAtmosphere=false;
};
render::PhysicalSkySettings physisSkySettings(const physis::NatureFieldSample& sample,render::PhysicalSkySettings authored,PhysisSkyPolicy p={});

// One binding per independent view/source. Source token changes on map/load/source
// replacement, including restores at the SAME tick; a decreasing tick also resets.
// Cosmetic displacement is transient, not authoritative or a replay checkpoint.
class PhysisSkyBinding {
public:
    void reset(){*this=PhysisSkyBinding{};}
    PhysisSkyFrame update(const World& world,Vec3 positionMeters,uint64_t sourceToken,
                          double secondsPerTick,render::PhysicalSkySettings authored,
                          PhysisSkyPolicy policy={});
private:
    bool valid_=false;
    uint64_t source_=0,tick_=0;
    double x_=0,z_=0,secondsPerTick_=0;
    float windX_=0,windZ_=0,scale_=0;
};
inline void applyPhysisSkyFrame(render::Prisma& post,const PhysisSkyFrame& frame) {
    post.setPhysicalSky(frame.settings);
    if(frame.hasAtmosphere)post.setPhysicalSkyAdvection(frame.displacementMeters);
    else post.clearPhysicalSkyAdvection();
}
}

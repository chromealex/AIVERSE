// PRISMA presentation policy: wet lens is independent from underwater optics.
#pragma once
namespace nemi::render {
struct PrismaLensWaterState {
    float wetness=0,age=0;
    bool submerged=false;
};
// engine/fledge/post_frame.fdg
PrismaLensWaterState advancePrismaLensWater(
        PrismaLensWaterState state,bool submerged,float seconds,float drySeconds);
}

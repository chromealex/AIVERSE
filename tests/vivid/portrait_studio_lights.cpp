#include "demos/vivid-portrait/PortraitCamera.h"
#include <cassert>
#include <cstdio>

int main() {
    using namespace nemi;
    using namespace nemi::portrait;
    const auto near=[](render::float3 a,render::float3 b){
        assert(std::abs(a.x-b.x)<2e-6f && std::abs(a.y-b.y)<2e-6f && std::abs(a.z-b.z)<2e-6f);
    };
    // HEYKEL centres relative to its target at camera pitch +3 degrees.
    for(float zoom:{1.f,2.f,3.f}){
        auto rig=studioLights(view(true,16,zoom),0);
        near(rig.key,{-.380450f,.687470f,.618581f});
        near(rig.fill,{1.611337f,.432091f,-.263285f});
        near(rig.rim,{.889263f,.583631f,-.853778f});
        near(studioLights(view(false,-40,zoom),0).rim,{1.258107f,.583631f,-.107385f});
        near(studioLights(view(false,30,zoom),0).rim,{.812785f,.583631f,-.923131f});
        near(studioLights(view(false,40,zoom),0).rim,{.631454f,.583631f,-1.049485f});
        for(float key:{-60.f,60.f}){
            const auto moved=studioLights(view(false,16,zoom),key);
            near(moved.fill,rig.fill);
            near(moved.rim,rig.rim);
            assert(std::abs(moved.key.x-rig.key.x)>.25f);
        }
    }
    std::puts("PASS HEYKEL light centres, orbits, zoom and key independence");
}

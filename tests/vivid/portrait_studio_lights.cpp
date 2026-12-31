#include "demos/vivid-portrait/PortraitCamera.h"
#include <cassert>
#include <cstdio>

int main() {
    using namespace nemi;
    using namespace nemi::portrait;
    const auto near=[](render::float3 a,render::float3 b){
        assert(std::abs(a.x-b.x)<2e-6f && std::abs(a.y-b.y)<2e-6f && std::abs(a.z-b.z)<2e-6f);
    };
    // Studio normalizes the model around the centre of its bounds.
    // Eye, chin and shoulder projections must survive that change of units.
    const auto home=view(true);
    for(float scale:{2.2f,3.8f,5.f}){
        const render::float3 eyes{.01f,.43f,-.1f};
        const auto studio=vivid::humanPortraitCamera(true,16,1,eyes,scale);
        near(studio.target,eyes+render::float3{-.004f,-.034502f,-.044472f}*scale);
        assert(studio.distance==1.5f*scale && studio.fovY==home.fovY);
        for(render::float3 point: {render::float3{.032f,0,0},render::float3{0,-.12f,0},
                                   render::float3{-.12f,-.18f,-.02f}}){
            render::float2 a,b;
            assert(home.worldToScreen(point,800,800,a));
            assert(studio.worldToScreen(eyes+point*scale,800,800,b));
            assert(std::abs(a.x-b.x)<.001f && std::abs(a.y-b.y)<.001f);
        }
    }
    std::puts("PASS Studio and HTML5 portrait camera projections");
    // Compare in Nobody coordinates, before the head export subtracts
    // the 58-year eye midpoint. HEYKEL centres use a +3 degree pitch.
    constexpr render::float3 eyes{.0005055f,.015859f,.074584f};
    near(vivid::HumanPortraitLight::target+eyes,{0,-.01f,.05f});
    for(float zoom:{1.f,2.f,3.f}){
        auto rig=vivid::portraitLight(view(true,16,zoom),0);
        near(rig.key,{-.380450f,.687470f,.618581f});
        near(rig.fill+eyes,{1.611337f,.432091f,-.263285f});
        near(rig.rim+eyes,{.889263f,.583631f,-.853778f});
        near(vivid::portraitLight(view(false,-40,zoom),0).rim+eyes,{1.258107f,.583631f,-.107385f});
        near(vivid::portraitLight(view(false,30,zoom),0).rim+eyes,{.812785f,.583631f,-.923131f});
        near(vivid::portraitLight(view(false,40,zoom),0).rim+eyes,{.631454f,.583631f,-1.049485f});
        const auto offset=rig.lower-vivid::HumanPortraitLight::target-rig.key*1.3f;
        assert(std::abs(render::dot(offset,rig.key))<1e-6f);
        assert(std::abs(render::dot(offset,offset)-.7875f*.7875f)<1e-6f);
        assert(rig.lower.y>0 && rig.lower.y<.4f);
        near(vivid::portraitLight(view(true,16,1)).lower,rig.lower);
        for(float key:{-60.f,60.f}){
            const auto moved=vivid::portraitLight(view(false,16,zoom),key);
            assert(std::abs(moved.lower.x-rig.lower.x)>.25f);
            near(moved.fill,rig.fill);
            near(moved.rim,rig.rim);
            assert(std::abs(moved.key.x-rig.key.x)>.25f);
        }
    }
    std::puts("PASS HEYKEL light centres, orbits, zoom and key independence");
}

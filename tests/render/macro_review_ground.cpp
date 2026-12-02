#include "apps/renderbench/MacroFlyCamera.h"
#include <cmath>
#include <cstdio>

int main() {
    using namespace aiverse;
    using platform::Key;
    bench::MacroFlyCamera flight;
    render::Camera preset;
    preset.target={0,0,0};
    preset.distance=.01f;
    preset.pitch=1.5f;
    flight.reset(preset);
    render::StaticShadowGeometry terrain;
    // Flat strip joined to a 1:2 slope; rays at the diagonal hit shared edges.
    terrain.triangles={
        {{-2,0,-2},{0,0,-2},{0,0,2}},{{-2,0,-2},{0,0,2},{-2,0,2}},
        {{0,0,-2},{2,1,-2},{2,1,2}},{{0,0,-2},{2,1,2},{0,0,2}}
    };
    flight.setTerrain(std::move(terrain),.00025f);
    flight.eye={-1.f,.001f,0.f};
    flight.speed=2.f;
    flight.key(Key::Q,true);
    flight.key(Key::LeftShift,true);
    for(int i=0;i<60;++i)flight.update(1./60.);
    if(flight.eye.y<.00025f||flight.eye.y>.002f)return 1;
    flight.clear();
    flight.eye={1.f,-2.f,0.f};
    flight.constrainToTerrain();
    if(flight.eye.y<.50025f||flight.eye.y>.502f)return 2;
    flight.eye={0.f,-2.f,0.f};
    flight.constrainToTerrain();
    if(flight.eye.y<.00025f||flight.eye.y>.002f)return 3;
    flight.key(Key::E,true);
    const float prior=flight.eye.y;
    flight.update(.05);
    if(flight.eye.y<=prior)return 4;
    flight.clear();
    flight.eye={-.5f,.001f,0.f};
    flight.look.yaw=.5f;
    flight.look.pitch=0.f;
    flight.key(Key::D,true);
    for(int i=0;i<18;++i){
        flight.update(.05);
        if(flight.eye.y<std::max(0.f,.5f*flight.eye.x)+.00024f)return 5;
    }
    if(flight.eye.x<=.5f)return 6;
    std::puts("Macro review terrain: descent, seam, uphill flight and ascent passed");
}

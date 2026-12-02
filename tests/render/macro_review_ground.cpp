#include "apps/renderbench/MacroFlyCamera.h"
#include "apps/renderbench/ShadowGeometry.h"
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
    // Two neighbouring materials export different maximum upward relief.
    render::Model model;
    model.materials.resize(2);model.nodes.resize(1);model.nodes[0].mesh=0;
    model.meshes.resize(1);model.bindWorld.push_back(render::mat4::identity());
    model.vertices.resize(6);model.indices={0,1,2,3,4,5};
    const std::array<std::string,2> names={"sand","soil"};
    const std::array<float,2> bounds={.00042f,.00055f};
    for(size_t i=0;i<names.size();++i){
        auto& m=model.materials[i];m.name=names[i];
        m.macro.mode=render::macro::MaterialMode::NormalHeight;m.macro.maxDisplacementMetres=bounds[i];
        render::Primitive p;p.firstIndex=uint32_t(3*i);p.indexCount=3;p.material=int(i);
        model.meshes[0].primitives.push_back(p);
        const float x=float(i);
        model.vertices[3*i].pos={x,0,0};model.vertices[3*i+1].pos={x,0,1};model.vertices[3*i+2].pos={x+1,0,0};
    }
    render::StaticShadowGeometry mixed;
    bench::appendReviewGroundGeometry(mixed,model,names,.00025f);
    flight.setTerrain(std::move(mixed),.00025f);
    for(size_t i=0;i<names.size();++i){
        flight.eye={float(i)+.2f,-1,.2f};
        flight.constrainToTerrain();
        if(std::abs(flight.eye.y-(bounds[i]+1.6f*flight.camera().zNear))>1.e-6f)return 7;
    }
    model.materials[0].macroParticleMix.material=1;
    render::StaticShadowGeometry mixedShoulder;
    bench::appendReviewGroundGeometry(mixedShoulder,model,names,.00025f);
    flight.setTerrain(std::move(mixedShoulder),.00025f);
    flight.eye={.2f,-1,.2f};flight.constrainToTerrain();
    if(std::abs(flight.eye.y-(bounds[1]+1.6f*flight.camera().zNear))>1.e-6f)return 8;
    model.materials[0].macroParticleMix.fraction=0.f;
    render::StaticShadowGeometry pureShoulder;
    bench::appendReviewGroundGeometry(pureShoulder,model,names,.00025f);
    flight.setTerrain(std::move(pureShoulder),.00025f);
    flight.eye={.2f,-1,.2f};flight.constrainToTerrain();
    if(std::abs(flight.eye.y-(bounds[0]+1.6f*flight.camera().zNear))>1.e-6f)return 9;
    std::puts("Macro review terrain: descent, seam, uphill flight and ascent passed");
}

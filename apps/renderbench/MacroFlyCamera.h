#pragma once
// Presentation-only metric free-flight camera. No physics or gameplay dependency. The rules are in engine/fledge/bench_fly.fdg.
#include "engine/render/fledge/BenchWalk.h"
#include "engine/render/CameraBehavior.h"
#include "engine/platform/Platform.h"
#include "engine/render/StaticPointShadows.h"
#include <algorithm>
#include <array>
#include <stdexcept>

namespace nemi::bench {
struct MacroFlyCamera {
    render::CameraLook look;
    render::float3 eye{};
    float speed=.6f; // metres/s, adjustable down to 0.1 mm/s
    std::array<bool,size_t(platform::Key::Count)> keys{};
    bool initialized=false;
    render::StaticShadowGeometry terrain;
    float rayTop=0.f,rayLength=0.f,reliefClearance=0.f;
    void setTerrain(render::StaticShadowGeometry mesh,float clearance){
        if(mesh.triangles.empty())throw std::runtime_error("review ground has no triangles");
        float low=mesh.triangles.front().a.y,high=low;
        for(const auto& t:mesh.triangles){
            low=std::min({low,t.a.y,t.b.y,t.c.y});
            high=std::max({high,t.a.y,t.b.y,t.c.y});
        }
        rayTop=high+1.f;
        rayLength=rayTop-low+1.f;
        reliefClearance=clearance;
        mesh.build();
        terrain=std::move(mesh);
        constrainToTerrain();
    }
    void constrainToTerrain(){
        if(!initialized || terrain.triangles.empty())return;
        const float distance=terrain.distance({eye.x,rayTop,eye.z},{0,-1,0},rayLength);
        if(distance<rayLength)
            eye.y=fledge::benchFlyAbove(eye.y,rayTop,distance,reliefClearance,camera().zNear);
    }
    void reset(const render::Camera& c){
        constexpr float tau=6.28318530718f;
        eye=c.eye();look.yaw=c.yaw/tau+.5f;look.pitch=-c.pitch/tau;
        look.settings.sensitivity=.00035f;
        look.settings.pitchLimit=.249f;
        look.settings.fovY=c.fovY;look.settings.zNear=c.zNear;look.settings.zFar=c.zFar;
        speed=fledge::benchFlyFirst(c.distance);
        keys.fill(false);initialized=true;
        constrainToTerrain();
    }
    void clear(){keys.fill(false);}
    bool held(platform::Key k)const{return keys[size_t(k)];}
    void scaleSpeed(float steps){
        speed=fledge::benchFlyFaster(speed,steps);
        constrainToTerrain();
    }
    void key(platform::Key k,bool down){
        if(size_t(k)<keys.size())keys[size_t(k)]=down;
    }
    void mouse(float dx,float dy){look.motion(dx,dy,held(platform::Key::LeftAlt)||held(platform::Key::RightAlt));}
    render::Camera camera()const{
        auto c=look.camera(eye);
        c.zNear=fledge::benchFlyNearest(c.zNear,speed);
        return c;
    }
    void update(double dt){
        if(!initialized)return;
        using platform::Key;
        const render::float3 way{float(held(Key::D))-float(held(Key::A)),float(held(Key::E)||held(Key::Space))-float(held(Key::Q)||held(Key::LeftCtrl)||held(Key::RightCtrl)),
                                 float(held(Key::W))-float(held(Key::S))};
        eye=fledge::benchFlyStep(eye,camera().target-eye,way,speed,held(Key::LeftShift)||held(Key::RightShift),held(Key::LeftAlt)||held(Key::RightAlt),dt);
        constrainToTerrain();
    }
};
}

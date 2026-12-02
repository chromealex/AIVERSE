#pragma once
// Presentation-only metric free-flight camera. No physics or gameplay dependency.
#include "engine/render/CameraBehavior.h"
#include "engine/platform/Platform.h"
#include "engine/render/StaticPointShadows.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace aiverse::bench {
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
            eye.y=std::max(eye.y,rayTop-distance+reliefClearance+1.6f*camera().zNear);
    }
    void reset(const render::Camera& c){
        constexpr float tau=6.28318530718f;
        eye=c.eye();look.yaw=c.yaw/tau+.5f;look.pitch=-c.pitch/tau;
        look.settings.sensitivity=.00035f;
        look.settings.pitchLimit=.249f;
        look.settings.fovY=c.fovY;look.settings.zNear=c.zNear;look.settings.zFar=c.zFar;
        speed=std::clamp(c.distance*.35f,.0001f,3.f);
        keys.fill(false);initialized=true;
        constrainToTerrain();
    }
    void clear(){keys.fill(false);}
    bool held(platform::Key k)const{return keys[size_t(k)];}
    void scaleSpeed(float steps){
        if(!std::isfinite(steps))return;
        speed=std::clamp(speed*std::exp(.23f*std::clamp(steps,-20.f,20.f)),.0001f,12.f);
        constrainToTerrain();
    }
    void key(platform::Key k,bool down){
        if(size_t(k)<keys.size())keys[size_t(k)]=down;
    }
    void mouse(float dx,float dy){look.motion(dx,dy,held(platform::Key::LeftAlt)||held(platform::Key::RightAlt));}
    render::Camera camera()const{
        auto c=look.camera(eye);
        // Precision flight is allowed well below the previous 0.7 mm plane.
        // Leave the authored larger plane at normal flight speed.
        c.zNear=std::min(c.zNear,std::clamp(speed*.08f,.000025f,.0007f));
        return c;
    }
    void update(double dt){
        if(!initialized||!std::isfinite(dt)||dt<=0)return;
        using namespace render;using platform::Key;
        const auto c=camera();
        const auto f=normalize(c.target-eye);
        const auto r=normalize(cross(f,float3{0,1,0}));
        const float x=float(held(Key::D))-float(held(Key::A));
        const float z=float(held(Key::W))-float(held(Key::S));
        const float y=float(held(Key::E)||held(Key::Space))-float(held(Key::Q)||held(Key::LeftCtrl)||held(Key::RightCtrl));
        float3 delta=r*x+f*z+float3{0,y,0};
        const float len=length(delta);
        if(len<=1e-6f)return;
        const float boost=(held(Key::LeftShift)||held(Key::RightShift))?4.f:1.f;
        const float fine=(held(Key::LeftAlt)||held(Key::RightAlt))?.1f:1.f;
        eye=eye+delta*(speed*boost*fine*float(std::min(dt,.05))/std::max(1.f,len));
        constrainToTerrain();
    }
};
}

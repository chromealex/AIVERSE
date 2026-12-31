#pragma once
#include "engine/render/Math3D.h"
#include <algorithm>
#include <cmath>

namespace nemi::portrait {
constexpr float degree=.01745329252f;

// Nobody sayfa/kamera.ts EV and EVI, relative to the exported eye midpoint.
inline render::Camera view(bool wide,float yaw=16,float zoom=1){
    render::Camera camera;
    camera.zNear=.01f;
    camera.target={-.004f,wide?-.034502f:-.018f,-.044472f};
    camera.distance=1.5f;
    const float height=(wide?.385f:.335f)/zoom;
    camera.fovY=2.f*std::atan(height/(2.f*camera.distance));
    camera.yaw=yaw*degree;
    camera.pitch=3.f*degree;
    return camera;
}

// HEYKEL studio centres from Nobody cizici/studyo.ts. Rotate about
// the face target by pitch, then yaw. Positive orbits hold the rim
// farther back through the first thirty degrees.
struct StudioLights { render::float3 key, fill, rim; };
inline StudioLights studioLights(const render::Camera& camera,float keyDegrees){
    const auto direction=[&](float side,float up,float yaw,float pitchGain){
        const float u=up*degree, a=side*degree, pitch=pitchGain*camera.pitch;
        const float x=std::sin(a)*std::cos(u), y=std::sin(u), z=std::cos(a)*std::cos(u);
        const float forward=z*std::cos(pitch)-y*std::sin(pitch);
        return render::float3{x*std::cos(yaw)+forward*std::sin(yaw),
            y*std::cos(pitch)+z*std::sin(pitch),forward*std::cos(yaw)-x*std::sin(yaw)};
    };
    const float yaw=camera.yaw;
    const float rimYaw=yaw>0 ? yaw-20*degree*std::min(1.f,yaw/(30*degree))
                            : .825f*yaw+.35f*std::min(0.f,yaw+60*degree);
    const render::float3 target{0,-.01f,.05f};
    return {direction(-44,43,.8f*yaw+keyDegrees*degree,.2f),
            target+direction(87,15,.85f*yaw,.5f)*1.7f,
            target+direction(129,27,rimYaw,1.f)*1.4f};
}

// The Fledge pick ellipses are calibrated at the home view. Reproject
// both drag endpoints through the cheek plane at eye-relative depth zero.
// Keep the original bounds check in portraitTouch even for off-face drags.
inline render::float2 homePoint(const render::Camera& camera,bool wide,render::float2 point){
    const auto home=view(wide);
    if(camera.yaw==home.yaw && camera.fovY==home.fovY)return point;
    render::float3 origin,ray;
    render::float2 projected;
    if(!camera.screenRay(point.x,point.y,1,1,origin,ray) || ray.z>=-1e-5f ||
       !home.worldToScreen(origin+ray*(-origin.z/ray.z),1,1,projected))return {};
    return {std::clamp(projected.x,0.f,1.f),std::clamp(projected.y,0.f,1.f)};
}
}

#pragma once
#include "engine/character/vivid/HumanPortraitLight.h"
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

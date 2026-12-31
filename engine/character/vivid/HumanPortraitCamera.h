#pragma once
#include "engine/render/Math3D.h"
#include <cmath>

namespace nemi::vivid {
// Nobody sayfa/kamera.ts EV and EVI, relative to the exported eye midpoint.
inline render::Camera humanPortraitCamera(bool wide,float yaw=16,float zoom=1,
                                          render::float3 eyes={},float unitsPerMetre=1){
    constexpr float degree=.01745329252f;
    render::Camera camera;
    camera.zNear=.01f;
    camera.target={-.004f,wide?-.034502f:-.018f,-.044472f};
    camera.distance=1.5f;
    const float height=(wide?.385f:.335f)/zoom;
    camera.fovY=2.f*std::atan(height/(2.f*camera.distance));
    camera.yaw=yaw*degree;
    camera.pitch=3.f*degree;
    camera.target=eyes+camera.target*unitsPerMetre;
    camera.distance*=unitsPerMetre;
    return camera;
}
}

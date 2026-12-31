#pragma once
#include "engine/render/Math3D.h"
#include <algorithm>
#include <cmath>

namespace nemi::vivid {
// Nobody cizici/studyo.ts HEYKEL. Positions are metres relative to
// the eye anchor. Angles on the camera are radians, key swing is degrees.
struct HumanPortraitLight {
    render::float3 key, fill, rim, lower;
    // The exported head is centred between the eyes. HEDEF in studyo.ts
    // uses the original head coordinates, before subtracting yasGozler(58).
    static constexpr render::float3 eyeCentre{.0005055f,.015859f,.074584f};
    static constexpr render::float3 target{-eyeCentre.x,-.01f-eyeCentre.y,.05f-eyeCentre.z};
    static constexpr render::float3 sky{.195f,.18f,.186f}, ground{.062f,.048f,.044f};
    static constexpr render::float3 white{1.f,.95f,.95f};
    static constexpr float keyGain=1.54f, lowerGain=.58f;
};

inline HumanPortraitLight portraitLight(const render::Camera& camera,float keyDegrees=0) {
    using Rig=HumanPortraitLight;
    constexpr float degree=.01745329252f;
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
    const float keyYaw=.8f*yaw+keyDegrees*degree;
    const auto key=direction(-44,43,keyYaw,.2f);
    // Lower row centre of the 4x4 outer emitter. Rotate the panel axis
    // with its centre so the height stays 2.1 m through a camera orbit.
    const auto up=direction(-44,133,keyYaw,.2f);
    return {key, Rig::target+direction(87,15,.85f*yaw,.5f)*1.7f,
            Rig::target+direction(129,27,rimYaw,1.f)*1.4f,
            Rig::target+key*1.3f-up*(1.05f*.75f)};
}
}

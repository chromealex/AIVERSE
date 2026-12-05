#pragma once
#include "engine/render/Math3D.h"
#include <algorithm>
#include <cmath>

namespace aiverse::lib::animation {

// Presentation-world component. Local cameras and remote rigs sample the
// same envelopes, with no writes to the motor or replicated transforms.
struct TraversalPresentation {
    enum class Move { Normal, WallRun, Grapple };
    float wall=0, pull=0, phase=0, lift=0;

    void update(Move move, render::float3 velocity, float dt) {
        if(!std::isfinite(dt) || dt<=0) return;
        const float speed=render::length(velocity);
        if(!std::isfinite(speed)) { *this={}; return; }
        dt=std::min(dt,0.25f);
        const float blend=-std::expm1(-14.f*dt);
        wall+=((move==Move::WallRun?1.f:0.f)-wall)*blend;
        pull+=((move==Move::Grapple?1.f:0.f)-pull)*blend;
        lift+=(velocity.y/std::max(1.f,speed)-lift)*blend;
        if(wall<0.0001f && move!=Move::WallRun)wall=0;
        if(pull<0.0001f && move!=Move::Grapple)pull=0;
        // A stride spans two steps. Integrate distance only while running.
        if(wall>0)phase=std::fmod(phase+std::min(speed,12.f)*dt/3.6f,1.f);
        else phase=0;
    }

    template<class Parameters> void writeParameters(Parameters& p) const {
        p.set("wallRun",wall);
        p.set("grapple",pull);
        p.set("wallRunPhase",phase);
        p.set("grappleLift",pull*lift);
    }

    // Model-local +Z forward. Keep the root at the host position. Both
    // baked crowds and skinned graphs receive the same body movement.
    render::mat4 body() const {
        const float sway=std::sin(6.28318530718f*phase);
        const float pitch=0.16f*wall-(0.12f+0.32f*lift)*pull;
        return render::mat4::rotateZ(0.065f*sway*wall)*render::mat4::rotateX(pitch);
    }

    // Apply once to a newly composed perspective camera each frame.
    void applyCamera(render::Camera& camera) const {
        if(camera.ortho || camera.useFrustumTangents || (wall==0 && pull==0))return;
        const float stride=std::cos(12.56637061436f*phase);
        const float widening=wall*(0.048f+0.004f*stride)+pull*(0.075f+0.015f*lift);
        camera.fovY+=std::min(widening,std::max(0.f,3.f-camera.fovY));
    }
};

} // namespace aiverse::lib::animation

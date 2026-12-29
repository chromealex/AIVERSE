#pragma once
#include "CameraBehavior.h"
#include "engine/gameplay/ThirdPersonCamera.h"
#include <algorithm>
#include <cmath>

namespace nemi::render {
// LENS adapter. Target and obstacle query share the current view origin.
// Angles use turns like CameraLook, positive pitch looks up.
struct CameraShoulder {
    lib::gameplay::camera::BoomProfile profile{};
    lib::gameplay::camera::BoomState state{};
    bool enabled=false, left=false;
    void reset() { state={}; }
    static CameraShoulder from(const Json& block); // engine/fledge/camera_blocks.fdg
    // View-angle mode (actor host): the boom takes the player's view yaw / pitch (turns) directly.
    bool evaluate(float3 target,float yaw,float pitch,float dt,
                  const lib::gameplay::camera::SweepQuery& sweep,Camera& out) {
        namespace boom=lib::gameplay::camera;
        if(!enabled || !std::isfinite(dt) || dt<0)return false;
        boom::BoomInput input=lookInput(target,yaw,pitch,dt);
        return run(input,sweep,out);
    }
    // Heading mode (profile.headingResponse > 0): the boom trails the target's heading (turns); lookYaw / lookPitch
    // are this frame's look deltas in degrees (an orbit around the heading that returns after profile.recenterAfter).
    bool evaluateHeading(float3 target,float heading,float lookYaw,float lookPitch,bool moving,float dt,
                         const lib::gameplay::camera::SweepQuery& sweep,Camera& out) {
        namespace boom=lib::gameplay::camera;
        if(!enabled || !std::isfinite(dt) || dt<0 || !std::isfinite(lookYaw) || !std::isfinite(lookPitch))return false;
        boom::BoomInput input;
        input.target={target.x,target.y,target.z};
        input.targetYaw=heading*360.f;
        input.lookYaw=lookYaw;input.lookPitch=lookPitch;input.moving=moving;
        input.dt=std::min(dt,1.f);
        return run(input,sweep,out);
    }
private:
    lib::gameplay::camera::BoomInput lookInput(float3 target,float yaw,float pitch,float dt) const;
    void show(const lib::gameplay::camera::BoomPose& pose,Camera& out) const;
    bool run(lib::gameplay::camera::BoomInput& input,const lib::gameplay::camera::SweepQuery& sweep,Camera& out) {
        namespace boom=lib::gameplay::camera;
        // The boom uses +X for right. With a +Z viewing direction,
        // the LENS screen-right vector is -X.
        state.shoulderSign=left?1.f:-1.f;
        boom::BoomPose pose;
        bool blocked=false;
        float lastHit=profile.distance;
        const auto probe=[&](boom::V3 origin,boom::V3 dir,float distance,float radius) {
            if(!sweep)return distance;
            const float hit=sweep(origin,dir,distance,radius);
            if(!std::isfinite(hit) || hit<0) {blocked=true;return 0.f;}
            lastHit=hit;
            return hit;
        };
        if(!boom::updateBoom(state,profile,{},input,probe,pose) || blocked || lastHit<profile.minDistance)return false;
        show(pose,out);
        return true;
    }
public:
};
} // namespace nemi::render

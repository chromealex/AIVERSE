// Nemi LENS: presentation-only camera rigs, lens and rail sampling.
// Reads one ECS snapshot AFTER SceneHierarchy update. Never mutates World.
#pragma once
#include "EcsCameraRender.h"
#include "../sim/CameraRigComponents.h"
#include "CameraRailPath.h"
#include "CameraBehavior.h"
#include "CameraShoulder.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <unordered_map>

namespace nemi::render {
// The calculations are in engine/fledge/camera_rig.fdg; this header reads the components.
quat cameraLookRotation(float3 from,float3 to);
// Between two cameras with poses, 0..1 with an ease; what does not blend is that of `to`.
Camera cameraBlend(const Camera& from,const Camera& to,float share);
struct CameraRigPose { quat rotation{}; float3 position{}; };
struct CameraRigAsk { // RigAsk in Fledge
    quat rotation{},targetRotation{};         // as it is, and of the target
    float3 position{},target{},offset{};
    float yaw=0,pitch=0,distance=0;           // radians
    CameraRigMode mode=CameraRigMode::Static; // Follow, Orbit, LookAt, Chase, FirstPerson
    bool trackTarget=false;
};
CameraRigPose cameraRigPose(const CameraRigAsk& ask);
struct CameraRigSettled { CameraRigPose kept,shown; }; // for the next frame, and with the shaking
CameraRigSettled cameraRigSettle(const CameraRigPose& was,const CameraRigPose& to,float smoothing,float dt,bool known,const CameraShakeOffset& shake);
inline float3 cameraEcsPos(Vec3 value,Vec3 origin={}) {
    return {float((value.x-origin.x).toDouble()),
            float((value.y-origin.y).toDouble()),
            float((value.z-origin.z).toDouble())};
}
inline quat cameraEcsRotation(const Rotation& r) {
    return qnormalize(quat{float(r.x.toDouble()),float(r.y.toDouble()),float(r.z.toDouble()),float(r.w.toDouble())});
}
inline CameraFollowSettings cameraFollowSettings(const CameraFollowComponent& f) {
    auto v=[](Real x){return float(x.toDouble());};
    CameraFollowSettings c;
    c.pitch=v(f.pitch);c.yaw=v(f.yaw);c.distance=v(f.distance);
    c.minDistance=v(f.minDistance);c.maxDistance=v(f.maxDistance);
    c.smoothing=v(f.smoothing);c.lookAheadSmoothing=v(f.lookAheadSmoothing);
    c.lookAhead=0;c.aimLookAhead=0;                       // no stick on an ECS rig: the velocity lead only
    c.velocityLookAhead=v(f.velocityLookAhead);c.maxLookAhead=v(f.maxLookAhead);
    c.speedFrom=v(f.speedFrom);c.speedTo=v(f.speedTo);c.speedDistance=v(f.speedDistance);
    c.speedSmoothing=v(f.speedSmoothing);c.fov=v(f.fov);
    c.bounds=f.bounds;c.margin=v(f.margin);
    finishCameraFollow(c);
    return c;
}
inline bool validCameraLens(const CameraLensComponent& lens) {
    return lens.sensorHeightMm>0_fx && lens.focalLengthMm>0_fx &&
           lens.fNumber>0_fx && lens.focusDistance>0_fx &&
           lens.shutterSeconds>0_fx && lens.iso>0_fx;
}
// Optional transient lens output for a per-camera postprocess/exposure host.
struct CameraPhysicalLens {
    bool enabled=false;
    float focalMm=50.f, sensorHeightMm=24.f;
    float fNumber=2.8f, focusDistance=10.f, shutterSeconds=1.f/60, iso=100.f;
};
inline CameraPhysicalLens cameraPhysicalLens(const CameraLensComponent& l) {
    if (!validCameraLens(l)) return {};
    return {l.physicalFov,float(l.focalLengthMm.toDouble()),
        float(l.sensorHeightMm.toDouble()),float(l.fNumber.toDouble()),
        float(l.focusDistance.toDouble()),float(l.shutterSeconds.toDouble()),
        float(l.iso.toDouble())};
}
class CameraRigEvaluator {
    struct State { CameraRigPose pose; bool initialized=false; CameraFollow follow; Camera followCam; CameraShoulder shoulder; Entity shoulderTarget=kNullEntity; };
    std::unordered_map<uint64_t,State> state_;
    const World* source_=nullptr;
public:
    lib::gameplay::camera::SweepQuery shoulderSweep;
    // Host inputs of a heading-follow Shoulder rig (CameraShoulderComponent::headingResponse > 0) for this frame:
    // look input in pixels (InputFlow camera orbit; scaled by orbitSensitivity) and whether the target moves.
    float shoulderLookX=0, shoulderLookY=0;
    bool shoulderMoving=true;
    // Optional: resolves rig targets that live in another ECS world (a presentation camera world following a
    // simulation entity). Returns false when the target is gone. Position in render space, forward = +Z of the target.
    std::function<bool(Entity,float3& position,float3& forward)> targetResolver;
    void reset(){source_=nullptr;state_.clear();}
    void forget(Entity e){state_.erase(e.packed());}

    // Returns true when the camera is valid. If a referenced rig target is
    // missing, leaves the authored camera pose untouched rather than aiming
    // at a fabricated origin. Uses dt only for smoothing; absolute seconds
    // drives rails/shake and permits cinematic seeking.
    bool apply(const World& world,EcsCameraView& view,double seconds,
               float dt,Vec3 renderOrigin={}) {
        if (!world.alive(view.entity) || !std::isfinite(seconds) ||
            !std::isfinite(dt) || dt<0) return false;
        if (source_ && source_!=&world) state_.clear();
        source_=&world;
        auto* rig=world.tryGetConst<CameraRigComponent>(view.entity);
        float3 desired=view.camera.eye();
        quat orientation=view.camera.usePose?view.camera.rotation:
            cameraLookRotation(desired,view.camera.target);
        bool followBody=false;   // the follow body smooths itself
        if (rig && rig->enabled && rig->mode!=CameraRigMode::Static) {
            float3 target{};
            const bool needsTarget=rig->mode==CameraRigMode::Follow ||
                                   rig->mode==CameraRigMode::Orbit ||
                                   rig->mode==CameraRigMode::LookAt ||
                                   rig->mode==CameraRigMode::Chase ||
                                   rig->mode==CameraRigMode::FirstPerson ||
                                   rig->mode==CameraRigMode::Shoulder;
            quat targetRotation{};
            if (needsTarget && targetResolver) {
                float3 forward{0,0,1};
                if (!targetResolver(rig->target,target,forward)) return true;
                const float yawRad=std::atan2(forward.x,forward.z);
                targetRotation=quat::axisAngle({0,1,0},yawRad);
            } else if (needsTarget) {
                const auto* xf=world.tryGetConst<WorldTransform>(rig->target);
                if (!xf) return true; // no implicit target at world origin
                target=cameraEcsPos(xf->position,renderOrigin);
                targetRotation=cameraEcsRotation(xf->rotation);
            }
            if (rig->mode==CameraRigMode::Follow &&
                world.tryGetConst<CameraFollowComponent>(view.entity)) {
                // The shared follow body (the game follow camera): its own smoothing, lead, speed zoom, bounds.
                const auto& fc=*world.tryGetConst<CameraFollowComponent>(view.entity);
                auto& st=state_[view.entity.packed()];
                const CameraFollowSettings settings=cameraFollowSettings(fc);
                CameraFollowInput in;
                in.focus=target;in.moveLookAhead=false;in.focusHeight=true;
                in.dt=st.initialized?dt:0.f;
                if(fc.bounds) {
                    const float3 o=cameraEcsPos(renderOrigin);
                    in.mapX=float(fc.minX.toDouble())-o.x;in.mapZ=float(fc.minZ.toDouble())-o.z;
                    in.mapW=float((fc.maxX-fc.minX).toDouble());in.mapH=float((fc.maxZ-fc.minZ).toDouble());
                }
                if(!st.initialized){st.follow.reset();st.followCam=Camera{};st.followCam.distance=settings.distance;}
                st.follow.update(settings,in,st.followCam);
                desired=st.followCam.eye();
                orientation=cameraLookRotation(desired,st.followCam.target);
                if(settings.fov>0)view.camera.fovY=st.followCam.fovY;
                followBody=true;
            } else if (rig->mode==CameraRigMode::Follow || rig->mode==CameraRigMode::Orbit || rig->mode==CameraRigMode::Chase ||
                       rig->mode==CameraRigMode::FirstPerson || rig->mode==CameraRigMode::LookAt) {
                const bool orbits=rig->mode==CameraRigMode::Orbit || rig->mode==CameraRigMode::Chase;
                const float distance=float(rig->distance.toDouble());
                const auto pose=cameraRigPose({orientation,targetRotation,desired,target,cameraEcsPos(rig->offset),
                    float(rig->yaw.toDouble()),float(rig->pitch.toDouble()),orbits?std::max(.01f,distance):distance,rig->mode,rig->trackTarget});
                desired=pose.position;
                orientation=pose.rotation;
            } else if(rig->mode==CameraRigMode::Shoulder) {
                auto& cached=state_[view.entity.packed()];
                auto& body=cached.shoulder;
                if(cached.shoulderTarget!=rig->target){body.reset();cached.shoulderTarget=rig->target;}
                body.enabled=true;
                body.left=rig->offset.x<Real{};
                body.profile.shoulder=std::abs(float(rig->offset.x.toDouble()));
                body.profile.height=float(rig->offset.y.toDouble());
                body.profile.distance=std::max(.1f,float(rig->distance.toDouble()));
                body.profile.minDistance=std::min(.6f,body.profile.distance);
                const auto forward=targetRotation.rotate({0,0,1});
                constexpr float tau=6.28318530718f;
                Camera result=view.camera;
                const auto* sc=world.tryGetConst<CameraShoulderComponent>(view.entity);
                if(sc) {   // third-person view settings (CameraShoulderComponent)
                    auto& p=body.profile;
                    p.minDistance=std::min(float(sc->minDistance.toDouble()),p.distance);
                    p.probeRadius=float(sc->probeRadius.toDouble());
                    p.minPitch=float(sc->minPitch.toDouble());p.maxPitch=float(sc->maxPitch.toDouble());
                    p.pitch=float(sc->pitch.toDouble());
                    p.pullInResponse=float(sc->pullInResponse.toDouble());p.pushOutResponse=float(sc->pushOutResponse.toDouble());
                    p.angleResponse=float(sc->angleResponse.toDouble());p.headingResponse=float(sc->headingResponse.toDouble());
                    p.recenterAfter=float(sc->recenterAfter.toDouble());p.recenterResponse=float(sc->recenterResponse.toDouble());
                    p.returnWhileMoving=sc->returnWhileMoving;
                    if(sc->fov>Real{})p.fov=float(sc->fov.toDouble());
                    else p.fov=view.camera.fovY/kCameraDeg;
                }
                const bool heading=sc && sc->headingResponse>Real{};
                const float sens=sc?float(sc->orbitSensitivity.toDouble()):0.f,tilt=sc?float(sc->pitchSensitivity.toDouble()):0.f;
                const bool ok=heading
                    ? body.evaluateHeading(target,(std::atan2(forward.x,forward.z)+float(rig->yaw.toDouble()))/tau,
                                           -shoulderLookX*sens,shoulderLookY*tilt,shoulderMoving,dt,shoulderSweep,result)
                    : body.evaluate(target,(std::atan2(forward.x,forward.z)+float(rig->yaw.toDouble()))/tau,
                                    float(rig->pitch.toDouble())/tau,dt,shoulderSweep,result);
                shoulderLookX=shoulderLookY=0;
                if(!ok) {
                    desired=target+float3{0,body.profile.height,0};
                    orientation=cameraLookRotation(desired,desired+forward);
                } else {
                    desired=result.eye();
                    orientation=cameraLookRotation(desired,result.target);
                }
                followBody=true;
            } else if(rig->mode==CameraRigMode::Rail) {
                if(const auto* rail=world.tryGetConst<CameraRailComponent>(view.entity);
                   rail && rail->count) {
                    desired=cameraRailPosition(*rail,seconds)-cameraEcsPos(renderOrigin);
                    if(rig->trackTarget && rig->target.valid()) {
                        if (const auto* xf=world.tryGetConst<WorldTransform>(rig->target))
                            orientation=cameraLookRotation(desired,cameraEcsPos(xf->position,renderOrigin));
                    } else if(cameraRailIsLegacy(*rail)) {
                        const float3 next=cameraRailPosition(*rail,seconds+.016);
                        if(length(next-(desired+cameraEcsPos(renderOrigin)))>1.e-4f)
                            orientation=cameraLookRotation(desired,next-cameraEcsPos(renderOrigin));
                    } else if(const auto sample=cameraRailSample(*rail,seconds);
                              length(sample.tangent)>0.5f) {
                        orientation=cameraLookRotation(desired,desired+sample.tangent);
                    }
                }
            }
        }
        auto& s=state_[view.entity.packed()];
        const float smooth=rig&&!followBody?float(std::max(0.,rig->smoothing.toDouble())):0.f;
        const auto* shake=world.tryGetConst<CameraShakeComponent>(view.entity);
        const auto settled=cameraRigSettle(s.pose,{orientation,desired},smooth,dt,s.initialized,shake?cameraShakeOffset(*shake,seconds):CameraShakeOffset{});
        s.pose=settled.kept;
        s.initialized=true;
        view.camera.setPose(settled.shown.position,settled.shown.rotation);
        if (const auto* lens=world.tryGetConst<CameraLensComponent>(view.entity);
            lens && lens->physicalFov && validCameraLens(*lens)) {
            const double sensor=lens->sensorHeightMm.toDouble();
            const double focal=lens->focalLengthMm.toDouble();
            view.camera.fovY=float(2.0*std::atan(sensor/(2.0*focal)));
        }
        return true;
    }
};
} // namespace nemi::render

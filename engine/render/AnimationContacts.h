#pragma once
#include "Animation.h"
#include "../data/Json.h"
#include <functional>
#include <memory>
namespace nemi::render {
struct AnimationParameters;
struct IKHit { float3 point{},normal{0,1,0};float depth=0;uint64_t surface=0; };
// Queries use world coordinates. Hosts own callbacks; the solver never changes collision/game state.
struct AnimationEnvironment {
    mat4 modelToWorld;
    std::function<bool(float3 start,float3 end,IKHit&)> raycast;
    std::function<bool(float3 center,float radius,IKHit&)> sphereContact;
    // Stable world surface ID -> current local-to-world frame. False means removed.
    std::function<bool(uint64_t surface,mat4&)> surfaceTransform;
};
struct AnimationContactReport { int supports=0,collisions=0;float penetration=0,balanceError=0,supportError=0;bool supported=false,stable=false; };
struct AnimationContactState {
    struct Foot {uint64_t surface=0;float3 anchor{},normal{0,1,0};bool planted=false;}; // as Planted in engine/fledge/touch.fdg
    bool active=false;
    std::vector<Foot> feet;
    AnimationContactReport report;
    void reset(){active=false;feet.clear();report={};}
};
// Feet that stay on the ground and capsules that stay out of solids: engine/fledge/touch.fdg.
struct TouchParts;
class AnimationContacts {
public:
    explicit AnimationContacts(std::shared_ptr<const TouchParts> parts):parts_(std::move(parts)){}
    AnimationContactReport report(const Model&,const AnimationParameters&,const Pose&,const std::vector<mat4>&,const AnimationContactState&) const;
private:
    std::shared_ptr<const TouchParts> parts_;
};
// Exact sphere-vs-primitive query reused by runtime host adapters and rig preview.
bool ikRayBox(float3 start,float3 end,float3 minimum,float3 maximum,const mat4& transform,IKHit&);
bool ikSphereOBB(float3 center,float radius,float3 minimum,float3 maximum,const mat4& transform,IKHit&);
bool ikSpherePlane(float3 center,float radius,float3 point,float3 normal,IKHit&);
bool ikSphereBox(float3 center,float radius,float3 minimum,float3 maximum,IKHit&);
bool ikSphereSphere(float3 center,float radius,float3 obstacle,float obstacleRadius,IKHit&);
}

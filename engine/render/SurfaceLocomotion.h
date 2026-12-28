#pragma once
#include "AnimationContacts.h"
namespace nemi::render {
struct SurfaceLocomotionReport {
    float3 position{},normal{0,1,0};
    int supports=0,stepping=0;
    float footError=0,penetration=0;
    bool active=false,attached=false;
};
// Between two updates. The order of the fields is that of WalkNow and WalkStep in engine/fledge/surface_walk.fdg.
struct SurfaceLocomotionState {
    struct Leg {
        uint64_t surface=0;
        float3 anchor{},normal{0,1,0},start{},target{},targetNormal{0,1,0};
        float3 localAnchor{},localNormal{0,1,0},localTarget{},localTargetNormal{0,1,0};
        float elapsed=0;
        bool planted=false,swing=false,framed=false,targetFramed=false;
    };
    struct Body {
        uint64_t support=0;
        float3 position{},normal{0,1,0};
        quat rotation;
        mat4 host,supportFrame;
        float resetToken=0;
        int next=0;
        SurfaceLocomotionReport report;
        bool initialized=false,supportFramed=false;
    };
    Body body;
    std::vector<Leg> legs;
    SurfaceLocomotionReport report;
    void reset(){*this={};}
};
// Presentation motor and gait planner. Hosts retain gameplay authority.
struct WalkParts;
class SurfaceLocomotion {
public:
    explicit SurfaceLocomotion(std::shared_ptr<const WalkParts> parts):parts_(std::move(parts)){}
    static std::shared_ptr<const SurfaceLocomotion> compile(const Model&,const Json&,const AnimationParameters&);
    void solve(const Model&,const AnimationParameters&,Pose&,float dt,SurfaceLocomotionState&,float weight=1) const;
private:
    std::shared_ptr<const WalkParts> parts_;
};
}

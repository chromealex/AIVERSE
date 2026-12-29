#pragma once
// The calculations are in engine/fledge/camera_boom.fdg. Engine-owned so LENS (engine/render/CameraShoulder.h) can use it; the follow-camera
// library package re-exports it from libraries/include/nemilib/gameplay/ThirdPersonCamera.h.
// follow-camera: third-person camera boom for the host camera (presentation only, float math, never fed back into the
// simulation). Orbit yaw/pitch around a pivot above the target, shoulder offset with side swap, obstacle avoidance by a
// sphere sweep supplied by the owner (pull in immediately, ease back out), auto-recenter behind the target's heading
// after idle time, and a controller stack so gameplay can push temporary camera profiles (aim, vehicle, cinematic) and
// pop them with a blend. Angles in degrees, yaw 0 looks along +Z, +X is right, +Y is up.
#include <cmath>
#include <cstdint>
#include <functional>
#include <vector>
namespace nemi::lib::gameplay::camera {
struct V3 {float x=0,y=0,z=0;};
inline V3 operator+(V3 a,V3 b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
inline V3 operator-(V3 a,V3 b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
inline V3 operator*(V3 a,float s){return {a.x*s,a.y*s,a.z*s};}
inline float dot(V3 a,V3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float length(V3 a){return std::sqrt(dot(a,a));}
inline bool finite(V3 a){return std::isfinite(a.x)&&std::isfinite(a.y)&&std::isfinite(a.z);}

struct BoomProfile {
    float distance=4.5f,minDistance=0.6f,height=1.6f,shoulder=0.6f,probeRadius=0.25f;
    float minPitch=-60,maxPitch=70,pullInResponse=40,pushOutResponse=4,angleResponse=18,recenterAfter=2.5f,recenterResponse=2,fov=70;
    // Heading follow (appended; 0 = off, the original free-look boom). > 0: the boom yaw eases toward the target's
    // heading at this rate (1/s) every frame and look input swings an orbit offset around it instead; after
    // recenterAfter seconds without look input the orbit eases back to 0 at recenterResponse (only while
    // BoomInput::moving when returnWhileMoving). Third-person character games steered by forward / turn.
    float headingResponse=0;
    float pitch=10;   // starting pitch (degrees, positive looks down)
    bool returnWhileMoving=false;
};
bool valid(const BoomProfile& p);
// Owner obstacle query: distance along `dir` (unit) from `origin` at which a sphere of `radius` first touches geometry,
// or `maxDistance` when nothing is hit. Ignore the followed character itself.
using SweepQuery=std::function<float(V3 origin,V3 dir,float maxDistance,float radius)>;
struct BoomInput {V3 target{};float targetYaw=0,lookYaw=0,lookPitch=0,dt=0;bool swapShoulder=false;bool moving=true;};
// heading / orbit: heading-follow mode only (yaw = heading + orbit)
struct BoomState {float yaw=0,pitch=10,distance=4.5f,idle=0,shoulderSign=1,blend=1,heading=0,orbit=0;BoomProfile from{};bool initialized=false;};
struct BoomPose {V3 eye{},pivot{},lookAt{};float distance=0,fov=70;bool occluded=false;};

inline float wrapDegrees(float a){return std::remainder(a,360.0f);}
V3 forwardFrom(float yaw,float pitch);
// Controller stack: the top profile is active; push/pop start a blend of blendSeconds from the previous effective profile.
struct ProfileStack {
    struct Entry {uint32_t id=0;BoomProfile profile{};};
    std::vector<Entry> entries;float blendSeconds=0.25f;
};
BoomProfile effective(const BoomState& s,const ProfileStack& stack,const BoomProfile& base);
bool pushProfile(ProfileStack& stack,BoomState& s,const BoomProfile& base,uint32_t id,const BoomProfile& p);
bool popProfile(ProfileStack& stack,BoomState& s,const BoomProfile& base,uint32_t id);

// One presentation frame. Returns false (state untouched) for invalid input.
bool updateBoom(BoomState& state,const BoomProfile& base,const ProfileStack& stack,const BoomInput& in,const SweepQuery& sweep,BoomPose& out);
}

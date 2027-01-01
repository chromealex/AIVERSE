#pragma once
// Pose limits and exponential easing of a ground camera (target x/z, zoom, yaw, pitch in degrees): engine/fledge/camera_ground.fdg. The engine
// follow camera (engine/render/CameraBehavior.h) runs on these; the result goes to the host camera, never the sim.
namespace nemi::lib::gameplay::camera {
struct Pose { float x=0,z=0,zoom=20,yaw=0,pitch=45; };
struct Limits { float minX=-10000,maxX=10000,minZ=-10000,maxZ=10000,minZoom=1,maxZoom=200,minPitch=5,maxPitch=89; };
// Both leave the pose as it is and return false where it or the limits make no sense.
bool constrain(Pose& p,const Limits& l);
bool advance(Pose& current,Pose target,const Limits& limits,float delta,float response);
// Pan/follow/zoom compute the target; apply it to the host camera, never the simulation.
inline bool pan(Pose& target,float x,float z,const Limits& limits) { auto next=target;next.x+=x;next.z+=z;if(!constrain(next,limits))return false;target=next;return true; }
}

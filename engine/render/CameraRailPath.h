// Nemi LENS: cinematic rail paths and procedural shake (presentation only).
// Calculated in engine/fledge/camera_rail.fdg from authored ECS data and absolute presentation seconds, so
// rails and shakes can be seeked/scrubbed deterministically. No ECS writes.
#pragma once
#include "Math3D.h"
#include "../sim/CameraRigComponents.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace nemi::render {

inline float3 cameraRailPoint(const CameraRailComponent& rail,int i) {
    const Vec3 p=rail.points[size_t(i)];
    return {float(p.x.toDouble()),float(p.y.toDouble()),float(p.z.toDouble())};
}
inline int cameraRailCount(const CameraRailComponent& rail) {
    return std::min<int>(rail.count,int(rail.points.size()));
}
// Number of spline segments: open rail n-1, closed (loop) rail n.
int cameraRailSegments(const CameraRailComponent& rail);
struct CameraRailSample { float3 position{}; float3 tangent{}; bool valid=false; };
// Position plus unit travel direction (from the path, not from time, so it
// stays defined while an eased rail is momentarily stationary).
CameraRailSample cameraRailSample(const CameraRailComponent& rail,double seconds);
// Straight from point to point, each in the same time (the original rail), or the sample above.
float3 cameraRailPosition(const CameraRailComponent& rail,double seconds);
// True when the rail uses only the original linear behaviour.
inline bool cameraRailIsLegacy(const CameraRailComponent& rail) {
    return rail.interpolation==CameraRailInterpolation::Linear&&
           !rail.constantSpeed&&rail.ease==CameraRailEase::None;
}

// ---- shake
struct CameraShakeOffset { float3 position{}; float3 rotation{}; bool active=false; };
// Offset at absolute seconds: position in metres, rotation as pitch/yaw/roll radians.
CameraShakeOffset cameraShakeOffset(const CameraShakeComponent& shake,double seconds);
} // namespace nemi::render

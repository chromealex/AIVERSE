// LENS camera body "sphere orbit": an orbit camera over the surface of a sphere (a planet), zooming out to the whole
// sphere and to a system of spheres, with smooth focus changes. Presentation only; one of the camera bodies of
// CameraBehavior.h (docs/camera-behaviors.md). The host supplies the sphere (centre, radius, ground height under the
// focus) and the system (centre, extent) each frame; the game planet camera (engine/view/game/GamePlanetCamera.h)
// is such a host.
//
// The renderer works in a "view world": world space moved and rotated so that the focus point on the surface is the
// origin and its local up is +Y (SphereViewFrame). Then the classic Camera, shadow fitting, light map and overlays
// work unchanged near the focus; far away the sphere simply curves down. Zoom regimes by camera distance d (from the
// focus point): surface (target on the ground, local frame) -> sphere (target slides to the centre) -> system (target
// slides to the system centre, frame turns to the orbital plane). The calculations are in engine/fledge/camera_planet.fdg.
#pragma once
#include "Math3D.h"

namespace nemi::render {

struct SphereViewFrame {
    float3 origin;               // world point mapped to the view-world origin
    float3 right{1, 0, 0}, up{0, 1, 0}, back{0, 0, 1};   // world directions of view X / Y / Z
    float3 toView(float3 w) const { float3 d = w - origin; return {dot(d, right), dot(d, up), dot(d, back)}; }
    float3 dirToView(float3 d) const { return {dot(d, right), dot(d, up), dot(d, back)}; }
    float3 toWorld(float3 v) const { return origin + right * v.x + up * v.y + back * v.z; }
    float3 dirToWorld(float3 v) const { return right * v.x + up * v.y + back * v.z; }
    // world -> view world as a matrix (for chunk / model transforms)
    mat4 matrix() const {
        mat4 m;
        const float3 t = {-dot(origin, right), -dot(origin, up), -dot(origin, back)};
        m.at(0, 0) = right.x; m.at(0, 1) = right.y; m.at(0, 2) = right.z; m.at(0, 3) = t.x;
        m.at(1, 0) = up.x;    m.at(1, 1) = up.y;    m.at(1, 2) = up.z;    m.at(1, 3) = t.y;
        m.at(2, 0) = back.x;  m.at(2, 1) = back.y;  m.at(2, 2) = back.z;  m.at(2, 3) = t.z;
        return m;
    }
};

// The sphere and its system this frame. The order of fields is that of PlanetSeen in Fledge.
struct SphereOrbitInput {
    float3 center{};              // sphere centre (world)
    float radius = 1;
    float ground = 0;             // height of the surface under the focus direction above the radius
    float3 systemCenter{};        // centre of the system of spheres
    float systemExtent = 4;       // radius of the system (at least a few sphere radii)
};

// PlanetOrbit in Fledge.
struct SphereOrbitState {
    float pitch = 0.95f;          // radians above the local horizon
    float distance = 24;          // from the focus point
    float minDistance = 6;
    float fovY = 0.75f;

    float3 dir_{0, 1, 0}, fwd_{0, 0, -1};
    float radius_ = 1, maxDistance_ = 1000, sphereW_ = 0, systemW_ = 0;
    SphereViewFrame frame_;
    bool snap_ = true, init_ = false, transition_ = false;
};

class CameraSphereOrbit : public SphereOrbitState {
public:
    // Focus direction `dir` (from the centre), looking along `forwardHint` projected on the tangent plane.
    void place(float3 dir, float3 forwardHint);
    float3 dir() const { return dir_; }
    float3 forward() const { return fwd_; }
    void setDir(float3 d);
    // A new sphere is focused: frame and target move there smoothly.
    void beginTransition() { transition_ = true; }
    bool inTransition() const { return transition_; }

    // Screen-space drag in pixels (viewport height h): the ground follows the cursor near the surface; at sphere zoom
    // the globe spins.
    void pan(float dx, float dy, float h);
    // Move the focus over the surface by (right, forward) world units at the surface radius. The forward vector is
    // parallel-transported: no singular poles or seams.
    void move(float right, float forward);
    void zoom(float factor);
    void rotate(float dHeading);                     // around the local up
    float maxDistance() const { return maxDistance_; }
    float sphereBlend() const { return sphereW_; }   // 0 surface .. 1 whole sphere
    float systemBlend() const { return systemW_; }   // 0 sphere .. 1 system

    // Per frame: smooth focus changes, build the Camera (view world) and the frame.
    void update(const SphereOrbitInput& in, float dt);
    const Camera& camera() const { return cam_; }
    const SphereViewFrame& frame() const { return frame_; }

private:
    Camera cam_;
};

} // namespace nemi::render

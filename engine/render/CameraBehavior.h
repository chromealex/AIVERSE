// LENS camera behaviours shared by every view: the map camera, the follow camera, the chase camera, the
// first-person look, and the ECS camera rigs (CameraRig.h evaluates the same chase / look math).
//
// Bodies (where the camera stands):
//   overhead     - game.json "camera": a free map camera (CameraOverhead, applyOverheadCamera);
//   follow       - keeps a focus point in frame with smoothing, look-ahead, speed zoom and map bounds (CameraFollow);
//   chase        - behind and above a heading (chaseCamera);
//   first person - eyes with mouse look (CameraLook).
// Every block may name a preset (CameraPresets.h): {"preset": "follow-speed", "distance": 24}.
// Presentation only: nothing here reads or writes the simulation. This header holds the settings; they are read in engine/fledge/
// camera_blocks.fdg, and the calculations are in camera_ground.fdg and camera_rig.fdg.
//
//   "camera": {"projection": "ortho", "pitch": 90, "yaw": 0, "fov": 43,
//              "zoom": 18, "zoomMin": 8, "zoomMax": 40, "pixelsPerCell": 32, "rotate": false}
// pitch/yaw/fov in degrees. Zoom values: visible map cells (vertically) for "ortho", camera distance for
// "perspective". "pixelsPerCell" (ortho) sets the start zoom so one cell is that many framebuffer pixels.
#pragma once
#include <cstdint>
#include "../data/Json.h"
#include "engine/data/CameraPresets.h"
#include "Math3D.h"

namespace nemi::render {

constexpr float kCameraDeg = 3.14159265358979f / 180.0f;

// ---- overhead (game.json "camera")
struct CameraOverhead {
    float pitch = 0.95f, yaw = 0, fovY = 0.75f;      // radians
    float zoom = -1, zoomMin = -1, zoomMax = -1;    // in the units above, -1 = keep
    float pixelsPerCell = 0, designAspect = 0;
    bool present = false, ortho = false, rotate = true;
};

CameraOverhead overheadCameraFrom(const Json& manifest);

// Converts a zoom value of the block into Camera::distance.
float overheadDistanceFor(const CameraOverhead& c, float zoom);

// Applies projection, angles and zoom limits. Sets the zoom when the block gives one (zoom or pixelsPerCell) and
// returns true; otherwise the caller's framing distance stays.
bool applyOverheadCamera(const CameraOverhead& c, Camera& cam, float viewHeightPx);

// ---- follow (directControl.camera, a map's "camera")
// The order of fields is that of FollowSettings in Fledge.
struct CameraFollowSettings {
    float pitch = 58, yaw = 0;       // degrees (yaw 0: north up)
    float distance = 20, minDistance = 10, maxDistance = 40;
    float smoothing = 6;             // 1/s: exponential follow response (0: locked to the focus)
    float lookAhead = 2.5f;          // world units ahead along the move direction
    float aimLookAhead = 1.5f;       // world units ahead along the aim
    float lookAheadSmoothing = 3;    // 1/s
    // speed zoom: the focus speed (world units / s, from its motion between frames) pulls the camera back from
    // `distance` (at speedFrom and slower) to speedDistance (at speedTo and faster) ...
    float speedFrom = 0, speedTo = 0;   // "speedZoom": {"from", "to", "distance", "smoothing"}; to <= from: off
    float speedDistance = 0;
    float speedSmoothing = 1.5f;     // 1/s
    // ... and shifts the focus ahead of the motion: velocity * velocityLookAhead seconds, at most maxLookAhead
    float velocityLookAhead = 0;     // seconds (0: off)
    float maxLookAhead = 0;          // world units for the whole look-ahead offset (0: no limit)
    float margin = 0;                // world units kept from the map edge by the focus
    // lens: vertical field of view in degrees (0: keep the view's); near / far clip planes follow the distance
    float fov = 0;
    enum class Projection : uint8_t { Keep, Perspective, Ortho } projection = Projection::Keep;   // "projection": "ortho"
    bool lockOffsetIfNoInput = true; // keep the look-ahead offset while there is no move input
    bool bounds = true;              // keep the focus inside the map
    bool fogFollow = true;           // with a fov: distance fog as a 43-degree camera framing the same view sees it
};

// Reads the keys of one follow block onto c (absent keys keep their value; "preset" first). finishCameraFollow
// clamps the result.
void readCameraFollow(const Json& block, CameraFollowSettings& cam);

void finishCameraFollow(CameraFollowSettings& cam);

// Clip planes for a camera at this distance: near grows with it (depth precision far away), far stays past the view.
void cameraClipPlanes(Camera& cam);

// Multiplier for the distance fog density (Renderer3D fog): 1 without a configured fov.
float cameraFogScale(const CameraFollowSettings& c);

// What the follow body sees this frame. move / aim: world ground directions (length <= 1).
struct CameraFollowInput {
    float3 focus{};
    float moveX = 0, moveZ = 0;
    float aimX = 0, aimZ = 0;
    float mapW = 0, mapH = 0;    // map bounds (0: none) ...
    float mapX = 0, mapZ = 0;    // ... starting at this corner
    float dt = 0;
    bool haveFocus = true;
    bool aiming = false;
    bool moveLookAhead = true;   // false: the move input does not point where the focus goes (pedals), velocity only
    bool focusHeight = false;    // false: the camera aims at the ground plane (y 0); true: at the focus height
};

class CameraFollow {
public:
    void reset() { state_ = {}; }
    float speed() const { return state_.speed; }   // smoothed focus speed, world units / s
    void update(const CameraFollowSettings& c, const CameraFollowInput& in, Camera& cam);

    struct State { // FollowState in Fledge
        float offX = 0, offZ = 0;      // look-ahead along the input
        float lastX = 0, lastZ = 0, velX = 0, velZ = 0, speed = 0;
        float vOffX = 0, vOffZ = 0, zoomAdd = 0, baseZoom = 0, appliedZoom = 0;
        bool init = false, haveLast = false;
    };

private:
    State state_;
};

// ---- chase: behind and above a heading. `pos` in local render space, `yawTurns` the heading in turns
// (0 faces +Z, a quarter turn faces +X).
struct CameraChaseSettings {
    float distance = 11, height = 1.4f, pitch = 0.26f, lead = 2.5f;   // pitch radians; lead: target ahead of pos
    float fovY = 1.05f, zNear = 0.1f, zFar = 1500;
};
CameraChaseSettings cameraChaseFrom(const Json& block);
Camera chaseCamera(float3 pos, float yawTurns, const CameraChaseSettings& s = {});
// Shortest-arc interpolation of a heading in turns (between two snapshots).
float lerpTurns(float a, float b, float t);

// ---- first person: eyes with mouse look (yaw / pitch in turns)
struct CameraLookSettings {
    float sensitivity = 0.0004f;     // turns per pixel
    float aimSensitivity = 0.00015f; // while aiming down sights
    float pitchLimit = 0.248f;       // turns either side of the horizon
    float fovY = 1.22f, zNear = 0.03f, zFar = 1000;
    bool invertY = false;
};
CameraLookSettings cameraLookFrom(const Json& block);
struct CameraLook {
    float yaw = 0, pitch = 0;        // turns
    CameraLookSettings settings{};
    void motion(float dx, float dy, bool aiming = false);
    Camera camera(float3 eye) const;
};

} // namespace nemi::render

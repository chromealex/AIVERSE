// Nemi XR · phone AR core (roadmap xr-ar, stage X7).
//
// One AR model for every platform, filled by a backend:
//  * ArBackend — ARCore (Android), ARKit (iOS), WebXR immersive-ar (web) in X8/X9, and ArRecording here:
//    a recorded session (JSON) played back by time, so AR games are developed and tested on a desktop or in CI
//    without a phone. ArRecorder writes the same format from any live backend.
//  * ArSession — keeps the tracked state (camera pose, planes, anchors, light estimate), reports what changed each
//    frame, answers hit tests against the detected planes itself (identical on every backend and in playback) and
//    manages anchors.
//  * ArSceneSync — mirrors planes and anchors into ECS as entities (Transform + ArPlane / ArAnchor components) and
//    moves entities attached to an anchor (ArAttached) with it. AR state is device-local presentation: it lives in
//    the client's scene world, never in the authoritative simulation; games send their own commands from it.
// Coordinates: Nemi right-handed, +Y up, metres; the AR world origin is where tracking started. A plane's pose
// puts its local +Y along the plane normal; its polygon lies in the local XZ plane.
//
// The computations are in Fledge: engine/fledge/ar.fdg and ar_record.fdg, called from ArSession.cpp and ArRecording.cpp.
//
// GPU-TWIN: exempt — tens of planes with ≤ 64-vertex convex outlines, updated a few times per second; control code.
#pragma once

#include "engine/core/ECS.h"
#include "engine/sim/SystemAccess.h"
#include "engine/core/Fixed.h"
#include "engine/data/Json.h"
#include "engine/platform/input/InputFlowCore.h"
#include "engine/sim/CommonComponents.h"

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace nemi::xr {

using lib::gameplay::enhanced::XrPose;
using lib::gameplay::enhanced::XrQuat;
using lib::gameplay::enhanced::XrVec3;

enum class ArTracking : std::uint8_t { NotTracking, Limited, Tracking };
enum class ArPlaneKind : std::uint8_t { HorizontalUp, HorizontalDown, Vertical };

struct ArVec2 { float x = 0, z = 0; bool operator==(const ArVec2&) const = default; };

struct ArPlaneState {
    std::uint64_t id = 0;
    ArPlaneKind kind = ArPlaneKind::HorizontalUp;
    XrPose pose{};                  // centre; local +Y = normal
    float extentX = 0, extentZ = 0; // bounding rectangle in local XZ, metres
    std::vector<ArVec2> polygon;    // convex outline in local XZ, counter-clockwise seen from +Y (may be empty)
    ArTracking tracking = ArTracking::Tracking;
    std::uint64_t subsumedBy = 0;   // merged into another plane (backend reports both until removal)
};

struct ArAnchorState {
    std::uint64_t id = 0;
    XrPose pose{};
    ArTracking tracking = ArTracking::Tracking;
    std::uint64_t plane = 0;        // attached to a plane when created from a plane hit
};

struct ArLightEstimate {
    bool valid = false;
    float intensity = 1;            // relative ambient intensity, 1 = neutral
    float colour[3] = {1, 1, 1};    // colour correction, linear
    XrVec3 mainDirection{0, -1, 0}; // towards where the light goes
};

// The device camera's view frustum for the current display orientation and aspect: ray slopes in camera space
// (x right, y up, looking down -Z), left/down negative. Give them to render::Camera::setFrustumTangents with the
// camera pose so the 3D scene lines up with the camera picture (and with depth occlusion, X8f).
struct ArFov {
    float left = -1, right = 1, down = -1, up = 1;
    bool valid = false;
};

// One frame from a backend: the full current state of everything it tracks.
struct ArFrame {
    double time = 0;
    ArTracking tracking = ArTracking::NotTracking;
    XrPose camera{};
    ArFov fov{};                    // view frustum of the camera (ARCore/ARKit projection; recordings may carry it)
    std::vector<ArPlaneState> planes;
    std::vector<ArAnchorState> anchors;   // backend-owned anchor poses (refined by tracking)
    ArLightEstimate light{};
};

// Affine map of normalized 2D coordinates (0..1, origin top-left): out = (a·u + c·v + tx, b·u + d·v + ty), the
// CGAffineTransform layout. ArCameraImage::viewToImage maps a point of the game view to the camera image.
struct ArUv { float u = 0, v = 0; };
struct ArUvTransform {
    float a = 1, b = 0, c = 0, d = 1, tx = 0, ty = 0;
    ArUv apply(float u, float v) const { return {a * u + c * v + tx, b * u + d * v + ty}; }
};

// The camera picture of the current frame for the AR background (engine/xr/ArCameraBackground.h): full-range
// YCbCr 4:2:0, luma `width`×`height` and interleaved Cb,Cr at half size, rows tightly packed, row 0 = top.
struct ArCameraImage {
    int width = 0, height = 0;
    std::vector<std::uint8_t> luma;     // width × height
    std::vector<std::uint8_t> chroma;   // (width/2) × (height/2) × 2: Cb, Cr
    ArUvTransform viewToImage{};        // game view (normalized) -> image (normalized), display orientation included
    double time = 0;
    bool valid() const {
        return width > 1 && height > 1 && luma.size() == std::size_t(width) * height &&
               chroma.size() == std::size_t(width / 2) * (height / 2) * 2;
    }
};

// Distance of the real world for depth occlusion (X8f): metres along the camera's view axis (view-space depth,
// not ray length), row 0 = top; 0 = unknown. ARKit sceneDepth (LiDAR) and ARCore Depth API (16-bit millimetres).
// `confidence` (optional, same size): 0 low, 1 medium, 2 high (ARKit ARConfidenceLevel; ARCore has none here).
struct ArDepthImage {
    int width = 0, height = 0;
    std::vector<float> metres;
    std::vector<std::uint8_t> confidence;
    ArUvTransform viewToDepth{};        // game view (normalized) -> depth image (normalized)
    double time = 0;
    bool valid() const {
        return width > 0 && height > 0 && metres.size() == std::size_t(width) * height &&
               (confidence.empty() || confidence.size() == metres.size());
    }
};

struct ArSessionConfig {
    bool planesHorizontal = true, planesVertical = true;
    bool lightEstimate = true;
    bool depth = false;             // depth occlusion (render stage), when the device supports it
};

// Immutable timeline shared by the tools and the playback system.
class ArRecording {
public:
    // Throws JsonError on malformed text; returns an empty playback for a foreign format.
    explicit ArRecording(const std::string& recordingJson, bool loop = false);
    const std::vector<ArFrame>& frames() const { return frames_; }
    std::size_t frameCount() const { return frames_.size(); }
    double length() const { return frames_.empty() ? 0.0 : frames_.back().time; }
    bool loop() const { return loop_; }
    // The frame shown at `time`: the last one that is not later, nullptr before the first.
    const ArFrame* at(double time) const;

private:
    std::vector<ArFrame> frames_;
    std::vector<double> times_;
    bool loop_;
};

// The phone's SDK behind a session (ArKitBackend.cpp, ArCoreBackend.cpp), linked statically. Its state never enters the World.
struct ArNativeState;
struct ArNativeCalls {
    bool (*start)(ArNativeState&, const ArSessionConfig&, std::string& error);
    void (*stop)(ArNativeState&);
    bool (*poll)(ArNativeState&, double time, ArFrame&);
    bool (*images)(ArNativeState&, ArCameraImage*, ArDepthImage*);
    std::uint64_t (*createAnchor)(ArNativeState&, const XrPose&, std::uint64_t plane);
    void (*destroyAnchor)(ArNativeState&, std::uint64_t);
};

// Host input queue. A stream defaults to WebXR, or has a recording or a native SDK handle.
struct ArBackend {
    std::string label = "webxr";
    std::string startError;
    std::optional<ArRecording> recording;
    std::shared_ptr<ArNativeState> native;
    const ArNativeCalls* calls = nullptr;  // set together with `native`
    std::optional<ArFrame> pending;
    std::optional<ArDepthImage> depth;
    std::map<std::uint64_t, ArAnchorState> anchors;
    std::vector<std::uint64_t> requests;
    std::uint64_t next = 1;
};

std::unique_ptr<ArBackend> recordedAr(const std::string& text, bool loop = false);
bool pollAr(ArBackend& source, double time, ArFrame& out);

// ---- Plane geometry ---------------------------------------------------------------------------------------
XrVec3 arPlaneNormal(const ArPlaneState& p);

// Is a local XZ point inside the plane's convex outline (or its extent rectangle when there is no outline)?
bool arPlaneContains(const ArPlaneState& p, ArVec2 q);

// Triangle fan over the convex outline (indices into polygon) for plane meshes and occlusion; extent quad if none.
std::vector<std::uint32_t> arTriangulatePlane(const ArPlaneState& p);

struct ArHit {
    std::uint64_t plane = 0;
    ArPlaneKind kind = ArPlaneKind::HorizontalUp;
    float distance = 0;
    XrPose pose{};   // on the plane, oriented like the plane (local +Y = normal)
};

// ---- Session --------------------------------------------------------------------------------------------
struct ArChanges {
    std::vector<std::uint64_t> planesAdded, planesUpdated, planesRemoved;
    std::vector<std::uint64_t> anchorsUpdated, anchorsRemoved;
    bool trackingChanged = false;
    bool empty() const {
        return planesAdded.empty() && planesUpdated.empty() && planesRemoved.empty() && anchorsUpdated.empty() &&
               anchorsRemoved.empty() && !trackingChanged;
    }
};

class ArSession {
public:
    explicit ArSession(std::unique_ptr<ArBackend> backend);
    ~ArSession();
    ArSession(ArSession&&) = delete;

    bool start(const ArSessionConfig& config = {});
    void stop();
    bool running() const { return running_; }

    // Once per frame. Returns what changed since the previous frame.
    ArChanges update(double time);

    // Hit test a world ray against the detected planes (front side for horizontal, both sides for vertical), nearest first.
    std::vector<ArHit> hitTest(XrVec3 origin, XrVec3 dir, float maxDistance = 20.0f) const;

    std::uint64_t createAnchor(const XrPose& pose, std::uint64_t plane = 0);
    std::uint64_t createAnchor(const ArHit& hit) { return createAnchor(hit.pose, hit.plane); }
    void destroyAnchor(std::uint64_t id);

    ArTracking tracking() const { return frame_.tracking; }
    const XrPose& camera() const { return frame_.camera; }
    const ArLightEstimate& light() const { return frame_.light; }
    double time() const { return frame_.time; }
    const std::map<std::uint64_t, ArPlaneState>& planes() const { return planes_; }
    const std::map<std::uint64_t, ArAnchorState>& anchors() const { return anchors_; }
    const ArPlaneState* plane(std::uint64_t id) const { auto it = planes_.find(id); return it == planes_.end() ? nullptr : &it->second; }
    const ArAnchorState* anchor(std::uint64_t id) const { auto it = anchors_.find(id); return it == anchors_.end() ? nullptr : &it->second; }
    ArBackend* backend() const { return backend_.get(); }
    // The camera picture of the last frame (see ArCameraImage); false without one.
    bool cameraImage(ArCameraImage& out);
    // The real-world depth of the last frame (see ArDepthImage); false without one.
    bool depthImage(ArDepthImage& out);
    // The camera's view frustum of the last frame (invalid until a backend reports it).
    const ArFov& fov() const { return frame_.fov; }

private:
    void followAnchors(const std::vector<ArAnchorState>& seen, ArChanges& changes);

    struct Rows;  // the planes as engine/fledge/ar.fdg reads them, in the order of their ids
    std::unique_ptr<ArBackend> backend_;
    std::unique_ptr<Rows> rows_;
    ArSessionConfig config_{};
    bool running_ = false;
    ArFrame frame_{};
    std::map<std::uint64_t, ArPlaneState> planes_;
    std::map<std::uint64_t, ArAnchorState> anchors_;
    std::vector<std::uint64_t> pendingAnchors_;    // made after the last frame
    std::vector<std::uint64_t> destroyedAnchors_;  // reported as removed on the next update
};

// ---- Recording format (JSON) ------------------------------------------------------------------------------
// {"format":"aiverse-ar-recording","version":1,"frames":[{"t":0.0,"tracking":2,"camera":[px,py,pz,qx,qy,qz,qw],
//   "fov":[left,right,down,up] (optional),
//   "planes":[{"id":1,"kind":0,"pose":[...7],"extent":[x,z],"polygon":[x,z,x,z,...],"tracking":2,"subsumedBy":0}],
//   "light":[intensity,r,g,b,dx,dy,dz]}]}
Json arFrameToJson(const ArFrame& f);
ArFrame arFrameFromJson(const Json& j);

// Records frames from any live session for later playback (anchors are app state and are not recorded).
class ArRecorder {
public:
    void add(const ArFrame& f);
    std::size_t size() const { return frames_.size(); }
    std::string json() const;

private:
    std::vector<std::string> frames_;
};

// ---- ECS mirror -------------------------------------------------------------------------------------------
// Client scene components (not simulation state; not persisted: AR tracking restarts every session).
struct ArPlane {
    std::uint64_t id = 0;
    ArPlaneKind kind = ArPlaneKind::HorizontalUp;
    float extentX = 0, extentZ = 0;
    XrQuat orientation{};
};
struct ArAnchor {
    std::uint64_t id = 0;
    XrQuat orientation{};
    ArTracking tracking = ArTracking::Tracking;
};
// A game entity that follows an anchor: Transform = anchor position + offset rotated by the anchor's yaw.
struct ArAttached {
    std::uint64_t anchor = 0;
    XrVec3 offset{};
    float yawOffsetTurns = 0;
};

inline SystemAccess arSceneSyncAccess() {
    return SystemAccess::named("xr.ar.scene").read<ArAttached>().write<Transform, ArPlane, ArAnchor>().changesStructure();
}

class ArSceneSync {
public:
    // Apply this frame's changes: create, update and destroy plane/anchor entities, move attached entities.
    void apply(World& world, const ArSession& session, const ArChanges& changes);
    Entity planeEntity(std::uint64_t id) const { auto it = planes_.find(id); return it == planes_.end() ? kNullEntity : it->second; }
    Entity anchorEntity(std::uint64_t id) const { auto it = anchors_.find(id); return it == anchors_.end() ? kNullEntity : it->second; }

    // Heading of the local −Z axis on the floor, in turns, positive = left (matches Transform::yaw).
    static float yawOf(const XrQuat& q);

private:
    std::map<std::uint64_t, Entity> planes_, anchors_;
};

} // namespace nemi::xr

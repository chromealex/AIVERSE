// Nemi XR · WebXR frame protocol (roadmap xr-ar, stage X9a).
//
// The web host (engine/platform/web/fledge/web/xr.fdg) packs every XRFrame into one Float32Array: head pose, up to two
// input sources (xr-standard gamepad, grip/aim poses, select state, 25 WebXR hand joints) and, in immersive-ar
// sessions, detected planes and the light estimate. decodeWebXrFrame() turns that buffer into the engine's own
// XrFrame (for XrInput, so InputFlow bindings are the same as on OpenXR) and ArFrame (for ArSession through
// ArBackend). The page only captures and forwards; there is no action logic on the web side.
//
// Layout (all float32; version 1). Offsets are in kWebXr* constants and mirrored in xr.fdg:
//   header  [magic, version, time s, mode (1 vr, 2 ar), headValid, head pose ×7, sourceCount]
//   source  [handedness (0 none, 1 left, 2 right), rayMode (0 gaze, 1 tracked-pointer, 2 screen, 3 transient),
//            flags (1 grip, 2 aim, 4 gamepad, 8 hand, 16 selecting, 32 squeezing), grip ×7, aim ×7,
//            buttonCount, 8 × (value, pressed, touched), axisCount, 4 axes, 25 × (pose ×7, radius)]
//   ar      [tracking (0..2), lightValid, intensity, r, g, b, dirX, dirY, dirZ, planeCount,
//            planes: id, orientation (0 horizontal, 1 vertical), pose ×7, vertexCount, vertexCount × (x, z)]
// Poses are [px, py, pz, qx, qy, qz, qw] in the session's local-floor reference space (Nemi axes: +Y up, −Z
// forward, metres — the same convention as WebXR).
//
// The reading is in engine/fledge/webxr.fdg, called from WebXrProtocol.cpp.
//
// GPU-TWIN: exempt — decoding of one small buffer per frame; I/O code.
#pragma once

#include "engine/platform/input/XrInput.h"
#include "engine/xr/ArSession.h"

#include <cstdint>
#include <span>
#include <vector>

namespace nemi::xr {

inline constexpr float kWebXrMagic = 22610.0f;  // "XR"
inline constexpr int kWebXrVersion = 1;
inline constexpr int kWebXrHeader = 13;
inline constexpr int kWebXrMaxButtons = 8, kWebXrMaxAxes = 4, kWebXrJoints = 25;
inline constexpr int kWebXrSource = 3 + 7 + 7 + 1 + kWebXrMaxButtons * 3 + 1 + kWebXrMaxAxes + kWebXrJoints * 8;  // 247
inline constexpr int kWebXrArHeader = 10;
inline constexpr int kWebXrMaxPlaneVertices = 64;

enum class WebXrMode : std::uint8_t { None, Vr, Ar };

struct WebXrDecoded {
    WebXrMode mode = WebXrMode::None;
    bool hasAr = false;
    // Screen / transient sources (phone AR taps): world ray and select state, in source order.
    struct ScreenPointer { lib::gameplay::enhanced::XrPose ray{}; bool selecting = false; };
    std::vector<ScreenPointer> screen;
};

// Decode one packed frame. Fills `xr` (head, controllers, hands) and, when the buffer carries an AR block and
// `ar` is given, `ar` (tracking, camera = head, planes, light). Returns false on a malformed buffer and leaves the
// outputs alone then.
bool decodeWebXrFrame(std::span<const float> data, lib::gameplay::enhanced::XrFrame& xr, ArFrame* ar = nullptr,
                      WebXrDecoded* info = nullptr);

// ---- Views (stereo rendering) --------------------------------------------------------------------------------
// Per view the host packs 27 floats: viewport x, y, width, height (layer framebuffer pixels, origin bottom-left),
// the column-major projectionMatrix (16) and the view pose (7, eye-to-world in the reference space).
inline constexpr int kWebXrViewFloats = 27;

struct WebXrView {
    int x = 0, y = 0, width = 0, height = 0;
    lib::gameplay::enhanced::XrPose pose{};
    float leftTan = -1, rightTan = 1, downTan = -1, upTan = 1;  // ray slopes, as render::CameraXrEye expects
};

// Frustum tangents of a perspective projection (column-major, OpenGL clip space as WebXR uses).
bool webXrTangents(const float* m, float& left, float& right, float& down, float& up);

std::vector<WebXrView> decodeWebXrViews(std::span<const float> data);

// The host consumes the anchor requests once, then refines known poses.
std::vector<std::uint64_t> takeAnchorRequests(ArBackend& source);
void pushAnchorPose(ArBackend& source, std::uint64_t id, const XrPose& pose, ArTracking tracking);

} // namespace nemi::xr

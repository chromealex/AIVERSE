// Nemi LENS: SDK-independent bridge for runtime-provided XR eye views.
// All poses and FOV tangents use Nemi's right-handed +Y-up, -Z-forward space.
// An OpenXR host must convert its coordinate conventions before calling this API.
// This builds ordinary per-eye CameraCaptureView descriptions; swapchain image
// import, late-latching, reprojection and frame submission belong to the host.
#pragma once
#include "CameraCaptureViews.h"
#include <array>
#include <cmath>
#include <cstdint>

namespace nemi::render {

struct CameraXrEye {
    float3 position{};             // predicted world-space eye position
    quat orientation{};            // predicted eye-to-world rotation
    float leftTan=-1.f, rightTan=1.f;
    float downTan=-1.f, upTan=1.f; // visible ray slopes in eye space
    uint64_t targetAssetKey=0;
    int width=0, height=0;
    bool hdr=false;
};

struct CameraXrFrame {
    std::array<CameraXrEye,2> eyes{};
    double predictedDisplayTime=0;
};

// Return false without modifying output on invalid runtime data.
// Exact frustum tangents avoid relying on eye-target pixel aspect.
// False, and `output` as it was, if the headset gave nothing that can be drawn. Checked in engine/fledge/camera_views.fdg.
bool makeXrCameraViews(const CameraXrFrame& frame,const Camera& cameraTemplate,std::array<CameraCaptureView,2>& output);
} // namespace nemi::render

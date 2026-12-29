// Nemi LENS: camera-only capture views. Supports six 2D cube faces,
// stereo pairs, planar reflections and linked portals without requiring
// a game module or mutating ECS. All targets are ordinary RHI textures.
// Cubemap packing, CPU readback and file export are separate layers.
#pragma once
#include "CameraRig.h"
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

namespace nemi::render {
constexpr float cameraPi = 3.14159265358979323846f;
struct CameraCaptureView {
    Camera camera{};
    uint64_t targetAssetKey=0;
    int width=0,height=0;
    bool hdr=false;
    // Optional light-frustum box shared by a set of views (cube faces). When
    // set, the host renders this view with Renderer3D::setShadowBounds so the
    // sun shadow map is identical for every face; without it each face fits
    // its own map and shadows break at the seams.
    bool shadowBounds=false;
    float3 shadowMin{},shadowMax{};
};
inline quat cameraPoseRotation(const Camera& camera) {
    return camera.usePose?camera.rotation:cameraLookRotation(camera.eye(),camera.target);
}
// Calculated in engine/fledge/camera_views.fdg. Cube faces: +X, -X, +Y, -Y, +Z, -Z.
std::array<CameraCaptureView,6> makeCubemapCameraViews(const Camera& source,const std::array<uint64_t,6>& targetKeys,
        int faceSize,bool hdr=false,float shadowRadius=40.f);
std::array<CameraCaptureView,2> makeStereoCameraViews(const Camera& source,float ipd,float convergence,
        const std::array<uint64_t,2>& targetKeys,int width,int height);
quat cameraOrientationFromBasis(float3 forward,float3 up);
Camera makePortalCamera(const Camera& source,const mat4& entrance,const mat4& exit);
Camera makeMirrorCamera(const Camera& source,float3 normal,float offset);
} // namespace nemi::render

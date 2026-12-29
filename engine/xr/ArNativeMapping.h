#pragma once
// Nemi XR · conversions shared by the native phone AR backends (roadmap xr-ar, stage X8).
//
// ARCore (engine/xr/ArCoreBackend.cpp, CMake NEMI_ARCORE) and ARKit
// (engine/xr/ArKitBackend.cpp, CMake NEMI_ARKIT) hand their raw values to these functions, so the
// part that decides what the game sees — poses, plane outlines and winding, light — is one Fledge file, tested on Linux
// (tests/xr/ar_native_mapping_tests.cpp). Both SDKs use the XR convention: metres, +Y up, the camera looks along −Z,
// and a plane's local +Y is its normal.
//
// The computations: engine/fledge/ar_camera.fdg, called from ArNativeMapping.cpp.
// GPU-TWIN: exempt — per-frame conversion of a handful of planes; no bulk computation.
#include "engine/xr/ArSession.h"

#include <cstdint>
#include <vector>

namespace nemi::xr {

// ARCore ArPose_getPoseRaw layout: qx, qy, qz, qw, tx, ty, tz.
XrPose arPoseFromArCoreRaw(const float raw[7]);
void arPoseToArCoreRaw(const XrPose& p, float raw[7]);

// Rigid 4×4 transform, column-major (simd_float4x4 columns[0..3], OpenGL order): m[col * 4 + row].
XrPose arPoseFromColumnMajor(const float m[16]);
void arPoseToColumnMajor(const XrPose& p, float m[16]);

// ARKit camera transforms are in the sensor's landscape-right frame. Turn the camera about its view axis by the
// interface orientation (quarter turns counter-clockwise: 0 landscape right, 1 portrait, 2 landscape left,
// 3 portrait upside down) so its +Y is the screen's up.
XrPose arDisplayOrientedCamera(const XrPose& sensorCamera, int quarterTurns);

// Signed area in the plane's local XZ, by the engine's winding rule (positive = counter-clockwise seen from +Y with
// x right and z towards the viewer, i.e. the order ArSession.h expects).
float arPolygonWindingArea(const std::vector<ArVec2>& poly);
void arNormalizeWinding(std::vector<ArVec2>& poly);

// A plane from SDK values. `xz` holds local (x, z) pairs; `centreOffset` is ARKit's plane centre in the anchor's local
// frame (zero for ARCore, whose centre pose is already the centre). The outline is re-centred and normalised.
ArPlaneState arPlaneFromNative(std::uint64_t id, ArPlaneKind kind, const XrPose& anchorPose, const float* xz,
                               int points, float extentX, float extentZ, XrVec3 centreOffset = {},
                               ArTracking tracking = ArTracking::Tracking);

// The same into a plane that may have been used before: its outline keeps its memory.
void arPlaneFromNative(ArPlaneState& p, std::uint64_t id, ArPlaneKind kind, const XrPose& anchorPose, const float* xz, int points,
                       float extentX, float extentZ, XrVec3 centreOffset, ArTracking tracking);
// A frame that is filled again: everything but its planes starts anew, `arNextPlane` gives one after the other, and the caller
// cuts the list to `used` at the end.
void arClearFrame(ArFrame& frame, double time);
ArPlaneState& arNextPlane(ArFrame& frame, std::size_t& used);

// ARCore ambient intensity (pixel intensity, 0.466 = middle grey) and colour correction (gamma space).
ArLightEstimate arLightFromArCore(float pixelIntensity, const float colourCorrection[4]);

// Kelvin to a linear RGB tint, brightest channel 1 (approximation of the black-body curve, 1000–40000 K).
void arKelvinToLinear(float kelvin, float out[3]);

// ARKit ambient intensity (lumens, 1000 = neutral) and colour temperature (Kelvin, 6500 = neutral white).
ArLightEstimate arLightFromArKit(float ambientIntensity, float colourTemperature);

// ---- Camera picture ----------------------------------------------------------------------------------------
// The affine map that sends the view corners (0,0), (1,0), (0,1) to the given image points (u0,v0, u1,v1, u2,v2):
// ARCore reports them through ArFrame_transformCoordinates2d(VIEW_NORMALIZED -> IMAGE_NORMALIZED).
ArUvTransform arUvTransformFromCorners(const float image[6]);
// Inverse map (ARKit's displayTransform goes image -> view; the background needs view -> image).
ArUvTransform arUvTransformInverse(const ArUvTransform& t);

// Copies SDK planes into ArCameraImage's packed layout. Chroma comes either interleaved (ARKit 420f plane 1:
// cb = base, cr = base + 1, pixel stride 2) or as two planes with their own pixel stride (ARCore YUV_420_888).
bool arPackYuv420(ArCameraImage& out, int width, int height, const std::uint8_t* y, int yRowStride,
                  const std::uint8_t* cb, const std::uint8_t* cr, int cRowStride, int cPixelStride);

// Reference of the background shader (tests): the display colour (sRGB, 0..1) at a view point, nearest sample,
// full-range BT.601 YCbCr -> RGB. Outside the image: black.
void arCameraRgb(const ArCameraImage& img, float viewU, float viewV, float rgb[3]);

// ---- Camera frustum and depth occlusion (X8f) -------------------------------------------------------------
// The view frustum from an SDK projection matrix, column-major (m[col * 4 + row], OpenGL layout: ARCore
// ArCamera_getProjectionMatrix, ARKit projectionMatrixForOrientation:viewportSize:zNear:zFar:). ndc.x =
// m00·(x/−z) − m02, so the slope at ndc ±1 is (±1 + m02) / m00; the same for y with m11, m12.
ArFov arFovFromProjection(const float m[16]);

// Window depth (0..1) of a point `metres` in front of the camera for render::Camera's projection
// (mat4::perspective / mat4::frustum: same depth rows) with these clip planes. `zeroToOne` = DeviceInfo::
// clipDepthZeroToOne (Vulkan, Metal, WebGPU); otherwise GL's −1..1 mapped to 0..1. 1 = unknown or beyond far.
float arDepthToWindow(float metres, float zNear, float zFar, bool zeroToOne);

// ARCore DEPTH16 (ArFrame_acquireDepthImage16Bits): unsigned millimetres, 0 = unknown.
bool arDepthFromMillimetres(ArDepthImage& out, int width, int height, const std::uint16_t* mm, int rowStrideBytes);

// Drops samples below `minConfidence` (0 keeps all) and non-finite ones: they become unknown (0). The
// background uploads the result, so this is the reference of what the occlusion shader sees.
void arDepthFilter(ArDepthImage& d, std::uint8_t minConfidence);

// Reference of the occlusion shader: the real-world depth at a view point (nearest sample), 0 = unknown.
float arDepthAt(const ArDepthImage& d, float viewU, float viewV);

// True when the real world at this view point is nearer than a virtual surface `sceneMetres` away (the camera
// picture shows there instead of the 3D scene).
bool arOccludes(const ArDepthImage& d, float viewU, float viewV, float sceneMetres);

} // namespace nemi::xr

// The host side of engine/fledge/ar_camera.fdg.
#include "engine/xr/ArNativeMapping.h"

#include "engine/xr/ArRows.h"

#include <algorithm>

namespace nemi::xr {
namespace {

using rows::fc::items;
using rows::fc::value;

fl_arr_u8 bytes(const std::uint8_t* from, std::size_t count) { return {const_cast<std::uint8_t*>(from), int64_t(count)}; }
fl_arr_f32 matrix(const float m[16]) { return {const_cast<float*>(m), 16}; }

} // namespace

XrPose arPoseFromArCoreRaw(const float raw[7]) { return {{raw[4], raw[5], raw[6]}, {raw[0], raw[1], raw[2], raw[3]}, true}; }
void arPoseToArCoreRaw(const XrPose& p, float raw[7]) {
    const float all[7] = {p.orientation.x, p.orientation.y, p.orientation.z, p.orientation.w, p.position.x, p.position.y, p.position.z};
    std::copy(all, all + 7, raw);
}

XrPose arPoseFromColumnMajor(const float m[16]) { return rows::pose(nemi_fdg_ar_from_matrix(matrix(m))); }
void arPoseToColumnMajor(const XrPose& p, float m[16]) { nemi_fdg_ar_to_matrix(rows::stand(p), matrix(m)); }

XrPose arDisplayOrientedCamera(const XrPose& sensorCamera, int quarterTurns) {
    return rows::pose(nemi_fdg_ar_upright(rows::stand(sensorCamera), quarterTurns));
}

float arPolygonWindingArea(const std::vector<ArVec2>& poly) { return nemi_fdg_ar_area(rows::numbers(poly)) * 0.5f; }
void arNormalizeWinding(std::vector<ArVec2>& poly) { nemi_fdg_ar_wind(rows::numbers(poly)); }

void arPlaneFromNative(ArPlaneState& p, std::uint64_t id, ArPlaneKind kind, const XrPose& anchorPose, const float* xz, int points, float extentX,
                       float extentZ, XrVec3 centreOffset, ArTracking tracking) {
    p.id = id;
    p.kind = kind;
    p.tracking = tracking;
    p.extentX = extentX;
    p.extentZ = extentZ;
    p.subsumedBy = 0;
    p.polygon.resize(std::size_t(std::max(points, 0)));
    p.pose = rows::pose(nemi_fdg_ar_sheet(rows::stand(anchorPose), centreOffset.x, centreOffset.y, centreOffset.z,
                                          {const_cast<float*>(xz), int64_t(p.polygon.size() * 2)}, rows::numbers(p.polygon)));
}
ArPlaneState arPlaneFromNative(std::uint64_t id, ArPlaneKind kind, const XrPose& anchorPose, const float* xz, int points, float extentX,
                               float extentZ, XrVec3 centreOffset, ArTracking tracking) {
    ArPlaneState p;
    arPlaneFromNative(p, id, kind, anchorPose, xz, points, extentX, extentZ, centreOffset, tracking);
    return p;
}

ArPlaneState& arNextPlane(ArFrame& frame, std::size_t& used) {
    if (used == frame.planes.size()) frame.planes.emplace_back();
    return frame.planes[used++];
}
void arClearFrame(ArFrame& frame, double time) {
    frame.time = time;
    frame.tracking = ArTracking::NotTracking;
    frame.camera = {};
    frame.fov = {};
    frame.anchors.clear();
    frame.light = {};
}

ArLightEstimate arLightFromArCore(float pixelIntensity, const float colour[4]) {
    return rows::light(nemi_fdg_ar_light_of_grey(pixelIntensity, colour[0], colour[1], colour[2]));
}

void arKelvinToLinear(float kelvin, float out[3]) {
    const ArGlow l = nemi_fdg_ar_light_of_heat(0, kelvin);
    out[0] = l.red;
    out[1] = l.green;
    out[2] = l.blue;
}

ArLightEstimate arLightFromArKit(float ambientIntensity, float colourTemperature) {
    return rows::light(nemi_fdg_ar_light_of_heat(ambientIntensity, colourTemperature));
}

ArUvTransform arUvTransformFromCorners(const float image[6]) {
    return {image[2] - image[0], image[3] - image[1], image[4] - image[0], image[5] - image[1], image[0], image[1]};
}
ArUvTransform arUvTransformInverse(const ArUvTransform& t) { return value(nemi_fdg_ar_backwards(value(t))); }

bool arPackYuv420(ArCameraImage& out, int width, int height, const std::uint8_t* y, int yRowStride, const std::uint8_t* cb,
                  const std::uint8_t* cr, int cRowStride, int cPixelStride) {
    if (width < 2 || height < 2 || !y || !cb || !cr || yRowStride < width || cPixelStride < 1) return false;
    const int halfWidth = width / 2, halfHeight = height / 2;
    out.width = width;
    out.height = height;
    out.luma.resize(std::size_t(width) * std::size_t(height));
    out.chroma.resize(std::size_t(halfWidth) * std::size_t(halfHeight) * 2);
    const fl_arr_u8 bright = bytes(y, std::size_t(yRowStride) * std::size_t(height - 1) + std::size_t(width));
    const std::size_t last = std::size_t(cRowStride) * std::size_t(halfHeight - 1) + std::size_t(cPixelStride) * std::size_t(halfWidth - 1) + 1;
    if (cPixelStride == 2 && cr == cb + 1)
        nemi_fdg_ar_pack_pairs(width, height, bright, yRowStride, bytes(cb, last + 1), cRowStride, items(std::span(out.luma)), items(std::span(out.chroma)));
    else
        nemi_fdg_ar_pack(width, height, bright, yRowStride, bytes(cb, last), bytes(cr, last), cRowStride, cPixelStride,
                         items(std::span(out.luma)), items(std::span(out.chroma)));
    return true;
}

void arCameraRgb(const ArCameraImage& img, float viewU, float viewV, float rgb[3]) {
    rgb[0] = rgb[1] = rgb[2] = 0;
    if (!img.valid()) return;
    const auto c = nemi_fdg_ar_colour_at(items(std::span(img.luma)), items(std::span(img.chroma)), value(img.viewToImage), img.width, img.height, viewU, viewV);
    rgb[0] = c.x;
    rgb[1] = c.y;
    rgb[2] = c.z;
}

ArFov arFovFromProjection(const float m[16]) { return value(nemi_fdg_ar_sight(matrix(m))); }

float arDepthToWindow(float metres, float zNear, float zFar, bool zeroToOne) { return nemi_fdg_ar_window_depth(metres, zNear, zFar, zeroToOne); }

bool arDepthFromMillimetres(ArDepthImage& out, int width, int height, const std::uint16_t* mm, int rowStrideBytes) {
    if (width <= 0 || height <= 0 || !mm || rowStrideBytes < width * 2 || rowStrideBytes % 2) return false;
    out.width = width;
    out.height = height;
    out.metres.resize(std::size_t(width) * std::size_t(height));
    out.confidence.clear();
    const std::size_t row = std::size_t(rowStrideBytes) / 2;
    nemi_fdg_ar_metres({const_cast<std::uint16_t*>(mm), int64_t(row * std::size_t(height - 1) + std::size_t(width))}, width, height, int32_t(row),
                       items(std::span(out.metres)));
    return true;
}

void arDepthFilter(ArDepthImage& d, std::uint8_t minConfidence) {
    nemi_fdg_ar_sure(items(std::span(d.metres)), items(std::span(d.confidence)), minConfidence);
}

float arDepthAt(const ArDepthImage& d, float viewU, float viewV) {
    return d.valid() ? nemi_fdg_ar_far_at(items(std::span(d.metres)), value(d.viewToDepth), d.width, d.height, viewU, viewV) : 0;
}

bool arOccludes(const ArDepthImage& d, float viewU, float viewV, float sceneMetres) {
    const float real = arDepthAt(d, viewU, viewV);
    return real > 0 && real < sceneMetres;
}

} // namespace nemi::xr

// Nemi XR · ARKit backend for iOS (roadmap xr-ar, stage X8). Built only with CMake NEMI_ARKIT=ON (iOS; links
// ARKit.framework). The app's Info.plist needs NSCameraUsageDescription; keep "arkit" out of
// UIRequiredDeviceCapabilities so devices without ARKit still install (makeNativeArBackend then returns nullptr).
//
// The calls of ARKit are Fledge (engine/platform/apple/fledge/apple/ar.fdg); poses, plane outlines and light go through
// engine/xr/ArNativeMapping.h (tested on Linux). The session is polled, no delegate.
//
// GPU-TWIN: exempt — SDK glue: a handful of planes and anchors per frame, no bulk computation.
#include "engine/platform/apple/fledge/AppleMemory.h"
#include "engine/xr/ArNativeBackend.h"
#include "engine/xr/ArNativeMapping.h"

#include <cstring>

namespace nemi::xr {

struct ArNativeState {
    ~ArNativeState() { stop(); }
    void stop() {
        if (session) nemi_apple_fdg_ar_stop(session);
        session = nullptr;
        last = -1;
    }
    fl_arr_f32 numbers() { return {row, 160}; }
    fl_arr_long counters() { return {next, 2}; }

    void* session = nullptr;
    int width = 0, height = 0;    // of the game's view
    double last = -1;             // time of the last frame
    int64_t next[2] = {1, 1};     // ids of the next plane and anchor; they go on after a new start
    float row[160] = {};          // ar.fdg: a place (16), the lens (16) or extent (3), centre (3) and outline of a plane
};

namespace {
using platform::apple::Memory;

struct Poll {
    ArNativeState& sdk;
    ArFrame& out;
    double time;
    std::size_t planes = 0;
};
struct Picture {
    ArCameraImage& out;
    bool taken = false;
};

void head(void* p, int32_t tracking, int32_t quarters) {
    auto& [sdk, out, time, planes] = *static_cast<Poll*>(p);
    arClearFrame(out, time);
    out.tracking = ArTracking(tracking);   // ARTrackingState has the same order
    out.camera = arDisplayOrientedCamera(arPoseFromColumnMajor(sdk.row), quarters);
    out.camera.valid = out.tracking == ArTracking::Tracking;
    out.fov = arFovFromProjection(sdk.row + 16);   // the clip planes do not change the slopes
}
void light(void* p, float intensity, float kelvin) { static_cast<Poll*>(p)->out.light = arLightFromArKit(intensity, kelvin); }
void plane(void* p, int64_t id, int32_t kind, int32_t points) {
    auto& [sdk, out, time, planes] = *static_cast<Poll*>(p);
    const float* r = sdk.row;
    arPlaneFromNative(arNextPlane(out, planes), std::uint64_t(id), ArPlaneKind(kind), arPoseFromColumnMajor(r), r + 22, points, r[16], r[18],
                      {r[19], r[20], r[21]}, ArTracking::Tracking);
}
void anchor(void* p, int64_t id, bool tracked) {
    auto& [sdk, out, time, planes] = *static_cast<Poll*>(p);
    ArAnchorState a;
    a.id = std::uint64_t(id);
    a.pose = arPoseFromColumnMajor(sdk.row);
    a.tracking = tracked ? out.tracking : ArTracking::Limited;
    out.anchors.push_back(a);
}

bool startNativeAr(ArNativeState& sdk, const ArSessionConfig& config, std::string& error) {
    const Memory memory;
    sdk.stop();
    const bool can = nemi_apple_fdg_ar_supported();
    error = can ? "" : "ARKit world tracking is not supported";
    if (can) sdk.session = nemi_apple_fdg_ar_start(config.planesHorizontal, config.planesVertical, config.lightEstimate, config.depth);
    return can;
}
void stopNativeAr(ArNativeState& sdk) {
    const Memory memory;
    sdk.stop();
}

bool pollNativeAr(ArNativeState& sdk, double time, ArFrame& frame) {
    if (!sdk.session) return false;
    const Memory memory;
    Poll poll{sdk, frame, time};
    const double taken = nemi_apple_fdg_ar_poll(sdk.session, sdk.counters(), sdk.last, sdk.width, sdk.height, sdk.numbers(), {head, &poll}, {light, &poll},
                                                {plane, &poll}, {anchor, &poll});
    if (taken == sdk.last) return false;
    sdk.last = taken;
    frame.planes.resize(poll.planes);
    return true;
}

// View (normalized) -> camera image (normalized): the inverse of ARKit's displayTransform.
ArUvTransform fromView(const float t[6]) { return arUvTransformInverse({t[0], t[1], t[2], t[3], t[4], t[5]}); }

// The captured picture (420f: a full-range Y plane and one of CbCr pairs) of the last polled frame
bool cameraImage(ArNativeState& sdk, ArCameraImage& out) {
    float six[6];
    Picture picture{out};
    nemi_apple_fdg_ar_picture(sdk.session, sdk.width, sdk.height, {six, 6},
                              {[](void* p, void* y, void* c, int32_t w, int32_t h, int32_t yRow, int32_t cRow) {
                                   auto& to = *static_cast<Picture*>(p);
                                   const auto* colors = static_cast<const std::uint8_t*>(c);
                                   to.taken = arPackYuv420(to.out, w, h, static_cast<const std::uint8_t*>(y), yRow, colors, colors ? colors + 1 : nullptr, cRow, 2);
                               }, &picture});
    if (!picture.taken) return false;
    out.viewToImage = fromView(six);
    out.time = sdk.last;
    return true;
}

template <class T>
void copyRows(std::vector<T>& to, const void* from, int32_t w, int32_t h, int32_t row) {
    to.resize(std::size_t(w) * std::size_t(h));
    for (int r = 0; r < h; ++r) std::memcpy(to.data() + std::size_t(r) * std::size_t(w), static_cast<const char*>(from) + std::size_t(r) * std::size_t(row), std::size_t(w) * sizeof(T));
}

// LiDAR depth (metres, aligned with the captured picture, so the same map from the view) and its confidence
bool depthImage(ArNativeState& sdk, ArDepthImage& out) {
    float six[6];
    ArDepthImage d;
    nemi_apple_fdg_ar_depth(sdk.session, sdk.width, sdk.height, {six, 6},
                            {[](void* p, void* from, int32_t w, int32_t h, int32_t row) {
                                 auto& to = *static_cast<ArDepthImage*>(p);
                                 to.width = w;
                                 to.height = h;
                                 copyRows(to.metres, from, w, h, row);
                             }, &d},
                            {[](void* p, void* from, int32_t w, int32_t h, int32_t row) {
                                 auto& to = *static_cast<ArDepthImage*>(p);
                                 if (w == to.width && h == to.height) copyRows(to.confidence, from, w, h, row);
                             }, &d});
    if (!d.valid()) return false;
    d.viewToDepth = fromView(six);
    d.time = sdk.last;
    out = std::move(d);
    return true;
}

bool nativeArImages(ArNativeState& sdk, ArCameraImage* camera, ArDepthImage* depth) {
    if (!sdk.session || (!camera && !depth)) return false;
    const Memory memory;
    return (!camera || cameraImage(sdk, *camera)) && (!depth || depthImage(sdk, *depth));
}

std::uint64_t createNativeAnchor(ArNativeState& sdk, const XrPose& pose, std::uint64_t) {
    if (!sdk.session) return 0;
    const Memory memory;
    float place[16];
    arPoseToColumnMajor(pose, place);
    return std::uint64_t(nemi_apple_fdg_ar_add(sdk.session, sdk.counters(), {place, 16}));
}
void destroyNativeAnchor(ArNativeState& sdk, std::uint64_t id) {
    if (!sdk.session) return;
    const Memory memory;
    nemi_apple_fdg_ar_remove(sdk.session, int64_t(id));
}
constexpr ArNativeCalls kCalls{startNativeAr, stopNativeAr, pollNativeAr, nativeArImages, createNativeAnchor, destroyNativeAnchor};
} // namespace

std::unique_ptr<ArBackend> makeNativeArBackend(std::string* why) {
    const Memory memory;
    if (!nemi_apple_fdg_ar_supported()) {
        if (why) *why = "this device does not support ARKit world tracking";
        return nullptr;
    }
    auto source = std::make_unique<ArBackend>();
    source->native = std::make_shared<ArNativeState>();
    source->calls = &kCalls;
    source->label = "arkit";
    return source;
}

// ARKit reads the interface orientation every frame; the size gives the view's aspect for the camera background.
void nativeArSetDisplay(ArBackend& backend, int, int width, int height) {
    if (backend.native) backend.native->width = width, backend.native->height = height;
}

} // namespace nemi::xr

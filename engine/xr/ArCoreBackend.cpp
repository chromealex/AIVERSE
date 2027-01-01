// Nemi XR · ARCore backend for Android (roadmap xr-ar, stage X8). Built only with CMake NEMI_ARCORE=ON (Android), which needs
// the libarcore_sdk_c.so of the com.google.ar:core AAR. The APK also needs that AAR as a Gradle dependency and the manifest
// entries listed in docs/agents/xr.md (camera permission, com.google.ar.core "optional"), so phones without ARCore still install.
//
// The calls of ARCore are Fledge (engine/system/fledge/arcore.fdg); poses, plane outlines and light go through
// engine/xr/ArNativeMapping.h (tested on Linux). ARCore needs a GL context on the calling thread: the camera feed is bound to
// an external OES texture that belongs to the session. Vulkan games get no Android AR for now.
//
// GPU-TWIN: exempt — SDK glue: a handful of planes and anchors per frame, no bulk computation.
#include "engine/platform/android/AndroidGame.h"
#include "engine/xr/ArNativeBackend.h"
#include "engine/xr/ArNativeMapping.h"

#include <algorithm>

namespace nemi::xr {

struct ArNativeState {
    enum { kSession = 64, kStamp = 70, kNextPlane = 71, kKnown = 72, kCells = 76 };   // arcore.fdg
    ArNativeState() { row_[kStamp] = -1, row_[kNextPlane] = 1; }
    ~ArNativeState() {
        const native::Memory memory;
        stop();
    }
    void stop() {
        nemi_system_fdg_arcore_stop(row(), list(planes), list(anchors));
        anchors.clear(), ids.clear();
    }
    static fl_arr_long list(std::vector<int64_t>& v) { return {v.data(), int64_t(v.size())}; }
    fl_arr_long row() { return {row_, kCells}; }
    bool runs() const { return row_[kSession] != 0; }
    double time() const { return double(row_[kStamp]) * 1e-9; }

    int64_t row_[kCells] = {};
    std::vector<int64_t> planes;    // of each its address and id, as many as row_[kKnown] says
    std::vector<int64_t> anchors;   // addresses
    std::vector<std::uint64_t> ids; // of the anchors
    std::uint64_t nextAnchor = 1;
    float numbers[137] = {};        // a pose (7), then the lens (16) or extents (2) and outline (128)
};

namespace {
using platform::detail::androidGame;
using native::Memory;

ArTracking trackingOf(int32_t state) { return state == 0 ? ArTracking::Tracking : state == 1 ? ArTracking::Limited : ArTracking::NotTracking; }

struct Poll {
    ArNativeState& sdk;
    ArFrame& out;
    std::size_t planes = 0;
};

bool startNativeAr(ArNativeState& sdk, const ArSessionConfig& c, std::string& error) {
    const Memory memory;
    error = native::text(nemi_system_fdg_arcore_start(sdk.row(), sdk.list(sdk.planes), sdk.list(sdk.anchors), androidGame.vm, androidGame.activity,
                                                      c.planesHorizontal, c.planesVertical, c.lightEstimate, c.depth));
    sdk.anchors.clear(), sdk.ids.clear();
    return error.empty();
}
void stopNativeAr(ArNativeState& sdk) {
    const Memory memory;
    sdk.stop();
}

bool pollNativeAr(ArNativeState& sdk, double time, ArFrame& frame) {
    const Memory memory;
    const int32_t n = nemi_system_fdg_arcore_update(sdk.row());
    if (n < 0) return false;
    // Each plane may be new and say that it is a part of another new one.
    if (const std::size_t room = 2 * (std::size_t(sdk.row_[ArNativeState::kKnown]) + 2 * std::size_t(n)); sdk.planes.size() < room) sdk.planes.resize(2 * room);
    arClearFrame(frame, time);
    Poll poll{sdk, frame};
    nemi_system_fdg_arcore_read(
        sdk.row(), sdk.list(sdk.planes), sdk.list(sdk.anchors), n, {sdk.numbers, 137},
        {[](void* p, int32_t state) {
             auto& [from, out, planes] = *static_cast<Poll*>(p);
             out.tracking = trackingOf(state);
             out.camera = arPoseFromArCoreRaw(from.numbers);
             out.camera.valid = state == 0;
             out.fov = arFovFromProjection(from.numbers + 7);   // the clip planes do not change the slopes
         }, &poll},
        {[](void* p, int64_t id, int32_t kind, int32_t state, int32_t points, int64_t whole) {
             auto& [from, out, planes] = *static_cast<Poll*>(p);
             const float* r = from.numbers;
             ArPlaneState& plane = arNextPlane(out, planes);
             arPlaneFromNative(plane, std::uint64_t(id), kind == 1 ? ArPlaneKind::HorizontalDown : kind == 2 ? ArPlaneKind::Vertical : ArPlaneKind::HorizontalUp,
                                                    arPoseFromArCoreRaw(r), r + 9, points, r[7], r[8], {}, trackingOf(state));
             plane.subsumedBy = std::uint64_t(whole);
         }, &poll},
        {[](void* p, int32_t i, int32_t state) {
             auto& [from, out, planes] = *static_cast<Poll*>(p);
             ArAnchorState a;
             a.id = from.ids[std::size_t(i)];
             a.tracking = trackingOf(state);
             a.pose = arPoseFromArCoreRaw(from.numbers);
             out.anchors.push_back(a);
         }, &poll},
        {[](void* p, float brightness, float red, float green, float blue) {
             const float colour[4] = {red, green, blue, 1};
             static_cast<Poll*>(p)->out.light = arLightFromArCore(brightness, colour);
         }, &poll});
    frame.planes.resize(poll.planes);
    return true;
}

template <class Image> struct Taken {
    Image& out;
    bool ok = false;
};

// The CPU camera image of the last polled frame (YUV_420_888) and the view -> image map for the display set by nativeArSetDisplay
bool cameraImage(ArNativeState& sdk, ArCameraImage& out) {
    Taken<ArCameraImage> taken{out};
    float corners[6];
    nemi_system_fdg_arcore_picture(sdk.row(), {corners, 6},
                                   {[](void* p, void* y, void* cb, void* cr, int32_t w, int32_t h, int32_t yRow, int32_t cRow, int32_t step) {
                                        auto& to = *static_cast<Taken<ArCameraImage>*>(p);
                                        using Bytes = const std::uint8_t*;
                                        to.ok = arPackYuv420(to.out, w, h, static_cast<Bytes>(y), yRow, static_cast<Bytes>(cb), static_cast<Bytes>(cr), cRow, step);
                                    }, &taken});
    if (!taken.ok) return false;
    out.viewToImage = arUvTransformFromCorners(corners);
    out.time = sdk.time();
    return true;
}

// Depth API (X8f): DEPTH16 millimetres along the principal axis
bool depthImage(ArNativeState& sdk, ArDepthImage& out) {
    Taken<ArDepthImage> taken{out};
    float corners[6];
    nemi_system_fdg_arcore_depth(sdk.row(), {corners, 6}, {[](void* p, void* from, int32_t w, int32_t h, int32_t row) {
                                                              auto& to = *static_cast<Taken<ArDepthImage>*>(p);
                                                              to.ok = arDepthFromMillimetres(to.out, w, h, static_cast<const std::uint16_t*>(from), row);
                                                          }, &taken});
    if (!taken.ok) return false;
    out.viewToDepth = arUvTransformFromCorners(corners);
    out.time = sdk.time();
    return true;
}

bool nativeArImages(ArNativeState& sdk, ArCameraImage* camera, ArDepthImage* depth) {
    const Memory memory;
    return (camera || depth) && (!camera || cameraImage(sdk, *camera)) && (!depth || depthImage(sdk, *depth));
}

std::uint64_t createNativeAnchor(ArNativeState& sdk, const XrPose& pose, std::uint64_t plane) {
    const Memory memory;
    float raw[7];
    arPoseToArCoreRaw(pose, raw);
    const int64_t made = nemi_system_fdg_arcore_add(sdk.row(), sdk.list(sdk.planes), int64_t(plane), {raw, 7});
    if (!made) return 0;
    sdk.anchors.push_back(made);
    sdk.ids.push_back(sdk.nextAnchor);
    return sdk.nextAnchor++;
}
void destroyNativeAnchor(ArNativeState& sdk, std::uint64_t id) {
    const auto it = std::find(sdk.ids.begin(), sdk.ids.end(), id);
    if (it == sdk.ids.end()) return;
    const Memory memory;
    const auto anchor = sdk.anchors.begin() + (it - sdk.ids.begin());
    nemi_system_fdg_arcore_drop(sdk.row(), *anchor);
    sdk.anchors.erase(anchor);
    sdk.ids.erase(it);
}
constexpr ArNativeCalls kCalls{startNativeAr, stopNativeAr, pollNativeAr, nativeArImages, createNativeAnchor, destroyNativeAnchor};
} // namespace

std::unique_ptr<ArBackend> makeNativeArBackend(std::string* why) {
    const Memory memory;
    auto state = std::make_shared<ArNativeState>();
    if (const std::string no = native::text(nemi_system_fdg_arcore_find(state->row(), androidGame.vm, androidGame.activity)); !no.empty()) {
        if (why) *why = no;
        return nullptr;
    }
    auto source = std::make_unique<ArBackend>();
    source->native = std::move(state);
    source->calls = &kCalls;
    source->label = "arcore";
    return source;
}

void nativeArSetDisplay(ArBackend& backend, int rotation, int width, int height) {
    if (!backend.native) return;
    const Memory memory;
    nemi_system_fdg_arcore_display(backend.native->row(), rotation, width, height);
}

} // namespace nemi::xr

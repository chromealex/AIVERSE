// The host side of engine/fledge/webxr.fdg.
#include "engine/xr/WebXrProtocol.h"

#include "engine/xr/ArRows.h"

#include <algorithm>
#include <array>
#include <utility>

namespace nemi::xr {
namespace fl = lib::gameplay::enhanced;
using rows::fc::items;

namespace {

constexpr std::size_t kButtons = std::size_t(fl::XrButton::Count), kAxes = std::size_t(fl::XrAxis::Count), kHand = std::size_t(fl::XrHandJoint::Count);
static_assert(kButtons == 15 && kAxes == 8 && kHand == 26, "engine/fledge/webxr.fdg counts on these");
static_assert(sizeof(fl::XrJoint) == sizeof(XrKnot) && sizeof(WebXrDecoded::ScreenPointer) == sizeof(ScreenRay));

fl_arr_f32 numbers(std::span<const float> d) { return {const_cast<float*>(d.data()), int64_t(d.size())}; }

// The lists that a frame is read into; they keep their size from one frame to the next.
struct Room {
    std::vector<ArSheet> sheets;
    std::vector<ArVec2> points;
    std::array<XrPose, 5> stands;
    std::array<fl::XrJoint, 2 * kHand> joints;
    std::array<WebXrDecoded::ScreenPointer, 8> rays;
};

} // namespace

bool decodeWebXrFrame(std::span<const float> data, fl::XrFrame& xr, ArFrame* ar, WebXrDecoded* info) {
    static thread_local Room room;
    if (room.points.size() * 2 < data.size()) {
        room.points.resize(data.size() / 2 + 1);
        room.sheets.resize(data.size() / 10 + 1);
    }
    std::array<float, 2 * kButtons> buttons{};
    std::array<float, 2 * kAxes> axes{};
    const XrWebFrame f = nemi_fdg_webxr_frame(numbers(data), items(std::span(room.stands)), items(std::span(buttons)), items(std::span(axes)),
                                              items(std::span(room.joints)), items(std::span(room.rays)), items(std::span(room.sheets)), rows::numbers(room.points));
    if (!f.good) return false;
    xr = {};
    xr.time = f.time;
    xr.head = room.stands[0];
    for (std::size_t h = 0; h < 2; ++h) {
        if (f.hands >> h & 1) {
            std::copy_n(room.joints.begin() + std::ptrdiff_t(h * kHand), kHand, xr.hands[h].joints.begin());
            xr.hands[h].tracked = f.tracked >> h & 1;
        }
        if (!(f.held >> h & 1)) continue;
        fl::XrControllerSample& c = xr.controllers[h];
        c.active = true;
        c.grip = room.stands[1 + h * 2];
        c.aim = room.stands[2 + h * 2];
        std::copy_n(buttons.begin() + std::ptrdiff_t(h * kButtons), kButtons, c.buttons.begin());
        std::copy_n(axes.begin() + std::ptrdiff_t(h * kAxes), kAxes, c.axes.begin());
        c.profile = "webxr";
    }
    if (ar && f.room) {
        ArFrame a;
        a.time = f.time;
        a.camera = xr.head;
        a.tracking = ArTracking(f.seen);
        a.light = rows::light(f.light);
        a.planes.reserve(std::size_t(f.sheets));
        for (int i = 0; i < f.sheets; ++i) a.planes.push_back(rows::plane(room.sheets[std::size_t(i)], room.points.data()));
        *ar = std::move(a);
    }
    if (info) {
        info->mode = WebXrMode(f.kind);
        info->hasAr = f.room;
        info->screen.assign(room.rays.begin(), room.rays.begin() + f.rays);
    }
    return true;
}

bool webXrTangents(const float* m, float& left, float& right, float& down, float& up) {
    const ArSight s = nemi_fdg_webxr_sight({const_cast<float*>(m), 16});
    if (s.valid) {
        left = s.left;
        right = s.right;
        down = s.down;
        up = s.up;
    }
    return s.valid;
}

std::vector<WebXrView> decodeWebXrViews(std::span<const float> data) {
    std::array<WebView, 4> eyes;
    const int n = nemi_fdg_webxr_views(numbers(data), items(std::span(eyes)));
    std::vector<WebXrView> views;
    views.reserve(std::size_t(n));
    for (int i = 0; i < n; ++i) {
        const WebView& v = eyes[std::size_t(i)];
        views.push_back({v.x, v.y, v.wide, v.high, rows::pose(v.eye), v.left, v.right, v.down, v.up});
    }
    return views;
}

std::vector<std::uint64_t> takeAnchorRequests(ArBackend& source) { return std::exchange(source.requests, {}); }

void pushAnchorPose(ArBackend& source, std::uint64_t id, const XrPose& pose, ArTracking tracking) {
    if (auto it = source.anchors.find(id); it != source.anchors.end()) {
        it->second.pose = pose;
        it->second.tracking = tracking;
    }
}

} // namespace nemi::xr

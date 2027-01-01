#include "engine/xr/XrPanelView.h"
#include "engine/fledge/Call.h"

namespace nemi::xr {
namespace fc = fledge::detail;
namespace {

XrVec3 along(XrVec3 a, XrVec3 way, float far_) { return {a.x + way.x * far_, a.y + way.y * far_, a.z + way.z * far_}; }

} // namespace

render::mat4 panelWorldMatrix(const XrPanelFrame& f) {
    render::mat4 m;
    nemi_fdg_xr_panel_matrix(fc::value(f), fc::Items{&m, 16, sizeof(float)});
    return m;
}

render::mat4 laserWorldMatrix(XrVec3 start, XrVec3 end, float thickness) {
    render::mat4 m;
    nemi_fdg_xr_beam_matrix({&start.x, 3}, {&end.x, 3}, thickness, fc::Items{&m, 16, sizeof(float)});
    return m;
}

XrLaser xrLaser(const XrWorldUiDriver& driver, lib::gameplay::enhanced::XrHand hand,
                       const lib::gameplay::enhanced::XrPose& aim, std::span<const XrPanelFrame> panels,
                       float idleLength, float cursorLift) {
    XrLaser l;
    const XrUiMode mode = driver.mode(hand);
    if (mode == XrUiMode::None) {
        if (aim.valid && idleLength > 0) {
            const XrVec3 d = lib::gameplay::enhanced::xrRotate(aim.orientation, {0, 0, -1});
            l.beam = true;
            l.start = aim.position;
            l.end = along(aim.position, d, idleLength);
        }
        return l;
    }
    const XrPanelHit& hit = driver.hit(hand);
    l.panel = hit.panel;
    l.pressed = driver.pressed(hand);
    XrVec3 normal{0, 0, 1};
    for (const auto& f : panels)
        if (f.entity == hit.panel) normal = f.normal;
    l.cursor = true;
    l.cursorPoint = along(hit.point, normal, cursorLift);
    if (mode == XrUiMode::Ray && aim.valid) {
        l.beam = true;
        l.start = aim.position;
        l.end = hit.point;
    }
    return l;
}

} // namespace nemi::xr

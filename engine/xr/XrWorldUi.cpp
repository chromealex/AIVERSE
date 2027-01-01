#include "engine/xr/XrWorldUi.h"
#include "engine/fledge/Call.h"

namespace nemi::xr {
namespace fc = fledge::detail;
namespace fl = lib::gameplay::enhanced;
static_assert(sizeof(XrPanelFrame) == sizeof(PanelFrame) && sizeof(XrPanelHit) == sizeof(PanelHit));

XrPanelFrame panelFrame(Entity e, const Transform& t, const XrWorldPanel& p) {
    const auto n = [](Real v) { return float(v.toDouble()); };
    XrPanelFrame f = fc::value(nemi_fdg_xr_panel(n(t.pos.x), n(t.pos.y), n(t.pos.z), t.yaw.toDouble(), p.pitch.toDouble(),
                                                 n(p.width), n(p.height), n(p.density), p.pixelWidth, p.pixelHeight));
    f.entity = e;
    f.ray = p.ray;
    f.poke = p.poke;
    return f;
}

std::vector<XrPanelFrame> collectXrPanels(World& world) {
    std::vector<XrPanelFrame> out;
    world.each<XrWorldPanel>([&](Entity e, XrWorldPanel& p) {
        if (const auto* t = world.tryGet<Transform>(e)) out.push_back(panelFrame(e, *t, p));
    });
    return out;
}

std::optional<XrPanelHit> rayPanel(const XrPanelFrame& f, XrVec3 o, XrVec3 d, float maxDistance, bool clampToPanel) {
    PanelFrame frame = fc::value(f);
    frame.index = 0;  // a panel without an entity can be hit too
    XrPanelHit h = fc::value(nemi_fdg_xr_panel_ray(frame, o.x, o.y, o.z, d.x, d.y, d.z, maxDistance, clampToPanel));
    if (!h.panel.valid()) return std::nullopt;
    h.panel = f.entity;
    return h;
}

XrPanelHit pokePanel(const XrPanelFrame& f, XrVec3 tip) {
    return fc::value(nemi_fdg_xr_panel_poke(fc::value(f), tip.x, tip.y, tip.z));
}

namespace {

std::vector<XrUiEvent> told(std::span<const PanelEvent> events) {
    constexpr platform::EventType kKinds[] = {platform::EventType::MouseMove, platform::EventType::MouseDown, platform::EventType::MouseUp};
    std::vector<XrUiEvent> out(events.size());
    for (size_t i = 0; i < events.size(); ++i) {
        out[i].panel = {events[i].index, events[i].gen};
        out[i].event.type = kKinds[events[i].kind];
        out[i].event.x = events[i].x;
        out[i].event.y = events[i].y;
    }
    return out;
}

} // namespace

std::vector<XrUiEvent> XrWorldUiDriver::update(fl::InputFlow& input, const std::array<fl::XrPose, 2>& aims, const std::array<fl::XrPose, 2>& tips,
                                               std::span<const XrPanelFrame> panels) {
    static_assert(sizeof(Hand) == sizeof(PanelHand));
    const bool active = input.isContextActive(options_.context);
    uint8_t chosen[2];
    for (size_t h = 0; h < 2; ++h) {
        const auto* sel = input.state(options_.selectActions[h]);
        chosen[h] = sel && sel->active && active;
    }
    PanelEvent events[10];
    const int n = nemi_fdg_xr_panels(fc::items(std::span(hands_)), fc::items(std::span(aims)), fc::items(std::span(tips)), {chosen, 2},
        fc::items(panels), {options_.maxRayDistance, options_.pokeHover, options_.pokePress, options_.pokeRelease, options_.pokeBehind},
        fc::items(std::span(events)));
    const bool anyRay = hands_[0].mode == XrUiMode::Ray || hands_[1].mode == XrUiMode::Ray;
    if (anyRay && !active) input.activateContext(options_.context, options_.contextPriority);
    else if (!anyRay && active && !hands_[0].pressed && !hands_[1].pressed) input.deactivateContext(options_.context);
    return told(std::span(events, size_t(n)));
}

std::vector<XrUiEvent> XrWorldUiDriver::cancel(fl::InputFlow& input) {
    PanelEvent events[10];
    const int n = nemi_fdg_xr_panels_leave(fc::items(std::span(hands_)), fc::items(std::span(events)));
    input.deactivateContext(options_.context);
    return told(std::span(events, size_t(n)));
}

} // namespace nemi::xr

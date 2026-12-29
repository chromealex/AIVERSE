#include "engine/fledge/Call.h"
#include "engine/gameplay/TouchAccessibility.h"
#include <algorithm>
#include <bit>
namespace nemi::lib::gameplay {using namespace fledge::detail;
namespace touch {
static_assert(sizeof(Tracked) == sizeof(TouchTrack) && offsetof(Tracked, start) == offsetof(TouchTrack, since) && offsetof(Tracked, longFired) == offsetof(TouchTrack, long_done));
static_assert(sizeof(Touch) == sizeof(ScreenFinger) && offsetof(Touch, down) == offsetof(ScreenFinger, down));

TouchFrame updateTouch(const Layout& l, TouchState& s, std::span<const Touch> touches, float dt) {
    const ThreadMemory memory;
    std::vector<TouchStick> sticks;
    std::vector<TouchButton> buttons;
    for (const auto& k : l.sticks) sticks.push_back({k.centerX, k.centerY, k.radius, k.deadZone, k.areaX0, k.areaY0, k.areaX1, k.areaY1, k.floating});
    for (const auto& b : l.buttons) buttons.push_back({b.x, b.y, b.radius, b.toggle});
    if (s.marks.size() != buttons.size() * 2) s.marks.assign(buttons.size() * 2, 0);
    float times[]{l.doubleTapSeconds, l.longPressSeconds, l.swipeDistance, l.tapSlop};
    int32_t count[]{int32_t(s.touches.size())};
    s.touches.resize(s.touches.size() + touches.size());
    std::vector<TouchWay> ways(sticks.size());
    std::vector<TouchPress> presses(buttons.size());
    std::vector<TouchGesture> made(touches.size() * 2 + 2);
    const int found = nemi_fdg_touch_frame(items(std::span(sticks)), items(std::span(buttons)), items(std::span(times)), items(std::span(s.touches)), items(std::span(count)),
                                           items(std::span(s.marks)), items(std::span(s.now)), items(touches), dt, items(std::span(ways)), items(std::span(presses)), items(std::span(made)));
    s.touches.resize(size_t(count[0]));
    TouchFrame out;
    for (size_t i = 0; i < ways.size(); ++i) out.sticks.push_back({l.sticks[i].action, ways[i].x, ways[i].y, ways[i].active, ways[i].middle_x, ways[i].middle_y});
    for (size_t i = 0; i < presses.size(); ++i) out.buttons.push_back({l.buttons[i].action, presses[i].held, presses[i].pressed, presses[i].released});
    constexpr GestureKind kinds[]{GestureKind::Tap, GestureKind::DoubleTap, GestureKind::LongPress, GestureKind::Swipe, GestureKind::Pan, GestureKind::Pinch, GestureKind::Rotate};
    for (int i = 0; i < found; ++i) {
        const auto& g = made[size_t(i)];
        const auto kind = kinds[size_t(g.kind)];
        out.gestures.push_back({kind, g.x, g.y, g.dx, g.dy, kind == GestureKind::Pinch ? g.amount : 1, kind == GestureKind::Rotate ? g.amount : 0});
    }
    return out;
}
} // namespace touch
}

// A gamepad that plays like a mouse, in Fledge (pad_cursor.fdg, which says what each number is).
#pragma once
#include <array>
#include <cstdint>
#include <span>
#include <string_view>

namespace nemi::fledge::pad {

inline constexpr size_t kSlots = 17; // the buttons, then the triggers
enum Kind : int32_t { None, Click, RightClick, MiddleClick, Key, Pan, Action };
struct Rules {
    float dead = 0.2f, speed = 900, pan = 1, zoom = 1, radius = 70;
    int32_t helds = 0; // bits of the buttons that are the first of a pair
    bool flick = true, snaps = true;
};
struct Hand {
    float x = -1, y = -1, fromX = 0, fromY = 0;
    int32_t quiet = 0, triggers = 0;
    bool active = false, flicked = false, aiming = false;
};
struct Sticks {
    float lx = 0, ly = 0, rx = 0, ry = 0, lt = 0, rt = 0;
    int32_t down = 0, was = 0; // bits of the buttons
};
struct Pair {
    int32_t held = -1, button = -1, acts = 0, sends = 0;
};
enum What : int32_t { Moved, Does, PairDoes, Pressed, Released, Wheel };
struct Said {
    int32_t what = 0, which = 0;
    float x = 0, y = 0; // from where, of an action; the steps of the wheel
};
struct Way {
    float x = 0, y = 0;
    int32_t count = 0; // of `Said`
};

Kind kindOf(std::string_view what);
// `things`: places on the screen, x and y of each.
Way frame(Hand& hand, std::array<float, kSlots>& since, const Rules& rules, const Sticks& sticks, float dt, float width, float height, std::span<const float> things,
          const std::array<int32_t, kSlots>& kinds, std::span<const Pair> pairs, std::array<Said, 19>& out);

} // namespace nemi::fledge::pad

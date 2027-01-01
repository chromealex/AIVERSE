#pragma once
// The screen of a character game over actor_screen.fdg and actor_touch.fdg. apps/actor/ScreenView.h draws the marks.
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge::screen {
enum class Kind : int32_t { Rect, Frame, Disc, Ring, Triangle, Quad, Line, Clip, Unclip, Text, Join, Row, Measure };
struct Mark { // what each field is for: actor_screen.fdg
    Kind kind;
    int32_t text;
    uint32_t color, back;
    int32_t with[4];
    float x0, y0, x1, y1, x2, y2, w, z;
};
struct Hand {
    double time = 0;
    float flash = 0, barrel = 0, blind = 0;
    bool riding = false, hit = false, aim = false, scope = false, moving = false, reloading = false, smoke = false;
};
struct Circle {
    double x = 0, z = 0, radius = 0;
};
struct Zone {
    double minX = 0, minZ = 0, maxX = 0, maxZ = 0;
    Circle circle, target, bombs;
    double carrierX = 0, carrierZ = 0, x = 0, z = 0, yaw = 0;
    int32_t health = 0, slot = 0, stage = 0, phase = 0, dive = 3, seconds = 0, alive = 0, teamsIn = 0, kills = 0, place = 0, teams = 0;
    bool enabled = false, bombing = false, door = false, outside = false, finished = false;
};
struct Event {
    int32_t kind, subject, actor, value;
};
struct Panel {
    int32_t health = 0, ammo = 0, reserve = 0, tick = 0, weapon = 0, weapons = 0, armor = 0, money = 0, action = -1, round = 0, scoreA = 0, scoreB = 0, bomb = 0;
    bool race = false, touch = false, ready = false, connected = false, won = false, loading = false, reloading = false, systems = false, downed = false,
         bag = false, bombs = false;
};
struct Wall {
    double x, z;
    float turn, length;
};
struct Feel {
    double flash = 0, hit = 0, step = 0;
    uint32_t shots = 0, hits = 0, life = 0, reload = 0;
};
struct Felt {
    bool reload, step;
    uint32_t shots;
};
struct Spot { // a button on a touch screen
    int32_t name;
    float anchorX, anchorY, x, y, radius, throttle;
    bool toggle, look;
};
struct TouchPlayer {
    int32_t weapons = 0;
    float minimap = 0;
    bool drives = false, race = false, systems = false, bombs = false, melee = false, moves = false;
};

enum class With { Number, Time, Weapon, Item }; // seconds; the number of a weapon; the kind of an item
struct Text {
    std::string key; // empty: the name of a weapon alone
    std::vector<std::pair<With, std::string>> with;
};
struct Button {
    std::string action, key, digit; // `key` of what is written on it, or a digit
};
const std::vector<Text>& texts();     // of the marks
const std::vector<Button>& buttons(); // of the spots
// The marks stay until the next call of the thread.
std::span<const Mark> over(const Hand& hand, const Zone& zone, std::span<const Event> feed, std::span<const double> crates, float width, float height, float letters);
std::span<const Mark> panel(const Panel& from, std::span<const int32_t> bag);
std::span<const Wall> wall(const Circle& zone, double x, double z, double reach);
std::span<const Spot> touch(const TouchPlayer& player);
Felt feel(Feel& state, uint32_t shots, uint32_t hits, uint32_t life, uint32_t reload, bool walks, double dt);
} // namespace nemi::fledge::screen

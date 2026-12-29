// The screen of a character game: the lines of the panel, what stands over the picture, the buttons on a touch screen, the
// wall of the zone and what the player feels.
#include "engine/fledge/ActorScreen.h"
#include "tests/TestCheck.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>
using namespace nemi::fledge;

namespace {
size_t count(std::span<const screen::Mark> marks, screen::Kind kind) {
    return size_t(std::ranges::count_if(marks, [&](const auto& m) { return m.kind == kind; }));
}
bool says(std::span<const screen::Mark> marks, const char* key) {
    return std::ranges::any_of(marks, [&](const auto& m) { return m.kind >= screen::Kind::Text && screen::texts().at(size_t(m.text)).key == key; });
}

void panel() {
    screen::Panel p{.health = 80, .ammo = 0, .weapon = 1, .weapons = 3, .ready = true, .connected = true};
    auto marks = screen::panel(p, {});
    NEMI_TEST_CHECK(marks.size() == 1 + 1 + 1 + 3 + 1); // health, weapon, empty, three weapons, keys
    NEMI_TEST_CHECK(marks[0].with[0] == 80 && says(marks, "actor.empty") && !says(marks, "actor.dead") && marks[4].color != marks[3].color);
    p.touch = true;
    marks = screen::panel(p, {});
    NEMI_TEST_CHECK(marks[0].kind == screen::Kind::Measure && marks.size() == 4);
    p = {.race = true, .touch = true, .ready = true, .connected = true};
    NEMI_TEST_CHECK(screen::panel(p, {}).size() == 1);
    p = {.ready = true, .connected = true, .systems = true, .bag = true};
    const std::vector<int32_t> bag(200, 4);
    marks = screen::panel(p, bag); // more lines than the room it begins with
    NEMI_TEST_CHECK(std::ranges::count_if(marks, [](const auto& m) { return screen::texts().at(size_t(m.text)).key == "actor.item"; }) == 100);
    NEMI_TEST_CHECK(says(marks, "actor.dead") && !says(marks, "actor.round"));
}

void over() {
    screen::Hand hand;
    screen::Zone zone;
    NEMI_TEST_CHECK(screen::over(hand, zone, {}, {}, 800, 600, 13).size() == 5);
    hand.riding = true;
    NEMI_TEST_CHECK(screen::over(hand, zone, {}, {}, 800, 600, 13).empty());
    zone = {.maxX = 100, .maxZ = 100, .circle = {50, 50, 40}, .target = {60, 50, 10}, .bombs = {}, .x = 50, .z = 50, .health = 50, .slot = 2, .enabled = true, .outside = true};
    const std::vector<screen::Event> feed{{0, 2, 1, 0}, {-1, 1, 1, 0}, {1, 3, 0, 0}};
    const double crates[] = {10, 10, 20, 20};
    auto marks = screen::over(hand, zone, feed, crates, 800, 600, 13);
    NEMI_TEST_CHECK(count(marks, screen::Kind::Ring) == 2 && count(marks, screen::Kind::Rect) == 3 && count(marks, screen::Kind::Frame) == 1);
    NEMI_TEST_CHECK(count(marks, screen::Kind::Text) == 4 && says(marks, "actor.royale.feed.environment") && says(marks, "actor.royale.outside"));
    NEMI_TEST_CHECK(count(marks, screen::Kind::Clip) == 1 && count(marks, screen::Kind::Unclip) == 1);
    zone.finished = true;
    zone.place = 1;
    marks = screen::over(hand, zone, {}, {}, 800, 600, 13);
    NEMI_TEST_CHECK(says(marks, "actor.royale.winner") && marks.back().w == 2);
}

void buttons() {
    const auto names = [](const screen::TouchPlayer& p) {
        std::vector<std::string> out;
        for (const auto& s : screen::touch(p)) out.push_back(screen::buttons().at(size_t(s.name)).key);
        return out;
    };
    NEMI_TEST_CHECK((names({.weapons = 1, .drives = true}) == std::vector<std::string>{"touch.throttle", "touch.brake", "touch.handbrake", "touch.interact"}));
    NEMI_TEST_CHECK(names({.weapons = 1, .race = true}).empty() && names({.weapons = 1}).size() == 6 && names({.weapons = 9}).size() == 10);
    NEMI_TEST_CHECK(names({.weapons = 4, .systems = true, .bombs = true, .melee = true, .moves = true}).size() == 23);
}

void feelings() {
    screen::Feel s{.life = 1};
    auto felt = screen::feel(s, 7, 2, 1, 5, true, .5);
    NEMI_TEST_CHECK(felt.shots == 4 && felt.reload && felt.step && s.flash == .09 && s.hit == .18);
    felt = screen::feel(s, 7, 2, 1, 5, true, .1);
    NEMI_TEST_CHECK(!felt.shots && !felt.reload && !felt.step && s.flash == 0 && s.hit > 0);
    const auto wall = screen::wall({0, 0, 500}, 0, 490, 400);
    NEMI_TEST_CHECK(wall.size() > 60 && std::ranges::all_of(wall, [](const auto& w) { return std::abs(std::hypot(w.x, w.z) - 500) < 1e-6 && w.length < 6.1f; }));
    NEMI_TEST_CHECK(screen::wall({}, 0, 0, 400).empty());
}
} // namespace

int main() {
    panel();
    over();
    buttons();
    feelings();
    std::puts("actor screen: ok");
}

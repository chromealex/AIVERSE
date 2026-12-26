// The house of demos/sound-rooms: doors, walls and the walk change what is heard, the listener never passes a shut door.
#include "demos/sound-rooms/House.h"
#include <cmath>
#include <cstdio>
using namespace aiverse;
using namespace aiverse::roomsdemo;
static int failed = 0;
#define CHECK(x, ...) do { if (!(x)) { ++failed; std::printf("FAIL line %d: %s ", __LINE__, #x); std::printf(__VA_ARGS__); std::puts(""); } } while (0)
static float db(const House& h, int i) { return 20 * std::log10(std::max(1e-6f, h.path(i).gain)); }
int main() {
    audio::AudioEngine e;
    audio::AudioConfig cfg; cfg.openDevice = false;
    e.init(cfg);
    House h(e);
    CHECK(e.warnings().empty(), "the bank");
    const auto run = [&](double seconds) { for (int i = 0; i < int(seconds * 60); ++i) { h.update(1 / 60.); e.update(1 / 60.); } };
    run(.5);
    const float open = db(h, 0), workshop = db(h, 1);
    CHECK(open < -3 && open > -30, "radio through two doors %.1f dB", open);
    CHECK(workshop < open - 5, "the workshop is shut %.1f dB", workshop);
    h.door(0); run(.6);
    CHECK(db(h, 0) < open - 8, "door shut: %.1f to %.1f dB", open, db(h, 0));
    const float concrete = db(h, 0);
    h.walls(3); run(.6);
    CHECK(db(h, 0) > concrete + 8, "cloth lets through more: %.1f, %.1f dB", concrete, db(h, 0));
    h.walls(0); h.straight(true); run(.1);
    CHECK(db(h, 0) == 0 && !e.soundField(), "no walls");
    h.straight(false); run(.1);
    CHECK(db(h, 0) < -8, "walls again");
    // the shut door stops the walker, the open one lets it in
    h.walkTo(-3.4f, -2.4f); run(9);
    CHECK(h.z() > -.9f, "stands before the door: %.2f %.2f", h.x(), h.z());
    h.door(0); run(.6); h.walkTo(-3.4f, -2.4f); run(9);
    CHECK(std::hypot(h.x() + 3.4f, h.z() + 2.4f) < .3f && db(h, 0) > -.5f, "in the room: %.2f %.2f, %.1f dB", h.x(), h.z(), db(h, 0));
    const float room = h.field()->room().seconds;
    h.walkTo(8, -2.4f); run(14);
    CHECK(std::hypot(h.x() - 8, h.z() + 2.4f) < .3f && db(h, 2) > -.5f, "in the yard: %.2f %.2f", h.x(), h.z());
    CHECK(h.field()->room().seconds < room, "the yard is drier: %.2f, %.2f s", h.field()->room().seconds, room);
    CHECK(h.doorAt({6, 6, 0}, {0, -1, 0}) == 3 && h.doorAt({-4, 6, 3}, {0, -1, 0}) == -1, "doors under the pointer");
    if (!failed) std::puts("sound rooms demo: OK");
    return failed != 0;
}

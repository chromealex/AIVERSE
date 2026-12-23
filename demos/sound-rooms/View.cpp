// Draws the house with the engine's renderer: the ways of the sounds are the ones the mixer uses. The page has only buttons and text.
// GPU-TWIN: exempt — a list of solids for one small scene.
#include "House.h"
#include "demos/shared/ShapeView.h"

using namespace aiverse;
using namespace aiverse::roomsdemo;
namespace {
audio::AudioEngine sound;
demo::Stage stage;
demo::Meadow ground;
demo::ShapeView view;
std::unique_ptr<House> house;
enum Widget { Material, DoorToggle, Straight, WalkTo };
constexpr float kCut = 1.15f;                            // the walls are drawn low so that the rooms can be seen
const uint32_t kTint[]{0xffb35c, 0x7fd0ff, 0x65efc3};    // radio, anvil, water

demo::float3 to(const SoundPoint& p) { return {p[0], p[1], p[2]}; }

void rooms(demo::Shapes& s) {
    s.box({0, -.06f, 0}, {12.4f, .14f, 9.6f}, {0x8a6a4c, 0, 1, .35f}, 0, .02f);
    s.box({0, .012f, 0}, {11.7f, .02f, 1.5f}, {0x77544a, 0, 1, .1f}, 0, .005f);
    for (float z = -4.2f; z < 4.4f; z += .6f) s.bar({0, .0105f, z}, {12, .004f, .015f}, {0x5d4633});
    static const demo::Paint walls[]{{0xc9c4bb, 0, 1, .1f}, {0xb98753, 0, 1, .25f}, {0xbfe6ea, .04f, .38f, 1}, {0xa14d5a, 0, 1, .02f}};
    for (const auto& w : house->wallList()) {
        s.box({w.x, kCut / 2, w.z}, {w.width, kCut, w.depth}, walls[house->material()], 0, .02f);
        s.box({w.x, kCut + .02f, w.z}, {w.width + .03f, .04f, w.depth + .03f}, {0x2b333d, 0, 1, .4f}, 0, .008f);
    }
    for (const auto& d : house->doors()) {
        const float turn = (d.alongX ? 0 : demo::kPi / 2) + d.swing * 1.75f;
        const demo::Shapes::Place here(s, demo::Shapes::at({d.x - (d.alongX ? kDoorWide / 2 : 0), 0, d.z + (d.alongX ? 0 : kDoorWide / 2)}, turn));
        s.box({kDoorWide / 2, kCut / 2, 0}, {kDoorWide - .06f, kCut - .06f, .07f}, {0xe07a3f, 0, 1, .4f}, 0, .02f);
        s.ball({kDoorWide - .2f, .7f, .07f}, .05f, {0xe8d9b0, .1f, 1, 1});
    }
}
void things(demo::Shapes& s) {
    const auto& all = house->sources();
    {   // a cupboard with a radio
        const auto& r = all[0];
        const demo::Shapes::Place here(s, demo::Shapes::at({r.at[0], 0, r.at[2]}));
        s.box({0, .4f, -.1f}, {1.3f, .8f, .55f}, {0x5b3c2c, 0, 1, .4f});
        s.box({0, 1.02f, -.05f}, {.8f, .42f, .3f}, {0xb5402f, 0, 1, .7f}, 0, .06f);
        s.rod({-.2f, 1.02f, .09f}, {-.2f, 1.02f, .11f + .025f * r.beat}, .14f, {0x1d1a19, 0, 1, .2f});
        s.box({.18f, 1.08f, .105f}, {.3f, .12f, .02f}, {kTint[0], .5f + .4f * r.beat}, 0, .008f);
        s.rod({.32f, 1.2f, -.1f}, {.5f, 1.75f, -.1f}, .01f, {0xd8dde2, 0, 1, 1});
    }
    {   // an anvil on a block, a hammer that falls
        const auto& a = all[1];
        const demo::Shapes::Place here(s, demo::Shapes::at({a.at[0], 0, a.at[2]}));
        s.rod({0, 0, 0}, {0, .52f, 0}, .28f, {0x6b4a30, 0, 1, .1f});
        s.box({0, .6f, 0}, {.42f, .16f, .24f}, {0x4a525c, 0, 1, .8f}, 0, .03f);
        s.box({0, .74f, 0}, {.72f, .14f, .26f}, {0x5c6671, a.beat * .3f, 1, .9f}, 0, .03f);
        s.cone({.34f, .75f, 0}, {.66f, .78f, 0}, .08f, {0x5c6671, 0, 1, .9f});
        const float lift = .1f + .9f * (1 - a.beat) * .9f;
        s.rod({-.75f, .95f + lift * .3f, 0}, {0, .87f + lift, 0}, .025f, {0x9a7246});
        s.box({0, .87f + lift, 0}, {.14f, .16f, .26f}, {0x9aa4ae, 0, 1, .9f}, 0, .02f);
    }
    {   // a fountain in the yard
        const auto& w = all[2];
        const demo::Shapes::Place here(s, demo::Shapes::at({w.at[0], 0, w.at[2]}));
        s.rod({0, 0, 0}, {0, .3f, 0}, .85f, {0xa7a093, 0, 1, .15f});
        s.rod({0, .3f, 0}, {0, .32f, 0}, .74f, {0x3f93b5, .1f, 1, 1});
        s.rod({0, .3f, 0}, {0, .95f, 0}, .09f, {0xa7a093, 0, 1, .15f});
        for (int i = 0; i < 40; ++i) {
            const float t = std::fmod(float(stage.time) * .9f + float(i) * .137f, 1.f), a = float(i) * 2.4f, r = .62f * t;
            s.ball({r * std::cos(a), .95f + 1.5f * t - 2.2f * t * t, r * std::sin(a)}, .03f, {0xd4f3ff, .3f, .85f, 1});
        }
    }
    s.robot({house->x(), 0, house->z()}, house->yaw(), {0xe9edf2, 0, 1, .5f}, house->walking() ? house->stride() : 0, .82f);
}
// A tube along the free way, thicker when more arrives. What only comes through the walls is a row of dots.
void ways(demo::Shapes& s) {
    for (int i = 0; i < int(house->sources().size()); ++i) {
        const auto& from = house->sources()[size_t(i)];
        const auto p = house->path(i);
        const float heard = std::clamp(1 + 20 * std::log10(std::max(1e-5f, p.gain)) / 42, .06f, 1.f), dull = p.cutoff > 0 ? std::clamp(1 - p.cutoff / 5000, 0.f, 1.f) : 0;
        demo::Paint paint{kTint[i], .35f + .55f * heard, .25f + .7f * heard};
        std::vector<SoundPoint> way;
        if (house->field()) way = house->field()->way(from.at);
        const auto ear = house->ear();
        const float dx = p.from[0] - ear[0], dz = p.from[2] - ear[2], sx = from.at[0] - ear[0], sz = from.at[2] - ear[2];
        const bool wall = way.empty() || (way.size() > 2 && dx * sz - dz * sx < 1e-3f && dx * sz - dz * sx > -1e-3f);
        const auto lift = [](SoundPoint q) { return demo::float3{q[0], 1.35f, q[2]}; };
        if (wall && way.size() != 2) {
            const demo::float3 a = lift(ear), b = lift(from.at), d = b - a;
            const float length = std::sqrt(render::dot(d, d));
            for (float t = .6f; t < length; t += .34f) s.ball(a + d * (t / length), .028f + .03f * heard, paint);
        } else {
            if (way.empty()) way = {ear, from.at};
            float length = 0;
            for (size_t k = 1; k < way.size(); ++k) length += std::hypot(way[k][0] - way[k - 1][0], way[k][2] - way[k - 1][2]);
            float gone = 0;
            const float pulse = std::fmod(float(stage.time) * 5 + float(i) * 2, length + 2);
            for (size_t k = 1; k < way.size(); ++k) {
                const auto a = lift(way[k - 1]), b = lift(way[k]);
                const float part = std::hypot(b.x - a.x, b.z - a.z), at = length - pulse;
                s.rod(a, b, .014f + .034f * heard, paint);
                if (k + 1 < way.size()) s.ball(b, .02f + .036f * heard, paint);
                if (part > 0 && at >= gone && at < gone + part) s.ball(a + (b - a) * ((at - gone) / part), .05f + .07f * heard, {kTint[i], 1.f});
                gone += part;
            }
        }
        // where the ear believes the sound to be
        const float r = std::max(.01f, std::hypot(dx, dz));
        const demo::float3 head{ear[0] + dx / r * .62f, 1.95f, ear[2] + dz / r * .62f};
        s.cone(head, {head.x + dx / r * (.12f + .3f * heard), head.y, head.z + dz / r * (.12f + .3f * heard)}, .05f + .06f * heard, {kTint[i], .9f - .5f * dull});
    }
}
void report() {
#ifdef __EMSCRIPTEN__
    for (int i = 0; i < int(house->sources().size()); ++i) {
        const auto p = house->path(i);
        EM_ASM({ window.wayStatus && window.wayStatus($0, $1, $2, $3, $4); }, i, double(p.distance), 20 * std::log10(std::max(1e-5, double(p.gain))), double(p.cutoff), double(p.hidden));
    }
    int doors = 0;
    for (size_t i = 0; i < house->doors().size(); ++i) doors |= int(house->doors()[i].open) << i;
    const auto* f = house->field();
    EM_ASM({ window.houseStatus && window.houseStatus($0, $1, $2, $3, $4, $5); }, doors, house->material(), int(house->isStraight()), f ? double(f->room().seconds) : 0., double(house->x()), double(house->z()));
#endif
}
void tap(demo::float3 eye, demo::float3 d) {
    if (const int door = house->doorAt({eye.x, eye.y, eye.z}, {d.x, d.y, d.z}); door >= 0) { house->door(door); return; }
    if (d.y < -.01f) house->walkTo(eye.x - d.x * eye.y / d.y, eye.z - d.z * eye.y / d.y);
}
void init(gfx::Device& dev) {
    audio::AudioConfig cfg;
#ifndef __EMSCRIPTEN__
    cfg.openDevice = false;                              // scripted frames
#endif
    sound.init(cfg);
    house = std::make_unique<House>(sound);
    ground.hills = .8f; ground.sink = .1f;
    ground.init(dev, 22, "", .1f);
    view.init(dev, 12);
    stage.setSun(48);
    stage.shadowsAround(12, 4);
    stage.orbit = {{1.6f, .2f, .2f}, 17.5f, .32f, .92f, 6, 40, .3f, 1.45f};
    stage.tap = tap;
}
void command(int device, int widget, float value) {
    if (!stage.press(device)) return;
    if (widget == Material) house->walls(int(value));
    else if (widget == DoorToggle) house->door(int(value));
    else if (widget == Straight) house->straight(!house->isStraight());
    else if (widget == WalkTo) {
        constexpr float places[][2]{{-4.4f, 2.6f}, {-3.4f, -2.4f}, {3.4f, -2}, {4, 2.8f}, {8, -2.4f}, {4.6f, 0}};
        const auto& p = places[size_t(std::clamp(value, 0.f, 5.f))];
        house->walkTo(p[0], p[1]);
    }
}
void frame(gfx::Device&, double dt) {
    house->update(dt);
    sound.update(dt);
    ground.draw(stage, {1.f, 1.f, .95f, 1}, {0, 0, 0, 0}, {});
    demo::Shapes shapes;
    rooms(shapes); things(shapes); ways(shapes);
    view.draw(stage.renderer, shapes);
    report();
}
} // namespace
DEMO_API void cancelInput() { stage.cancelInput(); }
DEMO_API void control(int device, int widget, float value) { command(device, widget, value); }
int aiverseMain(int argc, char** argv) { return demo::run(stage, "AIVERSE · Sound in a house", {init, frame, command}, argc, argv); }

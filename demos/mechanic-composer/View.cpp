// Draws the two matches with the engine's renderer. The page has only text and buttons.
// GPU-TWIN: exempt — a list of solids for two small matches.
#include "Arena.h"
#include "demos/shared/ShapeView.h"

using namespace aiverse;
using namespace aiverse::composerdemo;
namespace {
demo::Stage stage;
demo::Meadow ground;
demo::ShapeView view;
std::unique_ptr<Arena> arena;
std::string typed;
enum Widget { Letter, Compose, Part };                 // the text comes letter by letter, then Compose
constexpr uint32_t blue = 0x4fa3ff, coral = 0xff5a48, mint = 0x65efc3, gold = 0xffc24d, dark = 0x2a323c;
constexpr float kLane = 3.6f;                          // from the middle to each field

uint32_t effectColour(const std::string& e) {
    if (e == "slow" || e == "shield") return 0x7fd4ff;
    if (e == "poison") return 0xff7a2a;
    if (e == "stun" || e == "strengthen") return gold;
    if (e == "root" || e == "regen" || e == "heal") return 0x6fe07a;
    if (e == "weaken" || e == "convert") return 0xc77bff;
    if (e == "lifesteal" || e == "damage") return coral;
    return mint;
}
void unit(demo::Shapes& s, const Body& b, float t) {
    const bool foe = b.player == 2, own = b.type != "mechanic_trial_foe" && b.type != "mechanic_trial_ally";
    const uint32_t paint = foe ? coral : own ? blue : mint;
    const float size = b.type == "wolf" ? .5f : own ? .78f : .7f, alpha = b.hidden ? .28f : 1;
    const demo::Shapes::Place here(s, demo::Shapes::at(b.at));
    if (b.type == "tower") {
        s.rod({0, 0, 0}, {0, 1.5f, 0}, .72f, {0x9c8c78, 0, 1, .15f});
        for (int i = 0; i < 6; ++i) { const float a = float(i) * demo::kPi / 3; s.box({.6f * std::cos(a), 1.62f, .6f * std::sin(a)}, {.32f, .3f, .32f}, {0x9c8c78, 0, 1, .15f}, -a); }
    } else {
        s.robot({0, .02f, 0}, b.yaw, {paint, 0, alpha, .5f}, b.stride, size);
        const demo::Shapes::Place hands(s, demo::Shapes::at({0, 0, 0}, b.yaw, size));
        if (b.type == "archer") { s.ring({.5f, .8f, .22f}, {1, 0, 0}, .36f, .03f, {0x7a4a26, 0, alpha, .4f}); s.rod({.5f, .8f, .0f}, {.5f, .8f, .62f}, .02f, {0xf3efe8, 0, alpha}); }
        else if (b.type == "knight") { s.bar({.5f, 1.1f, .24f}, {.05f, 1.0f, .12f}, {0xcfd8e2, 0, alpha, .9f}); s.bar({.5f, .66f, .24f}, {.08f, .06f, .34f}, {gold, .1f, alpha, .8f}); }
        else if (b.type == "mage") { s.rod({.5f, .1f, .2f}, {.5f, 1.6f, .2f}, .035f, {0x7a4a26, 0, alpha}); s.ball({.5f, 1.7f, .2f}, .12f, {0xc77bff, .9f, alpha}); }
    }
    const float top = b.type == "tower" ? 2.1f : size * 2.15f;
    {                                                  // health, turned to the camera
        const demo::Shapes::Place bar(s, demo::Shapes::at({0, top, 0}, stage.orbit.yaw));
        s.bar({0, 0, 0}, {.9f, .11f, .03f}, {dark, 0, 1, .1f});
        if (b.health > .01f) s.bar({-.43f * (1 - b.health), 0, .02f}, {.86f * b.health, .07f, .03f}, {foe ? coral : mint, .7f});
    }
    int k = 0;
    for (const auto& e : b.effects) {
        const uint32_t c = effectColour(e);
        if (e == "shield" || e == "protect") s.ellipsoid({0, top * .45f, 0}, {.62f, top * .56f, .62f}, {c, .25f, .30f, 1});
        else if (e == "slow") for (int i = 0; i < 5; ++i) { const float a = float(i) * 1.257f + .4f; s.crystal({.34f * std::cos(a), 0, .34f * std::sin(a)}, {.5f * std::cos(a), .34f + .08f * float(i % 3), .5f * std::sin(a)}, .09f, {c, .35f, 1, .9f}); }
        else if (e == "root") for (int i = 0; i < 3; ++i) s.ring({0, .12f + .14f * float(i), 0}, {.2f * float(i - 1), 1, .15f}, .38f - .03f * float(i), .04f, {c, .3f});
        else for (int i = 0; i < 6; ++i) {
            const float u = std::fmod(t * .8f + float(i) * .167f, 1.f), a = float(i) * 2.4f + float(k) + t;
            const float y = e == "stun" ? top - .28f : .2f + u * top * .8f;
            s.ball({.42f * std::cos(a), y, .42f * std::sin(a)}, e == "stun" ? .07f : .09f * (1 - .6f * u), {c, .9f});
        }
        ++k;
    }
}
void draw(demo::Shapes& s) {
    const float t = float(stage.time);
    for (int side = 0; side < 2; ++side) {
        const auto& m = arena->matches()[size_t(side)];
        const demo::Shapes::Place here(s, demo::Shapes::at({-1, 0, side ? kLane : -kLane}));
        s.box({1, .03f, 0}, {13, .06f, 6.6f}, {side ? 0x31504au : 0x4a4640u, 0, 1, .1f}, 0, .02f);
        for (float z : {-3.3f, 3.3f}) s.bar({1, .07f, z}, {13, .05f, .06f}, {side ? mint : 0xa79f92u, side ? .7f : .1f});
        for (float x : {-5.5f, 7.5f}) s.bar({x, .07f, 0}, {.06f, .05f, 6.6f}, {side ? mint : 0xa79f92u, side ? .7f : .1f});
        const demo::Shapes::Place up(s, demo::Shapes::at({0, .06f, -.6f}));
        for (const auto& b : m.bodies) unit(s, b, t);
        for (const auto& p : m.shots) s.ball({p.x, std::max(.9f, p.y), p.z}, .08f, {gold, .9f});
        if (m.burst >= 0) {
            const float u = m.burst / .9f, r = std::max(.1f, m.burstRadius * std::sqrt(u));
            const uint32_t c = effectColour(arena->part().effect);
            s.ring(m.burstAt + demo::float3{0, .08f, 0}, {0, 1, 0}, r, .05f * (1.2f - u), {c, .9f, 1 - .8f * u});
            if (arena->part().effect == "damage") s.ball(m.burstAt + demo::float3{0, .4f, 0}, .2f + r * .45f, {c, .9f, .5f * (1 - u)});
        }
    }
}
void report() {
#ifdef __EMSCRIPTEN__
    static std::string last;
    std::string now = arena->status().dump(-1);
    if (now != last) { last = std::move(now); EM_ASM({ window.planStatus && window.planStatus(UTF8ToString($0)); }, last.c_str()); }
    EM_ASM({ window.matchStatus && window.matchStatus($0, $1, $2); }, arena->shown(), arena->matches()[0].value, arena->matches()[1].value);
#endif
}
void init(gfx::Device& dev) {
    arena = std::make_unique<Arena>();
    ground.hills = .5f; ground.sink = .14f;
    ground.init(dev, 14, "", .2f);
    view.init(dev, 10.5f);
    stage.setSun(50);
    stage.shadowsAround(11, 3);
    stage.orbit = {{0, .4f, .4f}, 17.5f, .30f, .74f, 6, 40, .12f, 1.45f};
}
void command(int device, int widget, float value) {
    if (widget == Letter) {                            // a code point; the length is limited where the text is read
        const auto c = uint32_t(value);
        if (typed.size() > 4096) return;
        if (c < 0x80) typed += char(c);
        else if (c < 0x800) { typed += char(0xC0 | c >> 6); typed += char(0x80 | (c & 63)); }
        else { typed += char(0xE0 | (c >> 12 & 15)); typed += char(0x80 | (c >> 6 & 63)); typed += char(0x80 | (c & 63)); }
        return;
    }
    if (widget == Compose) { const std::string text = std::move(typed); typed.clear(); if (stage.press(device)) arena->compose(text); return; }
    if (widget == Part && stage.press(device)) arena->show(int(value));
}
void frame(gfx::Device&, double dt) {
    arena->update(dt);
    ground.draw(stage, {1.05f, .96f, .92f, 1}, {0, 0, 0, 0}, {});
    demo::Shapes shapes;
    draw(shapes);
    view.draw(stage.renderer, shapes);
    report();
}
} // namespace
DEMO_API void cancelInput() { stage.cancelInput(); }
DEMO_API void control(int device, int widget, float value) { command(device, widget, value); }
int aiverseMain(int argc, char** argv) { return demo::run(stage, "AIVERSE · Mechanics from words", {init, frame, command}, argc, argv); }

// Draws the two matches with the engine's renderer. The page has only text and buttons.
// GPU-TWIN: exempt — a list of solids for two small matches.
#include "Arena.h"
#include "demos/shared/ShapeView.h"

using namespace nemi;
using namespace nemi::composerdemo;
namespace {
demo::Stage stage;
demo::Meadow ground;
demo::ShapeView view;
std::unique_ptr<Arena> arena;
std::string typed;
enum Widget { Letter, Compose, Part };                 // the text comes letter by letter, then Compose

fl_str given(const std::string& text) { return {text.data(), int64_t(text.size())}; }
demo::Shapes picture() {
    std::vector<float> bodies, shots;
    std::string names;
    DemosBurst bursts[2];
    for (size_t side = 0; side < 2; ++side) {
        const auto& m = arena->matches()[side];
        for (const auto& b : m.bodies) {
            bodies.insert(bodies.end(), {b.at.x, b.at.y, b.at.z, b.yaw, b.stride, b.health, float(b.player), b.hidden ? 1.f : 0.f});
            names += b.type;
            for (const auto& e : b.effects) names += ' ' + e;
            names += '\n';
        }
        for (const auto& p : m.shots) shots.insert(shots.end(), {p.x, p.y, p.z});
        bursts[side] = {m.burstAt.x, m.burstAt.y, m.burstAt.z, m.burst, m.burstRadius};
    }
    const auto& first = arena->matches()[0];
    const std::vector<int32_t> counts{int(first.bodies.size()), int(first.shots.size())};
    const std::string effect = arena->part().effect;
    return nemi_demos_composer(float(stage.time), stage.orbit.yaw, given(names), demo::row(bodies), demo::row(shots), demo::row(counts), given(effect), bursts[0], bursts[1]);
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
    view.draw(stage.renderer, picture());
    report();
}
} // namespace
DEMO_API void cancelInput() { stage.cancelInput(); }
DEMO_API void control(int device, int widget, float value) { command(device, widget, value); }
int nemiMain(int argc, char** argv) { return demo::run(stage, "Nemi · Mechanics from words", {init, frame, command}, argc, argv); }

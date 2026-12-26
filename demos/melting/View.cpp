// Draws the bench with the engine's renderer. The page has only buttons and text.
// GPU-TWIN: exempt — a list of solids for one small scene; the matter is render::heatSurface.
#include "Bench.h"
#include "demos/shared/ShapeView.h"
#include "engine/render/HeatSurface.h"

using namespace aiverse;
using namespace aiverse::meltdemo;
namespace {
demo::Stage stage;
demo::Meadow ground;
demo::ShapeView view;
gfx::Device* device = nullptr;
std::unique_ptr<Bench> bench;
render::HeatMeshes skin;
uint32_t drawn = 0;
double since = 0;
enum Widget { Figure, UseTool, Again, Lava };

void remesh(double dt) {
    since += dt;
    if (bench->field().version() == drawn && since < .25) return;      // colours change without the shape
    if (since < .06) return;
    since = 0; drawn = bench->field().version();
    skin.update(*device, bench->field());
}
void matter() {
    const auto c = bench->corner();
    skin.draw(stage.renderer, {c[0], .02f, c[2]}, bench->which() == 3 ? .05f : .5f);
}
void tools(demo::Shapes& s) {
    const auto p = bench->at();
    const demo::float3 at{p[0], p[1], p[2]};
    const float t = float(stage.time);
    if (bench->tool() != Tool::Off) {
        const bool fire = bench->tool() == Tool::Flame;
        const demo::float3 back = render::normalize(demo::float3{.55f, .55f, 1.f}), mouth = at + back * .42f;
        s.rod(mouth, mouth + back * .5f, .045f, {fire ? 0xb5402fu : 0x2f7fb5u, 0, 1, .7f});
        s.rod(mouth + back * .5f, mouth + back * .56f, .06f, {0x20262e, 0, 1, .5f});
        s.rod(mouth - back * .06f, mouth, .055f, {0xc9ccd0, 0, 1, 1});
        for (int i = 0; i < 26; ++i) {
            const float q = std::fmod(t * 2.6f + float(i) * .1618f, 1.f), a = float(i) * 2.4f, r = .02f + .11f * q * float(i % 5) / 4;
            const demo::float3 side{std::cos(a) * r, std::sin(a) * r + (fire ? .10f * q * q : 0), std::sin(a * 1.3f) * r};
            s.ball(mouth - back * (.42f * q) + side, (fire ? .055f : .035f) * (1 - .65f * q) + .008f, {fire ? (q < .35f ? 0xfff1b8u : q < .7f ? 0xffa53cu : 0xff5a1fu) : 0xd4f3ffu, fire ? .95f : .3f, .8f - .5f * q});
        }
    }
    for (int i = 0; bench->steam() > .02f && i < 26; ++i) {
        const float q = std::fmod(t * .32f + float(i) * .381f, 1.f), a = float(i) * 2.4f + q;
        const float x = bench->which() < 0 ? -.3f : at.x, z = bench->which() < 0 ? 0 : at.z;
        s.ball({x + std::cos(a) * (.15f + .5f * q), (bench->which() < 0 ? .7f : at.y) + 1.5f * q, z + std::sin(a) * (.2f + .5f * q)}, .06f + .17f * q, {0xeef3f6, .15f, .34f * (1 - q) * std::min(1.f, bench->steam() * 4)});
    }
}
void report() {
#ifdef __EMSCRIPTEN__
    EM_ASM({ window.heatStatus && window.heatStatus($0, $1, $2, $3, $4, $5, $6, $7); }, bench->which(), int(bench->tool()), bench->solid(), bench->liquid(), bench->melted(), bench->frozen(), double(bench->hottest()) - 273.15, double(bench->steam()));
#endif
}
void tap(demo::float3 eye, demo::float3 d) {
    Point p;
    if (!bench->hit({eye.x, eye.y - .02f, eye.z}, {d.x, d.y, d.z}, p)) return;
    if (bench->tool() == Tool::Off) bench->tool(Tool::Flame);
    bench->aim({p[0] - d.x * .06f, p[1] - d.y * .06f, p[2] - d.z * .06f});
}
void init(gfx::Device& dev) {
    device = &dev;
    bench = std::make_unique<Bench>();
    ground.hills = .6f; ground.sink = .14f;
    ground.init(dev, 14, "", .15f);
    view.init(dev, 4.2f);
    stage.setSun(40);
    stage.shadowsAround(4, 3.5f);
    stage.orbit = {{0, .95f, 0}, 6.2f, .55f, .30f, 2.4f, 16, .05f, 1.35f};
    stage.tap = tap;
}
void command(int press, int widget, float value) {
    if (!stage.press(press)) return;
    if (widget == Figure) { bench->figure(int(value)); if (bench->tool() == Tool::Off) bench->tool(Tool::Flame); }
    else if (widget == UseTool) bench->tool(Tool(std::clamp(int(value), 0, int(Tool::Count) - 1)));
    else if (widget == Again) bench->which() < 0 ? bench->lava() : bench->figure(bench->which());
    else if (widget == Lava) bench->lava();
}
void frame(gfx::Device&, double dt) {
    bench->update(dt);
    remesh(dt);
    ground.draw(stage, {1.02f, 1.f, .92f, 1}, {0, 0, 0, 0}, {});
    demo::Shapes shapes;
    tools(shapes);
    view.draw(stage.renderer, shapes);
    matter();
    report();
}
} // namespace
DEMO_API void cancelInput() { stage.cancelInput(); }
DEMO_API void control(int press, int widget, float value) { command(press, widget, value); }
int aiverseMain(int argc, char** argv) { return demo::run(stage, "AIVERSE · Melting and freezing", {init, frame, command}, argc, argv); }

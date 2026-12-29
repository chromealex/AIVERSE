// Draws the bench with the engine's renderer. The page has only buttons and text.
// GPU-TWIN: exempt — a list of solids for one small scene; the matter is render::heatSurface.
#include "Bench.h"
#include "demos/shared/ShapeView.h"
#include "engine/render/HeatSurface.h"

using namespace nemi;
using namespace nemi::meltdemo;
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
    const auto at = bench->at();
    view.draw(stage.renderer, nemi_demos_melting(float(stage.time), int(bench->tool()), at[0], at[1], at[2], bench->which() < 0, bench->steam()));
    matter();
    report();
}
} // namespace
DEMO_API void cancelInput() { stage.cancelInput(); }
DEMO_API void control(int press, int widget, float value) { command(press, widget, value); }
int nemiMain(int argc, char** argv) { return demo::run(stage, "Nemi · Melting and freezing", {init, frame, command}, argc, argv); }

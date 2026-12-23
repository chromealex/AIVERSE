// Draws the three vases with the engine's renderer. The page has only buttons and text.
// GPU-TWIN: exempt — a list of solids for one small scene; the decoder is the material shader (engine/render/neural).
#include "Exhibits.h"
#include "demos/shared/ShapeView.h"

using namespace aiverse;
using namespace aiverse::neuraldemo;
namespace {
demo::Stage stage;
demo::Meadow ground;
demo::ShapeView view;
Exhibits exhibits;
std::vector<render::Material> looks[kSurfaces][kVariants];
int surface = 0, nearTo = -1;
bool still = false;
float turn = 0, light = .35f;
enum Widget { Surface, Look, Light, Turn };
constexpr float kGap = 1.75f, kPlinth = .55f;
constexpr uint32_t kBand[]{0xe8e2d6, 0x6ee7c0, 0xffb35c};   // the colours the page gives the three columns
demo::float3 place(int i) { return {float(i - 1) * kGap, 0, 0}; }

void look(int i) {
    nearTo = i;
    stage.orbit.target = i < 0 ? demo::float3{0, 1.12f, 0} : place(i) + demo::float3{0, kPlinth + .82f, 0};
    stage.orbit.distance = i < 0 ? 7.2f : 2.1f;
}
void report() {
#ifdef __EMSCRIPTEN__
    EM_ASM({ window.surfaceStatus && window.surfaceStatus($0, $1, $2, JSON.parse(UTF8ToString($3)), JSON.parse(UTF8ToString($4))); }, surface, nearTo, still,
           exhibits.comparisons[surface][0].dump(-1).c_str(), exhibits.comparisons[surface][1].dump(-1).c_str());
#endif
}
void init(gfx::Device& dev) {
#ifdef __EMSCRIPTEN__
    const char* folder = "/content/";
#else
    const char* folder = std::getenv("AIVERSE_DEMO_CONTENT") ? std::getenv("AIVERSE_DEMO_CONTENT") : "demos/neural-materials/content/";
#endif
    exhibits = build(folder);
    demo::require(render::uploadModel(dev, *exhibits.model), "Vase upload failed");
    for (int s = 0; s < kSurfaces; ++s) for (int v = 0; v < kVariants; ++v) looks[s][v] = dressed(exhibits, s, v);
    ground.hills = .6f; ground.sink = .14f;
    ground.init(dev, 14, "", .15f);
    view.init(dev, 4.2f);
    stage.shadowsAround(4, 3);
    stage.orbit = {{0, 1.12f, 0}, 7.2f, .0f, .20f, 1.2f, 16, .03f, 1.35f};
}
void command(int press, int widget, float value) {
    if (widget == Light) light = std::clamp(value, 0.f, 1.f);
    else if (!stage.press(press)) return;
    if (widget == Surface) surface = std::clamp(int(value), 0, kSurfaces - 1);
    else if (widget == Look) look(std::clamp(int(value), -1, kVariants - 1));
    else if (widget == Turn) still = !still;
    report();
}
void frame(gfx::Device&, double dt) {
    static bool told = false;
    if (!told) { told = true; report(); }
    if (!still) turn += float(dt) * .35f;
    stage.setSun(34);
    const float a = (light - .5f) * 2.6f;              // the light goes around: relief shows in moving shine
    stage.renderer.lighting.sunDir = render::normalize(demo::float3{std::sin(a), .62f, std::cos(a)});
    ground.draw(stage, {1.02f, 1.f, .92f, 1}, {0, 0, 0, 0}, {});
    demo::Shapes shapes;
    for (int i = 0; i < kVariants; ++i) {
        const auto at = place(i);
        shapes.box(at + demo::float3{0, kPlinth / 2, 0}, {.98f, kPlinth, .98f}, {0x6b665f, 0, 1, .3f});
        shapes.box(at + demo::float3{0, kPlinth - .06f, 0}, {1.0f, .05f, 1.0f}, {kBand[i], .25f}, 0, .02f);
        render::ModelDraw d;
        d.model = exhibits.model.get(); d.materials = &looks[surface][i];
        d.world = render::mat4::translate(at + demo::float3{0, kPlinth, 0}) * render::mat4::rotateY(turn);
        stage.renderer.drawModel(d);
    }
    view.draw(stage.renderer, shapes);
}
} // namespace
DEMO_API void cancelInput() { stage.cancelInput(); }
DEMO_API void control(int press, int widget, float value) { command(press, widget, value); }
int aiverseMain(int argc, char** argv) { return demo::run(stage, "AIVERSE · Neural materials", {init, frame, command}, argc, argv); }

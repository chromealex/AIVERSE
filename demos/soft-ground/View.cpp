// Draws the beds with the engine's renderer. The page has only buttons and text.
// GPU-TWIN: exempt — a list of solids for one small scene; the ground is render::GroundMeshes.
#include "Beds.h"
#include "demos/shared/ShapeView.h"
#include "engine/render/GroundSurface.h"

using namespace aiverse;
using namespace aiverse::tracksdemo;
namespace {
demo::Stage stage;
demo::Meadow meadow;
demo::ShapeView view;
gfx::Device* device = nullptr;
std::unique_ptr<Beds> beds;
std::array<render::GroundMeshes, 4> land;
std::vector<render::Mesh> skins;
int what = 0;                                                  // 0 stone .. 4 clay
enum Widget { Walk, Roll, What, Smooth };

void things(demo::Shapes& s) {
    const demo::Paint wood{0x8a6238, 0, 1, .15f};
    for (int i = 0; i <= 4; ++i) s.box({(float(i) - 2) * (kWide + kGap), kSoft / 2 + .03f, 0}, {kGap, kSoft + .06f, kDeep + 2 * kGap}, wood);
    for (const float side : {-1.f, 1.f}) s.box({0, kSoft / 2 + .02f, side * (kDeep / 2 + kGap / 2)}, {4 * (kWide + kGap), kSoft + .04f, kGap}, wood);
    for (const auto& p : beds->stones()) s.ball({p.at[0], p.at[1], p.at[2]}, Beds::kStone, {0x7d8288, 0, 1, .3f});
    const float x = beds->way(), z = beds->lane();
    if (beds->crossing() == Beds::Crossing::Walker) s.robot({x, beds->carriedAt(), z}, 1.5708f, {0xe08a2e, 0, 1, .4f}, x * 5, 1.1f);
    if (beds->crossing() == Beds::Crossing::Wheel) {
        const float y = beds->carriedAt() + Beds::kTyre;
        s.rod({x, y, z - .12f}, {x, y, z + .12f}, Beds::kTyre, {0x2a2d31, 0, 1, .25f});
        s.rod({x, y, z - .125f}, {x, y, z + .125f}, Beds::kTyre * .6f, {0xc3c8cd, 0, 1, .8f});
        for (int k = 0; k < 5; ++k) {
            const float a = float(k) * 1.2566f - x / Beds::kTyre;
            s.ball({x + std::cos(a) * .16f, y + std::sin(a) * .16f, z + .125f}, .035f, {0x4a4f55, 0, 1, .6f});
        }
    }
}
void soft() {
    for (int i = 0; i < 4; ++i) {
        const auto c = Beds::corner(i);
        land[size_t(i)].update(*device, beds->field(i), 3);
        land[size_t(i)].draw(stage.renderer, {c[0], c[1], c[2]});
    }
    for (size_t i = beds->blocks().size(); i < skins.size(); ++i) render::dropMesh(*device, skins[i]);
    skins.resize(beds->blocks().size());
    for (size_t i = 0; i < skins.size(); ++i) {
        const auto& b = beds->blocks()[i];
        const auto c = Beds::corner(b.bed);
        render::MeshBuilder m;
        render::softBodySurface(b.body, m);
        render::dropMesh(*device, skins[i]);
        skins[i] = m.upload(*device);
        const bool jelly = b.body.config().material == "jelly";
        stage.renderer.drawMesh(skins[i], render::mat4::translate({c[0], c[1], c[2]}), {1, 1, 1, jelly ? .82f : 1.f}, jelly ? uint32_t(render::kDrawFadeDepth) : 0, jelly ? .9f : .2f);
    }
}
void report() {
#ifdef __EMSCRIPTEN__
    EM_ASM({ window.groundStatus && window.groundStatus($0, $1, [$2, $3, $4, $5], $6, $7, $8); }, int(beds->crossing()), what, double(beds->deepest(0)), double(beds->deepest(1)), double(beds->deepest(2)), double(beds->deepest(3)),
           beds->prints(), int(beds->stones().size()), int(beds->blocks().size()));
#endif
}
void tap(demo::float3 eye, demo::float3 d) {
    Point p;
    if (!beds->hit({eye.x, eye.y, eye.z}, {d.x, d.y, d.z}, p)) return;
    if (beds->crossing() == Beds::Crossing::None) beds->lane(std::clamp(p[2], -kDeep / 2 + .3f, kDeep / 2 - .3f));
    beds->drop(Drop(what), p[0], p[2]);
}
void init(gfx::Device& dev) {
    device = &dev;
    beds = std::make_unique<Beds>();
    beds->walk();
    meadow.hills = .7f; meadow.sink = .14f;
    meadow.init(dev, 18, "", .15f);
    view.init(dev, 7);
    stage.setSun(24);                                          // low light shows the tracks
    stage.shadowsAround(6, 3);
    stage.orbit = {{.35f, .2f, .2f}, 10.4f, .32f, .62f, 3, 20, .12f, 1.45f};
    stage.tap = tap;
}
void command(int press, int widget, float value) {
    if (!stage.press(press)) return;
    if (widget == Walk) { beds->lane(value); beds->walk(); }
    else if (widget == Roll) { beds->lane(value); beds->wheel(); }
    else if (widget == What) { what = std::clamp(int(value), 0, int(Drop::Count) - 1); beds->drop(Drop(what), Beds::corner((beds->blocks().size() + beds->stones().size()) & 3)[0] + 1, .1f); }
    else if (widget == Smooth) beds->smooth();
}
void frame(gfx::Device&, double dt) {
    beds->update(dt);
    meadow.draw(stage, {1.02f, 1.f, .92f, 1}, {0, 0, 0, 0}, {});
    demo::Shapes shapes;
    things(shapes);
    view.draw(stage.renderer, shapes);
    soft();
    report();
}
} // namespace
DEMO_API void cancelInput() { stage.cancelInput(); }
DEMO_API void control(int press, int widget, float value) { command(press, widget, value); }
int aiverseMain(int argc, char** argv) { return demo::run(stage, "AIVERSE · Tracks in soft ground", {init, frame, command}, argc, argv); }

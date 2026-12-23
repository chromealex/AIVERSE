// Draws the town with the engine's renderer. The page has only buttons and text.
// GPU-TWIN: exempt — a list of solids for one small scene.
#include "Town.h"
#include "demos/shared/ShapeView.h"

using namespace aiverse;
using namespace aiverse::town;
namespace {
demo::Stage stage;
demo::Meadow meadow;
demo::ShapeView view;
std::unique_ptr<Town> town;
constexpr uint32_t kColour[kServers]{0x3d8fe0, 0xe8862e, 0x35b36b, 0xc45ad0}, kOff = 0x6b7076;
enum Widget { Stop, Call };

demo::Paint paint(int server, float glow = 0) { return {town->up(server) ? kColour[server] : kOff, town->up(server) ? glow : 0, 1, .35f}; }

void square(demo::Shapes& s) {
    constexpr float half = kReach * kRegion;
    s.box({0, -.12f, 0}, {half * 2 + 1.2f, .2f, half * 2 + 1.2f}, {0x55534e, 0, 1, .15f});
    for (int x = -kReach; x < kReach; ++x) for (int z = -kReach; z < kReach; ++z) {
        const int o = town->ownerOf(x, z);
        const float cx = (float(x) + .5f) * kRegion, cz = (float(z) + .5f) * kRegion;
        const uint32_t c = town->up(o) ? kColour[o] : kOff;
        const auto mix = [&](int shift) { return uint32_t(float(c >> shift & 255) * .42f + 150 * .58f) << shift; };
        s.box({cx, 0, cz}, {kRegion - .12f, .1f, kRegion - .12f}, {mix(16) | mix(8) | mix(0), 0, 1, .2f});
        // A light strip where one server ends and the next begins.
        for (const auto &[dx, dz] : {std::pair{1, 0}, std::pair{0, 1}}) {
            if (x + dx >= kReach || z + dz >= kReach || town->ownerOf(x + dx, z + dz) == o) continue;
            const float w = float(kRegion) / 2;
            s.box({cx + float(dx) * w, .06f, cz + float(dz) * w}, {dx ? .22f : kRegion, .08f, dz ? .22f : kRegion}, {0xfff1c8, .8f});
        }
    }
}
// A server stands at each corner; its lamps go out with it.
void servers(demo::Shapes& s) {
    for (int i = 0; i < kServers; ++i) {
        const float side = kReach * kRegion + 2.2f, x = i % 2 ? side : -side, z = i / 2 ? side : -side;
        s.box({x, 2.6f, z}, {2.4f, 5.2f, 2.4f}, {0x2b3038, 0, 1, .5f}, 0, .15f);
        for (int k = 0; k < 6; ++k) {
            const bool lit = town->up(i) && (int(town->tick()) / 3 + k * 5 + i) % 7 != 0;
            for (const float d : {-1.f, 1.f}) {
                s.box({x, .8f + float(k) * .75f, z + d * 1.21f}, {1.8f, .34f, .06f}, {lit ? kColour[i] : 0x3a3f46, lit ? .9f : 0, 1, .4f});
                s.box({x + d * 1.21f, .8f + float(k) * .75f, z}, {.06f, .34f, 1.8f}, {lit ? kColour[i] : 0x3a3f46, lit ? .9f : 0, 1, .4f});
            }
        }
        s.box({x, 5.35f, z}, {2.6f, .3f, 2.6f}, paint(i, .25f), 0, .1f);
    }
}
void people(demo::Shapes& s) {
    const float t = town->between();
    for (const auto& [id, p] : town->people()) {
        const auto at = [&](int k) { return p.before[size_t(k)] + (p.now[size_t(k)] - p.before[size_t(k)]) * t; };
        const demo::Shapes::Place here(s, demo::Shapes::at({at(0), .05f, at(2)}, p.yaw, p.young ? .8f : 1.15f));
        const auto coat = paint(p.owner);
        const demo::Paint dark{0x2c2f36, 0, 1, .3f}, skin{0xe9bd97, 0, 1, .3f};
        const float swing = std::sin(p.step) * .16f;
        s.rod({-.12f, .62f, 0}, {-.12f, .04f, swing}, .085f, dark);
        s.rod({.12f, .62f, 0}, {.12f, .04f, -swing}, .085f, dark);
        s.cone({0, .52f, 0}, {0, 1.62f, 0}, .36f, coat);
        s.ball({0, 1.5f, .02f}, .2f, skin);
    }
}
void tap(demo::float3 eye, demo::float3 d) {
    if (d.y > -.01f) return;
    const float k = eye.y / -d.y, x = eye.x + d.x * k, z = eye.z + d.z * k;
    const float side = kReach * kRegion + 2.2f;
    for (int i = 0; i < kServers; ++i) if (std::hypot(x - (i % 2 ? side : -side), z - (i / 2 ? side : -side)) < 2.2f) return town->stop(i);
    if (std::max(std::abs(x), std::abs(z)) < kReach * kRegion + 1) town->call(x, z);
}
void report() {
#ifdef __EMSCRIPTEN__
    EM_ASM({ window.townStatus && window.townStatus($0, $1, $2, $3, [$4, $5, $6, $7], [$8, $9, $10, $11], $12, $13); }, double(town->tick()), int(town->same()), town->crossings(), town->coins(),
           town->peopleOf(0), town->peopleOf(1), town->peopleOf(2), town->peopleOf(3), town->starts(0), town->starts(1), town->starts(2), town->starts(3),
           int(town->up(0)) | int(town->up(1)) << 1 | int(town->up(2)) << 2 | int(town->up(3)) << 3, int(town->people().size()));
#endif
}
void init(gfx::Device& dev) {
    town = std::make_unique<Town>();
    meadow.hills = 1; meadow.sink = .25f;
    meadow.init(dev, 34, "", .1f);
    view.init(dev, 7);
    stage.setSun(42);
    stage.shadowsAround(34, 7);
    stage.orbit = {{0, 0, 1}, 58, .62f, .72f, 14, 110, .2f, 1.45f};
    stage.tap = tap;
}
void command(int press, int widget, float value) {
    if (!stage.press(press)) return;
    if (widget == Stop) town->stop(int(value));
    else if (widget == Call) { const int k = int(value) & 3; town->call(k & 1 ? 14.f : -14.f, k & 2 ? 14.f : -14.f); }
}
void frame(gfx::Device&, double dt) {
    town->update(dt);
    meadow.draw(stage, {1, 1, 1, 1}, {0, 0, 0, 0}, {});
    demo::Shapes shapes;
    square(shapes); servers(shapes); people(shapes);
    view.draw(stage.renderer, shapes);
    report();
}
} // namespace
DEMO_API void cancelInput() { stage.cancelInput(); }
DEMO_API void control(int press, int widget, float value) { command(press, widget, value); }
int aiverseMain(int argc, char** argv) { return demo::run(stage, "AIVERSE · One world, four servers", {init, frame, command}, argc, argv); }

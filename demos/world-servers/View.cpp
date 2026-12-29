// Draws the town with the engine's renderer. The page has only buttons and text.
// GPU-TWIN: exempt — a list of solids for one small scene.
#include "Town.h"
#include "demos/shared/ShapeView.h"

using namespace nemi;
using namespace nemi::town;
namespace {
demo::Stage stage;
demo::Meadow meadow;
demo::ShapeView view;
std::unique_ptr<Town> town;
enum Widget { Stop, Call };

demo::Shapes picture() {
    std::vector<int32_t> owners, up;
    for (int x = -kReach; x < kReach; ++x) for (int z = -kReach; z < kReach; ++z) owners.push_back(town->ownerOf(x, z));
    for (int i = 0; i < kServers; ++i) up.push_back(town->up(i));
    std::vector<float> people;
    const float t = town->between();
    for (const auto& [id, p] : town->people()) {
        const auto at = [&](size_t k) { return p.before[k] + (p.now[k] - p.before[k]) * t; };
        people.insert(people.end(), {at(0), at(2), p.yaw, p.step, float(p.owner), p.young ? .8f : 1.15f});
    }
    return nemi_demos_town(demo::row(owners), demo::row(up), int(town->tick()), demo::row(people));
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
    view.draw(stage.renderer, picture());
    report();
}
} // namespace
DEMO_API void cancelInput() { stage.cancelInput(); }
DEMO_API void control(int press, int widget, float value) { command(press, widget, value); }
int nemiMain(int argc, char** argv) { return demo::run(stage, "Nemi · One world, four servers", {init, frame, command}, argc, argv); }

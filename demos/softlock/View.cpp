// Draws the vault with the engine's renderer. The page has only buttons and text.
// GPU-TWIN: exempt — a list of solids for one small scene.
#include "Vault.h"
#include "demos/shared/ShapeView.h"

using namespace nemi;
using namespace nemi::softlockdemo;
namespace {
demo::Stage stage;
demo::Meadow ground;
demo::ShapeView view;
std::unique_ptr<Vault> vault;
float grille = 0, gate = 1, treasure = 0, key = 1, pull = 0, red = 0; // 0..1, follow the game smoothly
enum Widget { FixLever, FixKey, FixGrille, Walk, Reset, EditCell };

constexpr float kWall = .95f;

void ease(float& v, float to, double dt, float speed) { v += (to - v) * std::min(1.f, float(dt) * speed); }

demo::Shapes picture() {
    std::vector<int32_t> walls, trapped;
    std::vector<float> trail;
    for (int z = 0; z < kHeight; ++z) for (int x = 0; x < kWidth; ++x) walls.push_back(vault->wall({x, z}));
    for (Cell c : vault->trapped()) trapped.insert(trapped.end(), {c.x, c.z});
    for (Spot p : vault->trail()) trail.insert(trail.end(), {p.x, p.z});
    DemosVault now{};
    now.grille = grille; now.gate = gate; now.treasure = treasure; now.key = key; now.pull = pull; now.red = red;
    now.hero_x = vault->hero().x; now.hero_z = vault->hero().z; now.heading = vault->heading();
    now.key_x = vault->key().x; now.key_z = vault->key().z;
    now.has_key = vault->hasKey(); now.lever = vault->fixed(Lever); now.finished = vault->finished(); now.walking = vault->walking();
    return nemi_demos_softlock(float(stage.time), now, demo::row(walls), demo::row(trapped), demo::row(trail));
}
void report() {
#ifdef __EMSCRIPTEN__
    std::string steps;
    for (const auto& s : vault->steps()) steps += (steps.empty() ? "" : " ") + s;
    int fixes = 0;
    for (int f = 0; f < kFixes; ++f) fixes |= vault->fixed(Fix(f)) << f;
    EM_ASM({ window.vaultStatus && window.vaultStatus(UTF8ToString($0), UTF8ToString($1), $2, $3, $4, $5, $6); }, vault->status().c_str(), steps.c_str(),
        int(vault->report().getInt("states")), int(vault->trapped().size()), fixes, int(vault->walking()), int(vault->finished()));
#endif
}
// The cell under a click: the top of a wall first, then the floor.
void tap(demo::float3 from, demo::float3 d) {
    if (d.y > -.01f) return;
    for (float level : {kWall, 0.f}) {
        const float t = (level - from.y) / d.y;
        const Cell c{int(std::floor(from.x + d.x * t + kWidth * .5f)), int(std::floor(from.z + d.z * t + kHeight * .5f))};
        if (c.x < 0 || c.z < 0 || c.x >= kWidth || c.z >= kHeight) continue;
        if (level > 0 && !vault->wall(c)) continue;
        vault->edit(c);
        return;
    }
}
void init(gfx::Device& dev) {
    vault = std::make_unique<Vault>();
    ground.hills = .5f; ground.sink = .14f;
    ground.init(dev, 14, "", .2f);
    view.init(dev, 11.4f);
    stage.setSun(47);
    stage.shadowsAround(12, 3);
    stage.orbit = {{0, .3f, .2f}, 21, .22f, .86f, 6, 45, .12f, 1.45f};
    stage.tap = tap;
}
void command(int device, int widget, float value) {
    if (widget == EditCell) { vault->edit({int(value) % kWidth, int(value) / kWidth}); return; }   // scripted frames
    if (!stage.press(device)) return;
    if (widget >= FixLever && widget <= FixGrille) vault->fix(Fix(widget), !vault->fixed(Fix(widget)));
    else if (widget == Walk) vault->walk();
    else if (widget == Reset) vault->reset();
}
void frame(gfx::Device&, double dt) {
    vault->update(dt);
    ease(grille, vault->door(kGrille) ? 1.f : 0.f, dt, 12);
    ease(gate, vault->door(kVaultDoor) ? 1.f : 0.f, dt, 4);
    ease(treasure, vault->finished() ? 1.f : 0.f, dt, 4);
    ease(key, vault->hasKey() ? 0.f : 1.f, dt, 6);
    ease(pull, vault->leverPulled() ? 1.f : 0.f, dt, 8);
    ease(red, vault->status() == "stuck" ? 1.f : 0.f, dt, 5);
    ground.draw(stage, {1.05f, .96f, .92f, 1}, {0, 0, 0, 0}, {});
    view.draw(stage.renderer, picture());
    report();
}
} // namespace
DEMO_API void cancelInput() { stage.cancelInput(); }
DEMO_API void control(int device, int widget, float value) { command(device, widget, value); }
int nemiMain(int argc, char** argv) { return demo::run(stage, "Nemi · Softlock check", {init, frame, command}, argc, argv); }

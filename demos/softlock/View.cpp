// Draws the vault with the engine's renderer. The page has only buttons and text.
// GPU-TWIN: exempt — a list of solids for one small scene.
#include "Vault.h"
#include "demos/shared/ShapeView.h"

using namespace aiverse;
using namespace aiverse::softlockdemo;
namespace {
demo::Stage stage;
demo::Meadow ground;
demo::ShapeView view;
std::unique_ptr<Vault> vault;
float grille = 0, gate = 1, treasure = 0, key = 1, pull = 0, red = 0; // 0..1, follow the game smoothly
enum Widget { FixLever, FixKey, FixGrille, Walk, Reset, EditCell };

constexpr demo::float3 at(Cell c, float y = 0) { return {float(c.x) - kWidth * .5f + .5f, y, float(c.z) - kHeight * .5f + .5f}; }
constexpr demo::float3 at(Spot p, float y = 0) { return {p.x - kWidth * .5f, y, p.z - kHeight * .5f}; }
constexpr uint32_t mint = 0x65efc3, gold = 0xffc24d, steel = 0x8d9aa8, dark = 0x2a323c, coral = 0xff5a48, stone = 0xb7a58c;
constexpr float kWall = .95f;

void ease(float& v, float to, double dt, float speed) { v += (to - v) * std::min(1.f, float(dt) * speed); }

void bars(demo::Shapes& s, Cell c, float shut) {   // a gate of steel bars that comes down from its frame
    const auto p = at(c);
    for (float side : {-1.f, 1.f}) s.box({p.x, .72f, p.z + side * .47f}, {.26f, 1.44f, .12f}, {dark, 0, 1, .6f});
    s.box({p.x, 1.46f, p.z}, {.30f, .16f, 1.06f}, {dark, 0, 1, .6f});
    const float up = (1 - shut) * 1.16f;
    for (int i = -2; i <= 2; ++i) if (shut > .02f) s.rod({p.x, up + .02f, p.z + float(i) * .17f}, {p.x, 1.38f, p.z + float(i) * .17f}, .035f, {steel, 0, 1, .8f});
    s.ball({p.x, 1.62f, p.z}, .09f, {shut > .5f ? coral : mint, .9f});
}
void draw(demo::Shapes& s) {
    const auto trapped = vault->trapped();
    for (int z = 0; z < kHeight; ++z) for (int x = 0; x < kWidth; ++x) {
        const Cell c{x, z};
        if (!vault->wall(c)) continue;
        const bool edge = !x || !z || x == kWidth - 1 || z == kHeight - 1;
        const float h = kWall + .06f * float((x * 7 + z * 13) % 5) * .5f;
        s.box(at(c, h / 2), {.98f, h, .98f}, {edge ? 0x9c8c78u : stone, 0, 1, .15f}, 0, .06f);
    }
    if (red > .02f) for (Cell c : trapped) s.bar(at(c, .035f), {.94f, .03f, .94f}, {coral, .25f + .3f * red, 1});
    // what each place does
    const auto plate = [&](Cell c, uint32_t rgb, float glow) { s.rod(at(c, .02f), at(c, .07f), .40f, {dark, 0, 1, .5f}); s.rod(at(c, .07f), at(c, .09f), .32f, {rgb, glow}); };
    plate(kTrap, coral, .5f);
    plate(kAltar, vault->hasKey() ? mint : gold, .5f);
    bars(s, kGrille, grille);
    bars(s, kVaultDoor, gate);
    if (key > .03f) {                              // the key
        const auto p = at(vault->key());
        const float y = .55f + .06f * std::sin(float(stage.time) * 2), a = float(stage.time) * 1.2f, k = key;
        const demo::Shapes::Place here(s, demo::Shapes::at({p.x, y, p.z}, a, k));
        s.ring({0, .22f, 0}, {0, 0, 1}, .13f, .04f, {gold, .45f, 1, .9f});
        s.rod({0, .10f, 0}, {0, -.26f, 0}, .035f, {gold, .45f, 1, .9f});
        for (float d : {-.12f, -.22f}) s.box({.07f, d, 0}, {.13f, .05f, .05f}, {gold, .45f, 1, .9f}, 0, .01f);
    }
    s.ring(at(vault->key(), .05f), {0, 1, 0}, .34f, .02f, {gold, .6f});
    if (vault->fixed(Lever)) {
        const auto p = at(kLever);
        s.box({p.x, .14f, p.z - .2f}, {.46f, .28f, .34f}, {dark, 0, 1, .6f});
        const float a = -.6f + 1.2f * pull;
        const demo::float3 tip{p.x + .5f * std::sin(a), .28f + .5f * std::cos(a), p.z - .2f};
        s.rod({p.x, .26f, p.z - .2f}, tip, .04f, {steel, 0, 1, .8f});
        s.ball(tip, .09f, {mint, .7f});
    }
    {                                              // the treasure
        const auto p = at(Cell{17, 4});
        s.box({p.x + .1f, .2f, p.z}, {.5f, .4f, .74f}, {0x7a4a26, 0, 1, .4f});
        const demo::Shapes::Place lid(s, render::mat4::translate({p.x + .35f, .4f, p.z}) * render::mat4::rotateZ(-1.3f * treasure));
        s.box({-.25f, .08f, 0}, {.52f, .16f, .76f}, {0x8f5a30, 0, 1, .4f});
        s.box({-.50f, .02f, 0}, {.05f, .16f, .14f}, {gold, .3f, 1, .9f});
    }
    if (treasure > .05f) {
        const auto p = at(Cell{17, 4});
        for (int i = 0; i < 9; ++i) {
            const float a = float(i) * 2.4f + float(stage.time) * .7f, r = .1f + .035f * float(i);
            s.ball({p.x + .1f + r * std::cos(a), .42f + treasure * (.12f + .1f * float(i)), p.z + r * std::sin(a)}, .055f, {gold, .8f, 1, .9f});
        }
    }
    for (const auto& p : vault->trail()) s.rod(at(p, .05f), at(p, .075f), .07f, {0xffffff, .5f});
    const auto p = vault->hero();
    s.robot(at(p, .02f), vault->heading(), {vault->finished() ? mint : 0x4fa3ff, 0, 1, .5f}, vault->walking() ? float(stage.time) * 9 : 0, .55f);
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
    demo::Shapes shapes;
    draw(shapes);
    view.draw(stage.renderer, shapes);
    report();
}
} // namespace
DEMO_API void cancelInput() { stage.cancelInput(); }
DEMO_API void control(int device, int widget, float value) { command(device, widget, value); }
int aiverseMain(int argc, char** argv) { return demo::run(stage, "AIVERSE · Softlock check", {init, frame, command}, argc, argv); }

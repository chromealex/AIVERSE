// Draws the workshop with the engine's renderer and plays it with the engine's audio. The page has only buttons and text.
// GPU-TWIN: exempt — a list of solids for one small scene.
#include "Workshop.h"
#include "demos/shared/ShapeView.h"

using namespace aiverse;
using namespace aiverse::contactdemo;
namespace {
audio::AudioEngine sound;
demo::Stage stage;
demo::Meadow ground;
demo::ShapeView view;
std::unique_ptr<Workshop> shop;
int material = 0, form = 0;
float height = 2;
enum Widget { Material, Shape, Height, Drop, Play, Clear, Many };

demo::float3 to(b3Vec3 v) { return {v.x, v.y, v.z}; }
b3Vec3 from(demo::float3 v) { return {v.x, v.y, v.z}; }
demo::Paint paint(int m, float light) {
    static const demo::Paint all[]{{0xaeb9c4, 0, 1, .95f}, {0x9fe3e0, .05f, .5f, 1}, {0xb07a45, 0, 1, .3f}, {0x8e8a84, 0, 1, .12f}, {0xff6b4a, 0, 1, .6f}, {0x33363c, 0, 1, .15f}};
    demo::Paint p = all[m];
    p.glow = std::min(1.f, p.glow + .75f * light);
    return p;
}
demo::mat4 place(physics::BodyHandle h) {
    const auto r = b3MakeMatrixFromQuat(shop->scene().rotation(h));
    const auto p = shop->scene().position(h);
    demo::mat4 m;
    const b3Vec3 axes[]{r.cx, r.cy, r.cz};
    for (int i = 0; i < 3; ++i) { m.at(0, i) = axes[i].x; m.at(1, i) = axes[i].y; m.at(2, i) = axes[i].z; }
    m.at(0, 3) = p.x; m.at(1, 3) = p.y; m.at(2, 3) = p.z;
    return m;
}
void draw(demo::Shapes& s) {
    for (const auto& o : shop->objects()) {
        const demo::Shapes::Place here(s, place(o.body));
        const auto p = paint(o.material, o.light);
        const demo::float3 e = to(o.size);
        if (o.form == Form::Ball) { s.ball({}, e.x / 2, p); if (e.x > .1f) s.ring({}, {0, 1, 0}, e.x / 2, .004f, {0x20262e}); }
        else if (o.form == Form::Crate) {            // a frame shows that it is hollow
            s.box({}, {e.x * .96f, e.y * .96f, e.z * .96f}, p, 0, .02f);
            for (float x : {-1.f, 1.f}) for (float z : {-1.f, 1.f}) s.box({x * (e.x / 2 - .02f), 0, z * (e.z / 2 - .02f)}, {.045f, e.y, .045f}, {0x2a323c, 0, 1, .5f}, 0, .01f);
        } else s.box({}, e, p, 0, .008f);
    }
    // the instrument: two rails, eight bars
    const float z = barPlace(0).z, half = .17f * kBars * .5f;
    for (float side : {-1.f, 1.f}) {
        s.box({0, kTable - .045f, z + side * .105f}, {2 * half + .1f, .05f, .03f}, {0x4a3527, 0, 1, .4f}, 0, .008f);
        for (float x : {-1.f, 1.f}) s.box({x * half, (kTable - .07f) / 2, z + side * .105f}, {.05f, kTable - .07f, .05f}, {0x4a3527, 0, 1, .4f}, 0, .008f);
    }
    for (const auto& b : shop->bars()) { const demo::Shapes::Place here(s, place(b.body)); s.box({}, to(b.size), paint(b.material, b.light), 0, .006f); }
    for (const auto& r : shop->ripples()) {
        const float t = r.age / .5f;
        s.ring({r.point.x, r.point.y + .015f, r.point.z}, {0, 1, 0}, .05f + .7f * t * r.strength, .012f * (1 - t) + .001f, {0x65efc3, .9f * (1 - t)});
    }
}
void report() {
#ifdef __EMSCRIPTEN__
    const auto last = shop->last();
    EM_ASM({ window.soundStatus && window.soundStatus(UTF8ToString($0), $1, $2, $3, $4, $5, $6, $7, $8); }, shop->lastMaterial().c_str(), double(last.speed), double(last.decibels),
        int(shop->blows()), int(shop->objects().size()), int(shop->sound().stats().streams), material, form, shop->barMaterial());
#endif
}
void tap(demo::float3 eye, demo::float3 d) {
    if (shop->hit(from(eye), from(d), 2.5f)) return;
    auto p = shop->ground(from(eye), from(d));
    const float far = std::hypot(p.x, p.z);
    if (far > 5) { p.x *= 5 / far; p.z *= 5 / far; }
    shop->drop(material, Form(form), {p.x, height, p.z});
}
void init(gfx::Device& dev) {
    audio::AudioConfig cfg;
#ifndef __EMSCRIPTEN__
    cfg.openDevice = false;                          // scripted frames
#endif
    sound.init(cfg);
    sound.loadBank(Json::parse(R"({"spatial":{"airAbsorption":0}})"), {});
    shop = std::make_unique<Workshop>(sound);
    ground.hills = .6f; ground.sink = .14f;
    ground.init(dev, 14, "", .15f);
    view.init(dev, 6.4f);
    stage.setSun(42);
    stage.shadowsAround(6, 4);
    stage.orbit = {{0, .45f, 0}, 5.4f, .35f, .42f, 2, 18, .06f, 1.4f};
    stage.tap = tap;
}
void command(int device, int widget, float value) {
    if (widget == Height) { height = std::clamp(value, .2f, 5.f); return; }
    if (!stage.press(device)) return;
    if (widget == Material) { material = std::clamp(int(value), 0, int(kMaterials.size()) - 1); if (shop->barMaterial() != material) shop->tune(material); }
    else if (widget == Shape) form = std::clamp(int(value), 0, int(Form::Count) - 1);
    else if (widget == Drop) shop->drop(material, Form(form), {.4f * std::sin(float(shop->objects().size()) * 2.4f), height, .5f + .4f * std::cos(float(shop->objects().size()) * 2.4f)});
    else if (widget == Play) shop->play();
    else if (widget == Clear) shop->clear();
    else if (widget == Many) for (int i = 0; i < 6; ++i) shop->drop(i, Form((form + i) % int(Form::Count)), {-1.5f + .6f * float(i), height + .25f * float(i), .7f});
}
void frame(gfx::Device&, double dt) {
    shop->update(dt);
    const auto eye = stage.camera.eye(), look = render::normalize(stage.orbit.target - eye);
    sound.setListener(audio::ListenerPose{{eye.x, eye.y, eye.z}, {look.x, look.y, look.z}, {0, 1, 0}, 1});
    sound.update(dt);
    ground.draw(stage, {1.02f, 1.f, .92f, 1}, {0, 0, 0, 0}, {});
    demo::Shapes shapes;
    draw(shapes);
    view.draw(stage.renderer, shapes);
    report();
}
} // namespace
DEMO_API void cancelInput() { stage.cancelInput(); }
DEMO_API void control(int device, int widget, float value) { command(device, widget, value); }
int aiverseMain(int argc, char** argv) { return demo::run(stage, "AIVERSE · Contact sound", {init, frame, command}, argc, argv); }

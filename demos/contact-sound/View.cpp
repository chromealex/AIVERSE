// Draws the workshop with the engine's renderer and plays it with the engine's audio. The page has only buttons and text.
// GPU-TWIN: exempt — a list of solids for one small scene.
#include "Workshop.h"
#include "demos/shared/ShapeView.h"

using namespace nemi;
using namespace nemi::contactdemo;
namespace {
audio::AudioEngine sound;
demo::Stage stage;
demo::Meadow ground;
demo::ShapeView view;
std::unique_ptr<Workshop> shop;
int material = 0, form = 0;
float height = 2;
enum Widget { Material, Shape, Height, Drop, Play, Clear, Many };

b3Vec3 from(demo::float3 v) { return {v.x, v.y, v.z}; }
// One thing: the axes and the middle of its frame, its size, material, form and light.
void put(std::vector<float>& out, const Workshop::Object& o) {
    const auto r = b3MakeMatrixFromQuat(shop->scene().rotation(o.body));
    const auto p = shop->scene().position(o.body);
    for (b3Vec3 v : {r.cx, r.cy, r.cz, b3Vec3{p.x, p.y, p.z}, o.size}) out.insert(out.end(), {v.x, v.y, v.z});
    out.insert(out.end(), {float(o.material), float(o.form), o.light});
}
demo::Shapes picture() {
    std::vector<float> things, bars, ripples;
    for (const auto& o : shop->objects()) put(things, o);
    for (const auto& b : shop->bars()) put(bars, b);
    for (const auto& r : shop->ripples()) ripples.insert(ripples.end(), {r.point.x, r.point.y, r.point.z, r.age, r.strength});
    return nemi_demos_workshop(demo::row(things), demo::row(bars), demo::row(ripples), barPlace(0).z, .17f * kBars * .5f);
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
    view.draw(stage.renderer, picture());
    report();
}
} // namespace
DEMO_API void cancelInput() { stage.cancelInput(); }
DEMO_API void control(int device, int widget, float value) { command(device, widget, value); }
int nemiMain(int argc, char** argv) { return demo::run(stage, "Nemi · Contact sound", {init, frame, command}, argc, argv); }

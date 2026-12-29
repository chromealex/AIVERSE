// Draws the house with the engine's renderer: the ways of the sounds are the ones the mixer uses. The page has only buttons and text.
// GPU-TWIN: exempt — a list of solids for one small scene.
#include "House.h"
#include "demos/shared/ShapeView.h"

using namespace nemi;
using namespace nemi::roomsdemo;
namespace {
audio::AudioEngine sound;
demo::Stage stage;
demo::Meadow ground;
demo::ShapeView view;
std::unique_ptr<House> house;
enum Widget { Material, DoorToggle, Straight, WalkTo };

demo::Shapes picture() {
    std::vector<float> walls, doors, sources, ways;
    std::vector<int32_t> points;
    for (const auto& w : house->wallList()) walls.insert(walls.end(), {w.x, w.z, w.width, w.depth});
    for (const auto& d : house->doors()) doors.insert(doors.end(), {d.x, d.z, d.alongX ? 1.f : 0.f, d.swing});
    const auto heard = house->sources();
    for (int i = 0; i < int(heard.size()); ++i) {
        const auto& from = heard[size_t(i)];
        const auto p = house->path(i);
        sources.insert(sources.end(), {from.at[0], from.at[1], from.at[2], from.beat, p.gain, p.cutoff, p.from[0], p.from[1], p.from[2]});
        const auto way = house->field() ? house->field()->way(from.at) : std::vector<SoundPoint>{};
        for (const auto& q : way) ways.insert(ways.end(), q.begin(), q.end());
        points.push_back(int(way.size()));
    }
    const DemosListener who{house->x(), house->z(), house->yaw(), house->walking() ? house->stride() : 0};
    return nemi_demos_rooms(float(stage.time), house->material(), demo::row(walls), demo::row(doors), who, demo::row(sources), demo::row(ways), demo::row(points));
}
void report() {
#ifdef __EMSCRIPTEN__
    for (int i = 0; i < int(house->sources().size()); ++i) {
        const auto p = house->path(i);
        EM_ASM({ window.wayStatus && window.wayStatus($0, $1, $2, $3, $4); }, i, double(p.distance), 20 * std::log10(std::max(1e-5, double(p.gain))), double(p.cutoff), double(p.hidden));
    }
    int doors = 0;
    for (size_t i = 0; i < house->doors().size(); ++i) doors |= int(house->doors()[i].open) << i;
    const auto* f = house->field();
    EM_ASM({ window.houseStatus && window.houseStatus($0, $1, $2, $3, $4, $5); }, doors, house->material(), int(house->isStraight()), f ? double(f->room().seconds) : 0., double(house->x()), double(house->z()));
#endif
}
void tap(demo::float3 eye, demo::float3 d) {
    if (const int door = house->doorAt({eye.x, eye.y, eye.z}, {d.x, d.y, d.z}); door >= 0) { house->door(door); return; }
    if (d.y < -.01f) house->walkTo(eye.x - d.x * eye.y / d.y, eye.z - d.z * eye.y / d.y);
}
void init(gfx::Device& dev) {
    audio::AudioConfig cfg;
#ifndef __EMSCRIPTEN__
    cfg.openDevice = false;                              // scripted frames
#endif
    sound.init(cfg);
    house = std::make_unique<House>(sound);
    ground.hills = .8f; ground.sink = .1f;
    ground.init(dev, 22, "", .1f);
    view.init(dev, 12);
    stage.setSun(48);
    stage.shadowsAround(12, 4);
    stage.orbit = {{.9f, .2f, .2f}, 18.6f, .32f, .92f, 6, 40, .3f, 1.45f};
    stage.tap = tap;
}
void command(int device, int widget, float value) {
    if (!stage.press(device)) return;
    if (widget == Material) house->walls(int(value));
    else if (widget == DoorToggle) house->door(int(value));
    else if (widget == Straight) house->straight(!house->isStraight());
    else if (widget == WalkTo) {
        constexpr float places[][2]{{-4.4f, 2.6f}, {-3.4f, -2.4f}, {3.4f, -2}, {4, 2.8f}, {8, -2.4f}, {4.6f, 0}};
        const auto& p = places[size_t(std::clamp(value, 0.f, 5.f))];
        house->walkTo(p[0], p[1]);
    }
}
void frame(gfx::Device&, double dt) {
    house->update(dt);
    sound.update(dt);
    ground.draw(stage, {1.f, 1.f, .95f, 1}, {0, 0, 0, 0}, {});
    view.draw(stage.renderer, picture());
    report();
}
} // namespace
DEMO_API void cancelInput() { stage.cancelInput(); }
DEMO_API void control(int device, int widget, float value) { command(device, widget, value); }
int nemiMain(int argc, char** argv) { return demo::run(stage, "Nemi · Sound in a house", {init, frame, command}, argc, argv); }

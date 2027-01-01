// The two experiments of main.cpp as one 3D scene drawn by the engine's renderer.
#include "demos/shared/ShapeView.h"

extern "C" {
int initialize();
void tick();
void pulse(int device, int widget);
double readLab(int field);
}
using namespace nemi;
namespace {
enum Field { Coin, Weight, Pressed, Floor, Spring, Height, Peak, Left };
demo::Stage stage;
demo::Meadow ground;
demo::ShapeView view;
double accumulator = 0;
float swapped = 0, pressed = 0, lent = 0; // eased 0..1, for the picture only

float read(Field f) { return float(readLab(f)); }
void ease(float& value, float goal, double dt, float speed) { value += (goal - value) * std::min(1.f, float(dt) * speed); }

void init(gfx::Device& dev) {
    demo::require(initialize(), "Simulation unavailable");
    ground.hills = .45f; ground.sink = .14f;
    ground.init(dev, 14, "", .12f);
    view.init(dev, 9.5f);
    stage.setSun(42);
    stage.shadowsAround(11, 7);
    stage.orbit = {{-.3f, 1.7f, 0}, 19, .16f, .24f, 6, 45, .04f, 1.35f};
}
void command(int device, int widget, float) { pulse(device, widget); }
void frame(gfx::Device&, double dt) {
    accumulator += dt;
    while (accumulator >= 1. / 60) { tick(); accumulator -= 1. / 60; }
    ease(swapped, read(Coin) > read(Weight) ? 1.f : 0.f, dt, 3);
    ease(pressed, read(Pressed), dt, 5);
    ease(lent, read(Left) > 0 ? 1.f : 0.f, dt, 6);
    ground.draw(stage, {1.05f, .92f, 1.f, 1}, {0, 0, 0, 0}, {});
    view.draw(stage.renderer, nemi_demos_transmute(float(stage.time), swapped, pressed, lent, read(Height), read(Peak), read(Left)));
#ifdef __EMSCRIPTEN__
    EM_ASM({ window.labStatus && window.labStatus($0, $1, $2, $3, $4); }, readLab(Coin), readLab(Pressed), readLab(Floor), readLab(Peak), readLab(Left));
#endif
}
}
DEMO_API void control(int device, int widget, float value) { command(device, widget, value); }
int nemiMain(int argc, char** argv) { return demo::run(stage, "Nemi · TRANSMUTE", {init, frame, command}, argc, argv); }

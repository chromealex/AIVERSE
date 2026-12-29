#pragma once
// The walk of apps/renderbench: times of day, films, a worn camera, flight, light switches and the study of the sun. Rules in Fledge:
// bench_day.fdg, bench_tour.fdg, bench_body.fdg, bench_fly.fdg, bench_switches.fdg, bench_sun.fdg. Those that read a scene throw
// std::runtime_error with what is wrong.
#include "engine/fledge/BenchRules.h"
#include "engine/render/Math3D.h"
#include <functional>

namespace nemi::fledge {

// A look is BenchDaySize numbers: the fields of bench::TimeOfDayState.
inline constexpr size_t BenchDaySize = 41;
struct BenchDays {
    struct Preset { std::string id, label; int key = 0; std::vector<float> look; };
    float seconds = 0;
    int start = -1;
    std::vector<Preset> presets;
};
BenchDays benchDays(const std::string& scene, std::span<const float> base);
void benchDayMixed(std::span<const float> from, std::span<const float> to, float x, std::span<float> out);

// Shots of a film. A camera is target, distance, yaw, pitch and height of the view; `cameras` has two for each shot.
struct BenchTour {
    bool joined = false;
    double all = 0;
    std::vector<double> seconds;
    std::vector<float> cameras;
};
struct BenchTourPlace { render::float3 target; float distance = 0, yaw = 0, pitch = 0, view = 0; int shot = 0; };
BenchTour benchTour(const std::string& track);
bool benchTourJoins(const BenchTour& tour, int shot);
BenchTourPlace benchTourSample(const BenchTour& tour, double time);

struct BenchBodyWay {
    float stride = 0.74f;          // metres per footstep
    float bob = 0.032f;            // vertical dip per footfall at walk speed (m)
    float runBob = 1.7f;           // bob/sway multiplier at run speed
    float sway = 0.022f;           // lateral sway per stride (m)
    float rollDeg = 1.6f;          // roll with the stride
    float joltDeg = 0.9f;          // pitch kick at every footfall
    float breathDeg = 0.35f;       // breathing pitch amplitude
    float tremorDeg = 0.22f;       // hand-held tremor (yaw/pitch/roll noise)
    float lag = 0.075f;            // seconds: look follows the mouse through this lag
    float landDip = 0.09f;         // maximum landing compression (m)
    float leanDeg = 2.2f;          // roll into strafes / turns
    float walkSpeed = 3.2f;
};
struct BenchBodyState {
    double time = 0;
    float yaw = 0, pitch = 0;      // smoothed look (turns)
    float phase = 0, speed = 0, strafe = 0, turnRate = 0;
    float land = 0, landVel = 0, fallSpeed = 0;
    bool seeded = false, wasGrounded = true;
};
struct BenchBodyMove {
    double dt = 0;
    render::float3 eye{}, velocity{};
    float yaw = 0, pitch = 0, side = 0;
    bool grounded = true, flying = false;
};
struct BenchPose { render::float3 place{}; render::quat turn{}; };
bool benchBodyWanted(const std::string& settings);
void benchBodyLoad(const std::string& settings, float walkSpeed, BenchBodyWay& way);
BenchPose benchBodyStep(BenchBodyState& state, const BenchBodyWay& way, const BenchBodyMove& move);

float benchFlyFaster(float speed, float steps);
float benchFlyFirst(float distance);
float benchFlyNearest(float zNear, float speed);
// `keys`: how much it goes right, up and ahead.
render::float3 benchFlyStep(render::float3 eye, render::float3 ahead, render::float3 keys, float speed, bool fast, bool fine, double dt);
float benchFlyAbove(float y, float top, float distance, float clearance, float zNear);

// The distance and the normal of what a ray meets, 500 when nothing.
using BenchTrace = std::function<float(render::float3 from, render::float3 way, render::float3& normal)>;
std::string benchSun(render::float3 eye, render::float3 target, float fovY, float aspect, const std::string& targets, const BenchTrace& trace);

struct BenchSwitch {
    struct Part { std::string model, node, material; };
    std::string id, label, rocker;
    render::float3 place{}, facing{};
    float off = 0, degrees = 12;
    bool on = true;
    std::vector<size_t> lights;
    std::vector<Part> parts;
};
struct BenchSwitches { float reach = 0, seconds = 0; std::vector<BenchSwitch> list; Texts warnings; };
BenchSwitches benchSwitches(const std::string& walk, const std::string& lamps, size_t first, size_t all, float reach, float seconds);
// Six numbers for each: its place and where it faces.
int benchSwitchPick(std::span<const float> rows, render::float3 eye, render::float3 ahead, float reach);
bool benchSwitchFade(std::span<float> levels, std::span<const uint8_t> on, float seconds, double dt);
bool benchSwitchMeans(const std::string& id, const std::string& path, const std::string& ref);

} // namespace nemi::fledge

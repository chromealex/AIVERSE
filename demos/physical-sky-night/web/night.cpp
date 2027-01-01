#include "engine/render/PhysicalSky.h"
#include "engine/render/shaders/generated/night_view.h"
#include <emscripten/emscripten.h>
#include <cmath>

using namespace nemi::render;

namespace {
// The uniform block of engine/render/shaders/night_view.fdg.
struct View {
    float4 right, up, middle, sun;
    float4 xAxis, yAxis, zAxis, moon, moonLight, stars, glow;
    float4 kind, globe, dust, ground;
};
float4 with(float3 v, float w) { return {v.x, v.y, v.z, w}; }
} // namespace

extern "C" EMSCRIPTEN_KEEPALIVE const char* night_vertex() { return night_view::kVertex; }
extern "C" EMSCRIPTEN_KEEPALIVE const char* night_fragment() { return night_view::kFragment; }
extern "C" EMSCRIPTEN_KEEPALIVE int night_bytes() { return int(sizeof(View)); }

// The picture looks at the moon. angle: its field of view in degrees.
extern "C" EMSCRIPTEN_KEEPALIVE const View* night_frame(float phase, float latitude, float angle, int stars, float aspect, float height) {
    PhysicalSkySettings s;
    s.moonPhase = phase;
    s.latitude = latitude;
    s.starRotation = 90;
    const float3 sun = normalize(float3{.2f, -.45f, -1.f});
    const auto sky = evaluatePhysicalSkyCelestial(s, sun);
    const float3 middle = normalize(sky.moonDir), right = normalize(cross(middle, float3{0, 1, 0})), up = cross(right, middle);
    const float half = std::tan(angle * 3.14159265f / 360.f);
    static View v;
    v = {with(right * (half * aspect), 0), with(up * half, 0), with(middle, 2 * half / height), with(sun, 0),
         with(sky.axisX, 0), with(sky.axisY, 0), with(sky.pole, 0), with(sky.moonDir, sky.moonRadius),
         {sky.moonIllumination, 1, 1, 1}, {1, 1, 1.2f, 0}, {1, 0, stars ? 1.f : 0.f, 1},
         {1, 1, 20, 0}, {s.planetRadius, s.planetRadius + s.atmosphereHeight, s.rayleighHeight, s.mieHeight},
         {s.mieTint[0], s.mieTint[1], s.mieTint[2], 0}, {}};
    return &v;
}

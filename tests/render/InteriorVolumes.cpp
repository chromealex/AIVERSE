// Interior volumes (engine/render/InteriorVolumes.h): JSON validation, the CPU twin of the shader's
// interiorSky (open space 1, closed room skyVisibility, doorway lets the outside back in on facing surfaces,
// turned boxes, blend outside the box) and the light block packing.
#include "engine/render/InteriorVolumes.h"
#include "engine/render/Lights.h"
#include <cassert>
#include <cmath>
#include <cstdio>
using namespace aiverse;
using namespace aiverse::render;
static bool near(float a, float b, float e = 1e-4f) { return std::abs(a - b) <= e; }
int main() {
    const auto volumes = interior_volume::parse(Json::parse(R"([
        {"center": [10, 2, 0], "halfSize": [5, 2, 3], "skyVisibility": 0.02, "blend": 0.5,
         "portal": {"point": [5, 1.2, 0], "radius": 4}},
        {"center": [0, 2, 20], "halfSize": [4, 2, 2], "yawDegrees": 90, "skyVisibility": 0.0}])"));
    assert(volumes.size() == 2);
    // Outside every box: untouched.
    assert(near(interior_volume::skyVisibility(volumes, {-20, 1, 0}, {0, 1, 0}), 1));
    // Deep inside, far from the door: the room's own share.
    assert(near(interior_volume::skyVisibility(volumes, {14.5, 1, 0}, {0, 1, 0}), 0.02f));
    // At the doorway, facing it: the outside ambient again; facing away: half of the portal term.
    const float facing = interior_volume::skyVisibility(volumes, {5.2, 1.2, 0}, {-1, 0, 0});
    const float away = interior_volume::skyVisibility(volumes, {5.2, 1.2, 0}, {1, 0, 0});
    assert(facing > 0.9f && away < facing && away >= 0.02f - 1e-6f);
    // Monotonic fade into the room along the axis.
    float last = 2;
    for(float x = 5.5f; x < 14.5f; x += 0.5f) { const float v = interior_volume::skyVisibility(volumes, {x, 1.2f, 0}, {-1, 0, 0}); assert(v <= last + 1e-5f); last = v; }
    // Blend outside the box: half-way through the blend between 0.02 and 1, beyond it 1.
    const float edge = interior_volume::skyVisibility(volumes, {10, 4.25f, 0}, {0, 1, 0});
    assert(edge > 0.02f && edge < 1);
    assert(near(interior_volume::skyVisibility(volumes, {10, 4.6f, 0}, {0, 1, 0}), 1));
    // Turned box (yaw 90: local X = world +Z): 4 m along world Z is inside, 3 m along world X is outside.
    assert(near(interior_volume::skyVisibility(volumes, {0, 2, 23.5f}, {0, 1, 0}), 0));
    assert(near(interior_volume::skyVisibility(volumes, {3.5f, 2, 20}, {0, 1, 0}), 1));
    // Packing: count, then 4 vec4 per volume.
    LightUniforms u{};
    interior_volume::pack(volumes, u.interiorInfo, u.interior);
    assert(u.interiorInfo[0] == 2);
    assert(u.interior[0][0] == 10 && near(u.interior[0][3], 0.02f) && near(u.interior[1][3], 0.5f) && u.interior[2][3] == 4);
    assert(near(u.interior[7][0], 0, 1e-6f) && near(u.interior[7][1], 1, 1e-6f));   // cos/sin of 90 degrees
    // Validation: bad values are rejected, too many volumes too.
    for(const char* bad : {R"([{"center": [0,0,0], "halfSize": [0,1,1]}])", R"([{"center": [0,0,0], "halfSize": [1,1,1], "skyVisibility": 2}])",
                           R"([{"center": [0,0], "halfSize": [1,1,1]}])", R"({"center": [0,0,0]})"}) {
        bool threw = false;
        try { interior_volume::parse(Json::parse(bad)); } catch(const std::exception&) { threw = true; }
        assert(threw);
    }
    std::string many = "[";
    for(int i = 0; i <= kMaxInteriorVolumes; ++i) many += std::string(i ? "," : "") + R"({"center": [0,0,0], "halfSize": [1,1,1]})";
    bool threw = false;
    try { interior_volume::parse(Json::parse(many + "]")); } catch(const std::exception&) { threw = true; }
    assert(threw);
    std::puts("interior_volumes: OK");
    return 0;
}

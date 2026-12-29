// The steps of particles (engine/fx/fledge/Particles.h): two effects with many modules run for three seconds. The hash is the one of the C++ that
// was here before, with its noise scaled as in Fledge (docs/fledge/view.md).
#include "engine/fx/ParticleSystem.h"
#include "engine/data/Json.h"
#include <cmath>
#include <cstdio>
#include <cstring>

using namespace nemi;
using render::float3;

namespace {
int faults = 0;
void check(bool ok, const char* what) {
    if (!ok) { ++faults; std::printf("FAULT: %s\n", what); }
}

const char* kEffect = R"({"emitters": [
 {"shape": "cone", "radius": 0.5, "spread": 30, "loop": true, "rate": 60, "life": [0.5, 1.2], "speed": [2, 4], "size": [0.1, 0.4], "gravity": [0, -4, 0], "drag": 0.4,
  "noise": {"strength": 1, "frequency": 0.7, "octaves": 2}, "collision": {"bounce": 0.6, "planes": [{"point": [0, 0, 1], "normal": [0, 0, -1]}]},
  "trail": {"time": 0.3}, "subEmitters": [{"on": "death", "effect": "spark", "inheritColor": true}]},
 {"shape": "box", "box": [1, 2, 1], "emitFrom": "shell", "burst": 20, "life": 2, "speed": 1, "size": 0.2, "velocityOverLife": {"orbital": [0, 90, 0], "radial": 0.5},
  "force": {"y": [1, 2]}, "speedLimit": 2, "particleProgram": {"version": 1, "update": [{"target": "size", "op": "addRate", "value": {"op": "sin", "a": {"var": "age"}}}]}}
]})";
const char* kSpark = R"({"emitters": [{"shape": "sphere", "emitFrom": "shell", "radius": 0.1, "burst": 5, "life": 0.3, "speed": [1, 2], "size": 0.05}]})";
} // namespace

int main() {
    fx::ParticleSystem particles;
    particles.init(nullptr);
    particles.setQuality(fx::FxQuality::High);
    particles.resetDeterministicSeed(7);
    std::vector<std::string> errors;
    fx::EffectDef effect, spark;
    check(fx::parseEffectText(kEffect, "fx/a.json", effect, errors), "the effect is good");
    check(fx::parseEffectText(kSpark, "fx/spark.json", spark, errors), "the spark is good");
    for (const auto& e : errors) std::printf("%s\n", e.c_str());
    particles.define("spark", spark);
    const auto play = particles.play(particles.define("a", effect), {0, 1, 0}, {0, 1, 0}, 1.5f);

    uint32_t digest = 2166136261u;
    std::vector<fx::FxParticleInfo> now;
    size_t most = 0;
    for (int i = 0; i < 180; ++i) {
        particles.move(play, {std::sin(float(i) * 0.03f), 1, 0});
        particles.update(1 / 60.0f);
        particles.snapshot(now);
        most = std::max(most, now.size());
        for (const auto& p : now)
            for (const float x : {p.pos.x, p.pos.y, p.pos.z, p.vel.x, p.vel.y, p.vel.z, p.size, p.age}) {
                digest = (digest ^ uint32_t(int32_t(std::lround(x * 64)))) * 16777619u;
                check(std::isfinite(x), "a number is lost");
            }
    }
    check(particles.alive(play) && most > 60, "particles live");
#if defined(__GLIBC__) && defined(__x86_64__) // sine and power of other libraries differ in the last bits, and paths of particles part from that
    if (digest != 0x86e274c3u) std::printf("%08x\n", digest);
    check(digest == 0x86e274c3u, "the particles are where they were");
#endif
    particles.kill(play);
    check(!particles.alive(play), "the play is over");
    for (int i = 0; i < 60; ++i) particles.update(1 / 60.0f);
    particles.snapshot(now);
    check(now.empty(), "nothing is left");
    return faults ? 1 : 0;
}

// The light of the studio for people and pictures of hair cards (engine/fledge/people_studio.fdg behind
// engine/character/vivid/HumanStudioLighting.cpp). The digests are those of the C++ before. Prints times with an argument.
#include "by_order.h"
#include "People.h"
#include "engine/character/vivid/HumanHairFringe.h"
#include "engine/character/vivid/HumanStudioLighting.h"
#include <chrono>
#include <cstdio>

using namespace people_tests;
using namespace nemi::vivid;
namespace {
void add(Digest& d, const HumanStudioPreset& p) {
    d.add(std::string(p.id)), d.add(std::string(p.label)), d.add(p.keyDirection), d.add(p.keyColor), d.add(p.key), d.add(p.ambient), d.add(p.background);
    for (const auto& l : p.lights) d.add(l.pos), d.add(l.radius), d.add(l.color), d.add(l.intensity);
}
template <class F> void time(const char* name, int times, F&& f) {
    double best = 1e18;
    for (int k = 0; k < 9; ++k) {
        const auto a = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - a).count() / times);
    }
    std::printf("%-34s %10.3f us\n", name, best);
}
render::Model pictures(uint32_t seed, int dots) {
    Random r(seed);
    render::Model m;
    m.materials.resize(2);
    m.materials[0].baseTex = 0;
    m.images.resize(1);
    const uint32_t kind = seed % 4;
    for (int i = 0; i < dots; ++i) {
        const auto a = uint8_t(kind == 0 || r.below(300) == 0 ? 255 : r.below(256));
        for (int k = 0; k < 3; ++k) m.images[0].rgba.push_back(uint8_t(kind == 1 && k == 0 ? std::min(255, int(a) + 2) : r.below(256)));
        m.images[0].rgba.push_back(a);
    }
    return m;
}
} // namespace
int main(int argc, char**) {
    if (argc > 1) {
        const auto m = pictures(3, 1 << 20);
        time("lamps of a hall", 1000, [] { humanStudioPointLights({}, {1, 0, 2}, 1.8f, 0.3f); });
        time("wall of the studio", 100, [] { humanStudioCyclorama({1, 0, 2}, 1.8f); });
        time("picture of cards, 1 Mpx", 10, [&] { inspectHumanCardTexture(m, m.materials[0]); });
        return 0;
    }
    Digest d;
    for (const auto& p : humanStudioPresets()) add(d, p);
    Random r(7);
    for (int i = 0; i < 400; ++i) {
        HumanStudioLighting s;
        s.preset = humanStudioPresets()[r.below(8)].id;
        s.rotation = number(r, 180), s.gain = 1.1f + number(r, 0.8f);
        const float3 foot{number(r, 50), number(r, 5), number(r, 50)};
        for (const auto& l : humanStudioPointLights(s, foot, number(r, 2.5f), number(r, 4), 1.6f + number(r, 1))) {
            d.add(l.position), d.add(l.color), d.add(l.intensity), d.add(l.radius), d.add(l.sourceRadius);
        }
    }
    for (float height : {1.0f, 1.83f}) {
        const auto wall = humanStudioCyclorama({number(r, 3), 0, number(r, 3)}, height);
        for (const auto& v : wall.vertices()) d.add(v.pos), d.add(v.nrm);
        for (uint32_t i : wall.indices()) d.add(int(i));
    }
    for (uint32_t seed = 0; seed < 24; ++seed) {
        const auto m = pictures(seed, seed < 12 ? int(1 + 97 * seed) : 4096 + int(seed) * 311);
        for (const auto& material : m.materials) {
            const auto t = inspectHumanCardTexture(m, material);
            d.add(int(t.known) + 2 * int(t.opaque) + 4 * int(t.attributeAtlas));
        }
    }
    bool thrown = false;
    HumanStudioLighting unknown;
    unknown.preset = "moon";
    try { humanStudioPointLights(unknown, {}, 1, 0); } catch (const std::invalid_argument&) { thrown = true; }
    std::printf("studio %016llx\n%s\n", (unsigned long long)d.h, thrown ? "ok" : "FAILED");
    return thrown && d.h == BY_ORDER(0xb34c98bb63d919ea, 0x68c6984fe7787380) ? 0 : 1;   // of the C++ before
}

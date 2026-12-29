// A person of round shapes (people_doll.fdg): the same as the C++ that did it before.
#include "engine/character/vivid/HumanPreview.h"
#include <chrono>
#include <cstdio>

using namespace nemi;
using namespace nemi::vivid;
namespace {
struct Dice {
    uint64_t s = 5;
    float share() {
        s = s * 6364136223846793005ull + 1442695040888963407ull;
        return float(uint32_t(s >> 40)) / float(1u << 24);
    }
};
uint64_t hash = 14695981039346656037ull;
void add(const void* data, size_t n) {
    for (size_t i = 0; i < n; ++i) hash = (hash ^ static_cast<const unsigned char*>(data)[i]) * 1099511628211ull;
}
HumanDNA person(Dice& dice) {
    HumanDNA d;
    auto& a = d.anatomy;
    a.heightMeters = 1.5f + 0.5f * dice.share();
    for (float* one : {&a.headScale, &a.headWidth, &a.jawWidth, &a.jawLength, &a.eyeScale, &a.earScale}) *one = 0.9f + 0.2f * dice.share();
    for (float* half : {&a.cheekFullness, &a.noseLength, &a.noseWidth, &a.eyeSpacing, &a.browHeight, &a.mouthWidth, &a.lipFullness, &a.neckLength, &a.shoulderWidth, &a.bodyBuild}) *half = dice.share();
    return d;
}
void add(const HumanPreviewAsset& p) {
    for (const auto& n : p.head->nodes) add(n.name.c_str(), n.name.size() + 1), add(&n.parent, 4), add(&n.mesh, 4), add(&n.t, 12), add(&n.s, 12);
    for (const auto& v : p.head->vertices) add(&v.pos, 12), add(&v.nrm, 12), add(&v.uv, 8), add(&v.tangent, 16);
    add(p.head->indices.data(), p.head->indices.size() * 4);
    for (const auto& m : p.head->materials) add(m.name.c_str(), m.name.size() + 1), add(&m.baseColor, 16), add(&m.roughness, 4);
    for (const auto& d : p.facialShapes.gpuDeltas()) add(&d.vertex, 4), add(d.position, 12);
}
} // namespace

int main(int argc, char**) {
    Dice dice;
    for (int round = 0; round < 6; ++round) {
        add(generateHumanPreview(person(dice), GroomQuality::Low));
        HumanFigureOutfit outfit;
        outfit.top = {dice.share(), dice.share(), dice.share()};
        add(generateHumanFigure(person(dice), GroomQuality::Low, HumanMaterialQuality::High, outfit));
    }
    std::printf("people_doll: %016llx\n", (unsigned long long)hash);
    if (argc > 1) {
        const auto from = std::chrono::steady_clock::now();
        for (int i = 0; i < 10; ++i) (void)generateHumanFigure(person(dice), GroomQuality::Low, HumanMaterialQuality::High);
        std::printf("  a figure %.2f ms\n", std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count() / 10);
    }
    return hash == 0x87a3ffa09ce3b41bull || argc > 1 ? 0 : 1;
}

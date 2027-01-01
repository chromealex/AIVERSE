// trees.fdg gives the trees that the C++ it took the place of gave: the digests are from that C++.
#include "engine/world/TerraWeaveArbor.h"
#include <cstdio>
#include <cstring>
using namespace nemi::terraweave;

struct Digest {
    uint64_t sum = 1469598103934665603ull;
    void add(uint64_t n) { sum = (sum ^ n) * 1099511628211ull; }
    void add(const TreeSkeleton& t) {
        add(uint32_t(t.heightCm)); add(uint32_t(t.crownRadiusCm)); add(t.speciesId); add(t.seed);
        for (const auto& b : t.branches)
            for (const int32_t n : {b.x0, b.y0, b.z0, b.x1, b.y1, b.z1, b.startRadiusCm, b.endRadiusCm, b.parent}) add(uint32_t(n));
        for (const auto& l : t.leaves) {
            for (const int32_t n : {l.xCm, l.yCm, l.zCm, l.parentBranch}) add(uint32_t(n));
            add(l.radiusCm); add(l.variation);
        }
    }
    void add(const ArborGrowth& g) {
        for (const auto& n : g.nodes) {
            for (const int32_t v : {n.x, n.y, n.z, n.parent, n.radiusUm, n.chain}) add(uint32_t(v));
            add(uint64_t(n.load)); add(n.children);
        }
        for (size_t i = 0; i < g.chains.size(); ++i) {
            add(uint32_t(g.chainParent[i])); add(g.chains[i].size());
            for (const int32_t n : g.chains[i]) add(uint32_t(n));
        }
    }
};

struct Dice {
    uint64_t state;
    int operator()(int a, int b) {
        state = state * 6364136223846793005ull + 1442695040888963407ull;
        return a + int((state >> 33) % uint64_t(b - a + 1));
    }
};

static int failed = 0;
static void expect(const char* what, uint64_t got, uint64_t wanted) {
    if (got == wanted) return;
    std::printf("%s: %016llx instead of %016llx\n", what, static_cast<unsigned long long>(got), static_cast<unsigned long long>(wanted));
    ++failed;
}

static uint64_t species() {
    Digest d;
    for (const auto& s : arborSpecies()) {
        TreeProfile p;
        setGrownForm(p, s.name);
        const auto form = grownForm(p, 5);
        const auto g = growArbor(form, 5);
        std::vector<int32_t> owner;
        d.add(g);
        d.add(growthSkeleton(g, 3, &owner));
        for (const int32_t n : owner) d.add(uint32_t(n));
        d.add(growthSkeleton(g, 3, nullptr, 30));
        for (const auto lod : {TreeLOD::High, TreeLOD::Low, TreeLOD::Impostor}) d.add(generateTree(p, 9, lod));
        for (const char c : s.leaf) d.add(uint64_t(c));
        for (const char c : s.bark) d.add(uint64_t(c));
        d.add(s.sprigPermille); d.add(s.boughSides); d.add(s.boughPermille);
        for (const float t : s.barkTint) { uint32_t bits; std::memcpy(&bits, &t, 4); d.add(bits); }
    }
    return d.sum;
}

static uint64_t forms() {
    Digest d;
    Dice r{7};
    for (int k = 0; k < 60; ++k) {
        ArborGrowthForm f;
        f.crown = ArborCrown(r(0, 4)); f.heightCm = r(20, 3000); f.crownRadiusCm = r(5, 900); f.trunkRadiusCm = r(1, 80);
        f.crownBasePermille = uint32_t(r(0, 950)); f.bolePermille = uint32_t(r(0, 950)); f.masses = uint32_t(r(1, 64));
        f.massPermille = uint32_t(r(50, 1000)); f.lights = uint32_t(r(8, 1500)); f.hollowPermille = uint32_t(r(0, 990));
        f.limbs = uint32_t(r(1, 48)); f.limbLengthPermille = uint32_t(r(0, 1000)); f.limbRisePermille = uint32_t(r(0, 8000));
        f.stepCm = r(5, 60); f.wanderPermille = uint32_t(r(0, 600)); f.droopPermille = uint32_t(r(0, 1000));
        f.leanPermille = uint32_t(r(0, 500)); f.twigs = uint32_t(r(0, 4)); f.twigCm = r(2, 200); f.twigRisePermille = uint32_t(r(0, 2000));
        f.boughsPerWhorl = uint32_t(r(1, 16)); f.whorlCm = r(20, 300); f.boughRisePermille = uint32_t(r(0, 2000));
        f.taperPermille = uint32_t(r(200, 2000));
        d.add(growArbor(f, uint64_t(k) * 7919));
    }
    return d.sum;
}

static uint64_t recipes() {
    Digest d;
    Dice r{11};
    for (int k = 0; k < 2000; ++k) {
        TreeProfile p;
        p.speciesId = uint32_t(r(0, 2000000000)) * 2u + 1u; p.minHeightCm = r(95, 4000); p.maxHeightCm = p.minHeightCm + r(0, 3000);
        p.trunkRadiusCm = r(1, 45); p.crownStartPermille = uint32_t(r(0, 999)); p.primaryBranches = uint32_t(r(0, 40));
        p.branchLengthPermille = uint32_t(r(0, 2000)); p.branchRisePermille = uint32_t(r(0, 2000)); p.leafRadiusCm = uint32_t(r(0, 300));
        p.shape = CrownShape(r(0, 2));
        if (p.shape == CrownShape::Conifer) { p.whorlSize = uint32_t(r(1, 8)); p.roundedConiferCrown = r(0, 1); }
        p.secondaryBranches = uint32_t(r(0, 4)); p.branchDroopPermille = uint32_t(r(0, 1) * r(0, 2000)); p.roundedBroadleafCrown = r(0, 1);
        p.tertiaryBranches = uint32_t(r(0, 3)); p.canopyHabit = CanopyHabit(r(0, 2)); p.crownRoundnessPermille = uint32_t(r(0, 1000));
        p.terminalDroopPermille = uint32_t(r(0, 2000));
        const auto lod = TreeLOD(r(0, 3));
        const auto dead = uint32_t(r(0, 1005));
        try {
            const auto tree = generateTree(p, uint64_t(k) * 104729, lod);
            d.add(tree);
            d.add(senescentTree(tree, dead));
        } catch (const std::invalid_argument&) { d.add(uint64_t(k)); }
    }
    return d.sum;
}

int main() {
    expect("species", species(), 0x2015e2b8e3c08ed9);
    expect("forms", forms(), 0x3b4d0964fd285fcc);
    expect("recipes", recipes(), 0x1f48ef2a9ec00cf9);
    return failed != 0;
}

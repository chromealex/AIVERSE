// tree_mesh.fdg, tree_shoots.fdg and tree_life.fdg make what the C++ they took the place of made: the numbers are from that C++. Sums, not
// digests, because the last bit of a sine is another one on each system.
#include "engine/world/TerraWeaveArborCones.h"
#include "engine/world/TerraWeaveArborLife.h"
#include "engine/world/TerraWeaveTreeLimbColliders.h"
#include <cmath>
#include <cstdio>
#include <iterator>
using namespace nemi::terraweave;

struct Sums {
    const char* species;
    size_t points, corners, capsules, shoots, leaves, sprigs, cones;
    double bark, limbs, crown, life;
};

static double of(arbor_detail::V3 v) { return std::abs(v.x) + v.y + std::abs(v.z); }

static Sums sumsOf(const char* name) {
    const TreePreset& preset = *findBotanicalPreset(name);
    const auto tree = generateTree(preset.profile, 5, TreeLOD::High);
    auto look = botanicalArborMeshSettings(preset);
    Sums out{};
    out.species = name;
    const auto add = [&](const ArborMesh& m) {
        out.points += m.vertices.size();
        out.corners += m.indices.size();
        for (const auto& v : m.vertices) out.bark += std::hypot(v.x, v.z) + v.y + std::abs(v.nx) + v.ny + v.u + v.v + double(v.color & 255) + v.owner;
    };
    const auto limbs = [&](const std::vector<TreeLimbCapsule>& all) {
        out.capsules += all.size();
        for (const auto& c : all) out.limbs += of({c.ax, c.ay, c.az}) + of({c.bx, c.by, c.bz}) + c.radiusCm + double(c.branch);
    };
    for (const uint32_t dead : {0u, 500u}) {
        look.deadwoodPermille = dead;
        add(buildArborMesh(tree, look));
        limbs(treeLimbCapsules(tree, look));
    }
    look.deadwoodPermille = 0;
    const auto crown = buildArborShootLayout(tree, preset, look);
    out.shoots = crown.shoots.size();
    out.leaves = crown.leaves.size();
    for (const auto& s : crown.shoots) out.crown += of(s.baseCm) + of(s.midCm) + of(s.tipCm) + s.baseRadiusCm + s.tipRadiusCm;
    for (const auto& l : crown.leaves) out.crown += of(l.baseCm) + of(l.direction) + of(l.side) + l.lengthCm + l.widthCm + l.petioleCm;
    const auto sprigs = buildArborConiferSprigs(crown, preset);
    out.sprigs = sprigs.size();
    for (const auto& s : sprigs) out.crown += of(s.rootCm) + of(s.heading) + of(s.side) + s.sourceShoot;
    const auto cones = buildArborSeedCones(crown, preset);
    out.cones = cones.size();
    for (const auto& c : cones) out.crown += of(c.rootCm) + of(c.axis) + c.lengthCm + c.radiusCm + c.scaleCount;
    const auto plan = planArborLife(tree);
    for (const auto& b : plan.branches) out.life += b.attach + b.birth + b.grow + b.shedStart + b.shedWindow + b.finalKeep + b.depth;
    for (const uint32_t part : {200u, 1000u}) {
        const auto view = arborGrowthView(plan, {part, 1000, 700, part / 2, 1000 - part});
        for (size_t i = 0; i < view.visible.size(); ++i) out.life += view.visible[i] + view.startRadius[i] + view.endRadius[i] + view.tipTaper[i] + double(view.branchColor[i] & 255);
        for (size_t i = 0; i < view.leafAt.size(); ++i) out.life += view.leafAt[i] + view.leafScale[i] + double(view.leafColor[i] & 255);
        out.life += view.moss + double(view.mossColor & 255);
        if (!look.naturalBroadleaf) continue;
        add(buildArborGrowthMesh(view, look));
        limbs(treeLimbCapsules(view, look));
    }
    return out;
}

static const Sums expected[] = {
    {"spruce", 23332, 62796, 30, 3465, 49848, 6638, 24, 26766204.4, 13847.591, 72006189.8, 166723.488},
    {"pine", 15214, 41904, 18, 3000, 47408, 7188, 24, 30437531, 13965.6603, 146354584, 105476.74},
    {"fir", 26914, 71904, 60, 3963, 32284, 7132, 16, 33349699.2, 35709.0194, 66074099.9, 196820.036},
    {"larch", 18724, 50904, 18, 530, 9788, 0, 24, 21676669.9, 8573.66991, 11007603.2, 132359.769},
    {"apple", 43341, 92616, 146, 2711, 12838, 0, 0, 27928656.8, 55368.0813, 9987355.28, 217068.397},
    {"maple", 60198, 130098, 246, 2576, 17088, 0, 0, 73497817.2, 288081.171, 27805352.8, 299958.048},
    {"willow", 61548, 136632, 317, 3755, 13201, 0, 0, 79736965.7, 460438.738, 29807053.2, 301216.192},
    {"birch", 61670, 123102, 115, 4050, 9295, 0, 0, 100635776, 142796.905, 32172561.3, 325712.924},
    {"poplar", 70140, 148974, 281, 4372, 15434, 0, 0, 123477101, 524165.713, 45929489.5, 351362.081},
    {"oak", 62975, 144012, 462, 3761, 13294, 0, 0, 100983883, 901075.1, 39218434.4, 300614.677},
};

int main() {
    int wrong = 0;
    for (const Sums& e : expected) {
        const Sums s = sumsOf(e.species);
        const auto near = [](double a, double b) { return std::abs(a - b) <= 1e-5 * std::abs(b) + 1e-6; };
        const bool same = s.points == e.points && s.corners == e.corners && s.capsules == e.capsules && s.shoots == e.shoots && s.leaves == e.leaves && s.sprigs == e.sprigs &&
                          s.cones == e.cones && near(s.bark, e.bark) && near(s.limbs, e.limbs) && near(s.crown, e.crown) && near(s.life, e.life);
        if (!same) {
            ++wrong;
            std::printf("    {\"%s\", %zu, %zu, %zu, %zu, %zu, %zu, %zu, %.9g, %.9g, %.9g, %.9g},\n", s.species, s.points, s.corners, s.capsules, s.shoots, s.leaves, s.sprigs, s.cones, s.bark, s.limbs,
                        s.crown, s.life);
        }
    }
    PlantEnvironment place;
    place.matureTicks = 100;
    place.lifespanTicks = 400;
    const auto ages = arborLifeKeyAges(place, 500, 44);
    if (ages.size() != 44 || ages.front() != 2 || ages.back() != 500) return 1;
    return wrong;
}

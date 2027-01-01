// tree_foliage.fdg draws the trees that the C++ it took the place of drew: the numbers are from that C++. Sums, not digests, because
// the last bit of a sine is another one on each system.
#include "engine/world/TerraWeaveArborGrowthMesh.h"
#include <cmath>
#include <cstdio>
using namespace nemi::terraweave;

struct Sums {
    size_t sprigs, points, corners;
    double light, place, normal, picture;
};

static ArborMesh woodOf(const ArborGrowth& g, const std::vector<int32_t>& owner, const GrownTierSettings& s) {
#ifdef NEMI_OLD_TREES // to make the table again from C++ outside of the tree
    ArborMesh out;
    appendGrownWood(out, g, owner, s);
    return out;
#else
    return buildGrownWood(g, owner, s);
#endif
}

static Sums sumsOf(const char* form) {
    TreeProfile p;
    setGrownForm(p, form);
    const auto g = growArbor(grownForm(p, 5), 5);
    std::vector<int32_t> owner;
    (void)growthSkeleton(g, 3, &owner);
    const auto sprigs = growthSprigs(g, owner, 4);
    Sums out{sprigs.size(), 0, 0, 0, 0, 0, 0};
    for (const auto& s : sprigs) out.light += s.open;
    const auto add = [&](const ArborMesh& m) {
        out.points += m.vertices.size();
        out.corners += m.indices.size();
        for (const auto& v : m.vertices) {
            out.place += std::hypot(v.x, v.z) + v.y;
            out.normal += std::abs(v.nx) + v.ny + std::abs(v.nz);
            out.picture += v.u + v.v + double(v.color & 255) + double(v.color >> 24) + v.owner;
        }
        for (const uint32_t i : m.indices) if (i >= m.vertices.size()) out.corners = 0;
    };
    for (const auto level : {TreeLOD::High, TreeLOD::Medium, TreeLOD::Low}) {
        add(buildGrownMesh(g, owner, sprigs, grownTier(level, 40, sprigs.size())));
        add(woodOf(g, owner, bareTier(level, float(g.form.trunkRadiusCm))));
    }
    return out;
}

static const struct {
    const char* form;
    Sums wanted;
} kTrees[] = {
    {"oak", {8604, 40279, 79866, 5483.0, 31289276.4, 51120.9, 15770310.1}},
    {"umbrella-acacia", {15575, 42309, 88878, 9980.8, 45422680.2, 52569.1, 17408182.8}},
    {"spruce", {6223, 48449, 97872, 4164.5, 24759899.8, 59505.1, 19509507.1}},
    {"shrub", {7091, 38008, 70992, 4584.2, 30120399.6, 47722.7, 15649959.8}},
    {"palm", {223, 11524, 43896, 221.8, 9313631.8, 13662.4, 3883113.2}},
    {"birch", {3823, 38217, 77532, 3187.5, 26114368.9, 46241.5, 15521892.4}},
};

static bool near(double a, double b) { return std::abs(a - b) <= std::abs(b) * .0005 + .5; }

int main(int count, char**) {
    int failed = 0;
    for (const auto& [form, w] : kTrees) {
        const Sums s = sumsOf(form);
        if (count > 1) std::printf("    {\"%s\", {%zu, %zu, %zu, %.1f, %.1f, %.1f, %.1f}},\n", form, s.sprigs, s.points, s.corners, s.light, s.place, s.normal, s.picture);
        else if (s.sprigs != w.sprigs || s.points != w.points || s.corners != w.corners || !near(s.light, w.light) || !near(s.place, w.place) ||
                 !near(s.normal, w.normal) || !near(s.picture, w.picture)) {
            std::printf("%s: %zu sprigs, %zu points, %zu corners, %.1f %.1f %.1f %.1f\n", form, s.sprigs, s.points, s.corners, s.light, s.place, s.normal, s.picture);
            ++failed;
        }
    }
    return failed != 0;
}

// Walls of neighbouring blocks of caves in different detail (engine/fledge/cave_seam.fdg): what is cut to fit
// is compared with digests of the C++ that was here before, to the bit.
#include <cstdio>
#include <cstring>
#include <random>

#include "engine/world/TerraWeaveCavernsLodWeld.h"
#include "engine/world/TerraWeaveCavernsMixedLodPlan.h"

using namespace nemi;
using namespace nemi::terraweave;
using namespace nemi::terraweave::caverns;

namespace {
uint64_t sum = 14695981039346656037ull;
int bad = 0;
void add(uint64_t v) {
    sum = (sum ^ v) * 1099511628211ull;
    sum ^= sum >> 29;
}
void check(const char* name, uint64_t expected) {
    if (sum != expected) std::printf("%s: 0x%016llxull\n", name, static_cast<unsigned long long>(sum)), ++bad;
    sum = 14695981039346656037ull;
}
void add(const CaveMesh& m) {
    add(m.vertices.size());
    for (const auto& v : m.vertices) {
        uint32_t w[6];
        std::memcpy(w, &v, 24);
        for (auto x : w) add(x);
    }
    for (auto i : m.indices) add(i);
}
struct Dice {
    std::mt19937_64 next;
    int64_t operator()(int64_t a, int64_t b) { return a + int64_t(next() % uint64_t(b - a + 1)); }
};
// A block with walls that end at one side in a line of pieces, each cut in `parts`.
CaveMesh wall(ChunkKey3 k, unsigned axis, bool high, std::vector<std::pair<int, int>> line, int parts, int span, int off) {
    CaveMesh m;
    m.key = k;
    auto put = [&](double a, double u, double v) {
        float c[3];
        int j = 0;
        for (unsigned d = 0; d < 3; ++d) c[d] = float((d == axis ? a : (j++ ? v : u)) / 100);
        m.vertices.push_back({c[0], c[1], c[2], float(u / 500), 1, float(v / 900)});
        m.indices.push_back(uint32_t(m.indices.size()));
    };
    double at = high ? span : 0, in = high ? span - 150 : 150;
    for (size_t i = 0; i + 1 < line.size(); ++i)
        for (int p = 0; p < parts; ++p) {
            auto L = [&](int q) {
                return std::pair<double, double>(line[i].first + double(line[i + 1].first - line[i].first) * q / parts,
                                                 line[i].second + double(line[i + 1].second - line[i].second) * q / parts);
            };
            auto a = L(p), b = L(p + 1);
            put(at, a.first, a.second);
            put(at, b.first, b.second);
            put(in, a.first + off, a.second);
            if (p % 2) {
                put(in, a.first + off, a.second);
                put(at, b.first, b.second);
                put(in, b.first, b.second + 40);
            }
        }
    return m;
}
}  // namespace

int main() {
    Dice random{std::mt19937_64(9)};
    auto R = [&](int a, int b) { return int(random(a, b)); };
    auto r = [&] { return random.next(); };
    auto shuffle = [&](auto& list) {
        for (size_t i = list.size(); i > 1; --i) std::swap(list[i - 1], list[r() % i]);
    };
    std::vector<std::vector<CaveCertifiedChunk>> G;
    std::vector<Settings> S;
    for (int i = 0; i < 8; ++i) {
        Settings s;
        s.seed = r();
        s.cellCm = R(900, 3000);
        s.tunnelRadiusCm = s.cellCm / 5;
        s.chamberRadiusCm = s.cellCm / 3;
        s.tunnelChance = 700;
        s.chamberChance = 400;
        s.minYcm = -200000;
        s.maxYcm = -300;
        S.push_back(s);
        std::vector<CaveCertifiedChunk> g;
        for (int x = 0; x < 3; ++x)
            for (int y = 0; y < 3; ++y)
                for (int z = 0; z < 3; ++z) {
                    if (i > 3 && r() % 4 == 0) continue;
                    int res = i < 2 ? 16 : (r() % 2 ? 16 : 8) >> (i == 7 ? int(r() % 2) : 0);
                    g.push_back(
                        {generateCaveMesh(s, {x - 1, y - 4, z}, res, 3200 / res), uint32_t(res), 3200 / res, uint64_t(i == 6 ? 1 + r() % 2 : 1), 1});
                }
        shuffle(g);
        G.push_back(g);
    }
    for (auto& g : G) {
        WeldResult w;
        for (auto& c : g) {
            {
                w = weldCaveMesh(c.mesh);
            }
            add(w.mesh);
            add(w.merged);
            add(w.degenerates);
        }
    }
    check("weld", 0xb65eb8c4b5077353ull);
    auto plan = [&](std::vector<CaveCertifiedChunk>& g) {
        CaveMixedLodPlan p;
        { p = planCaveMixedLodVisual(g); }
        add(p.sourceConflict);
        for (auto& f : p.faces) {
            add(f.keys.negative.x * 9 + f.keys.negative.y * 3 + f.keys.negative.z);
            add(f.keys.positive.x * 9 + f.keys.positive.y * 3 + f.keys.positive.z);
            add(f.axis);
            add(int(f.decision));
            add(f.targetResolution);
            add(f.targetSpacingCm);
        }
        for (auto& [k, q] : p.rebuild) {
            add(k.x * 9 + k.y * 3 + k.z);
            add(q.resolution);
            add(q.spacingCm);
            add(q.sourceRevision);
        }
        for (auto& [k, c] : p.visual) {
            add(k.x * 9 + k.y * 3 + k.z);
            add(c.mesh);
        }
        return p;
    };
    for (auto& g : G) plan(g);
    check("plan", 0x09bff6aeb6234686ull);
    for (auto& g : G)
        for (size_t i = 0; i < g.size(); ++i)
            for (size_t j = 0; j < g.size(); ++j) {
                auto a = g[i].mesh.key, b = g[j].mesh.key;
                if (std::abs(a.x - b.x) + std::abs(a.y - b.y) + std::abs(a.z - b.z) != 1) continue;
                CaveFaceResolution f;
                { f = resolveCaveFaceLod({&g[i].mesh, g[i].resolution, g[i].spacingCm, &g[j].mesh, g[j].resolution, g[j].spacingCm}); }
                add(int(f.decision));
                add(f.axis);
                add(f.commonResolution);
                add(f.firstMesh);
                add(f.secondMesh);
                if (g[i].resolution == g[j].resolution && a.x + a.y + a.z < b.x + b.y + b.z) {
                    auto q = auditCaveSameLodSeam(g[i].mesh, g[j].mesh, g[i].resolution, g[i].spacingCm, f.axis);
                    add(q.leftBoundaryEdges);
                    add(q.rightBoundaryEdges);
                    add(q.unmatchedLeft);
                    add(q.unmatchedRight);
                }
            }
    check("faces", 0x6b3d4245a391bfcdull);
    for (int i = 0; i < 3000; ++i) {
        std::vector<std::pair<int, int>> line;
        int n = R(2, 7);
        int parts = R(1, 4);
        int u = R(0, 40) * 12, v = R(0, 40) * 12;
        for (int k = 0; k < n; ++k) {
            line.push_back({u, v});
            u += R(-3, 6) * 12;
            v += R(-3, 6) * 12;
        }
        auto fl = line;
        if (i % 5 == 0) fl[R(0, n - 1)].first += 12;
        if (i % 7 == 0) fl.pop_back();
        if (fl.size() < 2) continue;
        unsigned axis = i % 3;
        bool high = i % 2;
        ChunkKey3 a{R(-9, 9), R(-9, 9), R(-9, 9)}, b = a;
        (axis == 0 ? b.x : axis == 1 ? b.y : b.z) += high ? 1 : -1;
        auto c = wall(a, axis, high, line, 1, 800, R(0, 30)), f = wall(b, axis, !high, fl, parts, 800, R(0, 9));
        CaveTransitionResult q;
        { q = stitchCaveCollinearBoundary(c, 4, 200, f, 8, 100, axis); }
        add(q.supported);
        if (q.supported) add(q.splitTriangles);
        add(q.coarseStitched);
        std::vector<CaveCertifiedChunk> g{{c, 4, 200, 1, 1}, {f, 8, 100, 1, 1}};
        plan(g);
    }
    check("stitch", 0x72db17629033757dull);
    for (int i = 0; i < 300; ++i) {
        std::vector<CaveLodEntry> e;
        for (int x = 0; x < 5; ++x)
            for (int y = 0; y < 5; ++y)
                for (int z = 0; z < 4; ++z)
                    if (r() % 3 == 0) {
                        int k = 1 << R(0, 3);
                        e.push_back({{x - 2, y, z - 9}, uint32_t(8 * k), 800 / k});
                    }
        shuffle(e);
        CaveLodPlan p;
        { p = planCaveSeamSafeLod(e); }
        add(p.promoted);
        for (auto& q : p.entries) {
            add(q.key.x * 99 + q.key.y * 9 + q.key.z);
            add(q.resolution);
            add(q.spacingCm);
        }
    }
    check("lods", 0xc897b5b409852584ull);
    if (!bad) std::puts("ok");
    return bad != 0;
}

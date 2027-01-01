// Caves (engine/fledge/cave_field.fdg, cave_mesh.fdg, cave_index.fdg): places, walls, shafts, rays and room to stand
// is compared with digests of the C++ that was here before, to the bit.
#include <cstdio>
#include <cstring>
#include <random>

#include "engine/world/TerraWeaveCavernsNavigationData.h"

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
}  // namespace

int main() {
    Dice R{std::mt19937_64(5)};
    std::vector<Settings> S;
    for (int i = 0; i < 12; ++i) {
        Settings s;
        s.seed = R.next();
        if (i) {
            s.cellCm = int(R(100, 10000));
            s.tunnelRadiusCm = int(R(1, s.cellCm / 3));
            s.chamberRadiusCm = int(R(1, s.cellCm / 2));
            s.tunnelChance = uint32_t(R(0, 1000));
            s.chamberChance = uint32_t(R(0, 1000));
            s.minYcm = R(-200000, -20000);
            s.maxYcm = R(-9000, 500);
        }
        S.push_back(s);
    }
    std::vector<std::shared_ptr<CaveVolumeSnapshot>> W;
    for (auto& s : S)
        for (int big = 0; big < 2; ++big) {
            auto w = std::make_shared<CaveVolumeSnapshot>();
            w->settings = s;
            int n = big ? 1500 : 12, m = big ? 60 : 2;
            for (int i = 0; i < n; ++i)
                w->stamps.push_back({uint64_t(i),
                                     {R(-20000, 20000), R(-9000, 300), R(-20000, 20000)},
                                     int32_t(i % 9 == 0 ? R(1000, 20000) : R(1, 900)),
                                     i % 3 ? CaveStampMode::Carve : CaveStampMode::Fill});
            for (int i = 0; i < m; ++i) {
                int64_t y = R(-9000, -1000);
                w->entrances.push_back({uint64_t(i), R(-20000, 20000), R(-20000, 20000), R(0, 200), y, int32_t(R(50, 900))});
            }
            canonicalizeCaveSnapshot(*w);
            W.push_back(w);
        }
    std::vector<std::vector<PointCm>> P(S.size());
    for (size_t k = 0; k < S.size(); ++k)
        for (int i = 0; i < 4000; ++i) P[k].push_back({R(-30000, 30000), R(-10000, 600), R(-30000, 30000)});
    for (auto& p : P)
        for (int i = 0; i < 50; ++i) p.push_back({R(-kLimitCm, kLimitCm), R(-200000, 0), R(-kLimitCm, kLimitCm)});
    {
        for (size_t k = 0; k < S.size(); ++k)
            for (auto p : P[k]) add(isVoid(S[k], p));
        check("void", 0x34590632851b40b3ull);
    }
    {
        for (auto& s : S)
            for (int i = 0; i < 6; ++i)
                for (auto b : generateChunk(s, {i - 3, -1 - i % 3, i % 4 - 2}, 16, 100 + i * 90).voidMask) add(b);
        check("chunk", 0xd1cd8fb533950f7dull);
    }
    {
        for (size_t k = 0; k < S.size(); ++k)
            for (auto p : P[k]) add(uint64_t(caveFieldCm(S[k], p)));
        check("field", 0xbd7c7a9d14da3300ull);
    }
    {
        for (size_t k = 0; k < W.size(); ++k)
            for (int i = 0; i < 300; ++i) add(uint64_t(caveSnapshotFieldCm(*W[k], P[k / 2][size_t(i)])));
        check("snapshot", 0xe608dcba4794c4b5ull);
    }
    std::vector<std::unique_ptr<CaveSnapshotSpatialIndex>> X;
    {
        for (auto& w : W) X.push_back(std::make_unique<CaveSnapshotSpatialIndex>(w));
        check("index", 0xcbf29ce484222325ull);
    }
    {
        for (size_t k = 0; k < X.size(); ++k)
            for (auto p : P[k / 2]) add(uint64_t(X[k]->field(p)));
        check("indexed", 0x143d27ad64044a93ull);
    }
    {
        for (auto& s : S)
            for (int i = 0; i < 4; ++i) add(generateCaveMesh(s, {i - 2, -1 - i, 1 - i}, 16, 100 + i * 50));
        check("mesh16", 0xdb9f3c6572e62388ull);
    }
    {
        for (auto& s : S) add(generateCaveMesh(s, {-1, -1, 0}, 33, 77));
        check("mesh33", 0x3d0fd0816126c02aull);
    }
    {
        for (size_t k = 0; k < W.size(); ++k)
            for (int i = 0; i < 3; ++i) add(generateCaveSnapshotMesh(*W[k], {i - 1, -1 - i, -i}, 12, 150));
        check("meshW", 0xfb6250e61d7fa8d5ull);
    }
    {
        for (size_t k = 0; k < X.size(); ++k)
            for (int i = 0; i < 3; ++i) add(generateCaveIndexedSnapshotMesh(*X[k], {i - 1, -1 - i, -i}, 12, 150));
        check("meshX", 0xfb6250e61d7fa8d5ull);
    }
    {
        for (int i = 0; i < 6; ++i)
            add(generateCaveMeshSampled(S[0], {i - 3, -1, 0}, 10, 200,
                                        [&](PointCm p) { return int64_t((p.x * p.x / 50 + p.y * 7 + p.z * p.z / 40) % 3000 - 1500); }));
        check("meshBy", 0x8ce7aa17f06eb886ull);
    }
    {
        for (auto& s : S)
            for (int i = 0; i < 6; ++i) {
                EntranceSettings e;
                e.seed = R.next();
                e.spacingCm = int(R(2000, 9000));
                e.radiusCm = int(R(50, e.spacingCm / 4));
                e.maxDepthCm = int(R(600, 16000));
                e.depthStepCm = int(R(20, 300));
                e.chancePermille = uint32_t(R(0, 1000));
                for (auto& x : generateEntrances(
                         s, e, {-60000, -50000, 70000, 60000}, [](int64_t x, int64_t z) { return (x + z) / 90; },
                         [](int64_t x, int64_t z) { return (x ^ z) % 7 == 0; })) {
                    add(x.id);
                    add(x.xCm);
                    add(x.zCm);
                    add(x.surfaceYcm);
                    add(x.caveYcm);
                    add(x.radiusCm);
                }
            }
        check("shafts", 0x12af23ab501726cdull);
    }
    {
        for (size_t k = 0; k < X.size(); ++k)
            for (int i = 0; i < 60; ++i) {
                const int64_t a = R(1, 99), b = R(-99, 99), c = R(-99, 99), d = R(-99, 99), all = a * a + b * b + c * c + d * d, one = 1 << 20;
                CaveRayCm q{P[k / 2][size_t(i)], int32_t((a * a + b * b - c * c - d * d) * one / all), int32_t(2 * (b * c + a * d) * one / all),
                            int32_t(2 * (b * d - a * c) * one / all)};
                auto h = raycastCaveSurface(*X[k], q, 8000, 50);
                add(h ? h->distanceCm * 2 + h->enteringVoid : ~0ull);
                if (h) add(h->point.x + h->point.y + h->point.z);
            }
        check("ray", 0xbb784f7077697252ull);
    }
    {
        for (size_t k = 0; k < X.size(); k += 2)
            for (int i = 0; i < 20; ++i) {
                CaveRayCm q{P[k / 2][size_t(i)], 1 << 20, 0, 0};
                auto h = raycastCaveSurface(*W[k], q, 5000, 50);
                add(h ? h->distanceCm * 2 + h->enteringVoid : ~0ull);
            }
        check("rayS", 0xa87cf22f10908a53ull);
    }
    {
        for (size_t k = 0; k < X.size(); ++k) {
            CaveNavigationDataProvider d(std::shared_ptr<const CaveSnapshotSpatialIndex>(X[k].get(), [](auto*) {}));
            for (int i = 0; i < 700; ++i)
                for (int f = 0; f < 2; ++f) {
                    CaveAgentProfile a;
                    a.radiusCm = 20 + i % 40;
                    a.heightCm = 100 + i % 90;
                    a.traversal = f ? CaveTraversal::Flying : CaveTraversal::Ground;
                    auto c = d.sample(P[k / 2][size_t(i)], a);
                    add(c.traversable * 4 + c.hasFloor * 2);
                    add(d.hasSupport(P[k / 2][size_t(i)], a));
                }
        }
        check("stand", 0x23954e9d8c78baeeull);
    }
    {
        for (size_t k = 0; k < X.size(); ++k) {
            CaveNavigationDataProvider d(std::shared_ptr<const CaveSnapshotSpatialIndex>(X[k].get(), [](auto*) {}));
            for (int i = 0; i < 200; ++i) {
                CaveAgentProfile a;
                a.traversal = CaveTraversal::Flying;
                auto p = P[k / 2][size_t(i)];
                add(d.canTraverse(p, {p.x + 100, p.y, p.z + 50}, a));
            }
        }
        check("links", 0x2ff3497381732098ull);
    }
    if (!bad) std::puts("ok");
    return bad != 0;
}

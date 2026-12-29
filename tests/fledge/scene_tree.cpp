// Random scenes: entities come, go, hang on each other and move, with snapshots of the World and without. The digests are those of
// the C++ that engine/fledge/scene_tree.fdg replaced; they hold the order of the components too.
// They are for whole numbers: doubles may have another last bit on another machine.
#include <cstdio>
#include <cstring>
#include <vector>

#include "engine/sim/SceneHierarchy.h"
using namespace nemi;
static uint64_t H = 1469598103934665603ull;
static void h(const void* p, size_t n) {
    auto* b = (const uint8_t*)p;
    for (size_t i = 0; i < n; i++) {
        H ^= b[i];
        H *= 1099511628211ull;
    }
}
static void hu(uint64_t x) { h(&x, 8); }
static uint32_t S = 7;
static uint32_t r(uint32_t n) {
    S ^= S << 13;
    S ^= S >> 17;
    S ^= S << 5;
    return S % n;
}
static Real num() { return Real::fromRatio(int64_t(r(4001)) - 2000, 97); }
static LocalTransform loc() {
    LocalTransform t;
    t.position = {num(), num(), num()};
    if (r(2)) {
        static const int q[4][4] = {{3, 4, 0, 0}, {0, 3, 0, 4}, {4, 0, 3, 0}, {0, 0, -3, 4}};
        auto& k = q[r(4)];
        t.rotation = {Real::fromRatio(k[0], 5), Real::fromRatio(k[1], 5), Real::fromRatio(k[2], 5), Real::fromRatio(k[3], 5)};
    }
    if (r(3) == 0) t.scale = {Real::fromRatio(1 + r(30), 10), Real::fromRatio(1 + r(30), 10), Real::fromRatio(1 + r(30), 10)};
    return t;
}
template <class T>
static void pool(World& w) {
    w.eachExistingConst<T>([](Entity e, const T& t) {
        hu(e.packed());
        h(&t, sizeof t);
    });
    hu(w.countExisting<T>());
}
int main() {
    static constexpr uint64_t want[8] = {0x1e8302b160a8c224ull, 0xceeef45c52654b78ull, 0xe31f747c23899d88ull, 0xed21f993122e098dull,
                                         0xeb826744c0660fdfull, 0xf7d41227aa377254ull, 0xfdf04be74c14f442ull, 0x0b4c97917d6355f9ull};
    int bad = 0;
    for (int seed = 1; seed <= 400; seed++) {
        S = seed * 2654435761u | 1;
        World w;
        SceneHierarchy g;
        std::vector<Entity> all;
        bool cow = seed % 3 == 0;
        if (cow) w.enableCowSnapshots(true);
        std::vector<World> keep;
        uint32_t span = 2 + r(60);
        for (int step = 0; step < 300; step++) {
            Entity a = all.empty() ? kNullEntity : all[r(all.size())], b = all.empty() ? kNullEntity : all[r(all.size())];
            switch (r(12)) {
                case 0:
                case 1:
                case 2:
                    if (all.size() < span || r(3) == 0) {
                        auto e = w.create();
                        all.push_back(e);
                        hu(g.attach(w, e, loc()));
                    }
                    break;
                case 3:
                case 4:
                case 5:
                    hu(g.setParent(w, a, r(6) ? b : kNullEntity));
                    break;
                case 6:
                case 7:
                    hu(g.setLocal(w, a, loc()));
                    break;
                case 8:
                    g.invalidate(a);
                    break;
                case 9:
                    if (r(3) == 0) {
                        hu(g.detach(w, a));
                        if (r(2)) w.destroy(a);
                    }
                    break;
                case 10:
                    hu(g.update(w));
                    hu(g.lastVisited());
                    break;
                case 11: {
                    int k = r(8);
                    if (k == 0 && cow) {
                        keep.push_back(w);
                    } else if (k == 1 && !keep.empty()) {
                        w.copyFrom(keep[r(keep.size())]);
                        g.rebuild(w);
                        g.update(w);
                    } else if (k == 2) {
                        if (w.alive(a) && w.alive(b) && w.has<LocalTransform>(a)) w.add<Parent>(a, Parent{b});
                        g.rebuild(w);
                    }
                }
            }
            hu(g.size());
            if (step % 10 == 0) {
                pool<LocalTransform>(w);
                pool<Parent>(w);
                pool<WorldTransform>(w);
            }
        }
        g.update(w);
        pool<WorldTransform>(w);
        for (auto& k : keep) {
            pool<LocalTransform>(k);
            pool<WorldTransform>(k);
        }
        if (kDeterministicSimulation && seed % 50 == 0 && H != want[seed / 50 - 1]) {
            ++bad;
            printf("up to scene %d: %016llx\n", seed, (unsigned long long)H);
        }
    }
    // A place that somebody took away comes back, and with it what hangs on it.
    World w;
    SceneHierarchy g;
    Entity e[3];
    LocalTransform one;
    one.position.x = 1_fx;
    for (auto& x : e) {
        x = w.create();
        g.attach(w, x, one);
    }
    g.setParent(w, e[1], e[0]);
    g.setParent(w, e[2], e[1]);
    g.update(w);
    w.remove<WorldTransform>(e[1]);
    g.setLocal(w, e[0], one);
    if (g.update(w) != 3 || w.get<WorldTransform>(e[2]).position.x != 3_fx || g.update(w) != 0) {
        ++bad;
        puts("a lost place");
    }
    if (!bad) puts("scene_tree: ok");
    return bad;
}

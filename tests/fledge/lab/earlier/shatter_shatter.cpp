#include "engine/destruction/Destruction.h"
#include "engine/core/Hash.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <random>
using namespace nemi;
namespace ds = nemi::destruction;
namespace fr = nemi::fracture;
struct Dice {
    std::uint64_t s;
    std::uint32_t next() { s += 0x9e3779b97f4a7c15ull; std::uint64_t z = s; z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull; z = (z ^ (z >> 27)) * 0x94d049bb133111ebull; return std::uint32_t((z ^ (z >> 31)) >> 32); }
    int below(int n) { return int(next() % std::uint32_t(n)); }
    int in(int a, int b) { return a + below(b - a + 1); }
    bool one(int n) { return below(n) == 0; }
};
static void e(Hasher& h, Entity x) { h.u64(x.packed()); }
static void b(Hasher& h, const world::Bounds& x) { h.v3(x.min); h.v3(x.max); }
struct Seen { int hurt = 0, split = 0, loose = 0, bodies = 0, gone = 0, severed = 0, waiting = 0, chunks = 0, dropped = 0; };
static bool g_trace = false;
static std::uint64_t lookAll(const World& w, Seen& n);
static std::uint64_t look(const World& w, Seen& n) { const auto v = lookAll(w, n); if (g_trace) { static int k = 0; std::printf("t %d %016llx\n", k++, (unsigned long long)v); } return v; }
static std::uint64_t lookAll(const World& w, Seen& n) {
    Hasher h;
    struct P { Hasher& h; const char* n; ~P() { if (g_trace) std::printf("  %016llx\n", (unsigned long long)h.value()); } };
    w.eachExistingConst<ds::Chunk>([&](Entity x, const ds::Chunk& c) { e(h, x); e(h, c.owner); e(h, c.parent); h.u32(c.level); h.u32(c.dormant); h.u32(c.anchored); h.i64(c.health); h.i64(c.maxHealth); h.i64(c.armor); b(h, c.box); h.u32(c.mass); ++n.chunks; n.hurt += c.health < c.maxHealth; });
    if (g_trace) std::printf("  %016llx %d\n", (unsigned long long)h.value(), 26);
    w.eachExistingConst<fr::Member>([&](Entity x, const fr::Member& c) { e(h, x); h.u32(c.anchored); h.u32(c.broken); h.u32(c.detached); n.loose += c.detached; });
    if (g_trace) std::printf("  %016llx %d\n", (unsigned long long)h.value(), 28);
    w.eachExistingConst<fr::Bond>([&](Entity x, const fr::Bond& c) { if (g_trace) std::printf("bond %u:%u %u:%u %u:%u %lld %lld %d\n", x.index, x.gen, c.first.index, c.first.gen, c.second.index, c.second.gen, (long long)c.strength, (long long)c.damage, c.enabled); e(h, x); e(h, c.first); e(h, c.second); h.i64(c.strength); h.i64(c.damage); h.u32(c.enabled); n.severed += c.damage == c.strength; });
    if (g_trace) std::printf("  %016llx %d\n", (unsigned long long)h.value(), 30);
    w.eachExistingConst<fr::Collapse>([&](Entity x, const fr::Collapse& c) { e(h, x); h.u64(c.eventKey); h.u32(c.detachedTick); h.u32(int(c.delivery)); });
    if (g_trace) std::printf("  %016llx %d\n", (unsigned long long)h.value(), 32);
    w.eachExistingConst<ds::Breakage>([&](Entity x, const ds::Breakage& c) { e(h, x); h.u64(c.eventKey); h.u32(c.tick); h.u32(int(c.delivery)); });
    if (g_trace) std::printf("  %016llx %d\n", (unsigned long long)h.value(), 34);
    w.eachExistingConst<ds::PendingBond>([&](Entity x, const ds::PendingBond&) { e(h, x); ++n.waiting; });
    if (g_trace) std::printf("  %016llx %d\n", (unsigned long long)h.value(), 36);
    w.eachExistingConst<ds::SplitPiece>([&](Entity x, const ds::SplitPiece& c) { e(h, x); e(h, c.parent); h.u32(c.cell); });
    if (g_trace) std::printf("  %016llx %d\n", (unsigned long long)h.value(), 38);
    w.eachExistingConst<ds::SplitRecord>([&](Entity x, const ds::SplitRecord& c) { e(h, x); h.u64(c.key); h.u32(c.grid); h.u32(c.pieces); for (int v : c.focus) h.i32(v); h.i32(c.focusRadius); ++n.split; });
    if (g_trace) std::printf("  %016llx %d\n", (unsigned long long)h.value(), 40);
    w.eachExistingConst<ds::DirtyRegion>([&](Entity x, const ds::DirtyRegion& c) { e(h, x); h.u32(c.tick); h.u32(c.any); b(h, c.box); });
    if (g_trace) std::printf("  %016llx %d\n", (unsigned long long)h.value(), 42);
    w.eachExistingConst<ds::Settings>([&](Entity x, const ds::Settings& c) { e(h, x); h.u32(c.loadPending); });
    if (g_trace) std::printf("  %016llx %d\n", (unsigned long long)h.value(), 44);
    w.eachExistingConst<ds::DamageInbox>([&](Entity x, const ds::DamageInbox& c) { e(h, x); h.u64(c.lastKey); h.u64(c.requests.size() * 1000 + c.areas.size()); });
    if (g_trace) std::printf("  %016llx %d\n", (unsigned long long)h.value(), 46);
    w.eachExistingConst<ds::DebrisSettings>([&](Entity x, const ds::DebrisSettings& c) { e(h, x); h.u32(c.dropped); n.dropped += int(c.dropped); });
    if (g_trace) std::printf("  %016llx %d\n", (unsigned long long)h.value(), 48);
    w.eachExistingConst<ds::DebrisBody>([&](Entity x, const ds::DebrisBody& c) {
        e(h, x); e(h, c.owner); h.u64(c.key); h.u32(c.spawnTick); h.u32(c.mass); h.u32(c.external); h.u32(c.impact);
        for (int v : c.origin) h.i32(v);
        for (auto* q : {&c.state.pos, &c.state.sub, &c.state.vel, &c.state.half, &c.rotation, &c.spin}) for (int v : *q) h.i32(v);
        b(h, ds::debrisBox(c)); ++n.bodies;
    });
    if (g_trace) std::printf("  %016llx %d\n", (unsigned long long)h.value(), 55);
    w.eachExistingConst<ds::DebrisPiece>([&](Entity x, const ds::DebrisPiece& c) { e(h, x); e(h, c.body); h.u32(c.gone); b(h, ds::chunkBox(w, x)); n.gone += c.gone; });
    if (g_trace) std::printf("  %016llx %d\n", (unsigned long long)h.value(), 57);
    return h.value();
}
static std::uint64_t stage(int which, std::uint64_t seed, Seen& n) {
    Dice d{seed * 7919 + std::uint64_t(which)};
    World w;
    std::vector<Entity> junk;
    for (int i = d.below(40); i > 0; --i) junk.push_back(w.create());
    for (const Entity x : junk) if (d.one(2)) w.destroy(x);
    const Entity r = ds::ensureRoot(w);
    auto& s = w.get<ds::Settings>(r);
    s.sharedLoad = d.one(2); s.bendingLoad = d.one(2); s.loadPaths = !d.one(6);
    if (d.one(8)) s.maxChunks = std::uint32_t(d.in(20, 200));
    auto& f = w.get<ds::DebrisSettings>(r);
    f.brittle = d.one(3); f.splitOnDetach = d.one(3); f.groundY = Real::fromRatio(d.in(-300, 200), 100);
    if (d.one(3)) f.splitOnImpact = Real::fromRatio(d.in(10, 600), 100);
    if (d.one(2)) f.scatter = Real::fromRatio(d.in(0, 300), 100);
    if (d.one(3)) f.topple = d.in(0, 200);
    f.tumble = d.one(4) ? d.in(0, 2048) : 256;
    f.lifetime = d.one(2) ? std::uint32_t(d.in(3, 40)) : d.one(8) ? 0u : 1800u;
    if (d.one(5)) f.maxBodies = std::uint32_t(d.in(1, 30));
    if (d.one(6)) f.tickRate = std::uint32_t(d.in(8, 241));
    if (d.one(12)) f.gravity = Real::fromInt(d.in(-1, 30));
    f.external = d.one(5);
    Hasher all;
    std::vector<Entity> chunks, things;
    const int many = d.in(1, 3);
    for (int t = 0; t < many; ++t) {
        ds::Destructible kind; kind.debris = d.one(6) ? ds::DebrisMode::Cosmetic : ds::DebrisMode::Gameplay;
        const Entity o = ds::createDestructible(w, kind); things.push_back(o);
        if (!d.one(3)) {
            ds::RuntimeFracture p; p.pieces = std::uint32_t(d.in(d.one(20) ? 1 : 2, 12)); p.grid = std::uint32_t(d.in(2, 14)); p.maxLevel = std::uint16_t(d.in(1, 3)); p.minSize = Real::fromRatio(d.in(1, 100), 100); p.bondPerFace = d.in(1, 40);
            w.add<ds::RuntimeFracture>(o, p);
        }
        const int nx = d.in(1, 4), ny = d.in(1, 5), nz = d.in(1, 3), x0 = t * d.in(0, 6);
        std::vector<Entity> grid;
        const std::int64_t armor = d.one(3) ? d.in(0, 20) : 0;
        const int strong = d.in(1, 2000);
        for (int y = 0; y < ny; ++y) for (int z = 0; z < nz; ++z) for (int x = 0; x < nx; ++x) {
            ds::ChunkSpec c; c.health = d.in(1, 200); c.armor = armor; c.anchored = y == 0 && !d.one(4); c.mass = std::uint32_t(d.in(1, 300));
            const int lift = d.one(12) ? d.in(-40, 40) : 0, size = d.one(10) ? d.in(20, 99) : 100;
            c.box.min = {Real::fromRatio((x0 + x) * 100 + lift, 100), Real::fromRatio(y * 100 + lift, 100), Real::fromRatio(z * 100, 100)};
            c.box.max = {Real::fromRatio((x0 + x) * 100 + size + lift, 100), Real::fromRatio(y * 100 + size + lift, 100), Real::fromRatio(z * 100 + size, 100)};
            if (d.one(60)) c.health = d.in(-1, 0);
            if (d.one(200)) c.box.max.x = Real::fromInt(-5);
            const Entity g = ds::addChunk(w, o, c);
            all.u64(g.packed()); grid.push_back(g);
            if (!g.valid()) continue;
            chunks.push_back(g);
            if (d.one(5)) {  // children of its own
                std::vector<Entity> kids;
                const int k = d.in(1, 4);
                for (int i = 0; i < k; ++i) {
                    ds::ChunkSpec q = c; q.parent = g; q.health = d.in(1, 60); q.anchored = c.anchored && i == 0; q.mass = std::max(1u, c.mass / 4);
                    q.box.max.x = c.box.min.x + (c.box.max.x - c.box.min.x) * Real::fromRatio(i + 1, k); q.box.min.x = c.box.min.x + (c.box.max.x - c.box.min.x) * Real::fromRatio(i, k);
                    const Entity y1 = ds::addChunk(w, o, q);
                    all.u64(y1.packed());
                    if (y1.valid()) { kids.push_back(y1); chunks.push_back(y1); }
                }
                for (std::size_t i = 1; i < kids.size(); ++i) { const int st = d.in(1, 300); all.u64(ds::addBond(w, kids[i - 1], kids[i], st).packed()); }
                if (!kids.empty() && grid.size() > 1) { const int at = d.below(int(grid.size()) - 1), st = d.in(1, 300); all.u64(ds::addBond(w, kids[0], grid[std::size_t(at)], st).packed()); }
            }
            const std::size_t at = grid.size() - 1;
            const int s1 = d.in(1, strong), s2 = d.in(1, strong), s3 = d.in(0, strong);
            if (x > 0 && !d.one(9)) all.u64(ds::addBond(w, grid[at - 1], g, s1).packed());
            if (z > 0 && !d.one(9)) all.u64(ds::addBond(w, grid[at - std::size_t(nx)], g, s2).packed());
            if (y > 0 && !d.one(9)) all.u64(ds::addBond(w, grid[at - std::size_t(nx * nz)], g, s3).packed());
            if (y > 0 && d.one(9)) all.u64(ds::addBond(w, g, grid[at - std::size_t(nx * nz)], s1).packed());
        }
    }
    if (d.one(4)) w.enableCowSnapshots(true);
    std::optional<World> kept;
    std::uint64_t keptSum = 0;
    std::uint64_t key = 1;
    const int ticks = 24;
    for (int t = 1; t <= ticks; ++t) {
        for (int i = d.one(3) ? d.in(1, 4) : 0; i > 0 && !chunks.empty(); --i) {
            std::vector<Entity> live;
            w.eachExistingConst<ds::Chunk>([&](Entity x, const ds::Chunk&) { live.push_back(x); });
            const int at = d.below(int(live.size()));
            const int amount = d.one(30) ? 0 : d.in(1, 260), step = d.one(9) ? 0 : 1;
            key += std::uint64_t(step);
            all.u32(ds::applyDamage(w, {key, d.one(40) ? r : live[std::size_t(at)], amount}));
        }
        for (int i = d.one(4) ? d.in(1, 3) : 0; i > 0; --i) {
            ds::AreaDamageRequest q; key += 1; q.key = d.one(9) ? key - 1 : key;
            const int x = d.in(-200, 900), y = d.in(-100, 500), z = d.in(-100, 400);
            q.centre = {Real::fromRatio(x, 100), Real::fromRatio(y, 100), Real::fromRatio(z, 100)};
            q.radius = Real::fromRatio(d.one(20) ? 0 : d.in(1, 400), 100); q.amount = d.in(d.one(20) ? 0 : 1, 500);
            all.u32(ds::applyAreaDamage(w, q));
        }
        ds::applyStage(w, std::uint32_t(t)); all.u64(look(w, n));
        ds::loadStage(w, std::uint32_t(t));
        fr::advance(w, std::uint32_t(t));
        ds::publishStage(w, std::uint32_t(t)); all.u64(look(w, n));
        ds::debrisStage(w, std::uint32_t(t)); all.u64(look(w, n));
        for (const Entity x : ds::externalDebris(w)) {
            const int px = d.in(-500, 500), py = d.in(-500, 500), pz = d.in(-500, 500), q0 = d.in(-100, 100), q1 = d.in(-100, 100), q2 = d.in(-100, 100), q3 = d.in(-100, 100);
            const bool rest = d.one(3);
            all.u32(ds::setDebrisPose(w, x, {Real::fromRatio(px, 100), Real::fromRatio(py, 100), Real::fromRatio(pz, 100)}, {Real::fromRatio(q0, 100), Real::fromRatio(q1, 100), Real::fromRatio(q2, 100), Real::fromRatio(q3, 100)}, rest));
        }
        const auto events = ds::pending(w);
        for (const auto& v : events) { all.u64(v.chunk.packed()); all.u64(v.key); all.u32(int(v.kind)); if (d.one(3)) all.u32(ds::acknowledge(w, v)); }
        const auto st = ds::stats(w);
        for (const std::size_t v : {st.destructibles, st.chunks, st.active, st.dormant, st.broken, st.detached, st.pendingBonds, st.queuedDamage, st.pendingEvents, st.debrisBodies, st.restingBodies, st.externalBodies, st.goneChunks, st.droppedIslands}) all.u64(v);
        if (w.cowSnapshotsEnabled()) {
            Seen skip;
            if (kept && d.one(5)) { if (look(*kept, skip) != keptSum) { std::puts("SNAPSHOT CHANGED"); std::exit(1); } if (d.one(2)) w = *kept; }
            if (d.one(5)) { kept = w; keptSum = look(w, skip); }
        }
        if (d.one(12) && !junk.empty()) { junk.push_back(w.create()); if (d.one(2)) w.destroy(junk.back()); }
        if (d.one(80) && things.size() > 1) { if (w.alive(things.back())) w.destroy(things.back()); }
    }
    return all.value();
}
int main(int c, char** v) {
    const int runs = c > 1 ? std::atoi(v[1]) : 300;
    const std::uint64_t seed = c > 2 ? std::strtoull(v[2], nullptr, 10) : 1;
    Hasher sum; Seen n;
    g_trace = c > 3;
    for (int i = c > 3 ? std::atoi(v[3]) : 0; i < runs; ++i) { const auto x = stage(i, seed, n); sum.u64(x); std::printf("shatter %d %d %016llx\n", i, 72, (unsigned long long)x); }
    std::fprintf(stderr, "%016llx hurt %d split %d loose %d bodies %d gone %d severed %d waiting %d chunks %d dropped %d\n", (unsigned long long)sum.value(), n.hurt, n.split, n.loose, n.bodies, n.gone, n.severed, n.waiting, n.chunks, n.dropped);
}

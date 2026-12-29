#include "engine/destruction/Destruction.h"
struct Row { const void* data; std::int64_t len; };
extern "C" { Row lab_nemi_fdg_lab_break(Row); Row lab_nemi_fdg_lab_break_float(Row); }
#include <cstdio>
#include <cstring>
#include <memory>
using namespace nemi;
using namespace nemi::destruction;
using LoadedHash = PersistentEcsRegistry::LoadedHash;
using Bytes = std::string;
static std::uint64_t g = 1;
static std::uint64_t next() { g += 0x9e3779b97f4a7c15ull; auto z = g; z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull; z = (z ^ (z >> 27)) * 0x94d049bb133111ebull; return z ^ (z >> 31); }
static int upto(int n) { return int(next() % std::uint64_t(n)); }
static bool one(int n) { return upto(n) == 0; }
static Real num(int lo, int hi) { return Real::fromRatio(std::int64_t(lo) * 1024 + std::int64_t(next() % (std::uint64_t(hi - lo) * 1024 + 1)), 1024); }
template<class... A> static void put(Bytes& b, A... v) { Archive a(&b); a(v...); }
struct Host final {
    std::string name() const { return "lab"; }
    void setup(Simulation& s, const Json&, const Json&) { install(s); }
    void applyCommand(Simulation&, const Command&) {}
    void hashState(Simulation&, Hasher&) {}
    int result(Simulation&) { return 0; }
    bool serializeState(Simulation&, Archive& a) { return a.ok(); }
};
static const char* kParts[] = {"destruction.destructible", "destruction.chunk", "destruction.pending_bond", "destruction.breakage", "destruction.damage_inbox", "destruction.dirty_region", "destruction.settings", "destruction.root", "destruction.debris_settings", "destruction.debris_body", "destruction.debris_piece", "destruction.runtime_fracture", "destruction.split_piece", "destruction.split_record", "fracture.member", "fracture.bond", "fracture.collapse"};
static LoadedHash::Chunk chunkOf(Simulation& s, const std::string& id) { LoadedHash::Chunk c; if (!s.persistentEcs().captureSchema(s.world(), id, c)) { std::printf("no schema %s\n", id.c_str()); std::exit(3); } return c; }
struct Mark { std::size_t at; std::string what; };
static std::vector<Mark> marks;
static std::size_t kinds[20], sizes[12], cases, ticks, total;
static void boxOut(Bytes& o, const world::Bounds& b) { put(o, b.min.x, b.min.y, b.min.z, b.max.x, b.max.y, b.max.z); }

static bool run(std::uint64_t seed) {
    g = seed * 1000003; marks.clear();
    Bytes in, want;
    SimConfig cfg; 
    auto sim = std::make_unique<Simulation>(cfg, std::make_unique<Host>());
    sim->setup(Json::object(), Json::object());
    World& w = sim->world();
    const World& read = w;
    const auto start = [&](int k) { ++kinds[k]; put(in, std::uint8_t(k)); marks.push_back({want.size(), "op " + std::to_string(k) + " tick " + std::to_string(sim->tick())}); };
    const Entity r = root(read);
    std::uint64_t key = 1;
    if (!one(4)) { start(7); auto& s = w.get<Settings>(r); s.maxChunks = one(8) ? 20u : 4096u; s.loadPaths = !one(4); s.sharedLoad = one(2); s.bendingLoad = one(2); put(in, s.maxChunks, s.loadPaths, s.sharedLoad, s.bendingLoad); }
    if (!one(6)) { start(8); auto& f = w.get<DebrisSettings>(r); if (one(2)) f.gravity = num(0, 30); f.groundY = one(2) ? Real{} : num(-20, 2); f.restSpeed = num(0, 2); if (one(2)) f.scatter = num(0, 9); if (!one(3)) f.splitOnImpact = num(0, 5);
        f.bounce = upto(256); f.friction = upto(257); f.tumble = upto(2049); f.topple = one(2) ? 0 : upto(500); f.lifetime = one(5) ? 0u : std::uint32_t(1 + upto(60)); f.maxBodies = one(4) ? std::uint32_t(1 + upto(12)) : 512u; f.tickRate = std::uint32_t(10 + upto(90)); f.external = one(3); f.brittle = one(3); f.splitOnDetach = one(3);
        put(in, f.gravity, f.groundY, f.restSpeed, f.scatter, f.splitOnImpact, f.bounce, f.friction, f.tumble, f.topple, f.lifetime, f.maxBodies, f.tickRate, f.external, f.brittle, f.splitOnDetach); }
    std::vector<Entity> chunks, things, bonds;
    const auto entity = [&]() -> Entity { return chunks.empty() || one(40) ? (one(2) ? kNullEntity : Entity{std::uint32_t(upto(50)), std::uint32_t(upto(2))}) : chunks[std::size_t(upto(int(chunks.size())))]; };
    const auto addC = [&](Entity owner, const ChunkSpec& s) { start(2); put(in, owner, s.parent, s.health, s.armor, s.anchored, s.box.min, s.box.max, s.mass); const Entity e = addChunk(w, owner, s); put(want, e); if (e.valid()) chunks.push_back(e); return e; };
    const auto addB = [&](Entity a, Entity b, std::int64_t k) { start(3); put(in, a, b, k); const Entity e = addBond(w, a, b, k); put(want, e); if (e.valid()) bonds.push_back(e); };
    const auto build = [&] {
        Destructible d; d.asset = next(); d.material = std::uint32_t(next()); d.debris = DebrisMode(one(4) ? 1 : 0);
        start(1); put(in, d.asset, d.material, d.debris == DebrisMode::Cosmetic);
        const Entity t = createDestructible(w, d); put(want, t); things.push_back(t);
        if (!one(4)) { start(6); RuntimeFracture f; f.pieces = std::uint32_t(2 + upto(one(4) ? 30 : 8)); f.grid = std::uint32_t(2 + upto(12)); f.maxLevel = std::uint16_t(upto(4)); f.minSize = num(0, 2); f.bondPerFace = 1 + upto(9); w.add<RuntimeFracture>(t, f); put(in, t, f.pieces, f.grid, std::uint32_t(f.maxLevel), f.minSize, f.bondPerFace); }
        const int nx = 1 + upto(4), ny = 1 + upto(5), nz = 1 + upto(3); const Real side = num(1, 3); const Vec3 at{num(-20, 20), one(2) ? Real{} : num(0, 8), num(-20, 20)};
        std::vector<Entity> grid; const bool loose = one(8);
        for (int y = 0; y < ny; ++y) for (int z = 0; z < nz; ++z) for (int x = 0; x < nx; ++x) {
            ChunkSpec s; s.health = one(60) ? 0 : 1 + upto(200); s.armor = upto(20); s.anchored = y == 0 && !loose; s.mass = one(60) ? 0u : std::uint32_t(1 + upto(50));
            s.box.min = {at.x + side * Real::fromInt(x), at.y + side * Real::fromInt(y), at.z + side * Real::fromInt(z)}; s.box.max = {s.box.min.x + side, s.box.min.y + side, s.box.min.z + side};
            if (one(80)) std::swap(s.box.min, s.box.max);
            grid.push_back(addC(one(90) ? entity() : t, s));
            const Entity mother = grid.back();
            if (one(6) && mother.valid()) { std::vector<Entity> kids; const int k = 2 + upto(3); for (int i = 0; i < k; ++i) { ChunkSpec c = s; c.parent = mother; c.health = 1 + upto(40); c.box.min.x = s.box.min.x + side * Real::fromRatio(i, k); c.box.max.x = s.box.min.x + side * Real::fromRatio(i + 1, k); kids.push_back(addC(t, c)); }
                for (int i = 1; i < k; ++i) addB(kids[i - 1], kids[i], 1 + upto(300)); if (one(2) && grid.size() > 1) addB(kids[0], grid[grid.size() - 2], 1 + upto(300)); if (one(3)) { ChunkSpec c = s; c.parent = kids[0]; addC(t, c); } }
        }
        const auto id = [&](int x, int y, int z) { return grid[std::size_t((y * nz + z) * nx + x)]; };
        for (int y = 0; y < ny; ++y) for (int z = 0; z < nz; ++z) for (int x = 0; x < nx; ++x) {
            const auto k = [&] { return std::int64_t(one(60) ? 0 : 1 + upto(one(3) ? 60 : 900)); };
            if (x && !one(5)) addB(id(x - 1, y, z), id(x, y, z), k()); if (y && !one(8)) addB(id(x, y - 1, z), id(x, y, z), k()); if (z && !one(5)) addB(id(x, y, z - 1), id(x, y, z), k()); }
        if (one(3)) addB(entity(), entity(), 1 + upto(99));
    };
    build(); if (one(2)) build();
    const int many = 25 + upto(35);
    std::vector<Event> old;
    for (int t = 0; t < many; ++t) {
        chunks.clear(); read.eachExistingConst<Chunk>([&](Entity e, const Chunk&) { chunks.push_back(e); });
        if (one(25)) build();
        for (int k = upto(4); k > 0; --k) {
            if (one(3)) { start(4); DamageRequest d{one(12) ? key : ++key, entity(), one(20) ? -1 : 1 + upto(250)}; put(in, d.key, d.target, d.amount); put(want, applyDamage(w, d)); }
            if (one(3)) { start(5); AreaDamageRequest d; d.key = one(12) ? key : ++key; const Entity e = entity(); const auto* c = read.tryGetConst<Chunk>(e); d.centre = c && !one(6) ? c->box.min : Vec3{num(-30, 30), num(-2, 12), num(-30, 30)}; d.radius = one(20) ? Real{} : num(0, 5); d.amount = one(20) ? 0 : 1 + upto(300); put(in, d.key, d.centre, d.radius, d.amount); put(want, applyAreaDamage(w, d)); }
            if (one(3)) { start(12); const auto l = pending(read); put(want, std::uint32_t(l.size())); for (auto& e : l) put(want, std::uint8_t(e.kind), e.chunk, e.key, e.tick);
                std::vector<Event> tell(l.begin(), l.end()); if (!old.empty() && one(3)) tell.push_back(old[std::size_t(upto(int(old.size())))]);
                for (auto e : tell) if (one(3)) { if (one(20)) ++e.key; start(9); put(in, std::uint8_t(e.kind), e.chunk, e.key, e.tick); const bool ok = acknowledge(w, e); put(want, ok); sizes[0] += ok; old.push_back(e); } }
            if (one(6) && !old.empty()) { const auto e = old[std::size_t(upto(int(old.size())))]; start(17); const std::uint32_t now = std::uint32_t(sim->tick()); put(in, e.chunk, e.key, e.tick, now); const bool ok = fracture::rearmAfterRepair(w, {e.chunk, e.key, e.tick}, now); put(want, ok); sizes[1] += ok; }
            if (one(25)) { const Entity e = one(6) ? things[std::size_t(upto(int(things.size())))] : one(4) ? bonds.empty() ? kNullEntity : bonds[std::size_t(upto(int(bonds.size())))] : entity(); if (!(e == r)) { start(10); put(in, e); w.destroy(e); } }
            if (one(3)) { start(14); const Entity e = entity(); put(in, e); boxOut(want, chunkBox(read, e)); }
            if (one(6)) { start(15); const auto s = stats(read); for (auto v : {s.destructibles, s.chunks, s.active, s.dormant, s.broken, s.detached, s.pendingBonds, s.queuedDamage, s.pendingEvents, s.debrisBodies, s.restingBodies, s.externalBodies, s.goneChunks, s.droppedIslands}) put(want, std::int32_t(v)); if (auto b = dirtyRegion(read)) boxOut(want, *b); }
            if (one(6)) { start(18); const auto l = externalDebris(read); put(want, std::uint32_t(l.size())); for (Entity e : l) put(want, e); }
            std::vector<Entity> bodies; read.eachExistingConst<DebrisBody>([&](Entity e, const DebrisBody&) { bodies.push_back(e); });
            if (!bodies.empty() && one(2)) { const Entity e = bodies[std::size_t(upto(int(bodies.size())))]; const auto* b = read.tryGetConst<DebrisBody>(e);
                start(19); const Vec3 p{num(-9, 9), num(-9, 9), num(-9, 9)}; put(in, e, p); put(want, debrisOffset(*b)); boxOut(want, debrisBox(*b)); put(want, debrisTransform(*b, p));
                start(13); Vec3 c{num(-9, 9), num(-9, 9), num(-9, 9)}; if (one(30)) c.x = Real::fromInt(9000000); const std::array<Real, 4> q{num(-1, 1), num(-1, 1), num(-1, 1), num(-1, 1)}; const bool rest = one(3); put(in, e, c, q[0], q[1], q[2], q[3], rest); const bool ok = setDebrisPose(w, e, c, q, rest); put(want, ok); sizes[2] += ok; }
            if (one(8)) { auto c = chunkOf(*sim, kParts[upto(17)]); { World same = w; if (!sim->persistentEcs().restoreSchemas(same, {c})) continue; /* a pose may be one that no save takes back */ } if (c.bytes.size() > 4 && one(2)) { const auto q = std::size_t(4 + upto(int(c.bytes.size() - 4))); c.bytes[q] = char(one(2) ? next() : c.bytes[q] ^ (1 << upto(8))); } else if (one(5)) c.bytes.pop_back();
                // a break that has no order: entities that are not there are refused by both
                World copy = w; const bool ok = sim->persistentEcs().restoreSchemas(copy, {c});
                if (ok && (c.id == "destruction.root" || c.id == "destruction.settings" || c.id == "destruction.dirty_region" || c.id == "destruction.damage_inbox" || c.id == "destruction.debris_settings" || c.id == "destruction.chunk" || c.id == "destruction.debris_body") && c.bytes != chunkOf(*sim, c.id).bytes) continue; // the rules count on a root, and on boxes and states of their own
                start(16); put(in, c.id, std::uint32_t(c.bytes.size())); in += c.bytes; put(want, ok); if (ok) w = std::move(copy); ++sizes[ok ? 3 : 4]; }
        }
        start(11); const auto now = std::uint32_t(sim->tick()); put(in, now); sim->step(); ++ticks;
        for (auto id : kParts) { const auto c = chunkOf(*sim, id); marks.push_back({want.size(), std::string(id) + " @" + std::to_string(t)}); std::string name = id; put(want, name, std::uint32_t(c.bytes.size())); want += c.bytes; }
    }
    const auto s = stats(read); sizes[5] += s.chunks; sizes[6] += s.broken; sizes[7] += s.detached; sizes[8] += s.debrisBodies; sizes[9] += s.goneChunks; sizes[10] += read.countExisting<SplitPiece>(); sizes[11] += s.droppedIslands;
    ++cases;
    const Row data{in.data(), std::int64_t(in.size())};
#if NEMI_NUMERIC_FLOAT
    const Row got = lab_nemi_fdg_lab_break_float(data);
#else
    const Row got = lab_nemi_fdg_lab_break(data);
#endif
    total += want.size();
    const auto* b = static_cast<const char*>(got.data); const std::size_t n = std::size_t(got.len);
    if (n == want.size() && !std::memcmp(b, want.data(), n)) return true;
    std::size_t i = 0; while (i < n && i < want.size() && b[i] == want[i]) ++i;
    std::size_t m = 0; while (m + 1 < marks.size() && marks[m + 1].at <= i) ++m;
    std::printf("seed %llu differs at %zu: %zu into %s, sizes %zu %zu\n", (unsigned long long)seed, i, i - marks[m].at, marks[m].what.c_str(), n, want.size());
    for (std::size_t q = i & ~std::size_t(7); q + 8 <= std::min({n, want.size(), (i & ~std::size_t(7)) + 24}); q += 8) { std::int64_t x, y; std::memcpy(&x, &want[q], 8); std::memcpy(&y, &b[q], 8); std::printf("  %llx|%llx", (long long)x, (long long)y); }
    std::string tail(b + (n > 60 ? n - 60 : 0), b + n); for (char& c : tail) if (c < 32) c = '.'; std::printf("  end %s\n", tail.c_str());
    return false;
}
extern "C" void lab_nemi_fdg_on_error(void (*)(void*, const char*), void*);
int main(int argc, char** argv) {
    const std::uint64_t from = std::strtoull(argv[1], nullptr, 10), many = std::strtoull(argv[2], nullptr, 10);
    int wrong = 0; lab_nemi_fdg_on_error([](void*, const char* t) { std::printf("%s\n", t); }, nullptr);
    for (std::uint64_t s = from; s < from + many; ++s) if (!run(s) && ++wrong >= 5) break;
    std::printf("cases %zu ticks %zu bytes %zu wrong %d ops", cases, ticks, total, wrong);
    for (int i = 1; i < 20; ++i) std::printf(" %zu", kinds[i]);
    std::printf("\ntold %zu mended %zu posed %zu read %zu refused %zu chunks %zu broken %zu loose %zu bodies %zu gone %zu pieces %zu lost %zu\n", sizes[0], sizes[1], sizes[2], sizes[3], sizes[4], sizes[5], sizes[6], sizes[7], sizes[8], sizes[9], sizes[10], sizes[11]);
    return wrong != 0;
}

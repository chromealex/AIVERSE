#include "engine/world/PhysisPlanetSnowContacts.h"
#include "engine/physis/PhysisPlanarSnowContacts.h"
#include "engine/physis/PhysisSnowContactFootprint.h"
#include "engine/physis/PhysisIntegration.h"
#include "engine/physis/PhysisStreaming.h"
struct Row { const void* data; std::int64_t len; };
extern "C" { Row lab_nemi_fdg_lab_prints(Row); void lab_nemi_fdg_on_error(void (*)(void*, const char*), void*); }
#include <cstdio>
#include <cstring>
#include <memory>
using namespace nemi;
using namespace nemi::physis;
using LoadedHash = PersistentEcsRegistry::LoadedHash;
using Bytes = std::string;
static std::uint64_t g = 1;
static std::uint64_t next() { g += 0x9e3779b97f4a7c15ull; auto z = g; z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull; z = (z ^ (z >> 27)) * 0x94d049bb133111ebull; return z ^ (z >> 31); }
static int upto(int n) { return int(next() % std::uint64_t(n)); }
static bool one(int n) { return upto(n) == 0; }
static Real num(int lo, int hi) { return Real::fromRatio(std::int64_t(lo) * 1024 + std::int64_t(next() % (std::uint64_t(hi - lo) * 1024 + 1)), 1024); }
template<class... A> static void put(Bytes& b, A... v) { Archive a(&b); a(v...); }
struct Mark { std::size_t at; std::string what; };
static std::vector<Mark> marks;
static std::size_t kinds[20], sizes[12], cases, total;
#include <functional>
struct Host final {
    InstallOptions o; bool nature; std::function<void(Simulation&)> more;
    std::string name() const { return "lab"; }
    void setup(Simulation& s, const Json&, const Json&) { if (nature) install(s, o); more(s); }
    void applyCommand(Simulation&, const Command&) {}
    void hashState(Simulation&, Hasher&) {}
    int result(Simulation&) { return 0; }
    bool serializeState(Simulation&, Archive& a) { return a.ok(); }
};
static Vec3 unit(Vec3 d) { const Real l = fxSqrt(d.dot(d)); return l > Real{} ? Vec3{d.x / l, d.y / l, d.z / l} : Vec3{Real::fromInt(1), Real{}, Real{}}; }
static void rulesOut(Bytes& in, const SnowpackConfig& c) { put(in, c.tickRate, c.snowfallMmPerHour, c.meltMmPerHourPerC, c.compactMmPerHour, c.driftMmPerHour, c.freshDensityPermille, c.packedDensityPermille, c.windStartMps, c.windFullMps); }

static bool run(std::uint64_t seed) {
    g = seed * 1000003; marks.clear();
    Bytes in, want;
    const bool planet = one(2), nature = !planet || one(3);
    const std::uint32_t rate = std::uint32_t(1 + upto(30));
    SnowpackConfig snow; snow.tickRate = rate; if (!one(3)) { snow.snowfallMmPerHour = std::uint32_t(upto(100000)); snow.meltMmPerHourPerC = std::uint32_t(upto(2000)); snow.compactMmPerHour = std::uint32_t(upto(3000)); snow.driftMmPerHour = std::uint32_t(upto(100000)); }
    if (one(3)) { snow.freshDensityPermille = std::uint32_t(50 + upto(100)); snow.packedDensityPermille = std::uint32_t(200 + upto(600)); }
    SnowContactConfig press; press.subdivisions = std::uint32_t(one(4) ? 64 : 2 + upto(9)); if (!one(3)) { press.yieldPa = std::uint32_t(upto(9000)); press.fullPa = press.yieldPa + std::uint32_t(1 + upto(100000)); press.indentationMmPerSecond = std::uint32_t(upto(10000)); press.maxIndentationMm = std::uint32_t(upto(2000)); press.fillPermille = std::uint32_t(upto(1001)); }
    if (one(25)) press.subdivisions = 1;
    press.tickRate = rate;
    put(in, planet, rate); rulesOut(in, snow); put(in, press); put(in, nature);
    auto host = std::make_unique<Host>(); host->nature = nature; auto& o = host->o;
    o.climate.originX = upto(9) - 5; o.climate.originZ = upto(9) - 5; o.climate.width = 1 + upto(6); o.climate.height = 1 + upto(6); o.climate.cellSizeMeters = one(3) ? 1 + upto(3) : 1 + upto(40);
    o.climate.seed = next(); o.climate.baseTemperature = num(-20, 8); o.enableSnowpack = !planet; o.snowpack = snow;
    if (!planet && one(2)) { o.climate.width = 1 + upto(14); o.climate.height = 1 + upto(14); o.streamingChunkCells = 4 + upto(3); const int S = o.climate.cellSizeMeters; o.anchors.push_back({{num(o.climate.originX * S, (o.climate.originX + o.climate.width) * S), Real{}, num(o.climate.originZ * S, (o.climate.originZ + o.climate.height) * S)}, num(1, 4 * S)}); }
    if (nature) put(in, o.climate.originX, o.climate.originZ, o.climate.width, o.climate.height, o.climate.cellSizeMeters, o.climate.seed, o.climate.baseTemperature, o.streamingChunkCells);
    if (nature && o.streamingChunkCells) put(in, o.anchors[0].position, o.anchors[0].radiusMeters);
    auto s = std::make_shared<game::Surface>();
    std::vector<PlanetSnowSeed> seeds; bool good = true;
    if (planet) {
        const int many = 1 + upto(3); put(in, std::int32_t(many));
        for (int b = 0; b < many; ++b) { game::BodyDef d; d.id = one(25) ? "a" : std::string(1, char('c' - b)) + "body"; d.kind = one(5) ? game::BodyKind::Star : one(2) ? game::BodyKind::Moon : game::BodyKind::Planet; d.radius = num(1, one(9) ? 1600 : 200); d.faceSize = one(6) ? 0 : 1 + upto(7); s->bodies.push_back(d); put(in, d.id, std::int32_t(d.kind), d.radius, std::int32_t(d.faceSize)); }
        if (getenv("SHOW")) { for (auto& b : s->bodies) std::printf("%s kind %d r %f n %d; ", b.id.c_str(), int(b.kind), double(q16(b.radius)) / 65536, b.faceSize); std::printf("\n"); }
        s->build();
        for (auto& c : s->corners) c = std::int16_t(one(2) ? 0 : upto(200) - 100);
        for (auto c : s->corners) put(in, c);
        for (auto& b : s->bodies) for (int f = 0; f < 6; ++f) for (int y = 0; y < b.faceSize; ++y) for (int x = 0; x < b.faceSize; ++x) {
            if (b.kind == game::BodyKind::Star && !one(200)) continue;
            if (one(4)) continue;
            PlanetSnowSeed e; e.key = {b.id, f, x, y}; if (one(900)) e.key.x += 9;
            if (!one(4)) { e.initial.swe = one(8) ? num(0, 10) : num(0, 1); e.initial.depth = snowDepthFor(e.initial.swe, std::uint32_t(snow.freshDensityPermille + upto(int(snow.packedDensityPermille - snow.freshDensityPermille) + 1))); if (one(2000)) e.initial.depth = e.initial.depth + Real::fromInt(20); }
            seeds.push_back(e);
        }
        if (one(40) && !seeds.empty()) seeds.push_back(seeds[0]);
        for (std::size_t i = seeds.size(); i > 1; --i) std::swap(seeds[i - 1], seeds[std::size_t(upto(int(i)))]);
        put(in, std::int32_t(seeds.size())); for (auto& e : seeds) { put(in, e.key.bodyId, e.key.face, e.key.x, e.key.y, e.initial.swe, e.initial.depth); }
    }
    bool tracks = false;
    const PlanetSnowSurfaceProvider where = [s](const World&) { return std::shared_ptr<const game::Surface>(s); };
    host->more = [&](Simulation& simulation) {
    if (planet) {
        // tick 0 of the simulation: its systems are called by hand below
        try { installPlanetSnowpack(simulation, seeds, snow, where, [](const World&, const PlanetSnowSite&, std::uint64_t, PlanetSnowWeather&) { return false; }); } catch (const std::invalid_argument&) { good = false; }
        put(want, good);
    }
    if (good) { try { if (planet) installPlanetSnowContacts(simulation, where, press); else if (initializePlanarSnowContacts(simulation.world(), press)) registerSnowContactPersistence(simulation, press, SnowContactTopology::Plane, planarSnowContactTick, readPlanarSnowContactColumn); else throw std::invalid_argument(""); tracks = true; } catch (const std::invalid_argument&) {} put(want, tracks); }
    };
    SimConfig cfg; cfg.tickRate = int(rate);
    auto sim = std::make_unique<Simulation>(cfg, std::move(host));
    sim->setup(Json::object(), Json::object());
    World& w = sim->world(); const World& read = w;
    sizes[0] += !good; sizes[1] += !tracks;
    if (good && tracks) {
        std::vector<std::string> ids;
        if (planet) ids = {"physis.planet_snow_cell", "physis.planet_snowpack_state"}; else ids = {"physis.cell", "physis.atmosphere", "physis.surface", "physis.climate_zone", "physis.weather_front", "physis.material", "physis.state", "physis.snowpack_layer", "physis.snowpack_state"};
        if (o.streamingChunkCells) { ids.push_back("physis.active_chunks"); ids.push_back("physis.activity_anchor"); }
        ids.push_back("physis.snow_load_contact"); ids.push_back("physis.snow_contact_state");
        std::uint64_t now = 0;
        const auto start = [&](int k) { ++kinds[k]; put(in, std::uint8_t(k)); marks.push_back({want.size(), "op " + std::to_string(k) + " tick " + std::to_string(now)}); };
        const auto chunkOf = [&](const std::string& id) { LoadedHash::Chunk c; if (!sim->persistentEcs().captureSchema(w, id, c)) { std::printf("no schema %s\n", id.c_str()); std::exit(3); } return c; };
        const auto save = [&] { start(3); for (auto& id : ids) { const auto c = chunkOf(id); marks.push_back({want.size(), id + " @" + std::to_string(now)}); std::string n = id; put(want, n, std::uint32_t(c.bytes.size())); want += c.bytes; } };
        std::vector<Entity> slots, cells;
        for (int i = 4 + upto(8); i > 0; --i) { start(4); const Entity e = w.create(); w.add<SnowLoadContact>(e, SnowLoadContact{}); slots.push_back(e); put(want, e); }
        if (planet) read.eachExistingConst<PlanetSnowCell>([&](Entity e, const PlanetSnowCell&) { cells.push_back(e); }); else cells = read.resourceConst<State>()->cells;
        const auto place = [&](std::string& name) -> Vec3 {
            if (!planet) { const auto& c = o.climate; const int S = c.cellSizeMeters; return {num((c.originX) * S - 1, (c.originX + c.width) * S + 1), num(-9, 9), num(c.originZ * S - 1, (c.originZ + c.height) * S + 1)}; }
            const int b = upto(int(s->bodies.size())); name = one(20) ? "none" : s->bodies[std::size_t(b)].id;
            if (one(40)) return {num(-9, 9000), num(-3000, 3000), num(-9, 9)};
            if (one(60)) return game::Surface::anchor(b);
            return game::Surface::anchor(b) + unit({num(-1, 1), num(-1, 1), num(-1, 1)}) * (s->bodies[std::size_t(b)].radius + num(0, 3));
        };
        const auto look = [&](std::string name, Vec3 p) -> std::optional<SnowContactSite> {
            start(7); put(in, name, p); std::optional<SnowContactSite> out; const auto& st = *read.resourceConst<SnowContactState>();
            if (planet) { const auto l = locatePlanetSnowContact(read, *s, name, p); put(want, l.has_value()); if (l) { put(want, l->site, l->uRaw, l->vRaw, snowTrackDepthRaw(st, l->site)); out = l->site; } put(want, samplePlanetSnowTrackRelief(read, *s, name, p)); }
            else { out = locatePlanarSnowContact(read, p); put(want, out.has_value()); if (out) put(want, *out, snowTrackDepthRaw(st, *out)); }
            sizes[2] += out.has_value(); return out;
        };
        save();
        std::vector<Entity> last;
        const int many = 8 + upto(16);
        for (int t = 0; t < many; ++t) {
            // the snow of the next tick
            const std::uint64_t to = one(30) ? now : now + 1;
            if (planet) {
                start(1); put(in, to); const std::uint64_t salt = next(); const int stop = one(10) ? upto(60) : -1; int at = 0;
                const auto ask = [&](const World&, const PlanetSnowSite& c, std::uint64_t tick, PlanetSnowWeather& x) {
                    auto q = c; put(want, q.key.bodyId, q.key.face, q.key.x, q.key.y, q.body, q.cell, q.ground, q.up);
                    const bool ok = !(at == stop && salt % 3 == 0); put(in, ok); if (!ok) return false;
                    x.key = c.key; x.climateTick = tick; x.snowfall = one(2) ? Real{} : num(0, 1); x.temperature = num(-30, 10); x.freezingPoint = num(-2, 2); x.wind = one(9) ? Vec3{} : Vec3{num(-60, 60), num(-60, 60), num(-60, 60)};
                    if (at == stop) { if (salt % 3 == 1) x.wind.y = num(101, 900); else if (salt % 5 == 1) x.climateTick += 1; else x.snowfall = num(-3, 4); }
                    ++at; put(in, x.climateTick, x.snowfall, x.temperature, x.freezingPoint, x.wind); return true; };
                const auto r = advancePlanetSnowpack(w, *s, to, ask);
                put(want, r.has_value()); if (!r) { ++sizes[3]; continue; }
                put(want, r->before, r->after, r->accepted, r->rejected, r->melted, r->moved, std::uint64_t(r->transfers.size())); for (auto m : r->transfers) put(want, m.donor, m.receiver, m.water); sizes[4] += r->transfers.size();
            } else { if (to == now) continue; start(1); put(in, to); sim->step(); }
            now = to;
            // who presses
            std::vector<SnowLoadContact> loads;
            const auto load = [&](std::optional<SnowContactSite> at) { if (!at) return; SnowLoadContact c; c.site = *at; c.completedTick = now; c.normalLoadMilliN = one(12) ? 0 : next() % (one(3) ? 1000000000ull : 3000000ull); c.coveredAreaCm2 = 1 + next() % 40; c.active = true; if (one(200)) c.site.u = 5000; loads.push_back(c); };
            for (int k = upto(7); k > 0; --k) { std::string n; const Vec3 p = place(n); load(look(n, p)); if (one(3) && !loads.empty()) loads.push_back(loads.back()); }
            if (!cells.empty() && one(2)) { SnowContactRectangle r; r.column = one(30) ? kNullEntity : cells[std::size_t(upto(int(cells.size())))]; r.u0 = std::uint32_t(upto(65536)); r.v0 = std::uint32_t(upto(65536)); r.u1 = r.u0 + std::uint32_t(upto(one(4) ? 60000 : 9000)); r.v1 = r.v0 + std::uint32_t(upto(9000)); r.normalLoadMilliN = next() % 900000000;
                SnowContactColumnInput c; const bool there = planet ? readPlanetSnowContactColumn(read, *s, r.column, now, c) : readPlanarSnowContactColumn(read, r.column, now, c);
                const std::uint64_t area = there ? c.bulk.area : 4000;
                start(8); put(in, r.column, r.u0, r.v0, r.u1, r.v1, r.normalLoadMilliN, area, now); const auto l = rasterizeSnowContactRectangle(r, area, now, press); put(want, std::uint32_t(l ? l->size() : 0)); if (l) { for (auto& x : *l) { put(want, x.site, x.normalLoadMilliN, x.coveredAreaCm2); if (there) loads.push_back(x); } sizes[5] += l->size(); } }
            if (loads.size() > slots.size() && !one(6)) loads.resize(slots.size());
            { start(5); auto list = slots; if (one(30)) list.push_back(one(2) ? slots[0] : cells.empty() ? kNullEntity : cells[0]); const auto when = one(25) ? now + 1 : now; put(in, when, std::int32_t(list.size())); for (Entity e : list) put(in, e); put(in, std::int32_t(loads.size())); for (auto& l : loads) put(in, l); const bool ok = publishSnowContactSamples(w, when, list, loads); put(want, ok); sizes[6] += ok; }
            if (one(8)) { start(6); const Entity e = slots[std::size_t(upto(int(slots.size())))]; SnowLoadContact c; c.active = !one(4); c.completedTick = one(2) ? now : one(5) ? now + 1 : now / 2; c.site.column = one(6) || cells.empty() ? Entity{std::uint32_t(upto(90)), std::uint32_t(upto(2))} : cells[std::size_t(upto(int(cells.size())))]; c.site.u = std::uint16_t(upto(int(press.subdivisions) + (one(9) ? 1 : 0))); c.site.v = std::uint16_t(upto(int(press.subdivisions))); c.normalLoadMilliN = next() % 5000000000ull; c.coveredAreaCm2 = one(9) ? 0 : 1 + next() % 900; put(in, e, c); *w.tryGet<SnowLoadContact>(e) = c; }
            for (int k = 0; k < 4; ++k) {
                start(2); const auto at = one(20) ? now + 1 : now; put(in, at); const bool ok = planet ? advancePlanetSnowContacts(w, *s, at) : advancePlanarSnowContacts(w, at); put(want, ok); sizes[ok ? 7 : 8]++;
                if (ok) break;
                start(5); put(in, now, std::int32_t(slots.size())); for (Entity e : slots) put(in, e); put(in, std::int32_t(0)); put(want, publishSnowContactSamples(w, now, slots, {}));
            }
            if (one(3)) for (int k = upto(5); k > 0; --k) { std::string n; const Vec3 p = place(n); look(n, p); }
            if (planet && !cells.empty() && one(2)) { start(11); const Entity e = one(20) ? slots[0] : cells[std::size_t(upto(int(cells.size())))]; put(in, e); PlanetSnowSurfaceSample q; const bool ok = samplePlanetSnowpack(read, *s, e, q); put(want, ok); if (ok) put(want, q.site.ground, q.site.up, q.snowTop, q.snow.waterEquivalent, q.snow.depth, q.snow.density, q.snow.meltedSWE, q.areaCm2, q.water, q.melted, q.snow.climateTick); }
            if (planet && one(3)) { start(12); PlanetSnowKey k{one(9) ? "x" : s->bodies[0].id, upto(7) - (one(9) ? 1 : 0), upto(8), upto(8)}; put(in, k); const auto a = planetSnowReferenceArea(*s, k); put(want, a ? *a : std::uint64_t(0)); }
            if (planet && nature && one(2)) { start(13); PlanetSnowSite q; q.key = {"b", 1, 2, 3}; PlanetSnowWeatherMapping m; m.key = q.key; if (one(9)) m.key.x = 1; const auto& l = read.resourceConst<State>()->cells; m.climateCell = one(9) ? slots[0] : l[std::size_t(upto(int(l.size())))]; m.bodyWind = {num(-9, 9), num(-9, one(5) ? 400 : 9), num(-9, 9)}; const std::uint64_t when = one(6) ? 1 : 0; put(in, q.key, when, m.key, m.climateCell, m.bodyWind); PlanetSnowWeather x; const bool ok = readMappedPlanetSnowWeather(read, q, when, m, x); put(want, ok); if (ok) put(want, x.snowfall, x.temperature, x.freezingPoint); sizes[9] += ok; }
            if (one(40) && !cells.empty()) { start(9); const auto i = std::size_t(upto(int(cells.size()))); put(in, cells[i]); w.destroy(cells[i]); if (planet) cells.erase(cells.begin() + std::ptrdiff_t(i)); }
            if (one(3)) { const auto& id = ids[ids.size() - (one(3) ? 1 + std::size_t(upto(planet ? 4 : 2)) : 1)]; auto c = chunkOf(id);
                if (one(2) && c.bytes.size() > 4) { const auto q = std::size_t(4 + upto(int(c.bytes.size() - 4))); c.bytes[q] = char(one(2) ? next() : c.bytes[q] ^ (1 << upto(8))); } else if (one(4)) c.bytes.pop_back();
                World copy = w; bool ok = sim->persistentEcs().restoreSchemas(copy, {c});
                start(10); std::string n = c.id; put(in, n, std::uint32_t(c.bytes.size())); in += c.bytes; put(want, ok); if (ok) w = std::move(copy); ++sizes[ok ? 10 : 11]; }
            save();
        }
    }
    ++cases; total += want.size();
    const Row got = lab_nemi_fdg_lab_prints({in.data(), std::int64_t(in.size())});
    const auto* b = static_cast<const char*>(got.data); const std::size_t n = std::size_t(got.len);
    if (n == want.size() && !std::memcmp(b, want.data(), n)) return true;
    std::size_t i = 0; while (i < n && i < want.size() && b[i] == want[i]) ++i;
    std::size_t m = 0; while (m + 1 < marks.size() && marks[m + 1].at <= i) ++m;
    std::printf("seed %llu planet %d differs at %zu: %zu into %s, sizes %zu %zu\n", (unsigned long long)seed, planet, i, marks.empty() ? 0 : i - marks[m].at, marks.empty() ? "" : marks[m].what.c_str(), n, want.size());
    for (std::size_t q = i & ~std::size_t(7); q + 8 <= std::min({n, want.size(), (i & ~std::size_t(7)) + 24}); q += 8) { std::int64_t x, y; std::memcpy(&x, &want[q], 8); std::memcpy(&y, &b[q], 8); std::printf("  %llx|%llx", (long long)x, (long long)y); }
    std::string tail(b + (n > 60 ? n - 60 : 0), b + n); for (char& c : tail) if (c < 32) c = '.'; std::printf("  end %s\n", tail.c_str());
    return false;
}
int main(int argc, char** argv) {
    const std::uint64_t from = std::strtoull(argv[1], nullptr, 10), many = std::strtoull(argv[2], nullptr, 10);
    int wrong = 0; lab_nemi_fdg_on_error([](void*, const char* t) { std::printf("%s\n", t); }, nullptr);
    for (std::uint64_t s = from; s < from + many; ++s) if (!run(s) && ++wrong >= 5) break;
    std::printf("cases %zu bytes %zu wrong %d ops", cases, total, wrong);
    for (int i = 1; i < 14; ++i) std::printf(" %zu", kinds[i]);
    std::printf("\nno snow %zu no tracks %zu found %zu stopped %zu drifts %zu parts %zu published %zu pressed %zu refused %zu mapped %zu read %zu not read %zu\n", sizes[0], sizes[1], sizes[2], sizes[3], sizes[4], sizes[5], sizes[6], sizes[7], sizes[8], sizes[9], sizes[10], sizes[11]);
    return wrong != 0;
}

// Caves in planets and their way to the graphics card (engine/fledge/cave_planet.fdg, cave_show.fdg) against digests of the C++ that was here before.
#include <cmath>
#include <cstdio>
#include <random>

#include "engine/render/TerraWeaveCavernsGpuMesh.h"
#include "engine/render/TerraWeaveCavernsGpuUploadBudget.h"
#include "engine/render/TerraWeaveCavernsPresentationLeases.h"
#include "engine/render/TerraWeaveCavernsPreviewPacer.h"
#include "engine/world/TerraWeaveCavernsNavigationEnvironment.h"
#include "engine/world/TerraWeaveCavernsPlanetBodyCut.h"
#include "engine/world/TerraWeaveCavernsPlanetDemand.h"
#include "engine/world/TerraWeaveCavernsPlanetMotion.h"
#include "engine/world/TerraWeaveCavernsShaftMesh.h"

using namespace nemi;
using namespace nemi::terraweave::caverns;

namespace {
uint64_t sum = 14695981039346656037ull;
int bad = 0;
void add(uint64_t v) {
    sum = (sum ^ v) * 1099511628211ull;
    sum ^= sum >> 29;
}
void add(Vec3 v) { add(uint64_t(q16(v.x))), add(uint64_t(q16(v.y))), add(uint64_t(q16(v.z))); }
void check(const char* name, uint64_t expected) {
    if (sum != expected) std::printf("%s: 0x%016llxull\n", name, static_cast<unsigned long long>(sum)), ++bad;
    sum = 14695981039346656037ull;
}
struct Dice {
    std::mt19937_64 next;
    int64_t operator()(int64_t a, int64_t b) { return a + int64_t(next() % uint64_t(b - a + 1)); }
} R{std::mt19937_64(10)};
template <class F> void tried(F f) {
    try {
        f();
    } catch (const std::logic_error& e) { add(dynamic_cast<const std::length_error*>(&e) ? 7001 : dynamic_cast<const std::out_of_range*>(&e) ? 7002 : 7003); }
}
Vec3 place(int64_t far) { // in 1/1000
    Vec3 v;
    v.x = Real::fromRatio(R(-far, far), 1000), v.y = Real::fromRatio(R(-far, far), 1000), v.z = Real::fromRatio(R(-far, far), 1000);
    return v;
}

std::shared_ptr<const game::Surface> planets() {
    auto s = std::make_shared<game::Surface>();
    for (int i = 0; i < 2; ++i) {
        game::BodyDef b;
        b.id = i ? "moon" : "planet";
        b.radius = Real::fromInt(i ? 60 : 100);
        b.faceSize = 16;
        s->bodies.push_back(b);
    }
    s->build();
    return s;
}
CavePlanetAnchor anchor(int body) {
    CavePlanetAnchor a;
    a.bodyId = body ? "moon" : "planet";
    a.face = int32_t(R(0, 5));
    a.a = Real::fromRatio(R(0, 1600), 100);
    a.b = Real::fromRatio(R(0, 1600), 100);
    a.halfExtentCm = int32_t(R(100, body ? 700 : 1200));
    return a;
}
void axes(const std::shared_ptr<const game::Surface>& surface) {
    std::vector<CavePlanetFrame> all;
    int stands = 0, meets = 0;
    for (int n = 0; n < 400; ++n) {
        const auto f = CavePlanetFrame::make(surface, anchor(n % 3 == 0));
        add(f.east()), add(f.up()), add(f.south()), add(f.originBody());
        for (const auto& o : all) {
            const bool may = cavePlanetFramesMayOverlap(o, f);
            add(may), meets += may;
        }
        if (n < 60) all.push_back(f);
        for (int i = 0; i < 6; ++i) {
            World w;
            physis::GravitySettings g;
            Vec3 pull = place(i == 0 ? 12 : 9000);
            if (i == 1) pull = f.east() * Real::fromInt(-9);
            g.baseline = pull;
            w.setResource<physis::GravitySettings>(g);
            const auto b = cavePlanetMotionBasis(f, w, f.toSimulation({}));
            add(b.right), add(b.up), add(b.back), add(uint64_t(q16(b.magnitude))), add(b.groundedCompatible);
            stands += b.groundedCompatible;
        }
    }
    if (stands < 1000 || meets < 20) std::printf("axes: %d stand, %d meet\n", stands, meets), ++bad;
    check("axes", 0xf059fc781ad3183bull);
}
void charts(const std::shared_ptr<const game::Surface>& surface) {
    for (int n = 0; n < 3000; ++n) {
        CavePlanetAnchor a = anchor(0);
        a.halfExtentCm = int32_t(R(1, 4000));
        CavePlanetDemandConfig c;
        c.resolution = uint32_t(R(0, 20));
        c.spacingCm = R(0, 1) ? 0 : int32_t(R(1, 200)) * (R(0, 3) ? 25 : 1);
        c.maxVolumeSlots = size_t(R(0, 65));
        tried([&] { add(uint64_t(resolvePlanetDemandLattice(a, c).spacingCm)); });
        tried([&] {
            for (const auto& k : planetInteriorKeys(a, c)) add(uint64_t(k.x)), add(uint64_t(k.y)), add(uint64_t(k.z));
        });
    }
    size_t taken = 0, refused = 0;
    for (int n = 0; n < 400; ++n) {
        CavePlanetAuthoritySet set;
        std::vector<CavePlanetFrame> frames;
        for (uint64_t id = 1; id < 10; ++id) {
            if (!R(0, 3)) continue;
            CavePlanetAuthorityEntry e;
            e.id = id;
            e.region.anchor = anchor(int(R(0, 1)));
            e.authority.recipeId = planetCaveConfig(id, 1).recipeId;
            auto& s = e.authority.volume.settings;
            s.cellCm = 1000, s.tunnelRadiusCm = 100, s.chamberRadiusCm = 250;
            s.minYcm = -90, s.maxYcm = -10;
            frames.push_back(CavePlanetFrame::make(surface, e.region.anchor));
            set.regions.push_back(e);
        }
        std::vector<CavePlanetObserver> eyes;
        for (int64_t k = R(0, 3); k > 0 && !frames.empty(); --k) {
            const auto& f = frames[size_t(R(0, int64_t(frames.size()) - 1))];
            const Vec3 off = place(20000);
            eyes.push_back({int(R(0, 9) ? f.body() : 1 - f.body()), game::Surface::anchor(f.body()) + f.originBody() + off});
        }
        std::set<uint64_t> resident, pins;
        for (int64_t k = R(0, 4); k > 0; --k) resident.insert(uint64_t(R(1, 9)));
        for (int64_t k = R(0, 2); k > 0; --k) pins.insert(uint64_t(R(1, 10)));
        CavePlanetDemandConfig c;
        c.maxRegions = size_t(R(1, 8));
        c.maxVolumeSlots = size_t(R(8, 64));
        c.enterCm = int32_t(R(0, 3000));
        c.leaveCm = c.enterCm + int32_t(R(0, 1000));
        tried([&] {
            const auto d = selectPlanetCaveDemand(set, surface, eyes, resident, pins, c);
            for (const auto& [body, ids] : d.bodies) {
                add(body.size());
                for (const uint64_t id : ids) add(id), ++taken;
            }
            for (const uint64_t id : d.refused) add(id), ++refused;
            add(d.volumeSlots), add(d.pinnedOverflow);
        });
    }
    if (taken < 300 || refused < 50) std::printf("charts: %zu taken, %zu refused\n", taken, refused), ++bad;
    check("charts", 0xc12806a57de38d76ull);
}
void leaves() {
    int good = 0;
    for (int n = 0; n < 3000; ++n) {
        auto p = std::make_shared<CavePlanetCutPlan>();
        p->anchor = anchor(0);
        p->surfaceRevision = p->surfaceEpoch = p->authorityRevision = 1;
        for (int64_t k = R(1, 5); k > 0; --k) {
            CavePlanetCutSlot s;
            const int size = 1 << R(0, 2);
            s.key.face = int(R(R(0, 30) ? 0 : -1, 5)), s.key.x = int(R(0, 7)) * size, s.key.z = int(R(0, 7)) * size, s.key.size = size, s.key.level = int(R(0, 2));
            s.originalBody.resize(1);
            p->slots.emplace(s.key, s);
        }
        tried([&] { add(collectPlanetBodyCutSlots(singlePlanetBodyCut(p)).size()), ++good; });
    }
    if (good < 500 || good > 2980) std::printf("leaves: %d are good\n", good), ++bad;
    check("leaves", 0x0e4542f028c1282eull);
}
void costs() {
    for (int n = 0; n < 300; ++n) {
        auto w = std::make_shared<World>();
        CaveEnvironmentCostSettings s;
        s.baseCost = uint32_t(R(1, 100)), s.maxCost = s.baseCost + uint32_t(R(0, 300)), s.waterSurcharge = uint32_t(R(0, 90));
        const auto c = makeCaveEnvironmentCallbacks({1, 1, w}, s);
        for (int t = 0; t < 5; ++t) add(c.traversalCost({R(-900, 900), 0, 7}, CaveTraversal(t)));
    }
    check("costs", 0x911c877674b09ed0ull);
}
void frames() {
    for (int n = 0; n < 200; ++n) {
        CaveGpuUploadLimits l;
        l.maxSourceBytesPerFrame = uint64_t(R(1, 1000)), l.maxShardsPerFrame = uint32_t(R(1, 4)), l.maxRetiredScenes = uint32_t(R(1, 6));
        l.maxLiveSourceBytes = uint64_t(R(1, 3000)), l.maxLiveScenes = uint32_t(R(1, 9));
        CaveGpuUploadBudget b(l);
        CavePreviewPacer p(uint64_t(R(1, 5)));
        uint64_t frame = 0, epoch = 1;
        for (int i = 0; i < 80; ++i) {
            frame += uint64_t(R(0, 1));
            const uint64_t bytes = uint64_t(R(0, 700)), old = uint64_t(R(0, 6));
            add(b.admit(frame, bytes, old)), add(b.admitEmpty(frame, old)), add(b.admitLive(bytes * 4, old, bytes));
            const auto s = b.stats();
            add(s.frame), add(s.sourceBytes), add(s.uploads), add(s.refusedBytes), add(s.refusedPressure), add(s.refusedLiveBudget);
            if (!R(0, 20)) {
                epoch = uint64_t(R(0, 2));
                p.reset(epoch, size_t(R(0, 6)));
            }
            const uint64_t at = R(0, 50) ? frame : UINT64_MAX - 2;
            add(p.mayStage(epoch, at)), add(p.mayStage(1, at));
            if (R(0, 1)) tried([&] { p.staged(at); });
            else if (!R(0, 3)) p.failed(at);
            add(p.ready(epoch)), add(p.completed()), add(p.remaining()), add(p.failures()), add(p.retryAfterFrame());
        }
    }
    check("frames", 0x1ee85a23603a51d3ull);
}
void ways() {
    int paged = 0;
    for (int n = 0; n < 300; ++n) {
        CavePresentationLeases l(uint32_t(R(1, 6)));
        std::vector<CavePresentationTicket> all;
        for (int i = 0; i < 120; ++i) {
            if (all.empty() || !R(0, 6))
                tried([&] {
                    ChunkKey3 k;
                    k.x = R(0, 2), k.y = R(0, 1);
                    const uint64_t source = uint64_t(R(R(0, 9) ? 1 : 0, 4));
                    all.push_back(l.begin(k, source, uint64_t(R(1, 4))));
                    add(all.back().generation);
                });
            if (all.empty()) continue;
            const auto t = all[all.size() - 1 - size_t(R(0, std::min<int64_t>(4, int64_t(all.size()) - 1)))];
            switch (R(0, 7)) {
            case 0:
            case 1: add(l.confirmFallback(t)); break;
            case 2:
            case 3: add(l.confirmStrataPrepared(t)); break;
            case 4: add(l.activateStrata(t, R(0, 3) != 0)); break;
            case 5: add(l.deactivateStrata(t)); break;
            case 6: add(l.requestRetirement(t)); break;
            default: add(l.finishRetirement(t, R(0, 1) != 0)); break;
            }
            add(l.count()), add(uint64_t(l.route(t.key)));
            paged += l.route(t.key) == CavePresentationRoute::Strata;
            if (const auto s = l.snapshot(t.key))
                add(s->ticket.generation), add(s->ticket.sourceRevision), add(s->ticket.renderRevision), add(s->fallbackResident + 2 * s->strataPrepared + 4 * s->strataExclusive + 8 * s->retirementRequested);
        }
    }
    if (paged < 200) std::printf("ways: only %d paged\n", paged), ++bad;
    check("ways", 0xfc40a4016abfb08aull);
}
void tables() {
    for (int n = 0; n < 60; ++n) {
        std::vector<uint32_t> counts(size_t(R(0, 5000))), masks(counts.size()), out, table, ids;
        for (auto& c : counts) c = uint32_t(R(0, 12));
        for (auto& m : masks) m = uint32_t(R(0, 2) ? 0 : R(0, 255));
        add(gpuCavePrefix(counts, out));
        for (const uint32_t v : out) add(v);
        const uint32_t edges = gpuCaveEdgeTable(masks, table, ids);
        add(edges);
        for (const uint32_t v : table) add(v);
        for (const uint32_t v : ids) add(v);
        std::vector<int32_t> places(size_t(edges) * 8), corners;
        for (auto& p : places) p = R(0, 3) == 0;
        for (int64_t k = edges ? 300 : 0; k > 0; --k) corners.push_back(int32_t(R(0, int64_t(edges) * 2 - 1)));
        add(gpuCaveTies(places, corners, uint32_t(corners.size() / 6)));
    }
    check("tables", 0xdb9ede2a29162617ull);
}
void shafts() {
    for (int n = 0; n < 200; ++n) {
        Entrance e;
        e.id = uint64_t(n), e.xCm = R(-90000, 90000), e.zCm = R(-90000, 90000), e.surfaceYcm = R(-100, 900), e.caveYcm = R(-5000, 100), e.radiusCm = int32_t(R(0, 700));
        const uint32_t sides = uint32_t(R(5, 40));
        tried([&] {
            const auto s = makeEntranceShaftSurface(e, [](int64_t x, int64_t z) { return (x * 3 + z) % 700; }, sides, uint32_t(R(1, 9)));
            for (const auto& v : s.vertices) add(uint64_t(std::llround(v.x * 4096))), add(uint64_t(std::llround(v.y * 4096))), add(uint64_t(std::llround(v.z * 4096)));
            for (const uint32_t i : s.indices) add(i);
        });
    }
    check("shafts", 0xd171fc3ba82671d4ull);
}
} // namespace

int main() {
    const auto surface = planets();
    axes(surface);
    charts(surface);
    leaves();
    costs();
    frames();
    ways();
    tables();
    shafts();
    std::printf(bad ? "cave_show: %d differences\n" : "cave_show: ok\n", bad);
    return bad != 0;
}

// Which chunks of caves are made and shown, and what edits touch (engine/fledge/cave_plan.fdg), against digests of the C++ that was here before.
#include <cstdio>
#include <random>

#include "engine/world/TerraWeaveCavernsChartPreview.h"
#include "engine/world/TerraWeaveCavernsColliderLeases.h"
#include "engine/world/TerraWeaveCavernsDirtyQueue.h"
#include "engine/world/TerraWeaveCavernsEcsCommand.h"
#include "engine/world/TerraWeaveCavernsMultiNav.h"
#include "engine/world/TerraWeaveCavernsNavigationInvalidation.h"
#include "engine/world/TerraWeaveCavernsPlanetRegion.h"
#include "engine/world/TerraWeaveCavernsSeamGate.h"
#include "engine/world/TerraWeaveCavernsWorldResidency.h"

using namespace nemi;
using namespace nemi::terraweave::caverns;

namespace {
uint64_t sum = 14695981039346656037ull;
int bad = 0, thrown = 0;
void add(uint64_t v) {
    sum = (sum ^ v) * 1099511628211ull;
    sum ^= sum >> 29;
}
void add(ChunkKey3 k) { add(uint64_t(k.x)), add(uint64_t(k.y)), add(uint64_t(k.z)); }
void check(const char* name, uint64_t expected) {
    if (sum != expected) std::printf("%s: 0x%016llxull\n", name, static_cast<unsigned long long>(sum)), ++bad;
    sum = 14695981039346656037ull;
}
struct Dice {
    std::mt19937_64 next;
    int64_t operator()(int64_t a, int64_t b) { return a + int64_t(next() % uint64_t(b - a + 1)); }
} R{std::mt19937_64(9)};
ChunkKey3 key(int64_t far) {
    ChunkKey3 k;
    k.x = R(-far, far), k.y = R(-far, far), k.z = R(-far, far);
    return k;
}
template <class F> void tried(F f) {
    try {
        f();
    } catch (const std::logic_error& e) { add(dynamic_cast<const std::length_error*>(&e) ? 7001 : dynamic_cast<const std::out_of_range*>(&e) ? 7002 : 7003), ++thrown; }
}

StreamSettings around() {
    StreamSettings s;
    s.radiusXZ = uint32_t(R(0, 4));
    s.radiusY = uint32_t(R(0, 2));
    s.maxResident = uint32_t(R(1, 120));
    s.maxBuildsPerPump = uint32_t(R(1, 30));
    s.maxRetiresPerPump = uint32_t(R(1, 12));
    return s;
}
void streams() {
    for (int n = 0; n < 60; ++n) {
        CaveStreamPlanner p(around());
        std::vector<StreamRequest> asked;
        p.setCenter(n == 7 ? ChunkKey3{kLimitCm, -kLimitCm, 3} : key(3));
        for (int i = 0; i < 40; ++i) {
            switch (R(0, 7)) {
            case 0: p.setCenter(key(4)); break;
            case 1: p.setSourceRevision(uint64_t(R(0, 3))); break;
            case 2: p.setVisualLod(uint32_t(R(0, 3))); break;
            default: break;
            }
            for (const auto& r : p.pump()) add(uint64_t(r.action)), add(r.key), add(r.generation), add(r.lod), asked.push_back(r);
            for (int k = 0; k < 12 && !asked.empty(); ++k) {
                const StreamRequest r = asked[size_t(R(0, int64_t(asked.size()) - 1))];
                add(p.accept(r, R(0, 9) ? p.revision() : 9));
            }
            add(p.tracked());
        }
    }
    check("streams", 0xf1d8f06dd582dfbeull);
}
void residency() {
    for (int n = 0; n < 120; ++n) {
        CaveWorldResidency w(around());
        std::vector<CaveResidencyTicket> asked;
        std::vector<std::pair<ChunkKey3, uint64_t>> held;
        for (int i = 0; i < 60; ++i) {
            tried([&] {
                switch (R(0, 13)) {
                case 0: w.center(key(5)); break;
                case 1: w.sourceRevision(uint64_t(R(0, 4))); break;
                case 2: w.visualLod(uint32_t(R(0, 3))); break;
                case 3: w.disableDistanceLod(); break;
                case 4: {
                    CaveDistanceLodSettings s;
                    s.maxLod = uint32_t(R(0, 5));
                    s.hysteresisChunks = uint32_t(R(0, 3));
                    s.transitionChunks[0] = uint32_t(R(0, 2));
                    s.transitionChunks[1] = uint32_t(R(1, 4));
                    w.enableDistanceLod(s);
                    break;
                }
                case 5:
                case 6: {
                    const ChunkKey3 k = key(6);
                    held.push_back({k, w.pin(k, CaveLeasePurpose::Edit)});
                    add(held.back().second);
                    break;
                }
                case 7:
                case 8:
                case 9:
                    if (!held.empty()) {
                        const size_t k = size_t(R(0, int64_t(held.size()) - 1));
                        add(w.unpin(held[k].first, held[k].second));
                        if (R(0, 3)) held.erase(held.begin() + int64_t(k));
                    }
                    break;
                case 10:
                    if (R(0, 1)) {
                        std::set<ChunkKey3, KeyLess> d;
                        for (int64_t k = R(0, 20); k > 0; --k) d.insert(key(3));
                        std::map<ChunkKey3, uint32_t, KeyLess> lods;
                        for (const auto& k : d) lods[k] = uint32_t(R(0, 4));
                        w.setExplicitVisualDemand(d);
                        if (R(0, 1)) w.setExplicitVisualLods(lods);
                    } else w.setExplicitVisualDemand(std::nullopt);
                    break;
                default: break;
                }
            });
            tried([&] {
                for (const auto& t : w.pump()) add(uint64_t(t.action)), add(t.key), add(t.generation), add(t.sourceRevision), add(t.lod), asked.push_back(t);
            });
            for (int k = 0; k < 14 && !asked.empty(); ++k) {
                const auto t = asked[asked.size() - 1 - size_t(R(0, std::min<int64_t>(40, int64_t(asked.size()) - 1)))];
                add(w.current(t));
                add(R(0, 4) ? w.acknowledge(t) : w.fail(t));
                add(w.tracked(t.key) + 2 * w.ready(t.key) + 4 * w.pinned(t.key));
            }
            const auto s = w.stats();
            add(s.tracked), add(s.ready), add(s.buildsInFlight), add(s.retirePending), add(s.pinned), add(s.sourceRevision);
        }
    }
    check("residency", 0xe5492df103ef490aull);
}
void details() {
    for (int n = 0; n < 4000; ++n) {
        CaveDistanceLodSettings s;
        uint32_t at = 0;
        for (auto& t : s.transitionChunks) t = at += uint32_t(R(R(0, 20) ? 1 : 0, 9));
        s.maxLod = uint32_t(R(0, 4));
        s.hysteresisChunks = uint32_t(R(0, 4));
        const uint64_t far = uint64_t(R(0, 40));
        const uint32_t now = R(0, 9) ? uint32_t(R(0, 6)) : UINT32_MAX;
        tried([&] { add(caveDistanceLod(far, now, s)); });
    }
    std::map<ChunkKey3, uint32_t, KeyLess> now;
    for (int n = 0; n < 60; ++n) {
        std::set<ChunkKey3, KeyLess> keys, exact;
        for (int i = 0; i < 80; ++i) {
            keys.insert(key(9));
            exact.insert(key(9));
        }
        for (const auto& [k, lod] : now)
            if (R(0, 1)) keys.insert(k);
        now = caveChartPreviewLods(keys, exact, key(4), now);
        for (const auto& [k, lod] : now) add(k), add(lod);
    }
    check("details", 0x7b1c7d8ec75fb186ull);
}
CaveSphereStamp ball(uint64_t id, int64_t far, int64_t most) {
    CaveSphereStamp s;
    s.id = id;
    s.center.x = R(-far, far), s.center.y = R(-far, far), s.center.z = R(-far, far);
    s.radiusCm = int32_t(R(1, most));
    s.mode = R(0, 1) ? CaveStampMode::Fill : CaveStampMode::Carve;
    return s;
}
void add(const CaveDirtyBounds& b) { add(uint64_t(b.minX)), add(uint64_t(b.minY)), add(uint64_t(b.minZ)), add(uint64_t(b.maxX)), add(uint64_t(b.maxY)), add(uint64_t(b.maxZ)); }
void dirt() {
    for (int n = 0; n < 60; ++n) {
        CaveDirtyQueue q(size_t(R(1, 300)));
        for (int i = 0; i < 60; ++i) {
            tried([&] {
                const int32_t halo = int32_t(R(0, 200));
                const auto b = dirtyBoundsForStamp(ball(1, 5000, 1500), halo);
                add(b);
                const uint32_t cells = uint32_t(R(4, 16));
                const int32_t size = int32_t(R(40, 100));
                for (const auto& k : dirtyCaveChunks(b, cells, size, size_t(R(1, 400)))) add(k);
                q.enqueue(b, 16, 100, uint64_t(R(0, 6)));
            });
            tried([&] {
                for (const auto& d : q.pending(size_t(R(1, 40)))) {
                    add(d.key), add(d.sourceRevision), add(d.serial);
                    if (R(0, 1)) add(q.acknowledge(d)), add(q.acknowledge(d));
                }
            });
            add(q.size());
        }
    }
    check("dirt", 0x69ca83619551c3eeull);
    CaveNavConfig c;
    c.tileColumns = 4;
    nav::Mesh mesh;
    const CaveNavSource air({}, c, {}, [](int64_t, int64_t) { return int64_t(-kLimitCm); });
    mesh.setRefreshTelemetryEnabled(true);
    mesh.build(air, caveNavMeshConfig(c));
    for (int n = 0; n < 3000; ++n) {
        CaveGraphGrid g;
        g.origin.x = R(-3000, 3000), g.origin.y = R(-3000, 3000), g.origin.z = R(-3000, 3000);
        g.width = uint32_t(R(1, 40)), g.height = uint32_t(R(1, 40)), g.depth = uint32_t(R(1, 40));
        g.cellCm = int32_t(R(20, 200));
        auto b = dirtyBoundsForStamp(ball(1, 5000, 800), 30);
        if (!R(0, 9)) b.maxY = b.minY;
        const int32_t halo = int32_t(R(0, 9));
        tried([&] {
            if (const auto r = caveGraphDirtyRange(b, g, halo)) add(uint64_t(r->min.x)), add(uint64_t(r->min.y)), add(uint64_t(r->min.z)), add(uint64_t(r->max.x)), add(uint64_t(r->max.y)), add(uint64_t(r->max.z));
            else add(5);
        });
        tried([&] {
            if (const auto r = caveHpaDirtyClusters(b, g, uint32_t(R(0, 20)), 1)) add(uint64_t(r->min.x)), add(uint64_t(r->min.y)), add(uint64_t(r->min.z)), add(uint64_t(r->max.x)), add(uint64_t(r->max.y)), add(uint64_t(r->max.z));
            else add(5);
        });
        c.originXcm = R(-5000, 3000);
        tried([&] {
            add(markCaveNativeNavDirty(mesh, c, b, halo));
            mesh.refresh(air);
            if (const auto& done = mesh.lastRefreshTelemetry())
                for (const uint32_t t : done->tileIds) add(t);
        });
    }
    check("cells", 0x5538706395cbd373ull);
}
void groups() {
    for (int n = 0; n < 80; ++n) {
        CaveShardRegistry r({uint32_t(R(1, 4)), 16});
        std::vector<CaveShardBuild> asked;
        for (int i = 0; i < 80; ++i) {
            tried([&] {
                for (int64_t k = R(0, 4); k > 0; --k) {
                    const ChunkKey3 at = key(4);
                    if (R(0, 2)) r.upsert(at, uint64_t(R(0, 5)));
                    else r.erase(at);
                }
            });
            tried([&] {
                for (const auto& b : r.pump(uint32_t(R(0, 8)))) {
                    add(ChunkKey3{b.shard.x, b.shard.y, b.shard.z}), add(b.generation), add(b.keys.size());
                    for (const auto& k : b.keys) add(k);
                    asked.push_back(b);
                }
            });
            for (int k = 0; k < 4 && !asked.empty(); ++k) {
                const auto& b = asked[asked.size() - 1 - size_t(R(0, std::min<int64_t>(8, int64_t(asked.size()) - 1)))];
                add(R(0, 3) ? r.acknowledge(b) : r.fail(b));
            }
            add(r.shardCount()), add(r.dirtyShards());
        }
    }
    check("groups", 0x50b051c9e1f1ea67ull);
    for (int n = 0; n < 80; ++n) {
        const uint32_t first = uint32_t(R(1, 9));
        CaveColliderLeasePool p(first, uint32_t(R(10, 300)));
        std::vector<ColliderLease> all;
        for (int i = 0; i < 100; ++i) {
            if (const auto l = p.reserve(uint32_t(R(0, 40)))) add(l->first), add(l->count), add(l->token), all.push_back(*l);
            if (!all.empty() && R(0, 1)) {
                const auto l = all[size_t(R(0, int64_t(all.size()) - 1))];
                add(p.holds(l)), add(p.release(l)), add(p.holds(l));
            }
            add(p.allocations());
        }
    }
    check("numbers", 0x3aa13779d78ff5e2ull);
}
CaveMesh plate(ChunkKey3 at, int cells, int size, int64_t height) { // a floor through a chunk of 800 cm, which its neighbours meet at the same height or not
    CaveMesh m;
    m.key = at;
    const float y = float(at.y * 800 + height) / 100, x0 = float(at.x * 800) / 100, z0 = float(at.z * 800) / 100, s = float(size) / 100;
    for (int i = 0; i < cells; ++i)
        for (int k = 0; k < cells; ++k)
            for (const int c : {0, 1, 2, 0, 2, 3}) {
                const int u = c == 1 || c == 2, v = c >= 2;
                m.indices.push_back(uint32_t(m.vertices.size()));
                m.vertices.push_back({x0 + float(i + u) * s, y, z0 + float(k + v) * s, 0, 1, 0});
            }
    return m;
}
void faces() {
    size_t fits = 0, breaks = 0, shown = 0;
    for (int n = 0; n < 60; ++n) {
        CaveSeamPublicationGate g(size_t(R(8, 40)));
        std::vector<CaveRebuildRequest> asked;
        uint64_t revision = 1;
        const auto chunk = [&](ChunkKey3 at, int cells, uint64_t source, int64_t height) {
            CaveCertifiedChunk c;
            c.mesh = plate(at, cells, 800 / cells, height);
            c.resolution = uint32_t(cells);
            c.spacingCm = 800 / cells;
            c.sourceRevision = source;
            c.renderRevision = ++revision;
            return c;
        };
        for (int i = 0; i < 30; ++i) {
            tried([&] {
                for (int64_t k = R(0, 5); k > 0; --k) {
                    const ChunkKey3 at = key(1);
                    const int cells = 2 << R(0, 2);
                    const int64_t height = R(0, 3) ? 400 : 370;
                    if (R(0, 5)) g.upsert(chunk(at, cells, uint64_t(R(1, 2)), height));
                    else add(g.erase(at));
                }
            });
            const auto s = g.analyze();
            fits += s.certifiedFaces, breaks += s.fallbackFaces;
            add(s.certifiedFaces), add(s.fallbackFaces), add(s.pendingChunks);
            for (const auto& r : g.requests(size_t(R(1, 8)))) {
                add(r.key), add(r.resolution), add(uint64_t(r.spacingCm)), add(r.sourceRevision), add(r.requestSerial);
                asked.push_back(r);
            }
            for (int k = 0; k < 3 && !asked.empty(); ++k) {
                const auto r = asked[asked.size() - 1 - size_t(R(0, std::min<int64_t>(6, int64_t(asked.size()) - 1)))];
                add(g.accept(r, chunk(r.key, int(r.resolution), r.sourceRevision, 400)));
            }
            for (int k = 0; k < 20; ++k) {
                const uint64_t which = revision - uint64_t(R(0, 12));
                const bool yes = g.canPublish(key(1), which);
                add(yes), shown += yes;
            }
        }
    }
    if (!fits || !breaks || !shown) std::printf("faces: nothing to compare\n"), ++bad;
    check("faces", 0x0b0d6ad4e3845978ull);
}
void edits() {
    int changed = 0;
    CaveAuthorityConfig cfg;
    cfg.recipeId = "caves";
    for (int n = 0; n < 60; ++n) {
        CaveVolumeSnapshot w;
        for (int64_t i = R(0, 30); i > 0; --i) w.stamps.push_back(ball(uint64_t(R(1, 200)), 4000, 700));
        for (int64_t i = R(0, 5); i > 0; --i) {
            Entrance e;
            e.id = uint64_t(R(0, 60)), e.xCm = R(-4000, 4000), e.zCm = R(-4000, 4000);
            e.caveYcm = R(-4000, 0), e.surfaceYcm = R(-100, 500), e.radiusCm = int32_t(R(0, 9) ? R(50, 500) : 0);
            w.entrances.push_back(e);
        }
        if (!R(0, 9)) w.stamps.push_back(ball(300, 4 * kLimitCm, 100));
        CaveAuthorityResource now;
        now.recipeId = cfg.recipeId;
        tried([&] {
            canonicalizeCaveSnapshot(w);
            for (const auto& s : w.stamps) add(s.id), add(uint64_t(s.center.x));
            for (const auto& s : w.entrances) add(s.id), add(uint64_t(s.xCm));
            const auto shared = std::make_shared<const CaveVolumeSnapshot>(w);
            add(uint64_t(CaveSnapshotSpatialIndex(shared).field({1, 2, 3})));
            now.volume = w;
            now.nextStampId = w.stamps.empty() ? 1 : w.stamps.back().id + 1;
        });
        for (int i = 0; i < 30; ++i) {
            CaveStampCommand c;
            c.expectedRevision = now.volume.sourceRevision;
            for (int64_t k = R(1, 4); k > 0; --k) {
                CaveStampEdit e;
                e.kind = CaveStampEditKind(R(0, 2));
                const auto& all = now.volume.stamps;
                const uint64_t id = !all.empty() && R(0, 20) ? all[size_t(R(0, int64_t(all.size()) - 1))].id : uint64_t(R(0, 200));
                const bool isNew = e.kind == CaveStampEditKind::Add && R(0, 20);
                e.stamp = ball(isNew ? 0 : id, R(0, 30) ? 4000 : 3 * kLimitCm, 900);
                if (e.kind == CaveStampEditKind::Replace && !R(0, 3))
                    for (const auto& s : all)
                        if (s.id == id) e.stamp = s; // nothing new
                c.edits.push_back(e);
            }
            tried([&] {
                CaveAuthorityResource next;
                const auto r = planAuthorizedCaveStampCommand(now, next, cfg, c, uint32_t(i));
                add(r.changed), add(r.newRevision), changed += r.changed;
                if (r.changed) add(r.bounds);
                for (const uint64_t id : r.createdIds) add(id);
                for (const auto& s : next.volume.stamps) add(s.id), add(uint64_t(s.center.x)), add(uint64_t(s.center.y)), add(uint64_t(s.center.z)), add(uint64_t(s.radiusCm)), add(uint64_t(s.mode));
                add(next.nextStampId);
                if (r.changed) now = next;
            });
        }
    }
    if (changed < 100) std::printf("edits: only %d changed something\n", changed), ++bad;
    check("edits", 0xab07713c448ad640ull);
    int right = 0;
    for (int n = 0; n < 20000; ++n) {
        Command c;
        c.type = 7;
        c.args.resize(R(0, 30) ? 10 : 9);
        const int64_t kind = R(0, 2);
        for (auto& a : c.args) a = R(0, 3) ? 0 : R(-1, 3);
        if (c.args.size() == 10) {
            if (R(0, 20)) c.args[0] = R(1, UINT32_MAX);
            c.args[1] = R(0, 3) ? 0 : R(0, int64_t(UINT32_MAX) + 9);
            c.args[2] = R(0, 20) ? kind : R(-1, 4);
            c.args[3] = kind ? R(0, 90) : 0;
            c.args[4] = kind && !R(0, 3) ? R(0, int64_t(UINT32_MAX)) : 0;
            if (kind != 2)
                for (int i = 5; i < 9; ++i) c.args[size_t(i)] = i == 8 ? R(0, 1000010) : R(-kLimitCm, kLimitCm + (R(0, 9) ? 0 : 99999999));
            c.args[9] = kind == 2 ? 0 : R(0, 1);
        }
        const auto got = decodeCaveStampCommand(c, uint16_t(R(0, 30) ? 7 : 8));
        add(bool(got));
        if (!got) continue;
        ++right;
        const auto& e = got->edits.at(0);
        add(got->expectedRevision), add(uint64_t(e.kind)), add(e.stamp.id), add(uint64_t(e.stamp.center.x)), add(uint64_t(e.stamp.center.y)), add(uint64_t(e.stamp.center.z)), add(uint64_t(e.stamp.radiusCm)), add(uint64_t(e.stamp.mode));
    }
    if (right < 1000) std::printf("commands: only %d were right\n", right), ++bad;
    check("commands", 0xc99ddcf635e9ff81ull);
}
void columns() {
    size_t floors = 0;
    for (int n = 0; n < 60; ++n) {
        Settings s;
        s.seed = R.next();
        s.cellCm = int(R(500, 2000));
        s.tunnelRadiusCm = s.cellCm / 4;
        s.chamberRadiusCm = s.cellCm / 3;
        s.tunnelChance = s.chamberChance = 900;
        CaveNavConfig c;
        c.width = c.depth = 12;
        c.minYcm = -6000;
        c.verticalStepCm = int(R(20, 120));
        c.maxSpansPerColumn = uint32_t(R(2, 20));
        c.originXcm = R(-3000, 3000);
        std::vector<Entrance> shafts;
        for (int64_t i = R(0, 4); i > 0; --i) {
            Entrance e;
            e.id = uint64_t(i), e.xCm = c.originXcm + R(0, 1200), e.zCm = R(0, 1200), e.surfaceYcm = 0, e.caveYcm = R(-5000, -500), e.radiusCm = int32_t(R(100, 400));
            shafts.push_back(e);
        }
        const int64_t wave = R(300, 900);
        CaveNavSource::Density own;
        if (n % 2) own = [=](PointCm p) { return (floorDiv(p.y, wave) & 1 ? 40 : -40) + p.x % 30; };
        const CaveNavSource source(s, c, shafts, [](int64_t x, int64_t z) { return -(x + z) / 8; }, own);
        for (int z = 0; z < c.depth; ++z)
            for (int x = -1; x < c.width; ++x)
                tried([&] {
                    std::vector<nav::Span> out;
                    source.spans(x, z, out);
                    for (const auto& f : out) add(uint64_t(f.y.raw));
                    floors += out.size();
                    add(source.link(x, z, 0, x + 1, z, 0));
                });
    }
    if (floors < 100) std::printf("columns: only %zu floors\n", floors), ++bad;
    check("columns", 0x3d4a2ca7478b24e3ull);
    for (int n = 0; n < 3000; ++n) {
        CaveVolumeSnapshot w;
        w.stamps.push_back(ball(1, 110000, 9000));
        CavePlanetAnchor a;
        a.bodyId = "home";
        a.halfExtentCm = int32_t(R(50000, 100000));
        tried([&] { validateCavePlanetBounds(a, w); });
        add(9);
    }
    check("charts", 0x82febf7267a2736cull);
}
} // namespace

int main() {
    streams();
    residency();
    details();
    dirt();
    groups();
    faces();
    edits();
    columns();
    if (thrown < 50) std::printf("only %d refusals\n", thrown), ++bad;
    std::printf(bad ? "cave_plan: %d differences\n" : "cave_plan: ok\n", bad);
    return bad != 0;
}

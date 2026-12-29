// Pieces of a world, bridges in rivers and news about doors (engine/fledge/world_tiles.fdg, bridge_water.fdg, leaf_news.fdg) through the C++ that
// calls them, compared with digests of the C++ that was here before.
#include "engine/buildings/BridgeWorldIntegration.h"
#include "engine/buildings/BuildingModuleTypes.h"
#include "engine/pack/Sha256.h"
#include "engine/world/WorldScene.h"
#include "engine/world/fledge/WorldTiles.h"
#include "trace_device.h"
#include <algorithm>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <limits>
#include <map>
#include <thread>

using namespace nemi;
using namespace nemi::building;
using terraweave::RectCm;

namespace {
constexpr bool kFixed = std::is_same_v<Real, Fixed>;
uint64_t state = 1, sum = 0;
int bad = 0;
int worked = 0, refused = 0;
double spent = 0;

uint64_t next() {
    uint64_t z = state += 0x9e3779b97f4a7c15ull;
    z = (z ^ z >> 30) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ z >> 27) * 0x94d049bb133111ebull;
    return z ^ z >> 31;
}
int64_t whole(int64_t low, int64_t high) { return low + int64_t(next() % uint64_t(high - low + 1)); }
int32_t some(int32_t low, int32_t high) { return int32_t(whole(low, high)); }
bool rarely(int one_in) { return next() % uint64_t(one_in) == 0; }
Real metres(int64_t cm) { return Real::fromRatio(cm, 100); }

float real(float low, float high) { return low + (high - low) * float(next() % 1000001) / 1000000.0f; }

template <class... T> void add(T... v) { ((sum = (sum ^ uint64_t(v)) * 1099511628211ull, sum ^= sum >> 29), ...); }
template <class... T> void addReal(T... v) { (add(std::bit_cast<uint32_t>(float(v) + 0.0f)), ...); }
void addPlace(const Vec3& v) { add(q16(v.x), q16(v.y), q16(v.z)); }
template <class F> void timed(const F& f) {
    const auto from = std::chrono::steady_clock::now();
    f();
    spent += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count();
}
void done(const char* what, uint64_t expected, bool talk) {
    if (sum != expected) std::printf("%s: 0x%016llx\n", what, static_cast<unsigned long long>(sum)), ++bad;
    if (talk) std::printf("%s: %d worked, %d refused, %.1f ms\n", what, worked, refused, spent);
    state = 1, sum = 0, worked = refused = 0, spent = 0;
}
void addAreas(const std::vector<RectCm>& areas) {
    add(areas.size());
    for (const auto& r : areas) add(r.minX, r.minZ, r.maxX, r.maxZ);
}

void areas(int rounds) {
    constexpr int64_t edge = terraweave::kWorldLimitCm;
    for (int round = 0; round < rounds; ++round) {
        std::vector<RectCm> list(size_t(some(0, round % 20 ? 40 : 3000)));
        for (auto& r : list) {
            r.minX = some(-6, 6) * 100, r.minZ = some(-6, 6) * 100;
            r.maxX = r.minX + some(1, 3) * 100, r.maxZ = r.minZ + some(1, 3) * 100;
        }
        if (!list.empty() && rarely(2)) {
            auto& r = list[size_t(whole(0, int64_t(list.size()) - 1))];
            switch (some(0, 5)) {
            case 0: r.maxX = r.minX; break;
            case 1: r.maxZ = r.minZ - 1; break;
            case 2: r.minX = -edge - some(0, 1); break;
            case 3: r.minZ = -edge - some(0, 1); break;
            case 4: r.maxX = edge + some(0, 1); break;
            case 5: r.maxZ = edge + some(0, 1); break;
            }
        }
        bool good = false;
        std::vector<RectCm> tidy;
        timed([&] { good = fledge::goodAreas(list), tidy = fledge::tidyAreas(list); });
        ++(good ? worked : refused);
        add(good), addAreas(tidy);

        const int32_t side = some(1, 1024);
        const int32_t far = int32_t(edge / (int64_t(side) * 100));
        const auto place = [&] { return rarely(2) ? some(-20, 20) : (rarely(2) ? far : -far) + some(-2, 2); };
        const int32_t x = place(), z = place();
        addAreas(fledge::tileArea({x, 0, z}, side));

        std::vector<world::Bounds> boxes(size_t(some(0, 60)));
        for (auto& b : boxes) {
            const auto at = [&] { return fromQ16(whole(-300, 300) * whole(0, 65536)); };
            b.min = {at(), at(), at()};
            b.max = b.min + Vec3{fromQ16(whole(0, 200000)), 1_fx, fromQ16(whole(0, 200000))};
        }
        std::vector<RectCm> covered;
        timed([&] { covered = fledge::coveredGround(boxes, int64_t(x) * side * 100, int64_t(z) * side * 100); });
        addAreas(covered);

        std::vector<Real> heights(size_t(some(0, 129)));
        for (auto& h : heights) h = rarely(3) ? Real::fromRatio(whole(-1000000, 1000000), 200) : fromQ16(whole(-10000 * kQ16One, 10000 * kQ16One));
        std::vector<int32_t> cm;
        timed([&] { cm = fledge::heightsCm(heights); });
        for (const auto v : cm) add(v);
        for (const auto v : fledge::tileCornersCm(side, uint32_t(some(2, 129)))) add(v);
    }
}

void pieces(int rounds) {
    for (int round = 0; round < rounds; ++round) {
        std::vector<render::ModelVertex> mesh(size_t(3 * some(0, round % 50 ? 20 : 3000)));
        for (auto& v : mesh) v.pos = {real(0, 128), real(-20, 60), real(0, 128)};
        if (!mesh.empty() && rarely(4)) mesh[1].pos = mesh[0].pos; // a triangle without a side
        timed([&] { fledge::groundMesh(mesh, real(0.01f, 16), real(-1, 1), 0.25f); });
        for (const auto& v : mesh) addReal(v.pos.x, v.nrm.x, v.nrm.y, v.nrm.z, v.uv.x, v.uv.y, v.tangent.x, v.tangent.w);

        const render::float3 place{real(0, 128), real(-50, 50), real(0, 128)};
        const render::float3 turn = rarely(3) ? render::float3{} : render::float3{real(-360, 360), real(-360, 360), real(-360, 360)};
        const render::float3 scale{real(0.01f, 6), real(0.01f, 6), real(0.01f, 6)};
        const render::float3 low{real(-9, 0), real(-9, 0), real(-9, 0)};
        const render::float3 high{real(0, 9), real(0, rarely(20) ? 9000.0f : 9.0f), rarely(30) ? std::numeric_limits<float>::infinity() : real(0, 9)};
        render::mat4 at;
        bool stays = false;
        const float overhang = rarely(2) ? 0.0f : float(some(0, 40));
        timed([&] { at = fledge::placedModel(place, turn, scale), stays = fledge::staysOnTile(at, low, high, 128, overhang); });
        ++(stays ? worked : refused);
        for (const auto v : std::bit_cast<std::array<float, 16>>(at)) addReal(v);
        add(stays);

        std::vector<std::pair<world::Cell, bool>> there;
        const int empty = some(2, 6), missing = some(2, 40);
        for (int x = -6; x < 6; ++x)
            for (int z = -6; z < 6; ++z)
                if (!rarely(empty)) there.push_back({{x, 0, z}, !rarely(missing)});
        const int32_t side = some(1, 128);
        const double x0 = double(some(-8 * side, 8 * side)), z0 = double(some(-8 * side, 8 * side));
        const double x1 = x0 + some(0, 2 * side), z1 = z0 + some(0, 2 * side);
        timed([&] { add(fledge::regionThere(there, side, x0, z0, x1, z1)); });
    }
}

void rivers(int rounds) {
    using namespace lib::nereid;
    for (int round = 0; round < rounds; ++round) {
        World world;
        std::vector<Entity> waters(size_t(some(0, 3)));
        for (auto& e : waters) {
            WaterBodyComponent b;
            b.kind = WaterKind::River;
            b.footprint = WaterFootprint::Box;
            b.center = {metres(whole(0, 6000)), 0_fx, metres(whole(-500, 500))};
            b.halfExtents = {metres(whole(300, 3000)), metres(whole(300, 3000))};
            b.bottomY = metres(whole(-900, -200));
            b.surfaceY = b.bottomY + metres(whole(50, 900));
            e = world.create();
            world.add<WaterBodyComponent>(e, b);
        }
        const auto ground = [slope = real(-0.2f, 0.2f), depth = real(0, 9)](float x, float z) { return slope * z + 3.0f - depth * std::sin(std::clamp(x, 0.0f, 60.0f) * 0.05f); };
        const std::function<float(float, float)> terrain = rarely(4) ? std::function<float(float, float)>{} : ground;
        const Vec3 a{metres(whole(-300, 300)), metres(whole(-100, 500)), metres(whole(-300, 300))};
        const Vec3 b{metres(whole(-300, rarely(10) ? 60000 : 8000)), metres(whole(-100, 500)), metres(whole(-300, 300))};
        RiverBridgePlacement p;
        timed([&] {
            p = buildBridgeSpecFromWaterAndTerrain(world, a, b, lib::systems::BridgeScheme::Pontoon, lib::systems::BridgeMaterialSystem::Timber, real(1, 45), real(0, 9), terrain);
        });
        ++(p.overWater ? worked : refused);
        addPlace(p.worldOrigin);
        add(p.overWater ? p.waterBody.index + 1 : 0);
        addReal(p.riverbedMinY, p.waterSurfaceY, p.spec.length, p.spec.width, p.spec.deckHeight, p.spec.waterLevel, p.spec.footingDepth);

        lib::systems::GeneratedBridge bridge;
        bridge.structure.mesh.vertices.resize(1); // a bridge, not a fault
        bridge.structure.constructionSize.width = p.spec.length, bridge.structure.constructionSize.depth = p.spec.width;
        bridge.piers.resize(size_t(some(0, 6)));
        for (auto& v : bridge.piers) {
            v.x = real(0, 100), v.z = real(0, 20), v.width = real(0, 40), v.length = real(0, 70), v.bottomY = real(-9, 3), v.topY = real(-3, 20);
            v.inWater = !rarely(4), v.hasCutwater = rarely(2);
        }
        bridge.pontoons.resize(size_t(some(0, 6)));
        for (auto& v : bridge.pontoons)
            v.x = real(0, 100), v.y = real(-3, 3), v.z = real(0, 20), v.draft = real(0, 2), v.buoyancyAccel = real(0, 120), v.immersionHeight = real(0, 12);
        const Entity body = waters.empty() ? world.create() : waters[0];
        BridgeNereidBinding tied;
        timed([&] { tied = attachBridgeToNereid(world, body, bridge, p.worldOrigin, uint64_t(round) + 1, uint32_t(some(0, 7))); });
        for (const Entity e : tied.pierObstacleEntities) {
            const auto& o = *world.tryGetConst<WaterFlowObstructionComponent>(e);
            add(q16(o.center.x), q16(o.center.y), q16(o.radius), q16(o.bottomY), q16(o.topY), o.permeabilityPermille, o.deflectionPermille, o.sourceKey);
        }
        for (const Entity e : tied.pontoonEntities) {
            addPlace(world.tryGetConst<WaterProbeComponent>(e)->position);
            const auto& f = *world.tryGetConst<WaterBuoyancyComponent>(e);
            add(q16(f.buoyancyAcceleration), q16(f.immersionHeight), q16(f.linearDrag));
        }
    }
    // A fault in the C++ that is asked comes back out of the call.
    World world;
    try {
        (void)buildBridgeSpecFromWaterAndTerrain(world, {}, {30_fx, 0_fx, 0_fx}, lib::systems::BridgeScheme::Pontoon, lib::systems::BridgeMaterialSystem::Timber, 8, 3,
            [n = 0](float, float) mutable -> float { return ++n > 5 ? throw std::range_error("ground") : 1.0f; });
        add(1);
    } catch (const std::range_error&) {
        add(2);
    }
}

void doors(int rounds) {
    for (int round = 0; round < rounds; ++round) {
        std::vector<BuildingEcsLeafState> before(size_t(some(0, 8)));
        const auto open = [] { return uint16_t(rarely(3) ? 0 : rarely(2) ? 1000 : some(1, 999)); };
        for (size_t i = 0; i < before.size(); ++i) before[i] = {std::string(1, char('a' + i)), open(), 1, false, rarely(2), rarely(2)};
        auto after = before;
        for (auto& leaf : after) {
            if (rarely(2)) leaf.physicalPermille = open();
            if (rarely(3)) leaf.moving = !leaf.moving;
            if (rarely(3)) leaf.targetOpen = !leaf.targetOpen;
        }
        if (!after.empty() && rarely(9)) after.back().socketId = "other";
        if (!after.empty() && rarely(9)) after.pop_back();
        std::vector<BuildingModuleEvent> news;
        timed([&] { buildingModuleTransitions(7, uint32_t(round), before, after, rarely(2), news); });
        worked += int(news.size());
        add(news.size());
        for (const auto& n : news) add(n.sceneId, n.socketId[0], n.kind, n.physicalPermille, n.tick);
    }
}

// A whole world with ground and a model that has none of the files a model may have next to it: every piece of it gets loaded.
void loaded() {
    std::map<std::string, std::string> files;
    files["roof.obj"] = "v 0 0 0\nv 2 0 0\nv 0 2 1\nf 1 2 3\n";
    std::string chunks;
    for (const char x : {'0', '1'}) {
        const std::string file = std::string("piece") + x + ".json";
        files[file] = R"({"terrain":{"resolution":3,"heights":[0,1,0,2,3,1,0,0,1]},"meshes":[{"file":"roof.obj","position":[4,2,5],"rotation":[0,30,0]}]})";
        chunks += (chunks.empty() ? "" : ",") + (R"({"cell":[)" + std::string(1, x) + R"(,0,0],"file":")" + file + R"(","reservedBytes":524288})");
    }
    auto manifest = Json::parse(R"({"async":true,"cellSize":16,"maxResidentChunks":2,"maxResidentBytes":2097152,"maxStagingBytes":2097152,"chunks":[)" + chunks + "]}");
    auto assets = Json::object();
    for (const auto& [name, bytes] : files) {
        const auto digest = pack::sha256(bytes.data(), bytes.size());
        assets.set(name, Json::string(pack::toHex(digest.data(), digest.size())));
    }
    manifest.set("assets", assets);
    world::WorldScene scene(manifest, [&files](const std::string& path, std::string& bytes) {
        const auto found = files.find(path);
        return found != files.end() && (bytes = found->second, true);
    });
    TraceDevice device;
    const Vec3 at{15_fx, 0_fx, 5_fx};
    for (int i = 0; i < 5000 && scene.status().ready < 2 && scene.status().error.empty(); ++i) {
        scene.update(device, std::span(&at, 1), 1);
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    if (scene.status().ready != 2) std::printf("loaded %zu of 2 pieces: %s\n", scene.status().ready, scene.status().error.c_str()), ++bad;
    scene.shutdown(device);
}
} // namespace

int main(int argc, char**) {
    const bool talk = argc > 1;
    areas(1000);
    done("areas", kFixed ? 0xb3fa824c5bad5036 : 0x443116210f938d52, talk);
    pieces(3000);
    done("pieces", 0xefeaf056cfe9526a, talk);
    rivers(1500);
    done("rivers", kFixed ? 0xe16aadb423d3e82c : 0x9a3b5a66fd186cfb, talk);
    doors(4000);
    done("doors", 0x96d446d01ee23175, talk);
    loaded();
    return bad;
}

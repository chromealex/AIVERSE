// The scene that rays of the graphics card run through (engine/render/RtScene.h): the same calls of the card, lists and numbers as in the old C++,
// on a card that is only pretended. NEMI_TIME=1 prints how long it takes.
#include "engine/render/RtScene.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <vector>

using namespace nemi;
using namespace nemi::render;
static uint32_t gState = 1, gHash = 2166136261u;
static int gFailed = 0;
static uint32_t next() { return gState = gState * 1664525u + 1013904223u, gState >> 8; }
static int upTo(int n) { return int(next() % uint32_t(n)); }
static bool chance(int perThousand) { return upTo(1000) < perThousand; }
static float some(float lo, float hi) { return lo + (hi - lo) * float(next() % 65536) / 65535.f; }
static void put(uint32_t v) {
    for (int i = 0; i < 4; ++i, v >>= 8) gHash = (gHash ^ (v & 255)) * 16777619u;
}
static void put(float v) {
    if (v == 0) v = 0;
    uint32_t bits;
    std::memcpy(&bits, &v, 4);
    put(std::isnan(v) ? 0x7fc00000u : bits);
}
static void expect(const char* what, uint32_t want) {
    if (gHash != want) ++gFailed, std::printf("FAIL %s: %08x, want %08x\n", what, gHash, want);
    gHash = 2166136261u;
}
static volatile size_t gKeep;
template <class F> static void timed(const char* what, int n, F f) {
    if (!std::getenv("NEMI_TIME")) return;
    double best = 1e30;
    for (int k = 0; k < 7; ++k) {
        const auto t = std::chrono::steady_clock::now();
        for (int i = 0; i < n; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count() / n);
    }
    std::printf("%s %.3f us\n", what, best);
}


static void put64(uint64_t v) { put(uint32_t(v)), put(uint32_t(v >> 32)); }

struct Card final : RtAccelBackend {
    struct One { gfx::AccelState state = gfx::AccelState::Encoded; size_t bytes = 0; uint64_t fence = 0; };
    mutable std::map<uint32_t, One> all;
    std::vector<uint32_t> gone, packed;   // their order does not matter
    uint32_t next = 1;
    uint64_t submitted = 1, completed = 0;
    size_t limit = 0, charged = 0;
    int refuse = 0;   // per thousand
    bool there = true, quiet = false;
    void tell(uint32_t v) { if (!quiet) put(v); }
    bool no() { return refuse && chance(refuse); }
    bool supported() const override { return there; }
    void shape(const gfx::BottomLevelAccelDesc& d) {
        const auto& g = d.geometries[0];
        tell(d.flags), tell(g.vertexBuffer.id), tell(uint32_t(g.vertexOffset)), tell(g.vertexCount), tell(g.indexBuffer.id), tell(g.indexCount), tell(g.opaque);
    }
    gfx::AccelerationStructureHandle createBlas(const gfx::BottomLevelAccelDesc& d) override {
        tell(1), shape(d);
        if (no()) return {};
        all[next] = {gfx::AccelState::Encoded, 1000 + size_t(d.geometries[0].indexCount) * 7, submitted};
        return {next++};
    }
    bool refitBlas(gfx::AccelerationStructureHandle h, const gfx::BottomLevelAccelDesc& d) override {
        tell(2), tell(h.id), shape(d);
        return !no();
    }
    gfx::AccelerationStructureHandle createTlas(const gfx::TopLevelAccelDesc& d) override {
        tell(3), tell(d.maxInstances), tell(d.flags);
        if (no()) return {};
        all[next] = {gfx::AccelState::Empty, 64 * size_t(d.maxInstances), submitted};
        return {next++};
    }
    bool buildTlas(gfx::AccelerationStructureHandle h, const gfx::AccelInstance* in, uint32_t n, bool refit) override {
        tell(4), tell(h.id), tell(n), tell(refit);
        if (!quiet)
            for (uint32_t i = 0; i < n; ++i) {
                if (!all.count(in[i].blas.id)) ++gFailed, std::puts("FAIL a structure that is gone");
                for (float v : in[i].transform) put(v);
                put(in[i].userId), put(uint32_t(in[i].mask)), put(uint32_t(in[i].flags)), put(in[i].blas.id);
            }
        return !no();
    }
    bool compact(gfx::AccelerationStructureHandle h) override {
        One& o = all[h.id];
        if (h.id % 5 == 0) return o.state = gfx::AccelState::Compacted, false;   // nothing to gain
        if (h.id % 7 == 0 && submitted % 2) return false;
        packed.push_back(h.id);
        return o.state = gfx::AccelState::Compacted, o.bytes /= 2, true;
    }
    void destroy(gfx::AccelerationStructureHandle h) override {
        if (!all.erase(h.id)) ++gFailed, std::puts("FAIL destroyed twice");
        gone.push_back(h.id);
    }
    bool info(gfx::AccelerationStructureHandle h, gfx::AccelStructureInfo& out) const override {
        const auto it = all.find(h.id);
        if (it == all.end() || h.id % 31 == 0) return false;
        out.state = it->second.state == gfx::AccelState::Encoded && it->second.fence <= completed ? gfx::AccelState::Built : it->second.state;
        out.bytes = it->second.bytes;
        return true;
    }
    uint64_t submissionFence() const override { return submitted; }
    uint64_t completedFence() const override { return completed; }
    bool reserve(size_t bytes) override { return limit && charged + bytes > limit ? false : (charged += bytes, true); }
    void retire(size_t bytes, uint64_t) override { charged -= std::min(charged, bytes); }
    void lists() {
        for (auto* l : {&gone, &packed}) {
            std::sort(l->begin(), l->end());
            tell(uint32_t(l->size()));
            for (uint32_t v : *l) tell(v);
            l->clear();
        }
    }
};

static const void* owner(int i) { return reinterpret_cast<const void*>(uintptr_t(0x700000001000ull + uint64_t(i) * 64)); }

static RtSourceItem thing(int owners, bool wild) {
    RtSourceItem s;
    const int o = upTo(owners);
    s.owner = owner(o);
    s.ownerRevision = uint64_t(upTo(20) == 0);
    s.objectId = chance(600) ? (uint64_t(next()) << 40) + uint64_t(o) + 1 : 0;
    s.primitive = 0xF000000000000000ull + uint64_t(upTo(3));
    s.materialIndex = upTo(6) - 1;
    auto& g = s.geometry;
    g.vertexBuffer = {uint32_t(o + 1)}, g.indexBuffer = {uint32_t(o + 100)};
    g.vertexOffset = uint64_t(upTo(2)) * 48, g.vertexStride = chance(500) ? 60 : 28, g.vertexCount = 4 + uint32_t(o) * 3;
    g.indexCount = 3 * (1 + uint32_t(upTo(4)) + uint32_t(o) * 50);
    g.opaque = chance(800);
    if (chance(300)) g.indexType = gfx::IndexType::UInt16;
    for (float& v : s.world) v = some(-2, 2);
    for (int i = 0; i < 3; ++i) s.world[12 + i] = some(-100, 100), s.world[3 + i * 4] = 0;
    s.world[15] = 1;
    s.mask = uint8_t(1 << upTo(3));
    if (chance(50)) s.mask = 0;
    s.doubleSided = chance(200), s.paletteBatch = chance(200), s.deforming = chance(200);
    s.poseRevision = uint64_t(upTo(3)), s.poseJob = next();
    s.sourceClass = uint8_t(chance(100));
    s.material = chance(500) ? owner(upTo(9)) : nullptr;
    for (float& v : s.tint) v = some(0, 1);
    s.vertexLayout = uint8_t(upTo(2)), s.meshRoughness = some(-1, 1), s.node = upTo(5) - 1, s.origin = RtSourceOrigin(upTo(5));
    s.hasBounds = chance(900);
    for (int i = 0; i < 3; ++i) s.boundsMin[i] = some(-3, 1), s.boundsMax[i] = some(0, 3);
    if (wild) {
        s.deformable = chance(30);
        if (chance(30)) g.indexCount += 1;
        if (chance(20)) s.world[upTo(15)] = NAN;
        if (chance(20)) s.world[upTo(15)] = INFINITY;
        if (chance(20)) s.boundsMin[upTo(3)] = NAN;
        if (chance(10)) s.ownerRevision = ~0ull;
        if (chance(10)) s.objectId = ~0ull;
    }
    return s;
}

static void told(const RtScene& scene) {
    const RtSceneStats& s = scene.stats();
    for (uint32_t v : {s.sources, s.instances, s.skippedDeformable, s.skippedInvalid, s.skippedPending, s.skippedCapacity, s.skippedDistance, s.skippedDuplicate,
                       s.skippedBudget, s.skippedFoliage, s.skippedPose, s.deformingInstances, s.blasRefitsThisFrame, s.refitsDeferred, s.deformRebuildsThisFrame,
                       s.tableSize, s.blasBuiltThisFrame, s.compactionsThisFrame, uint32_t(s.topLevelValid)})
        put(v);
    for (uint64_t v : {s.frames, s.blasRefits, s.deformRebuilds, s.poseUpdates, s.blasRefitFailed, s.blasBuilds, s.blasEvicted, s.blasFailed, s.compactions, s.tlasBuilds,
                       s.tlasRefits, s.tlasUnchanged, s.tlasFailed, s.budgetDenied, uint64_t(s.blasBytes), uint64_t(s.tlasBytes), scene.tableRevision(),
                       uint64_t(scene.cachedBlas())})
        put64(v);
    put(scene.topLevel().id);
    for (const RtInstanceRecord& r : scene.instances()) {
        put(r.userId), put64(r.objectId), put64(uint64_t(reinterpret_cast<uintptr_t>(r.owner))), put64(r.primitive), put(uint32_t(r.materialIndex)), put(uint32_t(r.mask));
        put(uint32_t(r.flags)), put64(r.blasKey), put(uint32_t(r.paletteBatch)), put(uint32_t(r.vertexLayout)), put(uint32_t(r.doubleSided)), put(uint32_t(r.deforming));
        for (float v : r.transform) put(v);
        for (float v : r.tint) put(v);
        for (float v : r.boundsMin) put(v);
        for (float v : r.boundsMax) put(v);
        put(r.meshRoughness), put(r.meshMetallic), put(uint32_t(r.node)), put(uint32_t(r.origin)), put(r.geometry.vertexBuffer.id), put(r.geometry.indexCount);
        put64(uint64_t(reinterpret_cast<uintptr_t>(r.material)));
    }
}

static void scenes() {
    gState = 77;
    for (int round = 0; round < 300; ++round) {
        const bool wild = round % 3 == 0;
        auto made = std::make_unique<Card>();
        Card& card = *made;
        RtSceneSettings s;
        s.rayDistance = some(20, 200), s.wholeScene = chance(300), s.maxInstances = chance(300) ? uint32_t(1 + upTo(40)) : 65536;
        s.maxBlasBuildsPerFrame = uint32_t(upTo(30)) + 1, s.maxBlasTrianglesPerFrame = uint64_t(upTo(3000)) + 1;
        s.maxCompactionsPerFrame = chance(900) ? 100000 : 0;   // which are packed first is not the same as before
        s.evictAfterFrames = uint32_t(upTo(8)), s.compaction = chance(800), s.refit = chance(800), s.foliage = chance(500);
        s.maxBlasRefitsPerFrame = uint32_t(upTo(12)), s.refitFullRateDistance = some(0, 60), s.refitMaxInterval = uint32_t(upTo(6)), s.rebuildAfterRefits = uint32_t(upTo(5));
        if (chance(200)) s.maxBlasBytes = size_t(2000 + upTo(60000));
        if (chance(200)) card.limit = size_t(9000 + upTo(90000));
        if (wild) card.refuse = 30;
        const int owners = 1 + upTo(30);
        RtScene scene(std::move(made), s);
        if (chance(900))
            scene.setPoseUpdater([&](RtSourceItem& i) {
                card.tell(7), card.tell(i.poseJob);
                if (chance(20)) return false;
                i.geometry.vertexBuffer.id += 1000;
                return true;
            });
        std::vector<RtSourceItem> list;
        const int count = upTo(90);
        for (int i = 0; i < count; ++i) list.push_back(thing(owners, wild));
        for (int frame = 0; frame < 25; ++frame) {
            const int what = upTo(10);
            if (what < 3)
                for (auto& i : list) i.world[12] += some(-1, 1);
            if (what < 6)
                for (auto& i : list) if (i.poseRevision) i.poseRevision = uint64_t(1 + upTo(4));
            if (what == 7)
                for (int k = 0; k < 6 && !list.empty(); ++k) {
                    const size_t at = size_t(upTo(int(list.size())));
                    list[at] = thing(owners, wild);
                }
            if (what == 8 && !list.empty()) list.resize(size_t(upTo(int(list.size()))));
            if (what == 9) for (int k = 0; k < 9; ++k) list.push_back(thing(owners, wild));
            if (chance(700)) {
                float eye[3];
                for (float& v : eye) v = some(-60, 60);
                scene.setViewer(eye);
            }
            if (chance(50)) scene.invalidateOwner(owner(upTo(owners)));
            if (chance(15)) scene.releaseAll();
            card.there = !chance(20);
            scene.beginFrame();
            const size_t external = size_t(upTo(4));
            for (size_t i = 0; i < list.size(); ++i) i < external ? scene.addExternal(list[i]) : scene.add(list[i]);
            for (const auto& i : list) put64(RtScene::blasKey(i));
            put(uint32_t(scene.build()));
            told(scene), card.lists();
            if (chance(800)) card.completed = card.submitted++;
        }
        scene.releaseAll();
        told(scene), card.lists();
        if (!card.all.empty()) ++gFailed, std::puts("FAIL structures left");
    }
    expect("scenes", 0x76c563b1u);
}

static void times() {
    gState = 5;
    std::vector<RtSourceItem> list;
    for (int i = 0; i < 5000; ++i) list.push_back(thing(200, false)), list.back().deforming = false;
    auto made = std::make_unique<Card>();
    Card& card = *made;
    card.quiet = true;
    RtSceneSettings s;
    s.wholeScene = true, s.maxBlasBuildsPerFrame = 100000, s.maxBlasTrianglesPerFrame = ~0u;
    RtScene scene(std::move(made), s);
    const auto frame = [&] {
        scene.beginFrame();
        for (const auto& i : list) scene.add(i);
        scene.build();
        card.completed = card.submitted++, card.gone.clear(), card.packed.clear();
        gKeep = scene.instances().size();
    };
    frame(), frame(), frame();
    timed("still frame of 5000", 10, [&](int) { frame(); });
    timed("all 5000 move", 10, [&](int i) {
        for (auto& o : list) o.world[12] += float(i + 1);
        frame();
    });
    for (auto& o : list) o.deforming = true;
    timed("all 5000 bend", 4, [&](int) { frame(); });
}
int main() {
    scenes(), times();
    std::puts(gFailed ? "FAILED" : "ok");
    return gFailed != 0;
}

// The tables that a ray of the graphics card reads where it hits (engine/render/RtMaterials.h): the same rows, places and changes as in the old C++.
// NEMI_TIME=1 prints how long it takes.
#include "engine/render/Model.h"
#include "engine/render/RtMaterials.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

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

using namespace nemi::render::rt;

static void put(const std::vector<RtRange>& list) {
    put(uint32_t(list.size()));
    for (const auto& r : list) put(r.first), put(r.count);
}
template <class R> static void rows(const std::vector<R>& list) {
    static_assert(sizeof(R) % 4 == 0);
    put(uint32_t(list.size()));
    for (const R& r : list) {
        uint32_t w[sizeof(R) / 4];
        std::memcpy(w, &r, sizeof r);
        for (uint32_t v : w) put(v);
    }
}
static void look(Material& m, int pictures) {
    m.baseColor.x = some(0, 1), m.baseColor.w = some(0, 1);
    m.roughness = some(0, 1);
    m.alpha = chance(300) ? AlphaMode::Mask : chance(200) ? AlphaMode::Blend : AlphaMode::Opaque;
    m.doubleSided = chance(300);
    m.baseTex = upTo(pictures + 1) - 1, m.normalTex = chance(500) ? -1 : upTo(pictures), m.mrTex = chance(500) ? -1 : upTo(pictures);
    m.occlusionTex = chance(300) ? m.mrTex : -1;
    m.emissiveTex = chance(800) ? -1 : upTo(pictures);
}
static mat4 matrix() {
    mat4 m{};
    for (float& v : m.m) v = some(-2, 2);
    if (chance(20)) m.m[0] = m.m[1] = m.m[2] = 0;
    return m;
}
static void scenes() {
    constexpr int kPictures = 7;
    for (int scene = 0; scene < 60; ++scene) {
        std::vector<Model> models(3);
        for (auto& m : models) {
            m.images.resize(kPictures);
            for (auto& i : m.images) i.tex.id = chance(100) ? 0 : 1 + next() % 12;
            m.materials.resize(5);
            for (auto& x : m.materials) look(x, kPictures);
        }
        std::vector<Material> others(3);
        for (auto& x : others) look(x, kPictures);
        const bool given = chance(500);   // rows from the scene of the card, or places of the table
        std::vector<RtDrawObject> list;
        RtSceneTables t;
        uint64_t lastId = 0, done = 0;
        const auto thing = [&] {
            RtDrawObject o;
            o.objectId = ++lastId * 0x9e3779b97f4a7c15ull;
            const Model& m = models[size_t(upTo(3))];
            o.model = &m;
            if (chance(700)) o.materialIndex = upTo(5), o.material = &m.materials[size_t(o.materialIndex)];
            else o.material = &others[size_t(upTo(3))];
            o.world = matrix();
            o.tint.w = chance(800) ? 1.f : some(0, 1);
            o.transparent = chance(100), o.meshVertices = chance(200);
            o.firstIndex = next() % 999, o.indexCount = next() % 999, o.baseVertex = next() % 99, o.vertexStride = chance(900) ? 0 : 32;
            return o;
        };
        for (int frame = 1; frame < 60; ++frame) {
            for (int k = upTo(chance(100) ? 40 : 4); k > 0; --k) list.push_back(thing());
            for (int k = upTo(chance(100) ? 40 : 4); k > 0 && !list.empty(); --k) list.erase(list.begin() + upTo(int(list.size())));
            if (chance(30)) list.clear();
            for (int k = upTo(3); k > 0 && list.size() > 1; --k) {
                const size_t a = size_t(upTo(int(list.size()))), b = size_t(upTo(int(list.size())));
                std::swap(list[a], list[b]);
            }
            for (auto& o : list) if (chance(100)) o.world = matrix();
            if (chance(200)) {
                Material& m = models[size_t(upTo(3))].materials[size_t(upTo(5))];
                look(m, kPictures);
            }
            if (given) {   // rows with holes; they move sometimes
                uint32_t row = 0;
                const bool holes = chance(300);
                for (auto& o : list) o.row = row, row += 1 + (holes ? next() % 3 : 0);
            }
            auto now = list;
            if (chance(100) && !now.empty()) now.push_back(now[size_t(upTo(int(now.size())))]);
            if (chance(100)) now.push_back(thing()), now.back().objectId = 0;
            if (chance(50)) now.push_back(thing()), now.back().row = given ? kRtNoSlot : 5;
            if (chance(50)) now.push_back(thing()), now.back().row = kRtMaxInstanceSlots;
            if (done + 1 < uint64_t(frame) && chance(700)) done += 1 + next() % uint32_t(uint64_t(frame) - done - 1);
            RtUpdateStats s;
            const RtFences f{uint64_t(frame), done};
            if (chance(500)) s = t.update(now, f, [](const RtDrawObject& o) { return RtGeometryAddress{o.objectId, o.objectId + 1}; });
            else s = t.update(now, f, {}, [&](const RtDrawObject& o) {
                RtMaterialSource m = materialSource(*o.model, *o.material);
                if (o.meshVertices) m.constants.roughness = .6f;
                return m;
            });
            for (uint32_t v : {s.instances, s.added, s.changed, s.removed, s.unchanged, s.rejected, s.materials, s.textures}) put(v);
            for (const auto& o : now) if (o.objectId) put(t.instances().slotOf(o.objectId));
            if (chance(200)) t.instances().reserveRows(uint32_t(upTo(200)));
            rows(t.instances().records()), rows(t.materials().records());
            put(t.instances().capacity()), put(t.materials().capacity()), put(t.textures().capacity()), put(uint32_t(t.materials().rewrites()));
            if (chance(800)) {
                put(t.instances().takeDirtyRanges()), put(t.materials().takeDirtyRanges());
                for (const auto& w : t.textures().takeWrites()) put(w.slot), put(w.texture.id);
            }
        }
    }
    expect("scenes", 0x7e3122f9);
}
static void times() {
    if (!std::getenv("NEMI_TIME")) return;
    Model m;
    m.images.resize(5);
    for (size_t i = 0; i < 5; ++i) m.images[i].tex.id = uint32_t(i + 1);
    m.materials.resize(40);
    for (auto& x : m.materials) look(x, 5);
    std::vector<RtDrawObject> list(5000);
    for (size_t i = 0; i < list.size(); ++i) {
        auto& o = list[i];
        o.objectId = i * 77 + 1, o.row = uint32_t(i), o.model = &m, o.materialIndex = upTo(40), o.material = &m.materials[size_t(o.materialIndex)], o.world = matrix();
    }
    RtSceneTables t;
    uint64_t f = 1;
    const auto ask = [&](bool all) {
        ++f;
        t.update(list, {f, f - 1}, {}, all ? std::function<RtMaterialSource(const RtDrawObject&)>([](const RtDrawObject& o) { return materialSource(*o.model, *o.material); }) : nullptr);
        gKeep = t.instances().takeDirtyRanges().size() + t.materials().takeDirtyRanges().size();
    };
    timed("still frame of 5000", 10, [&](int) { ask(false); });
    timed("the same with own materials", 10, [&](int) { ask(true); });
    timed("all 5000 move", 10, [&](int i) {
        for (auto& o : list) o.world.m[12] += float(i + 1);
        ask(true);
    });
    timed("all 5000 come and go", 4, [&](int) { t.update({}, {++f, f - 1}), ask(true); });
}
int main() {
    scenes(), times();
    std::puts(gFailed ? "FAILED" : "ok");
    return gFailed != 0;
}

// Lamps on the graphics card (engine/render/Lights.h, engine/fledge/lamp_draw.fdg): every call of the device is that of the old C++.
#include "engine/data/Json.h"
#include "engine/render/VirtualShadowLocalSampling.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <functional>
#include <map>
#include <memory>
#include <random>
#include <span>
#include <string>
#include <vector>
#define private public   // lamps with pages of shadows are set up here without what draws the pages
#include "engine/render/Lights.h"
#undef private
#include "trace_device.h"

using namespace nemi;
using namespace nemi::render;

namespace nemi::render {
// As in Lights.cpp.
struct LocalVsmLegacyLightMapState {
    LocalShadowRasterBank::Binding binding{};
    struct Entry {size_t ordinal=0;uint32_t key=0;uint64_t lifetime=0;LocalShadowSampleUniforms uniforms{};};
    std::vector<Entry> entries;
    const Entry* find(size_t ordinal,const PointLight& light)const{
        for(const auto& e:entries)if(e.ordinal==ordinal&&e.key==light.key&&e.lifetime==light.virtualShadowLifetime)return &e;
        return nullptr;
    }
};
}

static std::mt19937 r(5);
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
static bool one(uint32_t n) { return below(n) == 0; }
static float real(float a, float b) { return a + (b - a) * (float(r() >> 8) / 16777216.f); }
static float3 place(float side) {
    const float x = real(-side, side), y = real(-side, side), z = real(-side, side);
    return {x, y, z};
}
static PointLight lamp(float side) {
    PointLight l;
    l.pos = place(side);
    l.radius = real(0, 12);
    l.color = place(1);
    l.color = {std::fabs(l.color.x), std::fabs(l.color.y), std::fabs(l.color.z)};
    l.intensity = real(-0.1f, 6);
    if (one(3)) l.halo = real(-1, 4), l.haloAlpha = real(-0.2f, 2);
    if (one(2)) l.key = 1 + below(60), l.virtualShadowLifetime = 1 + below(3);
    if (one(2)) l.groundY = l.pos.y - real(-1, 9);
    if (one(3)) {
        const float3 to = place(1);
        l.makeSpot(to, real(5, 170));
        if (one(2)) l.beam = real(-0.2f, 2);
    }
    return l;
}
static Camera camera() {
    Camera c;
    c.target = place(30);
    c.distance = real(1, 90); c.yaw = real(-4, 4), c.pitch = real(0.1f, 1.5f), c.fovY = real(0.2f, 1.6f), c.ortho = one(5);
    return c;
}
static StaticLightGrid grid(int rows, int shape) {
    StaticLightGrid g;
    g.texels.resize(size_t(rows) * 2048);
    for (size_t i = 0; i < g.texels.size(); i += 97) g.texels[i].x = float(i);
    g.size = {float(shape), 2, 3, 2048};
    return g;
}

static uint64_t games(int fails, bool deaf) {
    TraceDevice d;
    for (int game = 0; game < 160; ++game) {
        LightSystem s;
        d.dice = uint32_t(game * 7919 + fails), d.idle = true, d.fails = fails;
        d.about.clipDepthZeroToOne = game & 1, d.about.renderTargetFlipY = game & 2;
        s.quality_ = LightQuality(below(4));
        const bool made = s.init(d);
        d.note(made ? "made" : "not made", {double(s.standaloneTargetOrphans())});
        if (!made) continue;
        d.idle = !deaf;
        std::vector<LightSystem::PreparedFrame> kept;
        int rows = 0;
        for (int k = 0; k < 8; ++k) {
            if (one(2)) s.setQuality(LightQuality(one(2) ? 3 : below(4)));
            if (one(3)) s.setLinearScene(one(2));
            if (one(3)) s.setIndirectQuality(IndirectQuality(below(3)));
            if (one(4)) {
                rows = int(below(4));
                d.note("grid", {double(s.setStaticLightGrid(rows ? grid(rows, 1) : StaticLightGrid{}))});
            }
            if (one(2) && rows) {
                const StaticLightGrid g = grid(rows, one(4) ? 2 : 1);
                std::vector<uint32_t> changed;
                for (uint32_t i = below(6); i; --i) {
                    const uint32_t more = one(9) ? 5000 : 0;
                    changed.push_back(below(uint32_t(g.texels.size()) + more));
                }
                d.note("change", {double(s.updateStaticLightGrid(g, changed))});
            }
            const Camera c = camera();
            s.begin(c, real(0.3f, 3));
            for (uint32_t i = one(9) ? 1024 : below(40); i; --i) s.add(lamp(40));
            for (uint32_t i = one(9) ? 3000 : below(20); i; --i) {
                const float3 at = place(30), color = place(1);
                const float size = real(-0.1f, 3), alpha = real(-0.1f, 2);
                s.addHalo(at, size, color, alpha);
            }
            for (uint32_t i = below(20); i; --i) {
                const float3 at = place(30);
                const float x = real(0, 3), z = real(0, 3), strength = real(-0.1f, 1), soft = real(0, 1);
                s.addContactShadow(at, x, z, strength, one(2), soft);
            }
            const bool cone = s.prepareSpotShadow();
            const auto pass = s.spotShadowPass();
            d.note("cone", {double(cone), double(pass.depthTarget.id), double(s.spotShadowSize())}), d.bytes(s.spotShadowMatrix().m, 64);
            if (one(2) && !s.lights_.empty()) {
                auto pages = std::make_shared<LocalVsmLegacyLightMapState>();
                pages->binding.frameFence = one(5) ? 0 : d.fence;
                pages->binding.atlas.id = 50, pages->binding.table.id = 51;
                for (size_t i = 0; i < s.lights_.size(); ++i)
                    if (one(3) || pages->entries.empty()) {
                        LocalShadowSampleUniforms u;
                        float* const f = &u.position.x;
                        for (int n = 0; n < 104; ++n) f[n] = real(-3, 3);
                        pages->entries.push_back({i, s.lights_[i].key, s.lights_[i].virtualShadowLifetime, u});
                    }
                if (s.ensureLocalVsmMapPipeline()) s.localVsmMap_ = pages;
            }
            s.renderMap();
            const LightStats& t = s.stats();
            d.note("map", {double(t.lights), double(t.perPixel), double(t.mapQuads), double(t.mapDrawn), double(t.mapSize), double(t.localVsmMapDraws), double(t.localVsmMapLights), double(!!s.localVsmMap_)});
            const int water = one(2) ? 5 : -1;
            s.bind(2, 1, water, one(2));
            const int w = int(below(400)), h = int(below(400));
            const float3 clear = place(1);
            const int divisor = int(below(6)), first = 2 + int(below(3)), second = 2 + int(below(3));
            if (s.beginReflection(w, h, clear, divisor)) s.drawHalos(c.view(), false), s.endReflection();
            s.orientNereidReflectionPair(w, h, first, second);
            if (one(2) && s.beginNereidSecondaryReflection(w, h, clear, second)) {
                s.endNereidSecondaryReflection();
                if (one(3)) d.note("promoted", {double(s.promoteNereidSecondaryReflection())});
                else if (s.beginReflection(w, h, clear, 3)) s.endReflection(), s.activateNereidDualReflection(0.4f, 9);
            }
            s.bindNereidSecondaryReflection(6);
            if (one(5)) s.releaseNereidSecondaryReflection();
            s.bind(2, 1, 5);
            s.drawHalos(c.proj(1.5f, false) * c.view());
            d.note("glows", {double(t.beams), double(t.halos), double(t.decals), double(t.reflW), double(t.reflH), double(t.nereidSecondaryW)});
            const auto memory = s.ownedGpuMemoryStats();
            d.note("memory", {double(memory.bufferKnownBytes), double(memory.textureKnownBytes)});
            LightUniforms u;
            gfx::TextureHandle light;
            const bool there = s.rayTracingSnapshot(u, light);
            d.note("snapshot", {double(there), double(light.id)}), d.bytes(&u, sizeof u);
            ++d.fence;
        }
        s.shutdown();
        d.note("gone", {double(s.standaloneTargetOrphans()), double(d.buffers.size()), double(d.textures.size())});
    }
    std::printf("%016llx of %llu calls\n", (unsigned long long)d.hash, (unsigned long long)d.calls);
    return d.hash;
}

int main() {
    const uint64_t a = games(0, false), b = games(60, false), c = games(20, true);
    if (std::getenv("NEMI_TIME")) {
        TraceDevice d;
        LightSystem s;
        s.setQuality(LightQuality::High);
        s.init(d);
        const Camera look = camera();
        const mat4 m = look.view();
        s.begin(look, 1.5f);
        for (int i = 0; i < 200; ++i) s.add(lamp(40));
        const auto time = [&](const char* what, auto&& f) {
            double best = 1e9;
            for (int k = 0; k < 9; ++k) {
                const auto t = std::chrono::steady_clock::now();
                for (int i = 0; i < 200; ++i) f();
                best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count() / 200);
            }
            std::printf("  %s: %.3f us\n", what, best);
        };
        time("bind", [&] { s.bind(); });
        time("map of 200 lamps", [&] { s.renderMap(); });
        time("glows of 200 lamps", [&] { s.drawHalos(m); });
        s.shutdown();
    }
    if (a != 0xca50f2860a3520fcull || b != 0xab6b793a5f53d8a5ull || c != 0x8d0b05b71e230d31ull) return std::puts("other calls than before"), 1;
    std::puts("ok");
}

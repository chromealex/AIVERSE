// Sprites on the graphics card (engine/render/SpriteBatch.h, engine/fledge/sprite_draw.fdg): every call of the device is that of the old C++.
#include "engine/render/SpriteBatch.h"
#include "trace_device.h"
#include <chrono>
#include <cstdlib>
#include <random>

using namespace nemi;
using namespace nemi::render;

static std::mt19937 r(3);
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
static bool one(uint32_t n) { return below(n) == 0; }
static float real(float a, float b) { return a + (b - a) * (float(r() >> 8) / 16777216.f); }
static mat4 view() {
    mat4 m{};
    for (float& f : m.m) f = real(-2, 2);
    return m;
}
static void quads(SpriteBatch& b, uint32_t n) {
    for (uint32_t i = 0; i < n; ++i) {
        SpriteVertex v[4]{};
        for (auto& c : v) c.pos.x = real(-9, 9), c.pos.y = real(-9, 9), c.uv.x = real(0, 1), c.color = uint32_t(r()), c.rpos.w = real(0, 1);
        gfx::TextureHandle t;
        t.id = 1 + below(4);
        const int layer = int(below(3));
        const float key = real(-5, 5);
        b.quadEx(t, v, layer, key, below(4));
        if (!one(3)) continue;
        float3 c[4]{};
        float2 uv[4]{};
        for (auto& p : c) p.x = real(-9, 9), p.y = real(-9, 9);
        b.caster(t, c, uv);
    }
}

static uint64_t games(int fails, bool deaf) {
    TraceDevice d;
    d.fails = fails, d.idle = !deaf;
    for (int game = 0; game < 40; ++game) {
        SpriteBatch b;
        d.dice = uint32_t(game * 7919 + fails), d.idle = true;
        const bool made = b.init(d);
        d.note(made ? "made" : "not made");
        if (!made) continue;
        SpriteLighting light;
        light.bind = [&] { d.note("bind the light"); };
        if (game % 3) light.bindReflection = [&](int slot) { d.note("bind the mirror", {double(slot)}); };
        light.ref = {real(0, 2), 0, real(0, 2)}, light.receiveShadows = one(2);
        std::vector<SpriteVertex> corners;
        for (uint32_t i = game == 3 ? 70000 : 4 * below(90); i; --i) corners.push_back({{real(-9, 9), 0, 0}, {}, i, 0, {}});
        d.fails = 0;
        SpriteMesh mesh = b.buildMesh(d, corners);
        d.fails = fails;
        gfx::TextureHandle picture;
        picture.id = 9;
        for (int k = 0; k < 6; ++k) {
            b.begin();
            quads(b, k == 4 && game == 5 ? 40000 : below(60));
            const mat4 m = view();
            const SpriteLighting* l = one(3) ? nullptr : &light;
            std::shared_ptr<SpriteBatch::PreparedFrame> frame;
            const int kind = int(below(4));
            if (kind < 2) {
                d.fails = 0;   // a failure there is an exception
                frame = b.beginFramePreparation();
                quads(b, below(9));
                b.prepareFrameUploads(d);
                if (kind) b.commitFramePreparation(frame);
                d.fails = fails;
            }
            b.flushCasters(d, m);
            b.drawMesh(d, mesh, picture, m, l, one(2));
            if (l) b.drawWater(d, mesh, picture, m, *l);
            b.flush(d, m, l);
            if (one(2)) b.flush(d, m, nullptr);
            d.note("draws", {double(b.drawCalls()), double(b.hasWaterReactive()), double(b.size()), double(b.casterCount())});
            const int w = int(below(900)), h = int(below(900));
            const uint32_t n = b.renderWaterReactive(d, {below(6)}, w, h, mesh, picture, m);
            const auto memory = b.ownedGpuMemoryStats();
            d.note("ripples", {double(n), double(memory.bufferKnownBytes)});
            frame.reset();
            d.fence += 1, d.completed = d.fence - 1;
            b.collectRetired(d);
        }
        b.destroyMesh(d, mesh);
        b.shutdownAfterGpuIdle();
    }
    std::printf("%016llx of %llu calls\n", (unsigned long long)d.hash, (unsigned long long)d.calls);
    return d.hash;
}

int main() {
    const uint64_t a = games(0, false), b = games(60, false);
    if (std::getenv("NEMI_TIME")) {
        TraceDevice d;
        SpriteBatch s;
        s.init(d);
        quads(s, 1000);
        const mat4 m = view();
        double best = 1e9;
        for (int k = 0; k < 9; ++k) {
            const auto t = std::chrono::steady_clock::now();
            for (int i = 0; i < 100; ++i) s.flush(d, m);
            best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count() / 100);
        }
        std::printf("  1000 quads that were uploaded: %.3f us\n", best);
        s.shutdown();
    }
    if (a != 0x4382d722c1d60545ull || b != 0xd5e1decfb7f32547ull) return std::puts("other calls than before"), 1;
    std::puts("ok");
}

// Sprites of 2D games: the part of an atlas page that a sprite shows, the order of the quads and what is drawn together (engine/render/SpriteBatch.h):
// the same as in the old C++. NEMI_TIME=1 prints how long it takes.
#include "engine/render/SpriteBatch.h"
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
struct Recorder final : gfx::Device {
    gfx::DeviceInfo about;
    std::string error;
    uint32_t made = 100;
    int slots = 16;
    bool noted = true;
    const gfx::DeviceInfo& info() const override { return about; }
    const std::string& lastError() const override { return error; }
    int maxFragmentTextureSlots() const override { return slots; }
    bool supportsRenderTargetPasses() const override { return true; }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc&) override { return {++made}; }
    void updateBuffer(gfx::BufferHandle, const void* p, size_t n, size_t) override { floats(p, n); }
    void destroyBuffer(gfx::BufferHandle) override {}
    gfx::TextureHandle createTexture(const gfx::TextureDesc& t) override { return note(t.width), note(t.height), gfx::TextureHandle{++made}; }
    void updateTexture(gfx::TextureHandle, int, int, int, int, const void*, int) override {}
    void destroyTexture(gfx::TextureHandle) override {}
    gfx::ShaderHandle createShader(const gfx::ShaderDesc&) override { return {++made}; }
    void destroyShader(gfx::ShaderHandle) override {}
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc&) override { return {++made}; }
    void destroyPipeline(gfx::PipelineHandle) override {}
    void beginFrame(int, int) override {}
    void endFrame() override {}
    bool waitForResourceIdle() override { return true; }
    void beginPass(const gfx::PassDesc& p) override { note(int(p.colorTarget.id)), note(int(p.depthTarget.id)); }
    void endPass() override {}
    void setViewport(const gfx::Rect&) override {}
    void setScissor(const gfx::Rect&) override {}
    void setPipeline(gfx::PipelineHandle p) override { note(int(p.id)); }
    void setVertexBuffer(gfx::BufferHandle b, size_t) override { note(int(b.id)); }
    void setIndexBuffer(gfx::BufferHandle, size_t) override {}
    void setTexture(int i, gfx::TextureHandle t) override { note(i), note(int(t.id)); }
    void setUniforms(int, const void* p, size_t n) override { floats(p, n); }
    void draw(uint32_t n, uint32_t) override { note(int(n)); }
    void drawIndexed(uint32_t n, uint32_t, int32_t base, uint32_t) override { note(int(n)), note(base); }
    void note(int v) { if (noted) put(uint32_t(v)); }
    void floats(const void* p, size_t n) {
        if (!noted) return;
        put(uint32_t(n));
        for (size_t i = 0; i < n / 4; ++i) put(static_cast<const float*>(p)[i]);
    }
};


static AtlasFrame frame(int wide, int high) {
    AtlasFrame f;
    f.tex.id = 1 + next() % 5;
    auto& r = f.region;
    r.w = 1 + upTo(wide), r.h = 1 + upTo(high);
    r.offsetX = upTo(wide - r.w + 1), r.offsetY = upTo(high - r.h + 1);
    r.x = upTo(900), r.y = upTo(900);
    r.sourceW = wide, r.sourceH = high;
    r.rotated = chance(400);
    f.pageW = chance(300) ? 2048 : 1024, f.pageH = chance(300) ? 512 : 1024;
    if (chance(500)) {   // a polygon inside of a circle, seldom with too many corners
        const int n = chance(100) ? 30 + upTo(40) : 3 + upTo(9);
        for (int i = 0; i < n; ++i) {
            const float k = 4.f * float(i) / float(n), a = k - float(int(k));
            const float x[5]{0, 1, 1, 0, 0}, y[5]{0, 0, 1, 1, 0};
            const int c = int(k);
            r.mesh.push_back((x[c] + (x[c + 1] - x[c]) * a) * float(r.w));
            r.mesh.push_back((y[c] + (y[c + 1] - y[c]) * a) * float(r.h));
        }
    }
    return f;
}
static AtlasSprite sheet(int cols, int rows, int wide, int high) {
    AtlasSprite s;
    s.cols = cols, s.rows = rows;
    for (int i = 0; i < cols * rows; ++i) s.frames.push_back(frame(wide, high));
    return s;
}
static float4 rectangle(int cols, int rows) {
    float4 uv;
    if (chance(700)) {   // a frame of the sheet
        const int c = upTo(cols), r = upTo(rows);
        uv = {float(c) / float(cols), float(r) / float(rows), float(c + 1) / float(cols), float(r + 1) / float(rows)};
    } else uv.x = some(-.2f, 1.2f), uv.y = some(-.2f, 1.2f), uv.z = some(-.2f, 1.2f), uv.w = some(-.2f, 1.2f);
    if (chance(300)) std::swap(uv.x, uv.z);
    if (chance(100)) std::swap(uv.y, uv.w);
    if (chance(20)) uv.z = uv.x;
    return uv;
}
static void shapes() {
    for (int i = 0; i < 20000; ++i) {
        const int cols = 1 + upTo(6), rows = 1 + upTo(4), wide = 1 + upTo(120), high = 1 + upTo(120);
        const AtlasSprite s = sheet(cols, rows, wide, high);
        TextureRef t;
        t.tex.id = 9, t.width = chance(10) ? 0 : cols * wide, t.height = rows * high;
        if (chance(900)) t.sprite = &s;
        else t.u0 = some(0, .5f), t.v0 = some(0, .5f), t.u1 = some(.5f, 1), t.v1 = some(.5f, 1);
        SpriteShape o;
        const bool drawn = spriteShape(t, rectangle(cols, rows), o);
        put(uint32_t(drawn)), put(o.tex.id);
        if (!drawn) continue;
        put(uint32_t(o.count));
        for (int k = 0; k < o.count; ++k) put(o.ab[k].x), put(o.ab[k].y);
        for (float v : o.m) put(v);
    }
    expect("shapes", 0xd9013c3d);
}
static void corner(SpriteVertex& v) {
    v.pos.x = some(-9, 9), v.pos.y = some(-9, 9), v.pos.z = some(-9, 9);
    v.uv.x = some(0, 1), v.uv.y = some(0, 1);
    v.color = next(), v.team = next();
    v.rpos.x = some(-9, 9), v.rpos.y = some(-9, 9), v.rpos.z = some(-9, 9), v.rpos.w = some(0, 1);
}
static void fill(SpriteBatch& b, int quads, int casters, int pictures, int layers) {
    for (int i = 0; i < quads; ++i) {
        SpriteVertex v[4];
        for (auto& c : v) corner(c);
        gfx::TextureHandle t;
        t.id = chance(5) ? 0 : 1 + next() % uint32_t(pictures);
        const int layer = upTo(layers) - 1;
        const float key = chance(300) ? float(upTo(6)) : some(-50, 50);
        b.quadEx(t, v, layer, key, next() % 4);
    }
    for (int i = 0; i < casters; ++i) {
        float3 c[4];
        float2 uv[4];
        for (int k = 0; k < 4; ++k) c[k].x = some(-9, 9), c[k].y = some(-9, 9), c[k].z = some(-9, 9), uv[k].x = some(0, 1), uv[k].y = some(0, 1);
        gfx::TextureHandle t;
        t.id = 1 + next() % uint32_t(pictures);
        b.caster(t, c, uv);
    }
}
static void frames() {
    Recorder d;
    SpriteBatch b;
    if (!b.init(d)) ++gFailed, std::printf("FAIL init\n");
    mat4 m{};
    for (int i = 0; i < 16; ++i) m.m[i] = float(i);
    SpriteLighting light;
    light.bind = [] { put(77u); };
    light.ref = {.5f, 0, 2};
    const AtlasSprite s = sheet(3, 2, 60, 40);
    TextureRef t;
    t.tex.id = 9, t.width = 180, t.height = 80, t.sprite = &s;
    for (int i = 0; i < 400; ++i) {
        b.begin();
        const int quads = upTo(60), casters = upTo(30), pictures = 1 + upTo(5), layers = 1 + upTo(4);
        fill(b, quads, casters, pictures, layers);
        for (int k = 0; k < 5; ++k) {
            float3 c[4];
            for (auto& p : c) p.x = some(-9, 9), p.y = some(-9, 9), p.z = some(-9, 9);
            const float4 uv = rectangle(3, 2);
            b.quad(t, c, uv, 7, 8, 1, 2.f);
        }
        b.flushCasters(d, m);
        b.flush(d, m, chance(500) ? &light : nullptr);
        put(b.drawCalls());
        if (chance(300)) {   // more of them after the first drawing
            fill(b, 5, 5, 3, 2);
            b.flushCasters(d, m);
            b.flush(d, m, &light);
        }
        b.flush(d, m, nullptr);
    }
    b.shutdown();
    expect("frames", 0xdf50b789);
}
static void times() {
    if (!std::getenv("NEMI_TIME")) return;
    const AtlasSprite s = sheet(8, 8, 64, 64);
    TextureRef t;
    t.tex.id = 9, t.width = t.height = 512, t.sprite = &s;
    std::vector<float4> uv(256);
    for (auto& r : uv) r = rectangle(8, 8);
    SpriteShape o;
    timed("shape", 100000, [&](int i) { gKeep = size_t(spriteShape(t, uv[size_t(i) % 256], o)) + size_t(o.count); });
    Recorder d;
    d.noted = false;
    SpriteBatch b;
    b.init(d);
    mat4 m{};
    b.begin();
    fill(b, 2000, 2000, 5, 4);
    timed("frame of 2000", 50, [&](int) { fill(b, 1, 1, 5, 4), b.flush(d, m), b.flushCasters(d, m); });
    b.shutdown();
}
int main() {
    shapes(), frames(), times();
    std::puts(gFailed ? "FAILED" : "ok");
    return gFailed != 0;
}

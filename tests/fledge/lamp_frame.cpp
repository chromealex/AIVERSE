// The lamps of a frame (engine/render/Lights.h) and rooms that do not see the open sky (InteriorVolumes.h): all that a graphics device gets.
// The recorded results are those of the C++ before.
#include "engine/render/Lights.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <string>
using namespace nemi;
using namespace nemi::render;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}
static float between(float a, float b) { return a + (b - a) * float(below(1u << 20u)) / float(1u << 20u); }
static float3 spot(float side) {
    const float x = between(-side, side), y = between(-side, side), z = between(-side, side);
    return {x, y, z};
}

static uint32_t hash = 2166136261u;
static FILE* dump;
static size_t numbers;
static void add(float v) {
    ++numbers;
    if (dump) std::fprintf(dump, "%.9g\n", double(v));
    uint32_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 4);
    for (int i = 0; i < 4; ++i) hash = (hash ^ ((bits >> (8 * i)) & 255u)) * 16777619u;
}
static void add(int v) { add(float(v)); }
static void add(const void* data, size_t bytes) {
    for (size_t i = 0; i + 4 <= bytes; i += 4) {
        float f;
        std::memcpy(&f, static_cast<const char*>(data) + i, 4);
        add(f);
    }
}
static int failed = 0;
static void expect(const char* what, uint32_t want) {
    if (dump) std::fprintf(dump, "# %s\n", what);
    if (hash != want) std::printf("FAIL %s: %08x, want %08x\n", what, hash, want), failed = 1;
    hash = 2166136261u;
}

struct Device : gfx::Device {
    gfx::DeviceInfo inf{};
    std::string err;
    uint32_t serial = 1;
    bool quiet = false;
    void note(std::initializer_list<int> list) {
        if (!quiet)
            for (const int i : list) add(i);
    }
    const gfx::DeviceInfo& info() const override { return inf; }
    const std::string& lastError() const override { return err; }
    bool supports(gfx::PixelFormat) const override { return true; }
    bool waitForResourceIdle() override { return true; }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc&) override { return {serial++}; }
    void updateBuffer(gfx::BufferHandle, const void* d, size_t n, size_t at) override {
        note({int(n), int(at)});
        if (!quiet) add(d, n);
    }
    void destroyBuffer(gfx::BufferHandle) override {}
    gfx::TextureHandle createTexture(const gfx::TextureDesc& d) override {
        note({d.width, d.height, int(d.format)});
        return {serial++};
    }
    void updateTexture(gfx::TextureHandle, int, int, int, int, const void*, int) override {}
    bool updateTextureRegion(gfx::TextureHandle, const gfx::TextureUploadDesc& u) override {
        note({u.x, u.y, u.width, u.height, int(u.rowPitchBytes)});
        add(u.data, 64);
        return true;
    }
    void destroyTexture(gfx::TextureHandle) override {}
    gfx::ShaderHandle createShader(const gfx::ShaderDesc&) override { return {serial++}; }
    void destroyShader(gfx::ShaderHandle) override {}
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc&) override { return {serial++}; }
    void destroyPipeline(gfx::PipelineHandle) override {}
    void beginFrame(int, int) override {}
    void endFrame() override {}
    void beginPass(const gfx::PassDesc& p) override {
        note({p.colorTarget.id != 0, p.depthTarget.id != 0});
        if (!quiet) add(p.clearColor, 16);
    }
    void endPass() override {}
    void setViewport(const gfx::Rect& r) override { note({r.x, r.y, r.w, r.h}); }
    void setScissor(const gfx::Rect&) override {}
    void setPipeline(gfx::PipelineHandle p) override { note({int(p.id)}); }
    void setVertexBuffer(gfx::BufferHandle b, size_t at) override { note({int(b.id), int(at)}); }
    void setIndexBuffer(gfx::BufferHandle, size_t) override {}
    void setTexture(int slot, gfx::TextureHandle t) override { note({slot, int(t.id)}); }
    void setUniforms(int slot, const void* d, size_t n) override {
        note({slot});
        if (!quiet) add(d, n);
    }
    void draw(uint32_t n, uint32_t first) override { note({int(n), int(first)}); }
    void drawIndexed(uint32_t, uint32_t, int32_t, uint32_t) override {}
};

static PointLight lamp(float side) {
    PointLight l;
    l.pos = spot(side);
    l.radius = between(0.0f, 12.0f);
    l.color = {between(0, 1), between(0, 1), between(0, 1)};
    l.intensity = between(-0.1f, 6);
    if (below(3) == 0) l.priority = between(0, 4);
    if (below(3) == 0) l.halo = between(-1, 4), l.haloAlpha = between(-0.2f, 2);
    if (below(2)) l.key = 1 + below(60);
    if (below(3) == 0) l.rank = between(-1, 3);
    if (below(2)) l.groundY = l.pos.y - between(-1, 9);
    if (below(3) == 0) {
        const float3 to = below(5) ? spot(1) : float3{0, -1, 0};
        const float angle = between(5, 170), soft = between(0, 1);
        l.makeSpot(to, angle, soft);
        if (below(2)) l.beam = between(-0.2f, 2);
        if (below(8) == 0) l.shadowMode = ShadowVisibilityMode::Off;
    }
    return l;
}

static Camera camera() {
    Camera c;
    c.target = spot(200);
    c.distance = between(1, 90);
    c.yaw = between(-4, 4);
    c.pitch = below(6) ? between(-0.2f, 1.57f) : 1.5707964f;
    c.fovY = between(0.2f, 1.6f);
    c.ortho = below(5) == 0;
    return c;
}

static std::vector<InteriorVolume> rooms(size_t count) {
    std::vector<InteriorVolume> out(count);
    for (auto& v : out) {
        v.center = spot(20);
        v.halfSize = {between(0.1f, 9), between(0.1f, 5), between(0.1f, 9)};
        v.yawRadians = between(-4, 4);
        v.skyVisibility = between(0, 1);
        v.blend = between(0.01f, 6);
        if (below(2)) v.portal = spot(20), v.portalRadius = between(0, 30);
        if (below(3) == 0) v.fill = between(0, 16);
    }
    return out;
}

static void stats(const LightSystem& l) {
    const LightStats& s = l.stats();
    for (const int i : {s.lights, s.perPixel, s.mapQuads, s.halos, s.beams, s.decals, s.mapSize, s.reflW, s.reflH, int(s.mapDrawn), int(s.reflection)}) add(i);
}

static void frames(int worlds) {
    for (int world = 0; world < worlds; ++world) {
        Device d;
        d.inf.clipDepthZeroToOne = below(2);
        d.inf.renderTargetFlipY = below(2);
        LightSystem l;
        l.setQuality(LightQuality(below(5) ? 3 : below(4)));
        add(int(l.init(d)));
        const float side = between(5, 120);
        std::vector<PointLight> all(below(4) ? below(60) : below(1100));
        for (auto& p : all) p = lamp(side);
        Camera cam = camera();
        for (int frame = 0; frame < 6; ++frame) {
            if (below(12) == 0) l.setQuality(LightQuality(below(4)));
            if (below(3) == 0) cam = camera();
            cam.target = cam.target + spot(0.5f);
            l.setLinearScene(below(2));
            l.setNightGlow(between(0, 2));
            const float cover = between(-0.3f, 1.4f), strength = between(-0.3f, 1.4f), scale = between(0, 3), x = between(-9, 9);
            if (below(2)) l.setClouds(cover, strength, scale, x, 2 * x);
            if (below(3) == 0) add(int(l.setInteriorVolumes(rooms(below(15)))));
            if (below(3) == 0) add(int(l.setStaticRadiance(spot(3), {1, 1, 1}, {0, 2, 20000}))), add(int(l.setStaticRadiance({1, 2, 3}, {4, 5, 6}, {0, 0, 1})));
            l.begin(cam, between(0.05f, 3));
            for (auto& p : all) {
                if (below(4) == 0) p.pos = p.pos + spot(0.3f);
                PointLight q = p;
                q.pos = q.pos + cam.target;
                if (q.groundY > -1e8f) q.groundY += cam.target.y;
                l.add(q);
            }
            for (uint32_t i = 0, n = below(9); i < n; ++i) {
                const float3 at = spot(30), color = spot(1);
                const float size = between(-0.1f, 3), alpha = between(-0.1f, 2);
                l.addHalo(at, size, color, alpha);
            }
            for (uint32_t i = 0, n = below(9); i < n; ++i) {
                const float3 at = spot(30);
                const float w = between(0, 3), h = between(0, 3), dark = between(-0.1f, 1), soft = between(0, 1);
                l.addContactShadow(at, w, h, dark, below(2), soft);
            }
            if (below(3) == 0) {
                const auto kept = l.capturePrepared();
                l.begin(cam, 1.5f);
                l.replayPrepared(kept);
            }
            const bool shadow = l.prepareSpotShadow();
            add(int(shadow));
            if (shadow) add(l.spotShadowMatrix().m, 64);
            l.renderMap();
            if (below(2)) {
                const int w = int(below(2000)), h = int(below(1200));
                const float3 color = spot(1);
                if (l.beginReflection(w, h, color, int(below(6)))) l.endReflection();
            }
            const int slot = below(2) ? 3 : -1;
            l.bind(2, 1, slot, below(2));
            const mat4 screen = cam.proj(1.5f, d.inf.clipDepthZeroToOne) * cam.view();
            if (below(2)) l.drawHalos(screen, false);
            l.drawHalos(screen);
            stats(l);
        }
        l.shutdown();
    }
}

static void grids() {
    Device d;
    LightSystem l;
    l.init(d);
    StaticLightGrid g;
    std::vector<PointLight> all(400);
    for (auto& p : all) p.pos = spot(40), p.radius = 6;
    g.build(all, 2);
    add(int(l.setStaticLightGrid(g)));
    for (int i = 0; i < 200; ++i) {
        std::vector<uint32_t> changed(below(40));
        const uint32_t part = 1 + below(uint32_t(g.texels.size()));
        for (auto& c : changed) c = below(part);
        if (below(20) == 0) changed.push_back(uint32_t(g.texels.size()) + below(3));
        add(int(l.updateStaticLightGrid(g, changed)));
    }
    l.setLinearScene(true);
    l.setQuality(LightQuality::High);
    l.renderMap();
    l.bind();
    l.shutdown();
}

static void rooms() {
    for (int i = 0; i < 3000; ++i) {
        auto all = rooms(1 + below(14));
        for (int k = 0; k < 20; ++k) {
            const float3 at = spot(22), way = normalize(spot(1));
            add(interior_volume::skyVisibility(all, at, way));
        }
        float info[4], out[kMaxInteriorVolumes * 4][4];
        interior_volume::pack(all, info, out);
        add(info, sizeof info), add(out, sizeof out);
        InteriorVolume& v = all[0];
        float* numbers[] = {&v.center.x, &v.halfSize.z, &v.yawRadians, &v.portal.y, &v.skyVisibility, &v.blend, &v.portalRadius, &v.fill};
        float& one = *numbers[below(8)];
        const uint32_t how = below(6);
        one = how == 0 ? std::numeric_limits<float>::quiet_NaN() : how == 1 ? std::numeric_limits<float>::infinity() : how == 2 ? 0 : between(-30, 150);
        for (const char c : interior_volume::validate(v)) add(int(c));
    }
}

template <class F> static void timed(const char* what, int times, F&& f) {
    double best = 1e30;
    for (int r = 0; r < 25; ++r) {
        const auto from = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f();
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - from).count() / times);
    }
    std::printf("%-34s %10.1f ns\n", what, best);
}

static void times() {
    for (const size_t count : {size_t(8), size_t(60), size_t(1000)}) {
        Device d;
        d.quiet = true;
        LightSystem l;
        l.setQuality(LightQuality::High);
        l.init(d);
        l.setInteriorVolumes(rooms(4));
        std::vector<PointLight> all(count);
        for (auto& p : all) p = lamp(20), p.pos.y = 3, p.halo = 1;
        Camera cam;
        cam.distance = 40;
        cam.pitch = 0.9f;
        const std::string n = std::to_string(count) + " lamps: ";
        const int k = count > 100 ? 30 : 500;
        timed((n + "begin and add").c_str(), k, [&] {
            l.begin(cam, 1.6f);
            for (const auto& p : all) l.add(p);
        });
        timed((n + "choice of the shadow").c_str(), k, [&] { l.prepareSpotShadow(); });
        timed((n + "map").c_str(), k, [&] { l.renderMap(); });
        timed((n + "bind").c_str(), k * 10, [&] { l.bind(); });
        for (int i = 0; i < 30; ++i) l.addContactShadow({float(i), 0, 0}, 1, 1, 0.5f);
        timed((n + "glows, beams, dark spots").c_str(), k, [&] { l.drawHalos(mat4{}); });
        timed((n + "30 dark spots added").c_str(), k, [&] {
            l.begin(cam, 1.6f);
            for (int i = 0; i < 30; ++i) l.addContactShadow({float(i), 0, 0}, 1, 1, 0.5f);
        });
    }
    const auto all = rooms(12);
    float sum = 0;
    timed("sky in 12 rooms", 1000, [&] { sum += interior_volume::skyVisibility(all, {1, 2, 3}, {0, 1, 0}); });
    if (sum == 0.123f) std::puts("");
}

int main() {
    if (const char* path = std::getenv("NEMI_DUMP")) dump = std::fopen(path, "w");
    if (std::getenv("NEMI_TIME")) return times(), 0;
    frames(400);
    expect("frames", 0x34f05911);
    grids();
    expect("grids", 0x23e4db91);
    rooms();
    expect("rooms", 0x723154fa);
    if (dump) std::fclose(dump);
    if (!failed) std::printf("lamps of a frame: ok\n");
    return failed;
}

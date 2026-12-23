// A small scene with shaders of its own on a planet-sized world, against the same shadows traced on the CPU.
// One body for GLES, WebGL2, Vulkan and Metal; step() is one frame, so a browser can run it from its own loop.
#pragma once
#include "engine/render/Math3D.h"
#include "engine/render/SunVirtualShadows.h"
#include "tests/AlwaysCheck.h"
#include <chrono>
#include <cstdio>
#include <string>
#include <vector>

namespace aiverse::render::test {
using namespace aiverse::gfx;

struct SunVirtualShadowsFixture {
    static constexpr int W = 320, H = 180;
    static constexpr float kFov = 1.0f, kSqueeze = .25f, kUnit = 2.f;   // the host's scene: units of 2 m, depth squeezed
    static constexpr double kPi = 3.14159265358979323846;
    struct Vec { double x = 0, y = 0, z = 0; };
    static Vec add(Vec a, Vec b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
    static Vec mul(Vec a, double k) { return {a.x * k, a.y * k, a.z * k}; }
    static double dotd(Vec a, Vec b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
    static Vec crossd(Vec a, Vec b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
    static Vec unit(Vec a) { return mul(a, 1 / std::sqrt(dotd(a, a))); }
    static float3 f(Vec a) { return {float(a.x), float(a.y), float(a.z)}; }

    struct Box { Vec c, h; bool moving = false; };          // east, up, north from the place on the planet; half sizes
    struct U0 { mat4 clip; float4 c, x, y, z; };
    struct Shot {                                            // what one picture was drawn with
        std::vector<Box> boxes; Vec eye, forward, right, up, sun; const char* what; double wrong, holes; float coarser;
    };

    explicit SunVirtualShadowsFixture(Device& d) : gpu(d) {}
    Device& gpu;
    SunVirtualShadows shadows;
    ShaderHandle depthShader, mainShader;
    PipelineHandle depthPipe, mainPipe;
    BufferHandle vb, ib;
    TextureHandle color, depth;
    std::vector<Box> boxes;
    Vec east, up, north, place;                              // the planet
    Vec eye{0, 1.7, 0}; double heading = .3, pitch = -.12, spin = .4, sunHeight = 35, sunSide = 40;
    int frame = 0, phase = 0, inPhase = 0, calls = 0, pending = 0, checked = 0, quiet = 0;
    uint64_t calmSince = 0;
    size_t steps = 0;
    bool finished = false, small = false;
    double cpuMs = 0; int cpuFrames = 0;

    Vec world(Vec p) const { return add(mul(east, p.x), add(mul(up, p.y), mul(north, p.z))); }
    Vec sunLocal() const {
        const double h = sunHeight * kPi / 180, s = sunSide * kPi / 180;
        return {std::cos(h) * std::sin(s), std::sin(h), std::cos(h) * std::cos(s)};
    }

    bool init(int pages = 1024) {
        small = pages < 256;    // a pool too small for the picture: coarser, but whole
        place = {3.1e6, 4.2e6, 3.7e6}; up = unit(place); east = unit(crossd({0, 1, 0}, up)); north = crossd(east, up);
        // The ground in rings: one quad of kilometres that starts under the eye is clipped too coarsely by SwiftShader.
        boxes.push_back({{0, -1, 0}, {10, 1, 10}});
        for (double half = 10; half < 3000; half *= 3)
            for (int z = -1; z <= 1; ++z) for (int x = -1; x <= 1; ++x)
                if (x || z) boxes.push_back({{x * half * 2, -1, z * half * 2}, {half, 1, half}});
        for (int i = 0; i < 9; ++i) boxes.push_back({{-2.0 + i * .9, .6, 5}, {.05, .6, .05}});    // a fence, posts of 10 cm
        boxes.push_back({{3, 1.5, 14}, {1.5, 1.5, 1.5}});
        boxes.push_back({{-9, 4, 26}, {2, 4, 2}});
        boxes.push_back({{22, 9, 60}, {5, 9, 5}});
        boxes.push_back({{90, 40, 280}, {12, 40, 12}});
        boxes.push_back({{260, 25, 700}, {40, 25, 40}});
        const std::string vs = R"(
layout(std140) uniform U0 { mat4 u_clip; vec4 u_c, u_x, u_y, u_z; };
layout(location=0) in vec3 a_pos;
layout(location=1) in vec3 a_nor;
out vec3 v_p; out vec3 v_n;
void main() {
    vec3 p = u_c.xyz + u_x.xyz*a_pos.x + u_y.xyz*a_pos.y + u_z.xyz*a_pos.z;   // units of the scene
    v_p = p; v_n = normalize(u_x.xyz)*a_nor.x + normalize(u_y.xyz)*a_nor.y + normalize(u_z.xyz)*a_nor.z;
    gl_Position = u_clip * vec4(p, 1.0);
}
)";
        const std::string fs = "in vec3 v_p; in vec3 v_n;\nlayout(location=0) out vec4 o_color;\n" + SunVirtualShadows::glsl(3, 5, 1) + R"(
void main() {
    float s = sunVirtualShadow(v_p, normalize(v_n), -1.0);
    o_color = vec4(max(s, 0.0), s < 0.0 ? 0.0 : 1.0, 0.5, 1.0);
}
)";
        const std::string head = R"(
#include <metal_stdlib>
using namespace metal;
struct Box { float4x4 clip; float4 c, x, y, z; };
struct In { float3 p [[attribute(0)]]; float3 n [[attribute(1)]]; };
struct Out { float4 pos [[position]]; float3 p, n; };
vertex Out vs_main(In v [[stage_in]], constant Box& u [[buffer(1)]]) {
    Out o; o.p = u.c.xyz + u.x.xyz*v.p.x + u.y.xyz*v.p.y + u.z.xyz*v.p.z;
    o.n = normalize(u.x.xyz)*v.n.x + normalize(u.y.xyz)*v.n.y + normalize(u.z.xyz)*v.n.z;
    o.pos = u.clip * float4(o.p, 1.0); return o;
}
)";
        const std::string ms = head + SunVirtualShadows::msl() + R"(
fragment float4 fs_main(Out in [[stage_in]], constant SunVirtualShadowsU& s [[buffer(2)]],
                        depth2d<float> tex3 [[texture(3)]], texture2d_array<float,access::read> tex5 [[texture(5)]]) {
    float v = sunVirtualShadow(s, in.p, normalize(in.n), -1.0, tex3, tex5);
    return float4(max(v, 0.0), v < 0.0 ? 0.0 : 1.0, 0.5, 1.0);
}
)";
        ShaderDesc s; s.glslVertex = vs.c_str(); s.glslFragment = "void main() {}\n"; s.msl = head.c_str();
        s.uniformSlots = 1; s.requireLinkedProgram = true; s.label = "fixture depth";
        depthShader = gpu.createShader(s);
        s.glslFragment = fs.c_str(); s.msl = ms.c_str(); s.uniformSlots = 2; s.textureSlots = 6; s.label = "fixture main";
        mainShader = gpu.createShader(s);
        if (!depthShader.valid() || !mainShader.valid()) { std::printf("shader: %s\n", gpu.lastError().c_str()); return false; }
        PipelineDesc p; p.shader = depthShader; p.attrs[0] = {0, VertexFormat::Float3, 0}; p.attrs[1] = {1, VertexFormat::Float3, 12};
        p.attrCount = 2; p.stride = 24; p.cull = CullMode::None; p.depthTest = p.depthWrite = true; p.depthOnly = true; p.colorWrite = false;
        p.label = "fixture depth";
        depthPipe = gpu.createPipeline(p);
        p.shader = mainShader; p.depthOnly = false; p.colorWrite = true; p.label = "fixture main";
        mainPipe = gpu.createPipeline(p);
        std::vector<float> v; std::vector<uint16_t> idx;
        for (int a = 0; a < 3; ++a) for (int side = -1; side <= 1; side += 2) {
            const auto at = uint16_t(v.size() / 6);
            for (int k = 0; k < 4; ++k) {
                float q[3], n[3] = {0, 0, 0}; q[a] = float(side); n[a] = float(side);
                q[(a + 1) % 3] = k == 1 || k == 2 ? 1.f : -1.f; q[(a + 2) % 3] = k >= 2 ? 1.f : -1.f;
                for (float t : q) v.push_back(t);
                for (float t : n) v.push_back(t);
            }
            for (int k : {0, 1, 2, 0, 2, 3}) idx.push_back(uint16_t(at + k));
        }
        vb = gpu.createBuffer({BufferType::Vertex, Usage::Immutable, v.size() * 4, v.data()});
        ib = gpu.createBuffer({BufferType::Index, Usage::Immutable, idx.size() * 2, idx.data()});
        TextureDesc t; t.width = W; t.height = H; t.renderTarget = true; t.filter = Filter::Nearest;
        color = gpu.createTexture(t); t.format = PixelFormat::Depth; depth = gpu.createTexture(t);
        if (!depthPipe.valid() || !mainPipe.valid() || !vb.valid() || !ib.valid() || !color.valid() || !depth.valid()) return false;
        SunVirtualShadowsConfig c; c.pages = pages; c.feedbackWidth = W; c.feedbackHeight = H;
        c.point.glsl = "vec3 sunVsmReceiverPoint(vec3 p) { return p*4.0; }";
        c.point.msl = "inline float3 sunVsmReceiverPoint(float3 p) { return p*4.0; }";
        const bool ok = shadows.initialize(gpu, c);
        if (!ok) std::printf("shadows: %s\n", gpu.lastError().c_str());
        return ok;
    }

    // The scene's axes turn on the planet as the frames go, as a camera of a globe does.
    std::array<Vec, 3> axes() const {
        const double c = std::cos(spin), s = std::sin(spin);
        const Vec x = world({c, 0, s}), y = world({-s * .6, .8, c * .6});
        return {x, y, crossd(x, y)};
    }
    static float3 turn(const std::array<Vec, 3>& a, Vec v) { return {float(dotd(a[0], v)), float(dotd(a[1], v)), float(dotd(a[2], v))}; }

    bool drawBoxes(Device& d, const std::array<Vec, 3>& a, const mat4& clip, bool still, bool moving, const SunVirtualShadowRegion* region) {
        for (const auto& b : boxes) {
            if (b.moving ? !moving : !still) continue;
            U0 u; u.clip = clip;
            const float3 c = turn(a, world(add(b.c, mul(eye, -1)))), x = turn(a, world({b.h.x, 0, 0})), y = turn(a, world({0, b.h.y, 0})), z = turn(a, world({0, 0, b.h.z}));
            if (region && !region->touches(c, float(std::sqrt(dotd(b.h, b.h))))) continue;
            const auto put = [](float3 v) { return float4{v.x / kUnit, v.y / kUnit, v.z / kUnit, 0}; };
            u.c = put(c); u.x = put(x); u.y = put(y); u.z = put(z);
            d.setUniforms(0, &u, sizeof u);
            if (!d.drawIndexedChecked(36, 0, 0, 1, true)) return false;
        }
        return true;
    }

    double trace(const std::vector<Box>& all, Vec from, Vec dir, int* which, Vec* normal) const {
        double best = 1e30;
        for (size_t i = 0; i < all.size(); ++i) {
            const Vec o = add(from, mul(all[i].c, -1)); const Vec h = all[i].h;
            const double od[3] = {o.x, o.y, o.z}, dd[3] = {dir.x, dir.y, dir.z}, hd[3] = {h.x, h.y, h.z};
            double t0 = -1e30, t1 = 1e30; int axis = 0;
            for (int k = 0; k < 3; ++k) {
                const double inv = 1 / (std::abs(dd[k]) < 1e-12 ? 1e-12 : dd[k]), m = -od[k] * inv, r = hd[k] * std::abs(inv);
                if (m - r > t0) { t0 = m - r; axis = k; }
                t1 = std::min(t1, m + r);
            }
            if (t0 > t1 || t0 < 1e-6 || t0 >= best) continue;
            best = t0;
            if (which) *which = int(i) * 3 + axis;
            if (normal) { const double s = dd[axis] > 0 ? -1 : 1; *normal = {axis == 0 ? s : 0, axis == 1 ? s : 0, axis == 2 ? s : 0}; }
        }
        return best;
    }

    void compare(const Shot& s, const std::vector<uint8_t>& px) {
        AIVERSE_TEST_CHECK(px.size() == size_t(W) * H * 4);
        const double t = std::tan(kFov / 2), pixel = 2 * t / H;
        std::vector<int> id(size_t(W) * H, -1); std::vector<Vec> hit(id.size()), nor(id.size()); std::vector<double> far(id.size());
        for (int y = 0; y < H; ++y) for (int x = 0; x < W; ++x) {
            const size_t i = size_t(y) * W + size_t(x);
            const Vec d = add(s.forward, add(mul(s.right, ((x + .5) / W * 2 - 1) * t * W / H), mul(s.up, (1 - (y + .5) / H * 2) * t)));
            const double at = trace(s.boxes, s.eye, d, &id[i], &nor[i]);
            if (at < 1e29) { hit[i] = add(s.eye, mul(d, at)); far[i] = at * std::sqrt(dotd(d, d)); }
        }
        const Vec r = unit(crossd({0, 1, 0}, s.sun)), u = crossd(s.sun, r);
        int seen = 0, holes = 0, tested = 0, wrong = 0, dark = 0;
        std::vector<Box> near;
        for (int y = 1; y < H - 1; ++y) for (int x = 1; x < W - 1; ++x) {
            const size_t i = size_t(y) * W + size_t(x);
            if (id[i] < 0 || far[i] > 1500) continue;
            const double facing = dotd(nor[i], s.sun);
            if (facing < .15) continue;
            bool edge = false;
            for (int b = -1; b <= 1; ++b) for (int a = -1; a <= 1; ++a) edge |= id[size_t(y + b) * W + size_t(x + a)] != id[i];
            if (edge) continue;
            ++seen;
            if (px[i * 4 + 1] < 128) { ++holes; continue; }
            // The filter reaches two and a half texels of the level, at most two levels coarser than wanted.
            const double texel = std::max(pixel * far[i] * std::exp2(1 + s.coarser), 15.0 / 2048);
            // All 49 ways to the sun run side by side: only a box that this bundle can meet is asked.
            near.clear();
            for (const auto& b : s.boxes) {
                const Vec o = add(b.c, mul(hit[i], -1));
                if (std::hypot(dotd(o, r), dotd(o, u)) < std::sqrt(dotd(b.h, b.h)) + texel * 5 + .01) near.push_back(b);
            }
            int lit = 0, all = 0;
            for (int b = -3; b <= 3; ++b) for (int a = -3; a <= 3; ++a) {
                const Vec from = add(add(hit[i], mul(nor[i], 1e-3)), add(mul(r, a * texel), mul(u, b * texel)));
                // back onto the surface along the light
                const double lift = dotd(add(hit[i], mul(from, -1)), nor[i]) / facing;
                lit += trace(near, add(from, mul(s.sun, lift + 1e-3)), s.sun, nullptr, nullptr) > 1e29; ++all;
            }
            if (lit != 0 && lit != all) continue;
            ++tested; dark += lit == 0;
            const int v = px[i * 4];
            wrong += lit ? v < 250 : v > 5;
        }
        std::printf("%-28s tested %5d dark %4d wrong %3d holes %d of %d\n", s.what, tested, dark, wrong, holes, seen);
        std::fflush(stdout);
        AIVERSE_TEST_CHECK(tested > 2000 && dark > (small ? 5 : 40));
        AIVERSE_TEST_CHECK(wrong <= tested * s.wrong);
        AIVERSE_TEST_CHECK(holes <= seen * s.holes);
        ++checked;
    }

    void next() { ++phase; inPhase = 0; quiet = 0; calmSince = gpu.gpuSubmissionFence(); }

    // One frame. False: everything is done.
    bool step() {
        gpu.beginFrame(W, H);
        const char* shot = nullptr; double wrong = 0, holes = 0;
        const auto& st = shadows.stats();
        const bool calm = shadows.ready() && !st.missing && !st.deferred && !st.stepping && !st.drawn && st.requests;
        // Calm for a while and in answer to a picture of that while: a slow device answers late.
        if (!calm) { quiet = 0; calmSince = gpu.gpuSubmissionFence(); }
        else if (quiet < 12 || st.answered > calmSince) ++quiet;
        ++frame; ++inPhase;
        if (phase >= 1 && phase != 6) spin += .002;
        // changed() belongs between begin() and render(): prepared here
        const Box* added = nullptr;
        switch (phase) {
        case 0:                                             // stand: every page comes in, then nothing is drawn
            if (quiet > 12) { AIVERSE_TEST_CHECK(calls == lastCalls); shot = "stand"; wrong = .002; next(); if (small) { AIVERSE_TEST_CHECK(st.coarser > 0); phase = 8; } }
            break;
        case 1: {                                           // a thing that moves: its shadow is where it is, every frame
            if (inPhase == 1) boxes.push_back({{-1.5, .8, 8}, {.3, .8, .3}, true});
            boxes.back().c.x = -1.5 + inPhase * .12;
            if (inPhase > 3 && inPhase % 6 == 0) { shot = "move"; wrong = .002; holes = 0; }
            if (inPhase == 30) next();
            break;
        }
        case 2:                                             // it stops being there: nothing of it stays
            if (inPhase == 1) boxes.pop_back();
            if (inPhase == 2) { shot = "gone"; wrong = .002; next(); }
            break;
        case 3:                                             // a still thing appears: its shadow is there in the same frame
            if (inPhase == 1) { boxes.push_back({{-1, 1.2, 9}, {.5, 1.2, .5}}); added = &boxes.back(); shot = "appear"; wrong = .002; next(); }
            break;
        case 4:                                             // the time of day is dragged: no holes on the way
            if (inPhase <= 60) { sunSide += .4; sunHeight += .1; if (inPhase % 10 == 0) { shot = "drag the sun"; wrong = .004; holes = .01; } }
            else if (quiet > 12) { AIVERSE_TEST_CHECK(st.steps > 2); shot = "sun stands"; wrong = .002; next(); }
            break;
        case 5:                                             // a walk of 20 m/s, then far from where it began
            if (inPhase <= 120) { eye = add(eye, {.02, .01, .35}); heading += .002; if (inPhase % 20 == 0) { shot = "walk"; wrong = .002; holes = .01; } }
            else if (quiet > 12) { shot = "walked"; wrong = .002; next(); }
            break;
        case 6:                                             // a jump: the anchor follows
            if (inPhase == 1) { for (auto& b : boxes) b.c.x += 2100; eye.x += 2100; shadows_jump = true; }
            else if (quiet > 12) { AIVERSE_TEST_CHECK(shadows.stats().cuts == 1); shot = "jump"; wrong = .002; next(); }
            break;
        case 7:                                             // a hill with a view: far pages alone are more than the pool holds
            if (inPhase == 1) { eye.y = 60; pitch = -.05; horizon = 9000; }
            else if (inPhase == 200) { std::printf("horizon: %zu requests, %.1f levels coarser\n", st.requests, st.coarser); AIVERSE_TEST_CHECK(st.coarser < 3); shot = "horizon"; wrong = .002; holes = .01; next(); }
            break;
        default: break;
        }
        if (inPhase > 500) { std::printf("phase %d: missing %zu requests %zu\n", phase, st.missing, st.requests); AIVERSE_TEST_CHECK(!"did not settle"); }
        lastCalls = calls;

        const auto a = axes();
        const Vec sun = sunLocal();
        const Vec forward{std::sin(heading) * std::cos(pitch), std::sin(pitch), std::cos(heading) * std::cos(pitch)};
        SunVirtualShadowsFrame fr;
        const Vec e = add(place, world(eye));
        fr.eye = {e.x, e.y, e.z}; fr.x = f(a[0]); fr.y = f(a[1]); fr.z = f(a[2]); fr.sun = f(world(sun));
        fr.pixel = 2 * std::tan(kFov / 2) / H; fr.unit = kUnit;
        const auto point = [&](Vec p) { const Vec w = add(place, world(p)); return SunVirtualShadowPoint{w.x, w.y, w.z}; };
        const auto t0 = std::chrono::steady_clock::now();
        AIVERSE_TEST_CHECK(shadows.begin(gpu, fr));
        if (added) shadows.changed(point(added->c), std::sqrt(dotd(added->h, added->h)));
        if (shadows_jump) { shadows.changedAll(); shadows_jump = false; }
        std::vector<SunVirtualShadowMover> movers;
        for (const auto& b : boxes) if (b.moving) movers.push_back({point(b.c), std::sqrt(dotd(b.h, b.h))});
        const auto cast = [&](Device& d, const SunVirtualShadowRegion& r) {
            ++calls;
            if (!d.setPipelineChecked(depthPipe)) return false;
            d.setVertexBuffer(vb); d.setIndexBuffer(ib);
            return drawBoxes(d, a, r.clip, !r.moving, r.moving, &r);
        };
        shadows.render(gpu, cast, movers, cast);
        cpuMs += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count(); ++cpuFrames;

        const float3 fw = turn(a, world(forward)), upv = turn(a, up);
        const mat4 vp = mat4::perspective(kFov, float(W) / H, .01f, horizon, gpu.info().clipDepthZeroToOne) * mat4::lookAt({0, 0, 0}, fw, upv);
        RenderTargetPassDesc pass; pass.colorCount = 1; pass.colors[0].texture = color; pass.depth.texture = depth; pass.requireLinkedPrograms = true;
        AIVERSE_TEST_CHECK(gpu.beginRenderTargets(pass));
        gpu.setViewport({0, 0, W, H}); gpu.setScissor({});
        AIVERSE_TEST_CHECK(gpu.setPipelineChecked(mainPipe));
        shadows.bind(gpu, 3, 5, 1); gpu.setVertexBuffer(vb); gpu.setIndexBuffer(ib);
        const bool drew = drawBoxes(gpu, a, vp * mat4::scale({kSqueeze, kSqueeze, kSqueeze}), true, true, nullptr);
        gpu.endPass();
        AIVERSE_TEST_CHECK(drew);
        shadows.request(gpu, depth, vp);
        if (shot) {
            const float3 w = shadows.shownSun(); const Vec wd{w.x, w.y, w.z};
            const Vec right = unit(crossd(forward, {0, 1, 0}));
            Shot s{boxes, eye, forward, right, crossd(right, forward), unit({dotd(wd, east), dotd(wd, up), dotd(wd, north)}), shot, wrong, holes, st.coarser};
            ++pending;
            AIVERSE_TEST_CHECK(gpu.readTextureAsync(color, {}, [this, s](TextureReadbackResult r) { --pending; compare(s, r.pixels); }));
        }
        gpu.endFrame();
        AIVERSE_TEST_CHECK(gpu.gpuHealthy());
        if (phase == 8 && !pending) finished = true;
        return !finished;
    }
    int lastCalls = 0; bool shadows_jump = false; float horizon = 1500;

    void report() const {
        const auto& s = shadows.stats();
        std::printf("sun_virtual_shadows: %d pictures, %d frames, %.2f ms of a CPU thread a frame, %zu pages, %.1f levels coarser, %zu MB\n",
                    checked, frame, cpuMs / std::max(cpuFrames, 1), s.requests, s.coarser, s.bytes >> 20);
    }
    void release() {
        gpu.waitIdle(); shadows.releaseAfterIdle();
        gpu.destroyPipeline(depthPipe); gpu.destroyPipeline(mainPipe); gpu.destroyShader(depthShader); gpu.destroyShader(mainShader);
        gpu.destroyBuffer(vb); gpu.destroyBuffer(ib); gpu.destroyTexture(color); gpu.destroyTexture(depth);
    }
};
} // namespace aiverse::render::test

// GPU path of the lightmap baker (Baker.cpp), Vulkan / GLES 3.1 / Metal from one kernel body.
// GPU-TWIN: exempt — baked output, not sim state; tolerance-verified. The baker is a float Monte Carlo path tracer;
// a fixed-point rewrite was declined (user decision 2026-12-12), so the GPU path is checked against the CPU baker
// within a stated tolerance instead of bit for bit.
//
// What runs where: bakeLightingWith (Baker.cpp) does the scene build, regions, rasterization, denoise, dilation,
// RGBM encoding and probes exactly as the CPU bake; only the per-texel integration of each page (hemisphere paths,
// bounces, sun / light shadow rays, sun visibility mask, AO, directional moments) runs here. It is the same
// algorithm line by line with the same random streams (PCG32 on (lo, hi) pairs, keyed by the texel like the CPU)
// and the same R2 sample pattern. Differences come from float rounding and from the GPU BVH (an object-median
// FloatBoxHierarchy over the same triangles instead of the CPU's binned SAH tree): a ray that grazes an edge can
// hit a different triangle, after which that texel's path diverges. The check is therefore statistical: decoded
// lightmap PSNR and mean absolute difference over every page (tests bake_gpu_vulkan / bake_gpu_gles / bake_gpu_metal).
//
// The integrator submits its own frames (beginFrame / endFrame / wait) on the device it is given: use a device the
// baking thread owns (offline / headless), not one a renderer is drawing with.
#pragma once
#include "BakerInternal.h"
#include "engine/spatial/FloatBoxHierarchy.h"
#include "engine/compute/shaders/generated/light_baker.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <cstring>
#include <memory>

namespace nemi::bake {

namespace gpu_bake_detail {
struct alignas(16) GTri {   // BVH order
    std::array<float, 4> v0{}, e1{}, e2{}, n0{}, n1{}, n2{}, fn{}, uv01{}, uv2{};
    std::array<uint32_t, 4> col{};   // colors[3], material
};
struct alignas(16) GMat {
    std::array<float, 4> albedo{};     // rgb, alphaCutoff
    std::array<float, 4> emissive{};
    std::array<uint32_t, 4> tex{};     // texel offset, width, height, flags (1 vertex colors, 2 double sided, 4 texture, 8 masked)
};
struct alignas(16) GLight { std::array<float, 4> posR{}, color{}, dir{}, extra{}; };   // color.w bakedOnly, dir.w cosOuter, extra.x cosInner
struct alignas(16) GTexel { std::array<float, 4> pos{}, nrm{}, fn{}; std::array<uint32_t, 4> key{}; };
struct alignas(16) GOut { std::array<float, 4> ind{}, dir{}, mom{}; };   // ind.w valid, dir.w mask
static_assert(sizeof(GTri) == 160 && sizeof(GMat) == 48 && sizeof(GLight) == 64 && sizeof(GTexel) == 64 && sizeof(GOut) == 48);
struct alignas(16) Params {
    std::array<uint32_t, 4> info{};     // texels this dispatch, first texel, lights, flags (1 sun, 2 directional, 4 subtractive)
    std::array<uint32_t, 4> counts{};   // samples, bounces, maskSamples, nodes
    std::array<float, 4> sunDir{};      // xyz, sunCos
    std::array<float, 4> sunColor{};    // rgb, eps
    std::array<float, 4> skyTop{};      // rgb, intensity
    std::array<float, 4> skyGround{};   // rgb, texelWorld
    std::array<float, 4> misc{};        // indirectIntensity, aoDistance, aoStrength
};

inline std::array<float, 4> f4(render::float3 v, float w = 0) { return {v.x, v.y, v.z, w}; }
} // namespace gpu_bake_detail

// Owns the kernel and the uploaded scene of the bake in progress.
class GpuLightBaker {
    spatial::GpuKernelSet set_;
    gfx::Device* device_ = nullptr;
    const detail::SceneRT* scene_ = nullptr;
    gfx::BufferHandle nodes_, tris_, mats_, lights_, tex_;
    uint32_t nodeCount_ = 0, lightCount_ = 0;
    void releaseScene() {
        if (!device_) return;
        for (auto* h : {&nodes_, &tris_, &mats_, &lights_, &tex_}) if (h->valid()) { device_->destroyBuffer(*h); *h = {}; }
        scene_ = nullptr;
    }
    gfx::BufferHandle make(size_t bytes, const void* data) {
        gfx::BufferDesc bd{}; bd.type = gfx::BufferType::Storage; bd.size = std::max<size_t>(bytes, 64);
        std::vector<uint8_t> pad;
        if (data && bytes < bd.size) { pad.assign(bd.size, 0); std::memcpy(pad.data(), data, bytes); data = pad.data(); }
        bd.data = data;
        return device_->createBuffer(bd);
    }
    bool upload(const detail::SceneRT& rt, bool fresh, std::string& error) {
        using namespace gpu_bake_detail;
        if (scene_ == &rt && !fresh) return true;
        releaseScene();
        const BakeScene& sc = *rt.scene;
        std::vector<std::array<float, 6>> boxes(rt.geometry.size());
        for (size_t i = 0; i < boxes.size(); ++i) {
            const auto& g = rt.geometry[i];
            const render::float3 a = g.v0, b = g.v0 + g.e1, c = g.v0 + g.e2;
            boxes[i] = {std::min({a.x, b.x, c.x}), std::min({a.y, b.y, c.y}), std::min({a.z, b.z, c.z}),
                        std::max({a.x, b.x, c.x}), std::max({a.y, b.y, c.y}), std::max({a.z, b.z, c.z})};
        }
        spatial::FloatBoxHierarchy h; h.build(boxes, 4);
        std::vector<GTri> tris(rt.geometry.size());
        for (size_t j = 0; j < h.order.size(); ++j) {
            const auto& g = rt.geometry[h.order[j]];
            const detail::Tri& t = rt.tris[g.id];
            GTri& o = tris[j];
            o.v0 = f4(g.v0); o.e1 = f4(g.e1); o.e2 = f4(g.e2);
            o.n0 = f4(t.n0); o.n1 = f4(t.n1); o.n2 = f4(t.n2); o.fn = f4(t.fn);
            o.uv01 = {t.t0.x, t.t0.y, t.t1.x, t.t1.y}; o.uv2 = {t.t2.x, t.t2.y, 0, 0};
            o.col = {t.colors[0], t.colors[1], t.colors[2], t.material};
        }
        std::vector<GMat> mats(sc.materials.size());
        std::vector<uint32_t> texels;
        for (size_t m = 0; m < mats.size(); ++m) {
            const BakeMaterial& bm = sc.materials[m];
            GMat& o = mats[m];
            o.albedo = f4(bm.albedo, bm.alphaCutoff); o.emissive = f4(bm.emissive);
            uint32_t flags = (bm.vertexColors ? 1u : 0u) | (bm.doubleSided ? 2u : 0u);
            const auto& img = bm.texture;
            if (img && img->width > 0 && img->rgba.size() >= size_t(img->width) * size_t(img->height) * 4) {
                o.tex = {uint32_t(texels.size()), uint32_t(img->width), uint32_t(img->height), 0};
                for (size_t k = 0; k < size_t(img->width) * size_t(img->height); ++k)
                    texels.push_back(uint32_t(img->rgba[k * 4]) | uint32_t(img->rgba[k * 4 + 1]) << 8 |
                                     uint32_t(img->rgba[k * 4 + 2]) << 16 | uint32_t(img->rgba[k * 4 + 3]) << 24);
                flags |= 4u;
                if (bm.alphaCutoff >= 0) flags |= 8u;
            }   // a short image: the CPU alpha test reads it as present and albedo ignores it, so neither flag
            o.tex[3] = flags;
        }
        std::vector<GLight> lights;
        for (const auto& l : sc.lights) {
            GLight o;
            o.posR = f4(l.pos, l.radius); o.color = f4(l.color, l.bakedOnly ? 1.f : 0.f);
            o.dir = f4(l.dir, l.cosOuter); o.extra = {l.cosInner, 0, 0, 0};
            lights.push_back(o);
        }
        nodeCount_ = uint32_t(h.nodes.size()); lightCount_ = uint32_t(lights.size());
        nodes_ = make(h.nodes.size() * sizeof(spatial::GpuBoxNode), h.nodes.data());
        tris_ = make(tris.size() * sizeof(GTri), tris.data());
        mats_ = make(mats.size() * sizeof(GMat), mats.data());
        lights_ = make(lights.size() * sizeof(GLight), lights.data());
        tex_ = make(texels.size() * 4, texels.data());
        if (!nodes_.valid() || !tris_.valid() || !mats_.valid() || !lights_.valid() || !tex_.valid()) {
            error = "GPU bake: scene upload failed: " + device_->lastError(); releaseScene(); return false;
        }
        scene_ = &rt;
        return true;
    }
public:
    // Paths per dispatch (texels x samples x (bounces + 1)): keeps each submit short.
    uint64_t workPerSubmit = 1u << 21;
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 7); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        if (device_ && device_ != &d) return false;
        device_ = &d;
        return set_.initialize(d, {compute::light_baker::bake()}, "GPU light baker");
    }
    void shutdown(gfx::Device& d) { releaseScene(); set_.shutdown(d); device_ = nullptr; }
    void releaseUploads() { releaseScene(); }

    // One page of bakeLightingWith.
    bool integrate(const detail::SceneRT& rt, const BakeSettings& st, size_t page, int W, int H,
                   const std::vector<detail::BakeTexel>& g, detail::BakePageResult& R, std::string& error) {
        using namespace gpu_bake_detail;
        if (!device_ || !set_.ready(*device_)) { error = "GPU bake: kernel not ready"; return false; }
        gfx::Device& d = *device_;
        if (!upload(rt, page == 0, error)) return false;   // page 0 starts a bake: never reuse a previous scene
        std::vector<GTexel> tx;
        std::vector<uint32_t> where;
        for (size_t at = 0; at < size_t(W) * size_t(H); ++at) {
            const auto& t = g[at];
            if (t.region < 0) continue;
            const uint64_t key = detail::mixKey(detail::mixKey(st.seed, page), at);
            GTexel o;
            o.pos = f4(t.pos); o.nrm = f4(t.nrm); o.fn = f4(t.fn);
            o.key = {uint32_t(key), uint32_t(key >> 32), 1, 0};
            tx.push_back(o); where.push_back(uint32_t(at));
        }
        if (tx.empty()) return true;
        Params p;
        p.info = {0, 0, lightCount_, (rt.scene->sun.on ? 1u : 0u) | (st.directional ? 2u : 0u) | (st.mode == BakedMode::Subtractive ? 4u : 0u)};
        p.counts = {uint32_t(st.samples), uint32_t(st.bounces), uint32_t(st.maskSamples), nodeCount_};
        p.sunDir = f4(rt.sunDir, rt.sunCos); p.sunColor = f4(rt.sunColor, rt.eps);
        p.skyTop = f4(rt.scene->sky.sky, rt.scene->sky.intensity);
        p.skyGround = f4(rt.scene->sky.ground, 1.0f / std::max(st.texelsPerUnit, 0.01f));
        p.misc = {st.indirectIntensity, st.aoDistance, st.aoStrength, 0};
        const gfx::BufferHandle tb = make(tx.size() * sizeof(GTexel), tx.data()), ob = make(tx.size() * sizeof(GOut), nullptr);
        if (!tb.valid() || !ob.valid()) {
            if (tb.valid()) d.destroyBuffer(tb);
            if (ob.valid()) d.destroyBuffer(ob);
            error = "GPU bake: texel buffers: " + d.lastError(); return false;
        }
        const uint64_t perTexel = uint64_t(st.samples) * uint64_t(st.bounces + 1) + uint64_t(st.maskSamples);
        const uint32_t step = uint32_t(std::clamp<uint64_t>(workPerSubmit / std::max<uint64_t>(perTexel, 1), 64, spatial::kMaxGpuQueryEntries));
        bool ok = true;
        std::vector<GOut> outv(tx.size());
        for (uint32_t first = 0; first < tx.size() && ok; first += step) {
            p.info[0] = std::min<uint32_t>(step, uint32_t(tx.size()) - first);
            p.info[1] = first;
            d.beginFrame(8, 8);
            ok = set_.encode(d, 0, {nodes_, tris_, mats_, lights_, tex_, tb, ob}, &p, sizeof p, p.info[0]) ||
                 (error = "GPU bake: encode: " + d.lastError(), false);
            // outputs are indexed by thread: copy this chunk after each submit
            d.endFrame();
            if (ok && !(d.waitForSubmittedGpuWork() && d.gpuHealthy())) { error = "GPU bake: GPU failure: " + d.lastError(); ok = false; }
            if (ok) {
                std::vector<GOut> part(p.info[0]);
                if (!d.readBuffer(ob, part.data(), part.size() * sizeof(GOut))) { error = "GPU bake: read back"; ok = false; }
                else std::copy(part.begin(), part.end(), outv.begin() + first);
            }
        }
        d.destroyBuffer(tb); d.destroyBuffer(ob);
        if (!ok) return false;
        for (size_t k = 0; k < tx.size(); ++k) {
            const GOut& o = outv[k];
            if (o.ind[3] == 0.0f) continue;   // buried texel: dilation fills it (CPU: continue)
            const size_t at = where[k];
            R.indirect[at * 3] = o.ind[0]; R.indirect[at * 3 + 1] = o.ind[1]; R.indirect[at * 3 + 2] = o.ind[2];
            R.direct[at * 3] = o.dir[0]; R.direct[at * 3 + 1] = o.dir[1]; R.direct[at * 3 + 2] = o.dir[2];
            R.mask[at] = o.dir[3];
            if (st.directional) R.moments[at] = {o.mom[0], o.mom[1], o.mom[2]};
            R.valid[at] = 1;
        }
        return true;
    }
    BakeIntegrator integrator() {
        return [this](const detail::SceneRT& rt, const BakeSettings& st, size_t page, int W, int H,
                      const std::vector<detail::BakeTexel>& g, detail::BakePageResult& R, std::string& error) {
            return integrate(rt, st, page, W, H, g, R, error);
        };
    }
};

// bakeLighting with the texel integration on the GPU (see the header comment for what stays on the CPU).
inline bool bakeLightingGpu(const BakeScene& scene, const BakeSettings& settings, LightmapData& out, std::string& error,
                            gfx::Device& device, GpuLightBaker& baker, const ProgressFn& progress = {}, BakeStats* stats = nullptr) {
    if (!baker.initialize(device)) { error = "GPU light baker unavailable on this device: " + device.lastError(); return false; }
    const bool ok = bakeLightingWith(scene, settings, out, error, progress, stats, baker.integrator());
    baker.releaseUploads();
    return ok;
}

} // namespace nemi::bake

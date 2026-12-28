// Light baker (agent-lightbake): threads, progress and the rows of a scene for engine/fledge/light_bake.fdg, which draws the
// surfaces into pages, follows the paths of light, smooths and packs. See BakeScene.h for units / inputs.
#include "BakerInternal.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <thread>

namespace nemi::bake {
using namespace detail;
using namespace fledge::detail;

namespace {

template <class T> Items rows(const std::vector<T>& list) { return items(std::span(list)); }

// Runs fn(from, end) for parts of [0, n) on `threads` threads; false when progress() cancelled.
bool parallelFor(int n, int part, int threads, const std::function<void(int, int)>& fn, const std::string& stage, const ProgressFn& progress) {
    std::atomic<int> next{0}, done{0};
    std::atomic<bool> cancel{false};
    auto work = [&] {
        while (!cancel) {
            const int from = next.fetch_add(part);
            if (from >= n) return;
            const int end = std::min(n, from + part);
            fn(from, end);
            done += end - from;
        }
    };
    std::vector<std::thread> pool;
    for (int i = 1; i < threads; ++i) pool.emplace_back(work);
    if (threads == 1 || !progress) work();
    else {
        // the calling thread reports progress while the pool works
        pool.emplace_back(work);
        while (done < n && !cancel) {
            if (!progress(stage, float(done) / float(n))) cancel = true;
            else std::this_thread::sleep_for(std::chrono::milliseconds(40));
        }
    }
    for (auto& t : pool) t.join();
    return !cancel && (!progress || progress(stage, 1.0f));
}

struct Region { int32_t inst = -1, w = 0, h = 0, page = -1, x = 0, y = 0; };   // w, h without padding

void addMatters(const BakeScene& scene, SceneRT& rt) {
    for (const BakeMaterial& m : scene.materials) {
        Matter& o = rt.matters.emplace_back(Matter{m.albedo, m.emissive, m.alphaCutoff});
        o.flags = (m.vertexColors ? Matter::VertexColors : 0) | (m.doubleSided ? Matter::TwoSides : 0);
        const auto& img = m.texture;
        const size_t size = img && img->width > 0 && img->height > 0 ? size_t(img->width) * size_t(img->height) : 0;
        if (!size || img->rgba.size() < size * 4) continue;
        o.flags |= Matter::Picture | (m.alphaCutoff >= 0 ? Matter::Holes : 0);
        o.texels = int32_t(rt.texels.size());
        o.width = img->width;
        o.height = img->height;
        for (const uint8_t* p = img->rgba.data(); p != img->rgba.data() + size * 4; p += 4)
            rt.texels.push_back(uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24);
    }
}

// A probe grid over the static scene; the sun's direct light stays realtime for things that move.
bool bakeProbes(const SceneRT& rt, const BakeSettings& st, int threads, LightProbeGrid& out, const ProgressFn& progress) {
    const auto g = nemi_fdg_bake_grid(value(rt.low), value(rt.high), st.probeSpacing, st.probeHeight, st.maxProbes);
    out = {{g.origin.x, g.origin.y, g.origin.z}, {g.cell.x, g.cell.y, g.cell.z}, g.nx, g.ny, g.nz, {}};
    const int count = g.nx * g.ny * g.nz;
    out.coeffs.assign(size_t(count) * 12, 0.0f);
    std::vector<uint8_t> valid(size_t(count), 0);
    const bool ok = parallelFor(count, 16, threads, [&](int from, int end) {
        const ThreadMemory memory;
        nemi_fdg_bake_probes(items(std::span(&rt.work, 1)), rows(rt.nodes), rows(rt.corners), rows(rt.tris), rows(rt.matters), rows(rt.texels),
                             rows(rt.lamps), g, std::clamp(st.probeSamples, 16, 16384), rows(out.coeffs), rows(valid), from, end);
    }, "probes", progress);
    const ThreadMemory memory;
    if (ok) nemi_fdg_bake_fill_probes(g, rows(out.coeffs), rows(valid));
    return ok;
}

} // namespace

float3 detail::SceneRT::albedoAt(size_t tri, float u, float v) const {
    const ThreadMemory memory;
    const auto c = nemi_fdg_bake_albedo(rows(tris), rows(matters), rows(texels), int32_t(tri), u, v);
    return {c.x, c.y, c.z};
}

bool detail::SceneRT::hidden(float3 from, float3 way, float most) const {
    const ThreadMemory memory;
    return nemi_fdg_bake_hidden(rows(nodes), rows(corners), rows(tris), rows(matters), rows(texels), value(from), value(way), most);
}

bool detail::buildSceneRT(const BakeScene& scene, const BakeSettings& settings, SceneRT& rt, std::string& error) {
    rt = SceneRT{};
    rt.scene = &scene;
    for (size_t ii = 0; ii < scene.instances.size(); ++ii) {
        const BakeInstance& in = scene.instances[ii];
        if (!in.cast) continue;
        auto bad = [&](const char* why) { error = "instance '" + in.name + "': " + why; return false; };
        if (in.mesh < 0 || size_t(in.mesh) >= scene.meshes.size()) return bad("bad mesh");
        const BakeMesh& m = scene.meshes[size_t(in.mesh)];
        if (!m.colors.empty() && m.colors.size() != m.pos.size()) return bad("vertex color count mismatch");
        const mat4 inverse = in.world.inverse();
        int32_t wrong = 0;
        const ThreadMemory memory;
        const auto made = nemi_fdg_bake_triangles(rows(m.pos), rows(m.nrm), rows(m.uv), rows(m.colors), view(m.idx), rows(m.triMaterial),
                                                  rows(in.materials), int32_t(scene.materials.size()), int32_t(ii), items(std::span(in.world.m)),
                                                  items(std::span(inverse.m)), items(std::span(&wrong, 1)));
        if (wrong) return bad(wrong == 1 ? "index out of range" : "bad material");
        const auto tris = copiedAs<Tri>(made);
        rt.tris.insert(rt.tris.end(), tris.begin(), tris.end());
    }
    if (rt.tris.empty()) { error = "nothing to bake: the scene has no static geometry"; return false; }
    for (const Tri& t : rt.tris) rt.corners.push_back({t.v0, t.e1, t.e2, int32_t(rt.corners.size())});
    rt.nodes = fledge::rayNodes(rt.corners);
    rt.low = rt.nodes[0].low;
    rt.high = rt.nodes[0].high;
    addMatters(scene, rt);
    for (const BakeLight& l : scene.lights) rt.lamps.push_back({l.pos, l.color, l.dir, l.radius, l.cosOuter, l.cosInner, l.bakedOnly});
    const float3 ext = rt.high - rt.low;
    const bool subtractive = settings.mode == BakedMode::Subtractive;
    Work& w = rt.work;
    w.sun = render::normalize(scene.sun.dir);
    w.sunColor = scene.sun.color;
    w.sky = scene.sky.sky;
    w.ground = scene.sky.ground;
    w.sunCos = std::cos(std::clamp(scene.sun.angle, 0.0f, 20.0f) * 0.5f * 0.017453292f);
    w.skyStrength = scene.sky.intensity;
    w.texelWorld = 1.0f / std::max(settings.texelsPerUnit, 0.01f);
    w.eps = std::max(1e-4f, std::max({ext.x, ext.y, ext.z}) * 2e-5f + 0.01f * w.texelWorld);
    w.strength = settings.indirectIntensity;
    w.aoDistance = settings.aoDistance;
    w.aoStrength = settings.aoStrength;
    w.samples = settings.samples;
    w.bounces = settings.bounces;
    w.sunRays = settings.maskSamples;
    w.flags = (scene.sun.on ? Work::Sun : 0) | (settings.directional ? Work::Ways : 0) | (subtractive ? Work::SunInPicture : 0);
    w.seed = settings.seed;
    return true;
}

bool bakeLighting(const BakeScene& scene, const BakeSettings& settingsIn, LightmapData& out, std::string& error,
                  const ProgressFn& progress, BakeStats* stats) {
    return bakeLightingWith(scene, settingsIn, out, error, progress, stats, {});
}

bool bakeLightingWith(const BakeScene& scene, const BakeSettings& settingsIn, LightmapData& out, std::string& error,
                      const ProgressFn& progress, BakeStats* stats, const BakeIntegrator& integrate) {
    const auto started = std::chrono::steady_clock::now();
    BakeSettings st = settingsIn;
    st.samples = std::clamp(st.samples, 1, 16384);
    st.bounces = std::clamp(st.bounces, 0, 8);
    st.pageSize = std::clamp(st.pageSize, 64, 8192);
    st.padding = std::clamp(st.padding, 1, 16);
    st.maskSamples = std::clamp(st.maskSamples, 1, 1024);
    const int threads = st.threads > 0 ? st.threads : int(std::max(1u, std::thread::hardware_concurrency()));
    SceneRT rt;
    if (!buildSceneRT(scene, st, rt, error)) return false;
    if (progress && !progress("scene", 1.0f)) { error = "cancelled"; return false; }

    std::vector<Region> regs;
    for (size_t ii = 0; ii < scene.instances.size(); ++ii) {
        const BakeInstance& in = scene.instances[ii];
        if (!in.receive || in.mesh < 0 || size_t(in.mesh) >= scene.meshes.size()) continue;
        const BakeMesh& m = scene.meshes[size_t(in.mesh)];
        if (m.uv2.size() != m.pos.size()) continue;
        Region r;
        r.inst = int32_t(ii);
        const float tpu = st.texelsPerUnit * std::max(in.scale, 0.01f);
        if (int(ii) == scene.terrain.instance) {
            r.w = std::clamp(int(std::ceil(scene.terrain.extent[0] * tpu)), st.minRegion, st.pageSize - st.padding * 2);
            r.h = std::clamp(int(std::ceil(scene.terrain.extent[1] * tpu)), st.minRegion, st.pageSize - st.padding * 2);
        } else {
            const ThreadMemory memory;
            const double side = nemi_fdg_bake_side(rows(m.pos), rows(m.uv2), view(m.idx), items(std::span(in.world.m)));
            if (side <= 0) continue;
            r.w = r.h = int(std::clamp(std::ceil(double(tpu) * side), double(st.minRegion), double(std::min(st.maxRegion, st.pageSize - st.padding * 2))));
        }
        regs.push_back(r);
    }
    std::vector<int32_t> dims;   // width and height of each page
    {
        const ThreadMemory memory;
        dims = copiedAs<int32_t>(nemi_fdg_bake_pack(rows(regs), st.pageSize, st.padding));
    }
    if (dims.empty() && !regs.empty()) { error = "a lightmap region does not fit a page (raise pageSize)"; return false; }
    const size_t pages = dims.size() / 2;

    out = LightmapData{};
    out.mode = st.mode;
    out.directional = st.directional;
    if (st.followDaylight && st.mode != BakedMode::Subtractive)
        out.referenceDaylight = LightmapData::daylight(scene.sky.sky*scene.sky.intensity,
            scene.sky.ground*scene.sky.intensity, scene.sun.on ? scene.sun.color : float3{}, rt.work.sun.y);
    out.rgbmRange = st.rgbmRange;
    std::vector<std::vector<BakeTexel>> texels(pages);
    for (size_t p = 0; p < pages; ++p) texels[p].resize(size_t(dims[p * 2]) * size_t(dims[p * 2 + 1]));
    for (size_t ri = 0; ri < regs.size(); ++ri) {
        const BakeInstance& in = scene.instances[size_t(regs[ri].inst)];
        const BakeMesh& m = scene.meshes[size_t(in.mesh)];
        const size_t p = size_t(regs[ri].page);
        const mat4 inverse = in.world.inverse();
        const ThreadMemory memory;
        nemi_fdg_bake_draw(rows(texels[p]), dims[p * 2], rows(regs), int32_t(ri), st.padding, rows(m.pos), rows(m.nrm), rows(m.uv2), view(m.idx),
                           items(std::span(in.world.m)), items(std::span(inverse.m)));
    }

    std::vector<BakePageResult> pageLight(pages);
    int lightable = 0;
    for (size_t p = 0; p < pages; ++p) {
        const int W = dims[p * 2], H = dims[p * 2 + 1];
        auto& lit = pageLight[p].lit;
        lit.resize(texels[p].size());
        lightable += int(std::count_if(texels[p].begin(), texels[p].end(), [](const BakeTexel& t) { return t.region >= 0; }));
        const std::string stage = "lightmap " + std::to_string(p + 1) + "/" + std::to_string(pages);
        if (integrate) {
            if (!integrate(rt, st, p, W, H, texels[p], pageLight[p], error)) { if (error.empty()) error = "lightmap integration failed"; return false; }
            if (progress && !progress(stage, 1.0f)) { error = "cancelled"; return false; }
            continue;
        }
        const bool ok = parallelFor(int(lit.size()), W, threads, [&](int from, int end) {
            const ThreadMemory memory;
            nemi_fdg_bake_light(items(std::span(&rt.work, 1)), rows(rt.nodes), rows(rt.corners), rows(rt.tris), rows(rt.matters), rows(rt.texels),
                                rows(rt.lamps), int32_t(p), rows(texels[p]), rows(lit), from, end);
        }, stage, progress);
        if (!ok) { error = "cancelled"; return false; }
    }

    for (size_t p = 0; p < pages; ++p) {
        const auto& lit = pageLight[p].lit;
        LightmapPage pg;
        pg.width = dims[p * 2]; pg.height = dims[p * 2 + 1];
        const ThreadMemory memory;
        nemi_fdg_bake_finish(rows(lit), rows(texels[p]), pg.width, int32_t(p), st.padding, rows(regs), st.denoise ? rt.work.texelWorld : 0.0f);
        const auto both = nemi_fdg_bake_pictures(rows(lit), st.rgbmRange, st.directional);
        const uint8_t *light = both.ptr, *mask = light + both.len / 2;
        pg.rgbm.assign(light, mask);
        if (st.directional || st.mode == BakedMode::Shadowmask) pg.mask.assign(mask, light + both.len);
        out.pages.push_back(std::move(pg));
    }
    for (const Region& r : regs) {
        const float W = float(dims[size_t(r.page) * 2]), H = float(dims[size_t(r.page) * 2 + 1]);
        const LightmapRegion lr{uint16_t(r.page), {float(r.w) / W, float(r.h) / H, float(r.x + st.padding) / W, float(r.y + st.padding) / H}};
        if (r.inst == scene.terrain.instance) {
            out.terrain.page = r.page;
            std::copy(lr.st, lr.st + 4, out.terrain.st);
            std::copy(scene.terrain.origin, scene.terrain.origin + 2, out.terrain.origin);
            std::copy(scene.terrain.extent, scene.terrain.extent + 2, out.terrain.extent);
        } else {
            out.regions.emplace(scene.instances[size_t(r.inst)].key, lr);   // first wins for duplicate placements
        }
    }

    if (st.probeSpacing > 0 && !bakeProbes(rt, st, threads, out.probes, progress)) { error = "cancelled"; return false; }

    out.hash = hashBakeInput(scene, settingsIn);
    out.settingsJson = settingsToJson(settingsIn);
    BakeStats s;
    s.instances = int(scene.instances.size()); s.regions = int(regs.size()); s.pages = int(pages);
    s.texels = lightable; s.probes = int(out.probes.coeffs.size() / 12); s.triangles = int(rt.tris.size());
    s.seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - started).count();
    out.statsJson = "{\"instances\": " + std::to_string(s.instances) + ", \"regions\": " + std::to_string(s.regions) + ", \"pages\": " + std::to_string(s.pages) +
                    ", \"texels\": " + std::to_string(s.texels) + ", \"probes\": " + std::to_string(s.probes) + ", \"triangles\": " + std::to_string(s.triangles) + "}";
    if (stats) *stats = s;
    return true;
}

} // namespace nemi::bake

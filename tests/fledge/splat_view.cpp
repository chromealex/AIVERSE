// Scans as a camera sees them, their solid ground and their light (engine/fledge/splat_view.fdg, splat_picture.fdg, splat_ground.fdg): random clouds
// and cameras, and one number for all that comes out. The number was recorded with the C++ that was there before.
#include "engine/render/Math3D.h"
#include "engine/render/splat/SplatLight.h"
#include "engine/render/splat/SplatPreview.h"
#include "engine/render/splat/SplatRender.h"
#include "model_digest.h"
#include <chrono>
#include <cstdlib>

using namespace nemi::render;
using namespace nemi::render::splat;
using modeldigest::add;
using modeldigest::below;
using modeldigest::hash;
using modeldigest::loose;
using modeldigest::state;
using modeldigest::unit;

static int shown = 0;

static void addFloats(const float* v, size_t count) {
    for (size_t i = 0; i < count; ++i) add(v[i], loose);
}

static SplatCloud cloud(int count) {
    SplatCloud c;
    c.resize(uint32_t(count), uint8_t(below(4)));
    c.antialiased = below(2);
    const float wide = float(1 + below(20)), size = float(1 + below(30)) / 100;
    for (auto& v : c.position) v = unit() * wide;
    for (auto& v : c.scale) v = (unit() + 1.05f) * size;
    for (auto& v : c.rotation) v = unit();
    for (auto& v : c.opacity) v = unit() * 0.5f + 0.5f;
    for (auto& v : c.shDc) v = unit() * 2;
    for (auto& v : c.shRest) v = unit() * 0.4f;
    for (uint32_t i = 0; i < c.count; ++i)
        if (!below(12)) c.opacity[i] = 1;
    if (below(4)) canonicaliseRotations(c);
    return c;
}

static float3 place() {
    const float x = unit() * 20, y = unit() * 20, z = unit() * 20;
    return {x, y, z};
}

static SplatViewParams camera(const SplatCloud& c) {
    const float3 eye = place();
    const float3 to = place() * 0.2f; // mostly at the cloud
    const float size = float(1 + below(20)) / 10;
    mat4 view = mat4::lookAt(eye, to, {0, 1, 0});
    if (!below(3)) view = view * mat4::scale({size, size, size});
    const float cam[3] = {eye.x, eye.y, eye.z};
    const float fx = float(20 + below(400)), fy = below(2) ? fx : float(20 + below(400)), wide = float(16 + below(100)), high = float(16 + below(100));
    return makeSplatViewParams(view.m, cam, fx, fy, wide, high, float(1 + below(50)) / 100, c);
}

static void look(int count) {
    const SplatCloud c = cloud(count);
    SplatViewParams p = camera(c);
    addFloats(&p.view[0][0], 28);
    const SplatChunkOrder order = buildSplatChunkOrder(c);
    const bool chunks = below(2);
    if (chunks) setSplatChunked(p, below(2) ? 0 : float(below(40)) / 10);
    const auto records = chunks ? packSplatRecordsChunked(c, order) : packSplatRecords(c);
    const auto sh = chunks ? packSplatShChunked(c, order) : packSplatSh(c);
    add(records.data(), records.size() * sizeof records[0], loose);
    addFloats(sh.data(), sh.size());
    SplatCpuProjection seen;
    projectAndSortSplatsCpu(records, sh, p, seen);
    shown += int(seen.visible);
    add(int64_t(seen.visible));
    add(seen.order.data(), seen.order.size() * 8, loose);
    add(seen.projected.data(), seen.projected.size() * 32, loose);
    std::vector<SplatProjected> ordered;
    gatherSplatsCpu(seen.projected, seen.order, ordered);
    add(int64_t(ordered.size()));
    add(ordered.data(), size_t(c.count) * 32, loose);
    std::vector<float> picture;
    const int wide = int(p.focal[2]), high = int(p.focal[3]);
    rasterizeSplatsCpu(ordered, c.count, wide, high, picture);
    addFloats(picture.data(), picture.size());
    splatAlphaDepthCpu(ordered, c.count, wide, high, float(below(10)) / 10, picture);
    addFloats(picture.data(), picture.size());
}

static void preview(int count) {
    const SplatCloud c = cloud(below(20) ? count : 0);
    SplatPreviewView v;
    v.width = below(80);
    v.height = below(80);
    v.yawDeg = float(below(720) - 360);
    v.pitchDeg = float(below(170) - 85);
    v.distance = float(below(30)) / 10;
    v.fovYDeg = float(20 + below(80));
    v.background = uint32_t(modeldigest::next());
    const SplatPreviewResult r = renderSplatPreviewCpu(c, v);
    add(int64_t(r.visible));
    add(r.rgba.data(), r.rgba.size(), loose);
}

static void ground(int count) {
    const SplatCloud c = cloud(below(20) ? count : 0);
    SplatProxyParams p;
    p.cellSize = below(20) ? float(1 + below(200)) / 100 : 0;
    p.minOpacity = float(below(10)) / 10;
    p.minSplats = uint32_t(below(4));
    p.extentSigma = float(below(30)) / 10;
    if (!below(6)) p.maxCells = uint32_t(below(500));
    SplatProxyGrid g;
    const bool made = buildSplatProxy(c, p, g);
    add(int64_t(made));
    for (const int64_t v : {int64_t(g.nx), int64_t(g.nz)}) add(v);
    for (const float v : {g.originX, g.originZ, g.cell, g.baseY}) add(v, loose);
    add(g.top.data(), g.top.size() * 4, loose);
    add(g.count.data(), g.count.size() * 4, loose);
    const SplatProxyMesh m = splatProxyMesh(g);
    add(int64_t(m.indices.size()));
    add(m.indices.data(), m.indices.size() * 4, loose);
    addFloats(m.positions.data(), m.positions.size());
}

static void light(int count) {
    const SplatCloud c = cloud(count);
    const float3 at = place();
    const float3 side = place();
    float probe[3] = {at.x, at.y, at.z}, all = 0;
    if (!below(5)) std::copy_n(c.position.begin(), 3, probe);
    const auto numbers = splatLightProbeCpu(c, probe, &all);
    addFloats(numbers.data(), numbers.size());
    add(all, loose);
    const float n[3] = {side.x, side.y, side.z};
    const auto on = splatLightIrradiance(numbers, n);
    addFloats(on.data(), on.size());
}

template <class F> static void time(const char* name, F&& f) {
    double best = 1e9, first = 0;
    for (int i = 0; i < 12; ++i) {
        const auto start = std::chrono::steady_clock::now();
        f();
        const double took = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
        if (!i) first = took;
        best = std::min(best, took);
    }
    std::printf("%-10s %6.2f ms, the first time %.2f\n", name, best, first);
}

static void speeds() {
    SplatCloud c;
    do c = cloud(100000); while (c.shDegree != 3);
    const auto order = buildSplatChunkOrder(c);
    const float cam[3] = {0, 0, 25};
    const mat4 view = mat4::lookAt({0, 0, 25}, {0, 0, 0}, {0, 1, 0});
    SplatViewParams p = makeSplatViewParams(view.m, cam, 300, 300, 640, 360, 0.1f, c);
    std::vector<SplatGpuRecord> records;
    std::vector<float> sh, picture;
    SplatCpuProjection seen;
    std::vector<SplatProjected> ordered;
    time("records", [&] { records = packSplatRecords(c); });
    time("chunked", [&] { records = packSplatRecordsChunked(c, order); });
    time("harmonics", [&] { sh = packSplatShChunked(c, order); });
    time("project", [&] { projectAndSortSplatsCpu(records, sh, p, seen); });
    time("gather", [&] { gatherSplatsCpu(seen.projected, seen.order, ordered); });
    time("paint", [&] { rasterizeSplatsCpu(ordered, 3000, 640, 360, picture); });
    time("depths", [&] { splatAlphaDepthCpu(ordered, 3000, 640, 360, 0.5f, picture); });
    SplatProxyGrid g;
    time("ground", [&] { buildSplatProxy(c, {}, g); });
    time("mesh", [&] { splatProxyMesh(g); });
    time("light", [&] { splatLightProbeCpu(c, cam); });
}

int main(int argc, char** argv) {
    if (std::getenv("NEMI_TIME")) { speeds(); return 0; }
    const int rounds = argc > 1 ? std::atoi(argv[1]) : 600;
    if (argc > 2) state = uint64_t(std::atoll(argv[2]));
    for (int i = 0; i < rounds; ++i) {
        const int count = 1 + below(below(10) ? 60 : 900);
        i % 4 == 0 ? look(count) : i % 4 == 1 ? preview(count) : i % 4 == 2 ? ground(count) : light(count);
        if (std::getenv("NEMI_LINES")) std::printf("%d %d %08x %08x\n", i, i % 4, hash, loose);
    }
    std::printf("%08x %08x, %d points seen\n", hash, loose, shown);
    return argc > 1 || (hash == 0x4a4d5639u && loose == 0x0a8b690bu) ? 0 : 1;
}

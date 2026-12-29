// Shapes of a face (engine/fledge/face_shapes.fdg, near_surface.fdg behind engine/character/vivid): packing, moving vertices, shapes for
// coarser meshes and the brush of an author. The digests are those of the C++ before. Prints times with an argument.
#include "engine/character/vivid/DeformedSculptPick.h"
#include "engine/character/vivid/MorphAuthoring.h"
#include "engine/character/vivid/MorphLodGpuAuthoring.h"
#include "engine/character/vivid/MorphLodMapping.h"
#include "engine/character/vivid/MorphLodTransfer.h"
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include <chrono>
#include <cstdio>

using namespace nemi;
using namespace nemi::vivid;
namespace {
int failed = 0;
void check(bool good, const char* what) {
    if (!good) { std::printf("FAILED %s\n", what); ++failed; }
}
struct Digest {
    uint64_t h = kFnv64Offset;
    void add(const void* data, size_t bytes) { h = fnv1a64(static_cast<const uint8_t*>(data), bytes, h); }
    void add(uint64_t x) { h = fnv1a64Le(h, x); }
    void add(const SparseMorphLibrary& l) {
        add(l.vertices());
        for (size_t t = 0; t < l.targets(); ++t) add(l.targetName(t).data(), l.targetName(t).size());
        add(l.gpuDeltas().data(), l.gpuDeltas().size_bytes());
        add(l.gpuRanges().data(), l.gpuRanges().size_bytes());
        add(l.gpuVertexOffsets().data(), l.gpuVertexOffsets().size_bytes());
        add(l.gpuVertexLinks().data(), l.gpuVertexLinks().size_bytes());
    }
};
float number(Random& r, float most) { return (float(r.below(200001)) / 100000.0f - 1.0f) * most; }

// A bent sheet of w * h points.
void sheet(int w, int h, std::vector<render::float3>& points, std::vector<uint32_t>& indices) {
    points.clear(), indices.clear();
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            const float u = float(x) / float(w - 1) - 0.5f, v = float(y) / float(h - 1) - 0.5f;
            points.push_back({u, v, u * u * 0.8f - v * v * 0.5f + u * v * 0.3f});
        }
    for (int y = 0; y + 1 < h; ++y)
        for (int x = 0; x + 1 < w; ++x) {
            const uint32_t a = uint32_t(y * w + x), b = a + 1, c = a + uint32_t(w), d = c + 1;
            for (uint32_t i : {a, b, c, b, d, c}) indices.push_back(i);
        }
}
std::vector<MorphTargetInput> shapes(Random& r, uint32_t vertices, int count, uint32_t each, bool mixed) {
    std::vector<MorphTargetInput> out;
    for (int t = 0; t < count; ++t) {
        MorphTargetInput one;
        one.name = "shape" + std::to_string(t);
        uint32_t v = r.below(4);
        for (uint32_t i = 0; i < each && v < vertices; ++i) {
            MorphDelta d;
            d.vertex = v;
            if (r.below(9)) {
                for (float& x : d.position) x = number(r, 0.05f);
                for (float& x : d.normal) x = number(r, 0.4f);
                for (float& x : d.tangent) x = number(r, 0.4f);
            }
            one.deltas.push_back(d);
            v += 1 + r.below(2 * vertices / each);
        }
        if (mixed)
            for (size_t i = one.deltas.size(); i > 1; --i) std::swap(one.deltas[i - 1], one.deltas[r.below(uint32_t(i))]);
        out.push_back(std::move(one));
    }
    return out;
}
std::vector<MorphVertex> vertices(Random& r, std::span<const render::float3> points) {
    std::vector<MorphVertex> out(points.size());
    for (size_t i = 0; i < out.size(); ++i) {
        out[i].position = {points[i].x, points[i].y, points[i].z};
        for (float& x : out[i].normal) x = number(r, 1);
        for (float& x : out[i].tangent) x = number(r, 1);
    }
    out[0].normal = {};
    return out;
}

uint64_t library() {
    Digest d;
    Random r(11);
    std::vector<render::float3> points, few;
    std::vector<uint32_t> indices, fewIndices;
    sheet(40, 30, points, indices);
    sheet(17, 13, few, fewIndices);
    const auto lib = SparseMorphLibrary::compile(points.size(), shapes(r, uint32_t(points.size()), 25, 160, true));
    d.add(lib);
    const auto base = vertices(r, points);
    std::vector<MorphVertex> out(base.size()), gathered(base.size());
    std::vector<float> weights(lib.targets());
    for (int k = 0; k < 6; ++k) {
        for (float& w : weights) w = r.below(3) ? float(r.below(1001)) / 1000.0f : 0.0f;
        check(lib.evaluate(base, weights, out, k % 2 == 0), "evaluate");
        check(lib.evaluateGather(base, weights, gathered, k % 2 == 0), "gather");
        d.add(out.data(), out.size() * sizeof(MorphVertex));
        d.add(gathered.data(), gathered.size() * sizeof(MorphVertex));
    }
    // a coarser mesh
    const auto spots = MorphLodSurface::projectAccelerated(points, indices, few, 0.5f);
    d.add(spots.data(), spots.size() * sizeof(spots[0]));
    const auto slow = MorphLodSurface::project(points, indices, few, 0.5f);
    d.add(slow.data(), slow.size() * sizeof(slow[0]));
    const auto lod = MorphLodSurface::transfer(lib, indices, spots);
    d.add(lod);
    std::vector<uint32_t> source;
    std::vector<render::float3> same;
    for (uint32_t i = 0; i < 300; ++i) source.push_back(i * 7 % uint32_t(points.size()));
    for (uint32_t i : source) same.push_back(points[i] + render::float3{1e-6f, 0, 0});
    const auto match = MorphLodTransfer::matchPositions(points, same);
    check(match == source, "match");
    d.add(MorphLodTransfer::transfer(lib, match));
    // one library for the model and its coarser meshes
    auto all = shapes(r, 1000, 25, 50, false);
    const auto full = SparseMorphLibrary::compile(1000 + few.size() * 2, all);
    std::vector<uint32_t> ids, more;
    for (uint32_t i = 0; i < few.size(); ++i) ids.push_back(1000 + i), more.push_back(1000 + uint32_t(few.size()) + i);
    const MorphLodGpuAuthoring::Layer layers[] = {{&lod, more}, {&lod, ids}};
    d.add(MorphLodGpuAuthoring::combineMany(full, layers));
    d.add(MorphLodGpuAuthoring::combine(full, lod, ids));
    return d.h;
}
uint64_t brush() {
    Digest d;
    Random r(5);
    std::vector<render::float3> points;
    std::vector<uint32_t> indices;
    sheet(31, 31, points, indices);
    std::vector<MorphVec3> places;
    for (const auto& p : points) places.push_back({p.x, p.y, p.z});
    auto author = MorphAuthoring::fromCompiled(SparseMorphLibrary::compile(points.size(), shapes(r, uint32_t(points.size()), 4, 60, false)));
    check(author.addTarget("new") && !author.addTarget("new"), "add");
    for (int i = 0; i < 40; ++i) {
        const auto target = r.below(5), centre = r.below(uint32_t(places.size()));
        const float radius = 0.05f + float(r.below(100)) / 300.0f;
        const float x = number(r, 0.1f), y = number(r, 0.1f), z = number(r, 0.1f);
        check(author.brush(target, places, centre, radius, {x, y, z}, i % 3 != 0), "brush");
        const auto spot = r.below(uint32_t(places.size()));
        const float move = number(r, 1);
        check(author.setPosition(target, spot, {move, 0, i % 5 ? 1.0f : 0.0f}), "set");
        d.add(author.compile());
        if (i % 7 == 0) check(author.undo(), "undo");
    }
    check(author.removeTarget(1), "remove");
    d.add(author.compile());
    return d.h;
}
template <class F> double fastest(F&& f) {
    double best = 1e9;
    for (int i = 0; i < 7; ++i) {
        const auto start = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count());
    }
    return best;
}
void times() {
    Random r(3);
    std::vector<render::float3> points, few;
    std::vector<uint32_t> indices, fewIndices;
    sheet(200, 120, points, indices);
    sheet(71, 53, few, fewIndices);
    const auto input = shapes(r, uint32_t(points.size()), 60, 2500, false);
    auto lib = SparseMorphLibrary::compile(points.size(), input);
    const auto base = vertices(r, points);
    std::vector<MorphVertex> out(base.size());
    std::vector<float> weights(lib.targets());
    for (float& w : weights) w = float(r.below(1001)) / 1000.0f;
    std::printf("pack %.0f us\n", fastest([&] { lib = SparseMorphLibrary::compile(points.size(), input); }));
    std::printf("move %.0f us\n", fastest([&] { lib.evaluate(base, weights, out); }));
    std::printf("gather %.0f us\n", fastest([&] { lib.evaluateGather(base, weights, out); }));
    std::vector<LodSurfaceSample> spots;
    std::printf("project %.0f us\n", fastest([&] { spots = MorphLodSurface::projectAccelerated(points, indices, few, 0.5f); }));
    std::printf("project one %.0f us\n", fastest([&] { MorphLodSurface::projectAccelerated(points, indices, std::span(few).first(1), 0.5f); }));
    SparseMorphLibrary lod;
    std::printf("spread %.0f us\n", fastest([&] { lod = MorphLodSurface::transfer(lib, indices, spots); }));
    std::vector<uint32_t> source(lib.vertices());
    for (uint32_t i = 0; i < source.size(); ++i) source[i] = i;
    std::printf("copied %.0f us\n", fastest([&] { MorphLodTransfer::transfer(lib, source); }));
    const auto full = SparseMorphLibrary::compile(points.size() + few.size(), input);
    std::vector<uint32_t> ids;
    for (uint32_t i = 0; i < few.size(); ++i) ids.push_back(uint32_t(points.size()) + i);
    std::printf("merged %.0f us\n", fastest([&] { MorphLodGpuAuthoring::combine(full, lod, ids); }));
    const auto part = std::span(points).first(3000);
    std::printf("match %.0f us\n", fastest([&] { MorphLodTransfer::matchPositions(points, part); }));
    std::vector<MorphVec3> places;
    for (const auto& p : points) places.push_back({p.x, p.y, p.z});
    auto author = MorphAuthoring::fromCompiled(lib);
    std::printf("brush %.0f us\n", fastest([&] { author.brush(3, places, 9000, 0.1f, {0.01f, 0, 0}, true); }));
}
} // namespace

int main(int argc, char**) {
    const uint64_t a = library(), b = brush();
    std::printf("0x%016llx 0x%016llx\n", (unsigned long long)a, (unsigned long long)b);
    if (argc > 1) times();
    return failed;
}

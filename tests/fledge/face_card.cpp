// The kernels that move faces (engine/fledge/face_card.fdg behind engine/character/vivid/FaceCard.cpp) on a card that only writes down what it is
// told: what each kernel sees, what is refused, what stays when the card fails, on each kind of card. The digest is that of the C++ before.
// Prints times with an argument.
#include "Card.h"
#include "engine/character/vivid/GpuActorStream.h"
#include "engine/character/vivid/GpuMorphMeshStream.h"
#include <chrono>
#include <cstdio>

using namespace people_tests;
using namespace nemi::vivid;
namespace {
class FaceDevice final : public Card {
public:
    uint64_t fence = 7;
    bool small = false, computes = true, open = true;
    bool supportsCompute() const override { return computes; }
    bool canUpdateSharedBuffers() const override { return open; }
    uint64_t gpuSubmissionFence() const override { return fence; }
    bool supportsComputeGeometryRead() const override { return true; }
    bool computeGeometryReadable(gfx::BufferHandle h) const override { return buffers.count(h.id) != 0; }
    bool computeVertexStreamReadable(gfx::BufferHandle h) const override { return buffers.count(h.id) != 0; }
    bool computeIndexStreamReadable(gfx::BufferHandle h) const override { return buffers.count(h.id) != 0; }
    bool bufferInfo(gfx::BufferHandle h, gfx::BufferInfo& out) const override {
        const auto it = buffers.find(h.id);
        if (it == buffers.end()) return false;
        out.logicalBytes = it->second.bytes.size() - (small ? 1 : 0);
        return true;
    }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc& d) override {
        const auto h = Card::createBuffer(d);
        if (writes && h.valid()) seen.add(int(d.type)), seen.add(int(d.usage)), seen.add(int(d.size)), bytes(h.id);
        return h;
    }
    void updateBuffer(gfx::BufferHandle h, const void* p, size_t n, size_t at = 0) override {
        std::memcpy(buffers.at(h.id).bytes.data() + at, p, n);
        if (!well()) healthy = false;
    }
    bool updateStorageBufferChecked(gfx::BufferHandle h, const void* p, size_t n, size_t at = 0) override {
        if (!well()) return false;
        std::memcpy(buffers.at(h.id).bytes.data() + at, p, n);
        return true;
    }
    gfx::ComputeHandle createCompute(const gfx::ComputeDesc& d) override {
        if (!well()) return {};
        things[next] = std::string(d.msl).substr(0, 4000) + std::string(d.glsl).substr(0, 4000);
        return {next++};
    }
    void destroyCompute(gfx::ComputeHandle h) override { strange += !things.erase(h.id); }
    bool beginCompute(gfx::ComputeHandle h) override { return frame != 0 && open && Card::beginCompute(h); }
    void dispatch(uint32_t x, uint32_t y = 1) override {
        if (!well()) healthy = false;
        if (!writes) return;
        ++kernels, seen.add(things.at(kernel)), seen.add(int(x)), seen.add(int(y)), note(uniforms[9].data(), uniforms[9].size());
        for (auto [slot, id] : bound) seen.add(slot), bytes(id);
        // The last buffer is the one that a kernel fills.
        if (bound.empty()) return;
        auto& out = buffers.at(bound.rbegin()->second).bytes;
        for (size_t i = 0; i < out.size(); ++i) out[i] = (unsigned char)(seen.h >> i % 56);
    }
    void bytes(uint32_t id) { note(buffers.at(id).bytes.data(), buffers.at(id).bytes.size()); }
};
struct Head {
    render::Model m;
    std::vector<MorphVertex> points;
    SparseMorphLibrary shapes;
    FaceShapeBinding binding;
};
Head head(Random& r, uint32_t vertices, uint32_t many) {
    Head h;
    for (uint32_t i = 0; i < vertices; ++i) {
        render::ModelVertex v;
        v.pos = {number(r, 2), number(r, 1), number(r, 1)}, v.nrm = {number(r, 1), 1, 0}, v.tangent = {1, number(r, 1), 0, -1}, v.color = i;
        h.m.vertices.push_back(v);
        MorphVertex p;
        p.position = {v.pos.x, v.pos.y, v.pos.z}, p.normal = {v.nrm.x, 1, 0}, p.tangent = {1, v.tangent.y, 0};
        h.points.push_back(p);
    }
    h.m.geometryRevision = 1, h.m.nodes.resize(1), h.m.nodes[0].mesh = 0, h.m.meshes.resize(1);
    render::Primitive p;
    p.vertexCount = vertices, p.indexCount = 3, p.boundsMin = {-2, -1, -1}, p.boundsMax = {2, 1, 1};
    h.m.meshes[0].primitives.push_back(p);
    std::vector<MorphTargetInput> inputs;
    std::vector<ShapeRoute> routes;
    for (uint32_t s = 0; s < many; ++s) {
        MorphTargetInput t;
        t.name = "shape" + std::to_string(s);
        for (uint32_t v = r.below(4); v < vertices; v += 1 + r.below(6)) t.deltas.push_back({v, {number(r, .1f), 0, number(r, .1f)}, {number(r, .1f), 0, 0}, {}});
        inputs.push_back(t), routes.push_back({Channel(s % 52), t.name, 1.0f});
    }
    h.shapes = SparseMorphLibrary::compile(vertices, inputs);
    h.binding = FaceShapeBinding::compile(h.shapes, routes);
    return h;
}
template <class F> void time(const char* name, int times, F&& f) {
    double best = 1e18;
    for (int k = 0; k < 15; ++k) {
        const auto a = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - a).count() / times);
    }
    std::printf("%-34s %10.2f us\n", name, best);
}
} // namespace
int main(int argc, char**) {
    if (argc > 1) {
        Random r(5);
        Head h = head(r, 20000, 50);
        for (auto backend : {gfx::Backend::Metal, gfx::Backend::Vulkan}) {
            FaceDevice d;
            d.about.backend = backend, d.writes = false;
            h.m.vb = d.createBuffer({.size = 20000 * 60}), h.m.ib = d.createBuffer({.type = gfx::BufferType::Index, .size = 12});
            GpuActorStream one;
            one.initialize(d, h.m, h.shapes, h.m.vertices);
            FaceFrame f;
            time("a face of 50 shapes", 2000, [&] { ++d.frame, f.values[3] = f.values[3] == 0 ? 0.5f : 0.0f, one.dispatch(f, h.binding); });
            render::ModelDraw draw;
            time("a draw takes the vertices", 2000, [&] { draw = {}, draw.model = &h.m, one.attach(draw); });
            one.shutdownAfterIdle();
        }
        return 0;
    }
    Digest all;
    int good[4]{}, kernels = 0, strange = 0, left = 0;
    for (uint32_t seed = 1; seed <= 6000; ++seed) {
        Random r(seed * 7);
        const uint32_t vertices = 1 + r.below(40);
        Head h = head(r, vertices, r.below(6));
        FaceDevice d;
        d.about.backend = seed % 3 == 0 ? gfx::Backend::Metal : seed % 3 == 1 ? gfx::Backend::Vulkan : gfx::Backend::GLES3;
        h.m.vb = d.createBuffer({.size = h.m.vertices.size() * 60}), h.m.ib = d.createBuffer({.type = gfx::BufferType::Index, .size = 12});
        d.seen = {};
        if (r.below(3) == 0) d.fails = int(r.below(40));
        d.small = r.below(40) == 0;
        d.computes = r.below(40) != 0;
        const auto say = [&](bool ok, const std::string& error) { d.seen.add(int(ok)), d.seen.add(int(error.empty() || !d.fence)); return ok; }; // the C++ gave no reason without a fence
        const auto person = [&](GpuActorStream& a) {
            render::ModelDraw draw;
            draw.model = &h.m;
            good[2] += say(a.attach(draw), "");
            d.seen.add(int(draw.vertexOverride.valid())), d.seen.add(int(draw.vertexOverrideCount)), d.seen.add(int(a.dispatchedFrame()));
            d.seen.add(int(draw.sunVsmVertexStreamRevision)), d.seen.add(int(draw.sunVsmVertexStreamFrame)), d.seen.add(int(draw.sunVsmVertexStreamFence));
        };
        {
            std::string error;
            auto asset = GpuMorphSharedAsset::create(d, h.shapes, h.m.vertices, &error);
            say(asset != nullptr, error);
            GpuActorStream people[2];
            GpuMorphDeformer deform;
            GpuMorphMeshStream mesh;
            if (asset) d.seen.add(int(asset->gpuBytes())), d.seen.add(int(asset->vertexCount())), d.seen.add(int(asset->targetCount()));
            for (auto& a : people) if (asset) good[0] += say(a.initializeShared(d, h.m, asset), a.lastError());
            say(deform.initialize(d, h.shapes, h.points), deform.lastError()), say(mesh.initialize(d, h.m.vertices), mesh.lastError());
            for (int step = 0; step < 6; ++step) {
                if (r.below(5)) ++d.frame, ++d.fence;
                if (r.below(20) == 0) d.fence = 0;
                if (r.below(30) == 0) d.frame = 0;
                if (r.below(8) == 0) d.fails = int(r.below(9));
                d.open = r.below(15) != 0, d.healthy = r.below(20) != 0;
                FaceFrame f;
                if (step % 2) for (float& x : f.values) x = float(r.below(11)) / 10;
                if (r.below(20) == 0) f.values[0] = 2;
                for (auto& a : people) if (r.below(4)) good[1] += say(a.dispatch(f, h.binding, 1, r.below(3) != 0), a.lastError()), person(a);
                std::vector<float> weights(h.shapes.targets() + (r.below(20) == 0), 0.25f * float(step % 4));
                if (r.below(20) == 0 && !weights.empty()) weights[0] = NAN;
                say(deform.dispatch(weights, r.below(2)), deform.lastError());
                const bool wrong = r.below(10) == 0;
                good[3] += say(mesh.dispatch(wrong ? mesh.vertexBuffer() : deform.outputBuffer(), mesh.vertexCount() + (r.below(20) == 0)), mesh.lastError());
                if (r.below(9) == 0) ++d.fence;
                for (auto& a : people) person(a);
            }
            d.fails = -1;
            for (auto& a : people) a.shutdownAfterIdle();
        }
        left += int(d.buffers.size()) - 2 + int(d.things.size());
        strange += d.strange, kernels += d.kernels, all.add(int(d.seen.h)), all.add(int(d.seen.h >> 32));
    }
    std::printf("people %d, faces %d, draws %d, packed %d, kernels %d, left %d, strange %d\nfaces %016llx\n", good[0], good[1], good[2], good[3], kernels, left, strange,
                (unsigned long long)all.h);
    return all.h == 0x4a73837cb476c803 && left == 0 && strange == 0 ? 0 : 1; // of the C++ before
}

// Faces that the graphics card or the processor moves (engine/fledge/morph_bounds.fdg and face_routes.fdg behind engine/character/vivid/Gpu*.cpp,
// CpuActorStream.cpp, MorphBinding.cpp, FaceShapeBinding.cpp, HumanIdleFace.cpp): what goes to the card, the boxes for shadows, the shapes of a
// face, the idle of a bust. The digests are those of the C++ before. Prints times with an argument.
#include "by_order.h"
#include "People.h"
#include "engine/character/vivid/CpuActorStream.h"
#include "engine/character/vivid/GpuActorStream.h"
#include "engine/character/vivid/GpuMorphAssetCache.h"
#include "engine/character/vivid/HumanIdleFace.h"
#include "engine/character/vivid/MorphBinding.h"
#include <chrono>
#include <cstdio>
#include <map>

using namespace people_tests;
using namespace nemi::vivid;
namespace {
// A graphics card that keeps its buffers in memory and computes nothing.
class Card final : public gfx::Device {
public:
    gfx::DeviceInfo about{};
    Card() { about.backend = gfx::Backend::Metal; }
    std::string error;
    uint32_t next = 1;
    uint64_t frame = 0;
    std::map<uint32_t, std::vector<unsigned char>> buffers;
    const gfx::DeviceInfo& info() const override { return about; }
    const std::string& lastError() const override { return error; }
    bool gpuHealthy() const override { return true; }
    bool supportsCompute() const override { return true; }
    uint64_t frameSerial() const override { return frame; }
    uint64_t gpuSubmissionFence() const override { return frame; }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc& d) override {
        auto& b = buffers[next];
        b.resize(d.size);
        if (d.data) std::memcpy(b.data(), d.data, d.size);
        return {next++};
    }
    void updateBuffer(gfx::BufferHandle h, const void* data, size_t bytes, size_t offset = 0) override { std::memcpy(buffers.at(h.id).data() + offset, data, bytes); }
    void destroyBuffer(gfx::BufferHandle h) override { buffers.erase(h.id); }
    gfx::TextureHandle createTexture(const gfx::TextureDesc&) override { return {}; }
    void updateTexture(gfx::TextureHandle, int, int, int, int, const void*, int) override {}
    void destroyTexture(gfx::TextureHandle) override {}
    gfx::ShaderHandle createShader(const gfx::ShaderDesc&) override { return {}; }
    void destroyShader(gfx::ShaderHandle) override {}
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc&) override { return {}; }
    void destroyPipeline(gfx::PipelineHandle) override {}
    gfx::ComputeHandle createCompute(const gfx::ComputeDesc&) override { return {next++}; }
    void destroyCompute(gfx::ComputeHandle) override {}
    bool beginCompute(gfx::ComputeHandle) override { return true; }
    void setComputeBuffer(int, gfx::BufferHandle) override {}
    void setComputeUniforms(const void*, size_t) override {}
    void dispatch(uint32_t, uint32_t = 1) override {}
    void endCompute() override {}
    void beginFrame(int, int) override { ++frame; }
    void endFrame() override {}
    bool waitForResourceIdle() override { return true; }
    void beginPass(const gfx::PassDesc&) override {}
    void endPass() override {}
    void setViewport(const gfx::Rect&) override {}
    void setScissor(const gfx::Rect&) override {}
    void setPipeline(gfx::PipelineHandle) override {}
    void setVertexBuffer(gfx::BufferHandle, size_t = 0) override {}
    void setIndexBuffer(gfx::BufferHandle, size_t = 0) override {}
    void setTexture(int, gfx::TextureHandle) override {}
    void setUniforms(int, const void*, size_t) override {}
    void draw(uint32_t, uint32_t = 0) override {}
    void drawIndexed(uint32_t, uint32_t = 0, int32_t = 0, uint32_t = 1) override {}
};

struct Head {
    render::Model m;
    SparseMorphLibrary shapes;
    FaceShapeBinding binding;
    std::vector<render::mat4> pose;
};
Head head(uint32_t seed, uint32_t vertices, uint32_t many, bool odd) {
    using namespace render;
    Random r(seed);
    Head h;
    Model& m = h.m;
    const bool skinned = seed % 3 != 0;
    for (uint32_t i = 0; i < vertices; ++i) {
        ModelVertex v;
        v.pos = {number(r, 2), number(r, 1), number(r, 1)}, v.nrm = {number(r, 1), 1, 0}, v.tangent = {1, number(r, 1), 0, -1};
        v.uv = {number(r, 1), number(r, 1)}, v.color = i;
        if (skinned) for (int k = 0; k < 4; ++k) v.joints[k] = uint8_t(r.below(5)), v.weights[k] = uint8_t(r.below(256));
        m.vertices.push_back(v);
    }
    m.vb = {900}, m.ib = {901}, m.geometryRevision = 1;
    m.meshes.resize(2), m.nodes.resize(6), m.skins.resize(1);
    for (int k = 0; k < 6; ++k) {
        m.skins[0].joints.push_back(int(r.below(6)));
        m.skins[0].inverseBind.push_back(mat4::trs({number(r, 1), number(r, 1), 0}, quat::axisAngle({0, 1, 0.1f}, number(r, 2)), {1, 1, 1}));
        h.pose.push_back(mat4::trs({number(r, 3), number(r, 1), number(r, 3)}, quat::axisAngle({number(r, 1), 1, 0}, number(r, 3)), {1, 1.1f, 1}));
    }
    for (int k = 0; k < 2; ++k) {
        Primitive p;
        p.firstVertex = uint32_t(k) * (vertices / 2), p.vertexCount = vertices / 2, p.indexCount = 3;
        p.boundsMin = {-2, -1, -1}, p.boundsMax = {2, 1, 1};
        if (skinned) p.jointPalette = {0, 3, 2, 5, 1, 1};
        m.meshes[size_t(k)].primitives.push_back(p);
        m.nodes[size_t(k * 3)].mesh = k, m.nodes[size_t(k * 3)].skin = skinned ? 0 : -1;
    }
    std::vector<MorphTargetInput> inputs;
    std::vector<ShapeRoute> routes;
    for (uint32_t s = 0; s < many; ++s) {
        MorphTargetInput t;
        t.name = "shape" + std::to_string(s);
        for (uint32_t v = r.below(4); v < vertices; v += 1 + r.below(6))
            t.deltas.push_back({v, {number(r, .1f), number(r, .1f), number(r, .1f)}, {number(r, .1f), 0, 0}, {0, 0, number(r, .1f)}});
        inputs.push_back(t);
        if (r.below(5)) routes.push_back({Channel(r.below(52)), t.name, r.below(3) ? 1.0f : float(r.below(5))});
    }
    h.shapes = SparseMorphLibrary::compile(vertices, inputs);
    h.binding = FaceShapeBinding::compile(h.shapes, routes);
    if (!odd) return h;
    auto& p = m.meshes[r.below(2)].primitives[0];
    switch (r.below(20)) {
        case 0: p.vertexCount++; break;
        case 1: p.vertexCount = 0; break;
        case 2: p.indexCount = 0; break;
        case 3: p.jointPalette.resize(3); break;
        case 4: p.jointPalette.push_back(6); break;
        case 5: p.boundsMin.y = 3; break;
        case 6: p.boundsMax.z = NAN; break;
        case 7: m.nodes[2].mesh = 9; break;
        case 8: m.skins[0].inverseBind[1].m[3] = 0.1f; break;
        case 9: h.pose[r.below(6)].m[12] = NAN; break;
        case 10: h.pose[r.below(6)].m[13] = 8190; break;
        case 11: m.skins[0].joints[2] = 6; break;
        case 12: m.vertices[r.below(vertices)].pos.x = 9000; break;
        case 13: m.vertices[r.below(vertices)].nrm.x = INFINITY; break;
        case 14: h.pose.pop_back(); break;
        case 15: m.vertices[r.below(vertices)].tangent.y = 2e8f; break;
        case 16: p.boundsMin = p.boundsMax = {0, 0, 0}; break;
        default: break;
    }
    return h;
}
FaceFrame face(Random& r, bool odd) {
    FaceFrame f;
    for (float& x : f.values) x = r.below(3) ? float(r.below(1001)) / 1000.0f : 0.0f;
    if (odd) f.values[r.below(52)] = r.below(2) ? NAN : 1.5f;
    return f;
}
void add(Digest& d, const std::vector<unsigned char>& bytes) { d.h = fnv1a64(bytes.data(), bytes.size(), d.h); }
template <class F> void time(const char* name, int times, F&& f) {
    double best = 1e18;
    for (int k = 0; k < 9; ++k) {
        const auto a = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - a).count() / times);
    }
    std::printf("%-34s %10.3f us\n", name, best);
}
std::vector<MorphRoute> routesOf(Random& r, render::Model& m, bool odd) {
    m.meshes[0].primitives[0].morphTargets = 20, m.meshes[1].primitives[0].morphTargets = 64;
    std::vector<MorphRoute> out;
    for (int t = 0; t < 20; ++t) if (r.below(2)) out.push_back({Channel(r.below(52)), r.below(2) ? 0 : 3, t, float(r.below(40)) / 10});
    if (!odd || out.empty()) return out;
    MorphRoute& x = out[r.below(uint32_t(out.size()))];
    switch (r.below(8)) {
        case 0: x.channel = Channel(52); break;
        case 1: x.node = 6; break;
        case 2: x.node = -1; break;
        case 3: x.target = 64; break;
        case 4: x.target = 20, x.node = 0; break;
        case 5: x.scale = r.below(2) ? 4.5f : NAN; break;
        case 6: x.node = 1; break;
        default: out.push_back(x); break;
    }
    return out;
}
} // namespace
int main(int argc, char**) {
    if (argc > 1) {
        const Head h = head(7, 20000, 50, false);
        Random r(3);
        const auto f = face(r, false);
        std::string error;
        time("a face goes to the card", 1, [&] { Card card; GpuMorphSharedAsset::create(card, h.shapes, h.m.vertices, &error); });
        Card card;
        GpuMorphAssetCache cache(card);
        const auto asset = cache.acquire(h.shapes, h.m.vertices);
        time("a face that is there already", 1, [&] { cache.acquire(h.shapes, h.m.vertices); });
        GpuActorStream gpu;
        gpu.initializeShared(card, h.m, asset);
        time("a picture with the box of its skin", 50, [&] {
            card.beginFrame(1, 1), gpu.dispatch(f, h.binding);
            render::ModelDraw draw;
            draw.model = &h.m, draw.nodeWorld = &h.pose;
            gpu.attach(draw);
        });
        CpuActorStream cpu;
        cpu.initialize(card, h.m, h.shapes, h.m.vertices);
        time("a face without the card", 1, [&] { card.beginFrame(1, 1), cpu.dispatch(f, h.binding); });
        std::vector<float> weights(h.shapes.targets());
        time("weights of the shapes", 1000, [&] { h.binding.evaluate(f, weights); });
        Head other = head(8, 20, 1, false);
        const auto binding = MorphBinding::compile(other.m, routesOf(r, other.m, false));
        render::Pose pose(6);
        time("shapes of a pose", 1000, [&] { binding.apply(f, pose, 0.5f); });
        time("idle of a bust", 5, [&] { humanBustIdleClip(h.m, 1, 3); });
        return 0;
    }
    Digest card, boxes, shapes, idle;
    int good[4]{};
    for (uint32_t seed = 1; seed <= 500; ++seed) {
        Random r(seed * 3);
        Head h = head(seed, 20 + r.below(60), 1 + r.below(8), seed % 2);
        Card device;
        std::string error;
        const auto f = face(r, seed % 7 == 0);
        const float influence = r.below(9) ? float(r.below(11)) / 10 : r.below(2) ? -0.1f : NAN;
        {
            GpuActorStream gpu;
            const bool made = gpu.initialize(device, h.m, h.shapes, h.m.vertices);
            good[0] += made, card.add(int(made)), card.add(int(gpu.lastError().empty()));
            for (const auto& [id, bytes] : device.buffers) add(card, bytes);
            if (made) {
                render::float3 lo{}, hi{};
                boxes.add(int(gpu.sharedAsset()->positionEnvelope(lo, hi))), boxes.add(lo), boxes.add(hi), boxes.add(int(gpu.sharedAsset()->requiredPaletteSlots()));
                device.beginFrame(1, 1);
                card.add(int(gpu.dispatch(f, h.binding, influence)));
                render::ModelDraw draw;
                draw.model = &h.m;
                if (r.below(9)) draw.nodeWorld = &h.pose;
                boxes.add(int(gpu.attach(draw))), good[1] += draw.sunVsmVertexStreamRevision != 0;
                boxes.add(int(draw.sunVsmVertexStreamRevision)), boxes.add(int(draw.sunVsmAnimationRevision)), boxes.add(draw.sunVsmVertexStreamLocalOffset);
                boxes.add(draw.sunVsmAnimationBoundsMin), boxes.add(draw.sunVsmAnimationBoundsMax);
                for (const auto& [id, bytes] : device.buffers) if (id == 8) add(card, bytes);
            }
            gpu.shutdownAfterIdle();
        }
        CpuActorStream cpu;
        shapes.add(int(cpu.initialize(device, h.m, h.shapes, h.m.vertices)));
        device.beginFrame(1, 1);
        shapes.add(int(cpu.dispatch(f, h.binding, influence)));
        for (const auto& [id, bytes] : device.buffers) add(shapes, bytes);
        cpu.shutdownAfterIdle();
        GpuMorphDeformer alone;
        std::vector<MorphVertex> points(h.m.vertices.size());
        for (auto& p : points) p.position = {number(r, 1), 0, 0}, p.tangent[2] = number(r, 3);
        if (r.below(5) == 0) points[3].normal[1] = r.below(2) ? NAN : -2e8f;
        card.add(int(alone.initialize(device, h.shapes, points))), card.add(int(alone.lastError().empty())), card.add(int(alone.gpuBytes()));
        std::vector<float> weights(h.shapes.targets(), 0.5f);
        weights[r.below(uint32_t(weights.size()))] = r.below(3) ? 1.0f : r.below(2) ? -0.01f : NAN;
        card.add(int(alone.dispatch(weights))), card.add(int(alone.lastError().empty()));
        for (const auto& [id, bytes] : device.buffers) add(card, bytes);
        alone.release();

        try {
            const auto binding = MorphBinding::compile(h.m, routesOf(r, h.m, seed % 4 == 1));
            render::Pose pose(6);
            for (auto& n : pose) for (float& w : n.w) w = float(r.below(100)) / 100;
            if (r.below(5) == 0) pose[3].w[r.below(20)] = NAN;
            const bool moved = binding.apply(f, pose, influence, r.below(2) ? MorphApply::Override : MorphApply::Additive);
            shapes.add(int(moved)), good[2] += moved;
            for (auto& n : pose) for (float w : n.w) if (w == w) shapes.add(w);
        } catch (const std::invalid_argument& e) { shapes.add(std::string(e.what())), ++good[3]; }
        try {
            FaceShapeBinding::compile(h.shapes, std::vector<ShapeRoute>{{Channel(r.below(54)), r.below(5) ? "shape0" : "", r.below(5) ? 1.0f : 5.0f}, {Channel(2), "shape0", 1}});
        } catch (const std::invalid_argument& e) { shapes.add(std::string(e.what())); }

        h.m.nodes[1].name = "torso", h.m.nodes[4].name = "shoulder.L", h.m.nodes[2].name = seed % 5 ? "shoulder.R" : "other";
        for (auto& n : h.m.nodes) n.r = render::quat::axisAngle({number(r, 1), 1, 0}, number(r, 1)), n.s = {1, 0.9f + number(r, 0.2f), 1.2f}, n.t = {number(r, 1), 1, 0};
        if (seed % 10 == 0) idle.add(humanBustIdleClip(h.m, int(seed % 6), seed));
    }
    std::printf("good %d %d %d %d\ncard %016llx\nboxes %016llx\nshapes %016llx\nidle %016llx\n", good[0], good[1], good[2], good[3], (unsigned long long)card.h,
                (unsigned long long)boxes.h, (unsigned long long)shapes.h, (unsigned long long)idle.h);
    return card.h == BY_ORDER(0x0b91d27f02c7b2d4, 0x4cb87604ed87ef8b) && boxes.h == BY_ORDER(0x64a92833af2d0e8d, 0xbebed17b16659328) && shapes.h == BY_ORDER(0xea114308d244109c, 0x6f7be78fc74a0475) && idle.h == BY_ORDER(0x2e9913a990e26804, 0xe20b42556b50197f) ? 0 : 1;   // of the C++ before
}

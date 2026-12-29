// What is drawn of STRATA models, and how they look in pictures for people who work on them (engine/render/StrataPortableRender.h,
// StrataDebugView.h). The recorded result is that of the C++ that the Fledge code took the place of: every primitive, every copy to the graphics
// card and every line must be the same.
#include "engine/render/StrataPortableRender.h"
#include "engine/render/StrataGpuScene.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
using namespace nemi;
using namespace nemi::render;
using namespace nemi::render::strata;

static uint64_t state = 1;
static uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}
static uint32_t below(uint32_t n) { return uint32_t(next() % n); }

static uint32_t hash = 2166136261u;
static void add(const void* data, size_t size) {
    const auto* bytes = static_cast<const uint8_t*>(data);
    for (size_t i = 0; i < size; ++i) hash = (hash ^ bytes[i]) * 16777619u;
}
static void add(uint64_t v) { add(&v, sizeof v); }
static void add(const std::string& s) { add(s.data(), s.size()); }
static float part() { return float(below(4096)) / 4096.f; }

struct Card final : gfx::Device {
    explicit Card(gfx::Backend b) : info_{b, true, false, "test"} {}
    gfx::DeviceInfo info_;
    std::string error_;
    bool healthy = true, open = true;
    uint32_t fail = 0, nextId = 1;
    uint64_t frame = 1, finished = 0;
    std::map<uint32_t, size_t> buffers;
    const gfx::DeviceInfo& info() const override { return info_; }
    const std::string& lastError() const override { return error_; }
    bool gpuHealthy() const override { return healthy; }
    bool canUpdateSharedBuffers() const override { return open; }
    uint64_t frameSerial() const override { return frame; }
    uint64_t completedFrameSerial() const override { return finished; }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc& d) override {
        if (fail && --fail == 0) return {};
        add(d.size);
        if (d.data) add(d.data, d.size);

        buffers[nextId] = d.size;
        return {nextId++};
    }
    bool updateSharedBufferChecked(gfx::BufferHandle h, const void* bytes, size_t size, size_t offset = 0) override {
        if (fail && --fail == 0) return false;
        if (!buffers.count(h.id) || offset + size > buffers[h.id]) std::printf("a copy outside of the buffer\n"), std::exit(1);
        add(h.id), add(offset), add(size), add(bytes, size);
        return true;
    }
    void updateBuffer(gfx::BufferHandle, const void*, size_t, size_t = 0) override {}
    void destroyBuffer(gfx::BufferHandle h) override { add(h.id), buffers.erase(h.id); }
    gfx::TextureHandle createTexture(const gfx::TextureDesc&) override { return {}; }
    void updateTexture(gfx::TextureHandle, int, int, int, int, const void*, int) override {}
    void destroyTexture(gfx::TextureHandle) override {}
    gfx::ShaderHandle createShader(const gfx::ShaderDesc&) override { return {}; }
    void destroyShader(gfx::ShaderHandle) override {}
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc&) override { return {}; }
    void destroyPipeline(gfx::PipelineHandle) override {}
    void beginFrame(int, int) override {}
    void endFrame() override {}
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


// Boxes inside of those of their parents, errors that get smaller, and leaves that have all triangles of the model once.
struct Scene {
    Model model;
    ModelAsset asset;
};
static void grow(Asset& g, uint32_t most) {
    const uint32_t roots = 1 + below(3);
    for (uint32_t r = 0; r < roots; ++r) g.roots.push_back(r);
    const auto add = [&](const ClusterBounds& in, float error) {
        ClusterNode n;
        n.geometricError = error;
        n.resident = true;
        g.nodes.push_back(n);
        ClusterBounds b;
        for (int k = 0; k < 3; ++k) {
            const float size = in.max[k] - in.min[k];
            b.min[k] = in.min[k] + size * .4f * part();
            b.max[k] = std::max(b.min[k], in.max[k] - size * .4f * part());
        }
        g.bounds.push_back(b);
    };
    for (uint32_t r = 0; r < roots; ++r) add({{-4, -4, -4}, {4, 4, 4}}, .5f + part());
    for (uint32_t i = 0; i < g.nodes.size(); ++i) {
        const uint32_t children = g.nodes.size() < most && below(4) ? 1 + below(5) : 0;
        if (children) g.nodes[i].firstChild = uint32_t(g.nodes.size()), g.nodes[i].childCount = children;
        const ClusterBounds in = g.bounds[i];
        const float error = g.nodes[i].geometricError * (.3f + .6f * part());
        for (uint32_t k = 0; k < children; ++k) add(in, error);
    }
}
static Scene scene(uint32_t most, uint32_t triangles) {
    Scene s;
    Model& m = s.model;
    m.path = "model";
    m.batching.autoLod = false;
    m.vertices.resize(40 + below(100));
    for (auto& v : m.vertices) v.pos = {part() * 8 - 4, part() * 8 - 4, part() * 8 - 4};
    if (!below(6)) m.vertices.resize(70000);
    const uint32_t vertices = uint32_t(m.vertices.size());
    m.materials.resize(1 + below(3));
    m.meshes.resize(1 + below(2));
    for (uint32_t mesh = 0; mesh < m.meshes.size(); ++mesh)
        for (uint32_t p = 0, count = 1 + below(3); p < count; ++p) {
            ModelPrimitiveAsset entry;
            entry.mesh = mesh;
            entry.primitive = p;
            entry.material = below(uint32_t(m.materials.size()));
            Asset& g = entry.geometry;
            grow(g, most);
            Primitive drawn;
            drawn.firstIndex = uint32_t(m.indices.size());
            drawn.vertexCount = vertices;
            drawn.material = int(entry.material);
            for (auto& n : g.nodes) {
                n.materialGroup = entry.material;
                n.firstIndex = uint32_t(g.indices.size());
                n.indexCount = 3 * (1 + below(triangles));
                const uint32_t from = below(vertices), wide = 1 + below(vertices);
                for (uint32_t i = 0; i < n.indexCount; ++i) g.indices.push_back((from + below(wide)) % vertices);
                if (!n.childCount) m.indices.insert(m.indices.end(), g.indices.end() - n.indexCount, g.indices.end());
            }
            drawn.indexCount = uint32_t(m.indices.size()) - drawn.firstIndex;
            m.meshes[mesh].primitives.push_back(drawn);
            if (below(2)) {
                uint32_t at = 0;
                for (size_t i = 0; i < g.nodes.size(); ++i) {
                    at += below(5) ? 0 : 3;
                    entry.meshGroups.push_back({at, 1 + below(4)});
                    at += entry.meshGroups.back().count;
                }
                entry.meshWords.resize(20 + below(30), 7);
            }
            s.asset.primitives.push_back(std::move(entry));
        }
    for (uint32_t i = 0; i < m.meshes.size() + below(3); ++i) {
        Node n;
        n.mesh = i < m.meshes.size() ? int(i) : int(below(uint32_t(m.meshes.size())));
        n.t = {part() * 6 - 3, part() * 6 - 3, part() * 6 - 3};
        m.nodes.push_back(n);
    }
    m.finalize();
    m.vb = {900001};
    m.ib = {900002};
    m.gpuBaseVertex = below(5);
    m.gpuFirstIndex = below(5);
    return s;
}
static void spoil(ModelAsset& a) {
    auto& g = a.primitives[below(uint32_t(a.primitives.size()))].geometry;
    auto& n = g.nodes[below(uint32_t(g.nodes.size()))];
    auto& b = g.bounds[below(uint32_t(g.nodes.size()))];
    switch (below(9)) {
        case 0: g.indices[below(uint32_t(g.indices.size()))] = 5000000; break;
        case 1: n.geometricError = 9; break;
        case 2: n.materialGroup = 77; break;
        case 3: n.resident = false; break;
        case 4: n.firstIndex = uint32_t(g.indices.size()); break;
        case 5: n.indexCount += 3; break;
        case 6: b.max[below(3)] = 5; break;
        case 7: b.min[below(3)] = std::nanf(""); break;
        default: b.min[below(3)] = 4.5f; break;
    }
}

static void add(float3 v) { add(&v, sizeof v); }
static void add(const Model& m) {
    add(m.path), add(m.vb.id), add(m.ib.id), add(m.gpuFirstIndex), add(m.gpuBaseVertex);
    for (const auto& mesh : m.meshes) {
        add(mesh.primitives.size());
        for (const auto& p : mesh.primitives) {
            for (const uint64_t v : {p.firstIndex, p.indexCount, p.firstVertex, p.vertexCount, uint32_t(p.material), p.meshletRange.buffer.id, p.meshletRange.first,
                     p.meshletRange.count}) add(v);
            add(p.boundsMin), add(p.boundsMax);
        }
    }
}

struct Lines final : DebugSink {
    void line(float3 a, float3 b, uint32_t c) override { add(a), add(b), add(c); }
    void triangle(float3 a, float3 b, float3 c, uint32_t d) override { add(a), add(b), add(c), add(d); }
};

static mat4 around() {
    return mat4::perspective(.5f + part(), 1.5f, .1f, 200.f, true) * mat4::translate({part() * 6 - 3, part() * 6 - 3, -part() * (below(2) ? 80.f : 12.f)}) *
           mat4::rotateY(part() * 6.f);
}
static std::vector<PortablePassView> views() {
    std::vector<PortablePassView> out(1 + below(3));
    for (auto& v : out) {
        v.viewProjection = around();
        v.width = 64 << below(5);
        v.height = 64 << below(5);
        v.clipDepthZeroToOne = below(2);
        v.errorThresholdPixels = .25f + float(below(20));
    }
    return out;
}

static uint32_t prepared = 0, compacted = 0, streamed = 0, refused = 0;
static void rounds(int count) {
    for (int round = 0; round < count; ++round) {
        Scene s = scene(1 + below(60), 1 + below(12));
        if (!below(10)) spoil(s.asset);
        const bool stream = !below(3), whole = below(2);
        Card card(whole && stream ? gfx::Backend::GLES3 : below(2) ? gfx::Backend::Metal : gfx::Backend::Vulkan);
        PortableSource source;
        const bool compact = below(2), debug = below(2);
        source.setCompactSelection(compact);
        source.setMergeAdjacentClusters(below(2));
        source.setDebugCaptureEnabled(debug);
        size_t all = 0;
        for (const auto& p : s.asset.primitives) all += p.geometry.indices.size() * 4;
        std::string error;
        const bool good = source.stage(card, s.model, s.asset, &error, stream ? all / 4 + next() % all + 200 : 0, !whole);
        add(good), add(error), add(source.stats().residentIndexBytes);
        if (!good) {
            ++refused;
            source.shutdown(card);
            continue;
        }
        PortableLodHistory history[2];
        PortableCompactBuffer buffers[2];
        for (auto& b : buffers) b.release(card);
        auto passes = views();
        for (int step = 0; step < 12; ++step) {
            ++card.frame;
            card.finished = card.frame - 1;
            if (below(3)) passes = views();
            const int who = int(below(2));
            const mat4 world = mat4::translate({float(who) * 3.f, 0, 0});
            const float calm = below(2) ? float(below(5)) * .1f : 0.f;
            const bool finest = !below(8);
            if (!below(15)) passes[0].height = below(2) ? 0 : 99999;
            if (stream && below(2)) {
                std::vector<IndexDemand> wishes;
                add(source.collectResidencyDemands(world, passes, finest, wishes, &history[who], calm));
                for (const auto& w : wishes) add(w.primitive), add(w.node), add(uint64_t(w.priority));
                add(source.updateResidency(wishes, &error)), add(error);
                ++streamed;
            }
            Model out;
            PortableCpuIndexCapture capture(below(2) ? 65536u * 3u : below(400));
            const bool captured = !below(3);
            const bool done = source.prepareModel(world, passes, finest, out, &error, &history[who], calm, compact && below(20) ? &buffers[who] : nullptr,
                                                  captured ? &capture : nullptr);
            add(done), add(error);
            const auto& st = source.stats();
            for (const uint64_t v : {st.drawPreparations, st.selectedClusters, st.fallbackPreparations, st.hysteresisTransitions}) add(v);
            if (!done) continue;
            ++prepared;
            compacted += compact && !stream;
            add(out);
            add(capture.valid()), add(capture.indexCount());
            if (captured)
                for (size_t m = 0; m < out.meshes.size(); ++m)
                    for (size_t p = 0; p < out.meshes[m].primitives.size(); ++p) {
                        const auto list = source.capturedCpuIndices(out, world, capture, m, p);
                        add(list.data(), list.size_bytes());
                    }
            for (const auto& h : history)
                for (const auto& [key, list] : h.states) add(list.data(), list.size());
            add(buffers[who].uploads), add(buffers[who].reuses), add(buffers[who].signature);
            if (debug) {
                for (const auto& c : source.debugSelection()) add(c.primitive), add(c.node);
                Lines lines;
                DebugViewOptions look;
                look.enabled = true;
                look.clusterBounds = below(2);
                look.clusterWireframe = below(2);
                look.clusterFill = below(2);
                look.color = DebugColorMode(below(4));
                look.fillAlpha = part();
                if (below(2)) look.maxLines = below(500), look.maxTriangles = below(100);
                DebugGeometry places;
                captureDebugGeometry(s.model, places);
                DebugDrawStats drawn;
                emitSelectedClusters(lines, s.asset, s.model, below(4) ? &places : nullptr, world, source.debugSelection(), look, drawn);
                emitDebugBox(lines, world, {-1, -2, -3}, {3, 2, 1}, debugRouteColor(DebugRoute(below(4))), look, drawn);
                for (const uint64_t v : {drawn.instances, drawn.clusters, drawn.lines, drawn.triangles, drawn.truncated, drawn.wireframeUnavailable}) add(v);
                const auto depth = summarizeSelectionDepth(s.asset, source.debugSelection());
                add(depth.clusters), add(depth.minDepth), add(depth.maxDepth), add(depth.hierarchyDepth), add(depth.maxCoarseness);
                add(&depth.meanDepth, 8), add(&depth.meanCoarseness, 8);
            }
        }
        for (auto& b : buffers) b.release(card);
        source.shutdown(card);
        add(card.buffers.size());
    }
}

// The rows of a model for the graphics card, or why there are none.
static uint32_t packed = 0;
static void rows(int count) {
    std::vector<uint8_t> out;
    for (int round = 0; round < count; ++round) {
        Scene s = scene(1 + below(60), 1 + below(12));
        if (!below(3)) spoil(s.asset);
        if (!below(40)) s.asset.primitives.back().primitive = 0, s.asset.primitives.back().mesh = 0;
        std::string error;
        const bool good = packGpuMetadata(s.asset, out, &error);
        packed += good;
        add(good), add(error), add(out.data(), out.size());
    }
}

template <class F> static void time(const char* name, int times, F&& f) {
    double best = 1e9;
    for (int round = 0; round < 7; ++round) {
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count() / times);
    }
    std::printf("%-22s %9.2f us\n", name, best);
}
static void times() {
    Scene s = scene(4000, 60);
    size_t nodes = 0;
    for (const auto& p : s.asset.primitives) nodes += p.geometry.nodes.size();
    std::printf("%zu clusters\n", nodes);
    std::vector<uint8_t> packedRows;
    time("rows for the card", 20, [&](int) { packGpuMetadata(s.asset, packedRows); });
    std::vector<std::vector<PortablePassView>> passes(16);
    for (auto& p : passes) p = views();
    for (const bool compact : {false, true}) {
        Card card(gfx::Backend::Metal);
        PortableSource source;
        source.setCompactSelection(compact);
        std::string error;
        if (!source.stage(card, s.model, s.asset, &error)) std::printf("%s\n", error.c_str()), std::exit(1);
        PortableCompactBuffer buffer;
        Model out;
        time(compact ? "compact, another view" : "another view", 20, [&](int i) { source.prepareModel(mat4{}, passes[size_t(i % 16)], false, out, &error, nullptr, 0, &buffer); });
        time(compact ? "compact, the same" : "the same view", 20, [&](int) { source.prepareModel(mat4{}, passes[0], false, out, &error, nullptr, 0, &buffer); });
        buffer.release(card);
        source.shutdown(card);
    }
}

int main(int count, char** list) {
    if (count > 1 && !std::strcmp(list[1], "time")) return times(), 0;
    rounds(count > 1 ? std::atoi(list[1]) : 400);
    std::printf("%08x: %u drawn, %u as one buffer, %u updates, %u models refused\n", hash, prepared, compacted, streamed, refused);
    const uint32_t drawn = hash;
    hash = 2166136261u;
    rows(count > 1 ? std::atoi(list[1]) * 10 : 400);
    std::printf("%08x: %u models as rows of the graphics card\n", hash, packed);
    if (count > 1) return 0;
    return drawn == 0x29bbc3c1u && hash == 0x2d5cac24u ? 0 : 1;
}

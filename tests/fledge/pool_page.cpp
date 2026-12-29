// Models that share buffers of the graphics card (engine/fledge/pool_page.fdg, engine/render/GlobalGeometryPool.cpp): a digest of where the
// C++ code put them, on a card that is only pretended. With NEMI_GEOMETRY_POOL_RECYCLE=1 pieces are used again in place.
#include "engine/render/GlobalGeometryPool.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <map>
#include <memory>
#include <random>
#include <vector>

using namespace nemi;
using namespace nemi::render;
static uint64_t g = 1469598103934665603ull;
static void put(uint64_t v) { g = (g ^ v) * 1099511628211ull, g ^= g >> 29; }
static std::mt19937 r(7);
static int below(int n) { return int(uint32_t(r()) % uint32_t(n)); }

template <class F> static void timed(const char* what, int n, F f) {
    if (!std::getenv("NEMI_TIME")) return;
    double best = 1e9;
    for (int k = 0; k < 15; ++k) {
        const auto t = std::chrono::steady_clock::now();
        for (int i = 0; i < n; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count() / n);
    }
    std::printf("%s: %.3f us\n", what, best);
}
struct Card final : gfx::Device {
    gfx::DeviceInfo deviceInfo{};
    std::string error;
    std::map<uint32_t,std::vector<uint8_t>> buffers;
    uint32_t nextId = 1;
    int refuse = 0; // one of so many
    uint64_t serial = 0, completed = 0;
    uint64_t frameSerial() const override { return serial; }
    uint64_t completedFrameSerial() const override { return completed; }
    const gfx::DeviceInfo& info() const override { return deviceInfo; }
    const std::string& lastError() const override { return error; }
    bool supportsMultiDrawIndirect() const override { return indirectSupported; }
    bool indirectSupported = true;
    gfx::BufferHandle createBuffer(const gfx::BufferDesc& d) override {
        if (refuse && !below(refuse)) return {};
        auto id = nextId++;
        buffers[id].resize(d.size);
        if (d.data && d.size) std::memcpy(buffers[id].data(), d.data, d.size);
        return {id};
    }
    void updateBuffer(gfx::BufferHandle h, const void* data, size_t size, size_t offset) override {
        auto& v = buffers.at(h.id);
        if (offset > v.size() || size > v.size() - offset) std::abort();
        if (size) std::memcpy(v.data() + offset, data, size);
    }
    bool updateSharedBufferChecked(gfx::BufferHandle h,
                                   const void* data, size_t size, size_t offset) override {
        if (refuse && !below(refuse)) return false;
        put(h.id), put(size), put(offset);
        updateBuffer(h, data, size, offset);
        return true;
    }
    void destroyBuffer(gfx::BufferHandle h) override {
        if (buffers.erase(h.id) != 1) std::abort();
        put(h.id);
    }
    gfx::TextureHandle createTexture(const gfx::TextureDesc&) override { return {1}; }
    void updateTexture(gfx::TextureHandle,int,int,int,int,const void*,int) override {}
    void destroyTexture(gfx::TextureHandle) override {}
    gfx::ShaderHandle createShader(const gfx::ShaderDesc&) override { return {1}; }
    void destroyShader(gfx::ShaderHandle) override {}
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc&) override { return {1}; }
    void destroyPipeline(gfx::PipelineHandle) override {}
    void beginFrame(int,int) override {}
    void endFrame() override {}
    void beginPass(const gfx::PassDesc&) override {}
    void endPass() override {}
    void setViewport(const gfx::Rect&) override {}
    void setScissor(const gfx::Rect&) override {}
    void setPipeline(gfx::PipelineHandle) override {}
    void setVertexBuffer(gfx::BufferHandle,size_t) override {}
    void setIndexBuffer(gfx::BufferHandle,size_t) override {}
    void setTexture(int,gfx::TextureHandle) override {}
    void setUniforms(int,const void*,size_t) override {}
    void draw(uint32_t,uint32_t) override {}
    void drawIndexed(uint32_t,uint32_t,int32_t,uint32_t) override {}
};

static Model model(int corners, int triangles) {
    Model m;
    m.vertices.resize(size_t(corners));
    m.indices.resize(size_t(triangles) * 3);
    m.materials.resize(1), m.nodes.resize(1), m.meshes.resize(1);
    m.nodes[0].mesh = 0;
    m.meshes[0].primitives.resize(1);
    m.geometryRevision = 1;
    return m;
}

static void stats(Card& dev) {
    const auto s = geometryPoolStats(dev);
    for (const uint64_t v : {uint64_t(s.pages), uint64_t(s.allocatedBytes), uint64_t(s.occupiedBytes), uint64_t(s.liveModels), uint64_t(s.retiredPairs),
                             uint64_t(s.reusablePairs), s.recycledUploads, uint64_t(s.auxiliaryIndexSpans), uint64_t(s.auxiliaryIndexBytes),
                             uint64_t(s.retiredAuxiliarySpans), uint64_t(s.reusableAuxiliarySpans), s.recycledAuxiliaryUploads})
        put(v);
}

static void life(int steps, bool fences, int refuse) {
    Card dev;
    dev.refuse = refuse;
    struct Used {
        Model m;
        std::vector<GeometryPoolIndexSpan> more;
    };
    std::vector<std::unique_ptr<Used>> all;
    for (int k = 0; k < steps; ++k) {
        if (fences) dev.serial += uint64_t(below(3)), dev.completed = dev.serial > 4 ? dev.serial - uint64_t(below(4)) : 0;
        const int what = below(10);
        if (what < 5) {
            const int corners = below(12) ? 3 + below(6000) : 30000 + below(300000), triangles = 1 + below(8000);
            auto u = std::make_unique<Used>();
            u->m = model(corners, triangles);
            put(uploadModelToGeometryPool(dev, u->m));
            put(u->m.gpuBaseVertex), put(u->m.gpuFirstIndex), put(u->m.gpuPoolVertexBytes), put(u->m.gpuPoolIndexBytes), put(u->m.vb.id);
            if (u->m.geometryPoolPage) all.push_back(std::move(u));
        } else if (what < 7 && !all.empty()) {
            Used& u = *all[size_t(below(int(all.size())))];
            std::vector<uint32_t> corners(size_t(1 + below(5000)));
            for (auto& c : corners) c = uint32_t(below(int(u.m.vertices.size())));
            if (!below(8)) corners[size_t(below(int(corners.size())))] = uint32_t(below(400000));
            GeometryPoolIndexSpan s;
            put(uploadAuxiliaryGeometryIndices(dev, u.m, corners.data(), corners.size(), s));
            put(s.firstIndex), put(s.indexCount), put(s.reservedBytes), put(auxiliaryGeometryIndicesValidFor(s, u.m));
            if (s.valid()) u.more.push_back(std::move(s));
        } else if (what < 8 && !all.empty()) {
            Used& u = *all[size_t(below(int(all.size())))];
            if (!u.more.empty()) releaseAuxiliaryGeometryIndices(dev, u.more.back()), u.more.pop_back();
        } else if (!all.empty()) {
            const size_t i = below(2) ? all.size() - 1 : size_t(below(int(all.size())));
            for (auto& s : all[i]->more) releaseAuxiliaryGeometryIndices(dev, s);
            releaseModelGeometryPool(dev, all[i]->m);
            put(all[i]->m.gpuBaseVertex);
            all.erase(all.begin() + long(i));
        }
        stats(dev);
        if (k % 16 == 0) {
            std::vector<const Model*> list;
            std::vector<GeometryPoolPageReference> pages;
            for (const auto& u : all) list.push_back(&u->m), pages.push_back(u->m.geometryPoolPage);
            for (const auto& s : {geometryPoolReferencedStats(dev, list), geometryPoolPageReferencedStats(dev, pages)})
                put(s.uniquePages), put(s.referenceModels), put(s.allocatedBytes), put(s.occupiedBytes);
        }
    }
    for (auto& u : all) {
        for (auto& s : u->more) releaseAuxiliaryGeometryIndices(dev, s);
        releaseModelGeometryPool(dev, u->m);
    }
    stats(dev);
    if (!dev.buffers.empty()) std::abort();
}

static void admission() {
    Card dev;
    dev.indirectSupported = below(20) != 0;
    Model m = model(1, 1);
    m.meshes.resize(size_t(1 + below(5)));
    for (auto& mesh : m.meshes) {
        mesh.deformable = !below(30);
        mesh.primitives.resize(size_t(below(4)));
        for (auto& p : mesh.primitives) {
            p.morphTargets = below(40) ? 0 : 2;
            if (!below(40)) p.jointPalette.push_back(1);
            if (!below(40)) p.variantMaterial.push_back(1);
        }
        for (int n = below(3); n > 0; --n) {
            ModelLod l;
            l.mesh = below(6) - (below(9) ? 0 : 1);
            l.maxPixels = below(15) ? 10.f + float(below(100)) : below(2) ? 0.f : std::numeric_limits<float>::infinity();
            mesh.lods.push_back(l);
        }
    }
    if (!below(20)) m.vertices.resize(size_t(270000 + below(20000)));
    if (!below(20)) m.indices.resize(size_t(4180000 + below(20000)));
    if (!below(20)) m.indices.clear();
    if (!below(20)) m.variants.emplace_back();
    if (!below(20)) m.skins.emplace_back();
    if (!below(20)) m.clips.emplace_back();
    m.batching.geometryPoolPolicy = Model::Batching::GeometryPoolPolicy(below(3));
    m.batching.allowGeometryPool = below(20) != 0;
    const auto a = geometryPoolAdmission(dev, m);
    put(uint64_t(a.reason)), put(uint64_t(a.modelBlock));
}

int main() {
    for (int i = 0; i < 60; ++i) life(400, i % 5 != 0, i % 4 == 0 ? 15 : 0);
    std::printf("places %llx\n", (unsigned long long)g);
    for (int i = 0; i < 3000; ++i) admission();
    std::printf("digest %llx\n", (unsigned long long)g);
    const char* again = std::getenv("NEMI_GEOMETRY_POOL_RECYCLE");
    const bool good = g == (again && *again == '1' ? 0xefd9a9ebcbed5decull : 0xb4434059b3f382deull);
    Card dev;
    Model m = model(300, 200);
    timed("a model put in and taken out", 200, [&](int) {
        ++dev.serial, dev.completed = dev.serial - 1;
        (void)uploadModelToGeometryPool(dev, m);
        releaseModelGeometryPool(dev, m);
    });
    timed("may a model of a part go in", 10000, [&](int) { put(uint64_t(geometryPoolAdmission(dev, m).reason)); });
    return good ? 0 : 1;
}

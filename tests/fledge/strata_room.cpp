// Which clusters of STRATA models are in the memory of the graphics card (engine/render/StrataIndexResidency.h). The recorded result is that
// of the C++ that the Fledge code took the place of: every copy to the card, every page asked for and every place must be the same.
#include "by_order.h"
#include "engine/render/StrataIndexResidency.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <map>
#include <set>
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
static bool quiet = false; // while the time is taken

// The pages of a file, read whenever the test says so.
struct Pages {
    const ModelAsset* asset = nullptr;
    bool mesh = false;
    std::vector<std::vector<MeshPage>> pages;
    std::set<std::pair<uint32_t, uint32_t>> asked, here, bad;
    DiskPageStats stats;
};
struct DiskIndexPages::State : Pages {};
static Pages* disk = nullptr;
DiskIndexPages::DiskIndexPages() : state_(std::make_shared<State>()) { disk = state_.get(); }
DiskIndexPages::~DiskIndexPages() { disk = nullptr; }
bool DiskIndexPages::valid() const { return state_->asset; }
bool DiskIndexPages::meshPages() const { return state_->mesh; }
uint32_t DiskIndexPages::pageVertices(uint32_t p, uint32_t n) const { return uint32_t(state_->pages[p][n].vertices.size()); }
DiskPageStats DiskIndexPages::stats() const { return state_->stats; }
bool DiskIndexPages::readRoot(uint32_t p, uint32_t n, MeshPage& out, std::string*) { return out = state_->pages[p][n], true; }
bool DiskIndexPages::readRoot(uint32_t p, uint32_t n, std::vector<uint32_t>& out, std::string*) { return out = state_->pages[p][n].indices, true; }
void DiskIndexPages::retainRequested(const std::vector<std::pair<uint32_t, uint32_t>>& wanted) {
    add(wanted.size());
    std::set<std::pair<uint32_t, uint32_t>> kept;
    for (const auto& w : wanted) {
        add(w.first), add(w.second);
        if (state_->asked.count(w)) kept.insert(w);
    }
    state_->asked = kept;
}
bool DiskIndexPages::request(uint32_t p, uint32_t n) {
    add(p), add(n);
    state_->asked.insert({p, n});
    state_->stats.requests++;
    return true;
}
bool DiskIndexPages::ready(uint32_t p, uint32_t n, MeshPage& out) const {
    if (!state_->here.count({p, n})) return false;
    out = state_->pages[p][n];
    if (state_->bad.count({p, n})) out.indices[0] ^= 1u;
    return true;
}
bool DiskIndexPages::ready(uint32_t p, uint32_t n, std::vector<uint32_t>& out) const {
    MeshPage page;
    if (!ready(p, n, page)) return false;
    out = page.indices;
    return true;
}
void DiskIndexPages::consume(uint32_t p, uint32_t n) {
    add(p), add(n);
    state_->here.erase({p, n});
    state_->stats.bytesRead += n + 1;
}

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
        if (quiet) return true;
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

static ModelAsset model(uint32_t parts, uint32_t most, uint32_t widest, uint32_t triangles) {
    ModelAsset a;
    for (uint32_t p = 0; p < parts; ++p) {
        ModelPrimitiveAsset entry{};
        auto& g = entry.geometry;
        const uint32_t roots = 1 + below(3);
        for (uint32_t r = 0; r < roots; ++r) g.roots.push_back(r);
        g.nodes.resize(roots);
        for (auto& n : g.nodes) n.geometricError = 100;
        for (uint32_t i = 0; i < g.nodes.size(); ++i) {
            const uint32_t children = g.nodes.size() < most && below(4) ? 1 + below(widest) : 0;
            const float error = g.nodes[i].geometricError * .5f;
            if (children) g.nodes[i].firstChild = uint32_t(g.nodes.size()), g.nodes[i].childCount = children;
            g.nodes.resize(g.nodes.size() + children);
            for (uint32_t k = 1; k <= children; ++k) g.nodes[g.nodes.size() - k].geometricError = error;
        }
        for (auto& n : g.nodes) {
            n.resident = true;
            n.firstIndex = uint32_t(g.indices.size());
            n.indexCount = 3 * (1 + below(triangles));
            for (uint32_t i = 0; i < n.indexCount; ++i) g.indices.push_back(below(1 + n.indexCount * 2 / 3) + n.firstIndex);
            g.bounds.push_back({{-1, -1, -1}, {1, 1, 1}});
        }
        a.primitives.push_back(std::move(entry));
    }
    return a;
}

static std::shared_ptr<DiskIndexPages> file(const ModelAsset& a, bool mesh) {
    auto out = std::make_shared<DiskIndexPages>();
    disk->asset = &a;
    disk->mesh = mesh;
    for (const auto& entry : a.primitives) {
        disk->pages.emplace_back();
        for (const auto& n : entry.geometry.nodes) {
            MeshPage page;
            page.indices.assign(entry.geometry.indices.begin() + n.firstIndex, entry.geometry.indices.begin() + n.firstIndex + n.indexCount);
            if (mesh) {
                std::map<uint32_t, uint32_t> places;
                for (uint32_t& i : page.indices) i = places.emplace(i, uint32_t(places.size())).first->second;
                page.vertices.resize(places.size());
                for (auto& v : page.vertices) std::memset(static_cast<void*>(&v), int(below(100)), sizeof v);
            }
            disk->pages.back().push_back(std::move(page));
        }
    }
    return out;
}

static void add(const IndexResidency& r, const ModelAsset& a) {
    const auto& s = r.stats();
    for (const uint64_t v : {s.activeBytes, s.pinnedRootBytes, s.budgetBytes, s.arenaBytes, s.uploadedBytes, s.uploadCalls, s.gpuTransferBytes,
             s.uploadBudgetDeferrals, s.fenceReuseDeferrals, uint64_t(s.incremental), s.diskBytesRead, s.generations, s.uploads, s.evictions,
             s.deferredDemands, s.failedUploads, uint64_t(s.residentNodes), s.activeVertexBytes, s.vertexBudgetBytes, s.vertexArenaBytes,
             uint64_t(s.meshPages)}) add(v);
    for (uint32_t p = 0; p <= a.primitives.size(); ++p)
        for (uint32_t n = 0; n <= (p < a.primitives.size() ? a.primitives[p].geometry.nodes.size() : 0); ++n) {
            const auto i = r.span(p, n);
            const auto v = r.vertexSpan(p, n);
            add(i.firstIndex), add(i.indexCount), add(v.firstVertex), add(v.vertexCount);
        }
}
static void add(const std::string& s) { add(s.data(), s.size()); }

static std::vector<IndexDemand> demands(const ModelAsset& a, uint32_t most) {
    std::vector<IndexDemand> out(below(most + 1));
    for (auto& d : out) {
        d.primitive = below(uint32_t(a.primitives.size()));
        d.node = below(uint32_t(a.primitives[d.primitive].geometry.nodes.size()));
        d.priority = float(below(40)) * .37f;
    }
    if (!out.empty() && !below(60)) {
        auto& d = out[below(uint32_t(out.size()))];
        switch (below(4)) {
            case 0: d.priority = -1; break;
            case 1: d.priority = std::numeric_limits<float>::infinity(); break;
            case 2: d.primitive = 99; break;
            default: d.node = 99999;
        }
    }
    return out;
}

static void rounds(int count) {
    for (int round = 0; round < count; ++round) {
        const auto a = model(1 + below(3), 1 + below(40), 1 + below(5), 1 + below(20));
        auto wrong = a;
        if (!below(12)) {
            auto& g = wrong.primitives[0].geometry;
            const uint32_t n = below(uint32_t(g.nodes.size()));
            if (below(2)) g.nodes[n].geometricError = 1000;
            else g.bounds[n].max[below(3)] = 2;
        }
        const uint32_t kind = below(5); // 0 a new buffer each time, 1 and 2 one buffer, 3 with a file, 4 with vertices in it
        Card card(kind == 0 ? gfx::Backend::GLES3 : kind == 1 ? gfx::Backend::Metal : gfx::Backend::Vulkan);
        size_t all = 0, vertices = 0;
        for (const auto& p : a.primitives) all += p.geometry.indices.size() * 4;
        std::shared_ptr<DiskIndexPages> pages;
        if (kind >= 3) {
            pages = file(a, kind == 4);
            if (kind == 4)
                for (const auto& p : disk->pages)
                    for (const auto& page : p) vertices += page.vertices.size() * sizeof(ModelVertex);
        }
        const auto some = [](size_t of) { return of ? of / 4 + next() % of + 200 : 0; };
        IndexResidency r;
        std::string error;
        if (!below(15)) card.fail = 1 + below(5);
        const size_t room = some(all), most = below(3) ? 0 : 100 + below(3000), own = some(vertices);
        const bool good = r.initialize(card, wrong, room, &error, kind != 0, most, pages, own);
        card.fail = 0;
        add(good), add(error), add(r, a);
        for (int step = 0; good && step < 40; ++step) {
            if (below(3)) card.frame += below(3);
            card.finished = std::max(card.finished, card.frame - std::min<uint64_t>(card.frame, below(5)));
            const uint64_t frame = card.frame;
            if (!below(25)) card.frame = 0;
            card.open = below(40) != 0;
            card.healthy = below(60) != 0;
            if (!below(12)) card.fail = 1 + below(4);
            if (pages) {
                for (const auto& p : disk->asked)
                    if (below(2)) disk->here.insert(p);
                disk->bad.clear();
                if (!below(30) && !disk->here.empty()) disk->bad.insert(*disk->here.begin());
            }
            const auto d = demands(a, 12);
            const size_t allowed = below(4) ? SIZE_MAX : below(2000);
            const bool done = r.update(d, &error, allowed);
            card.fail = 0;
            card.frame = frame;
            card.healthy = true;
            add(done), add(error), add(r, a);
        }
        r.shutdown(card);
        add(card.buffers.size()), add(r.valid());
    }
}

static void shares(int count) {
    for (int round = 0; round < count; ++round) {
        std::vector<SceneIndexBudgetRequest> asks(below(9));
        const bool huge = !below(5);
        uint64_t all = 0;
        for (auto& a : asks) {
            a.key = below(12) ? std::string(1, char('a' + below(5))) + std::to_string(below(4)) : "";
            a.rootBytes = below(10) ? below(2000) : 0;
            a.maxBytes = below(10) ? a.rootBytes + (huge ? next() >> 34u : below(5000)) : below(2000);
            all += a.maxBytes / 8;
        }
        for (const auto& g : apportionSceneIndexBudget(asks, below(6) ? huge ? next() >> (31 + below(8)) : next() % (all * 9 + 5) : 0)) add(g.key), add(g.bytes);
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
    quiet = true;
    const auto a = model(4, 1500, 5, 60);
    size_t all = 0, nodes = 0;
    for (const auto& p : a.primitives) all += p.geometry.indices.size() * 4, nodes += p.geometry.nodes.size();
    std::printf("%zu clusters, %zu bytes\n", nodes, all);
    std::vector<std::vector<IndexDemand>> views(16);
    for (auto& v : views) {
        while (v.size() < 300) {
            auto more = demands(a, 300);
            for (auto& d : more)
                if (d.primitive < 4 && d.node < a.primitives[d.primitive].geometry.nodes.size() && d.priority >= 0 && d.priority < 100) v.push_back(d);
        }
        v.resize(300);
    }
    Card card(gfx::Backend::Metal);
    std::string error;
    IndexResidency r;
    if (!r.initialize(card, a, all / 3, &error, true)) std::exit(1);
    time("the same view", 200, [&](int) { r.update(views[0], &error); });
    time("another view", 200, [&](int i) {
        card.finished = card.frame++;
        r.update(views[size_t(i % 16)], &error);
    });
    IndexResidency whole;
    if (!whole.initialize(card, a, all / 3, &error)) std::exit(1);
    time("the same, whole", 200, [&](int) { whole.update(views[0], &error); });
    std::vector<SceneIndexBudgetRequest> asks;
    for (int i = 0; i < 40; ++i) asks.push_back({"models/" + std::to_string(i * 7 % 40), below(5000) + 1, 100000});
    time("shares of 40 models", 200, [&](int) { apportionSceneIndexBudget(asks, 1000000); });
}

int main(int argc, char** argv) {
    if (std::getenv("NEMI_TIME")) return times(), 0;
    rounds(argc > 1 ? std::atoi(argv[1]) : 400);
    const uint32_t first = hash;
    shares(2000);
    std::printf("%08x %08x\n", first, hash);
    if (argc > 1) return 0;
    if (first != BY_ORDER(0x2bfdb957u, 0xc55bd04bu) || hash != BY_ORDER(0x8bd27de7u, 0xe3a5ef29u)) return std::printf("not what the C++ gave\n"), 1;
}

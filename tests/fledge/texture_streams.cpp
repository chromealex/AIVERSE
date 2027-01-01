// Streaming of textures and of pages (engine/fledge/{texture_stream,stream_object,page_stream}.fdg): random work whose trace was that of the
// C++ before, as hashes.
#include "by_order.h"
#include "engine/gfx/TextureResidentStreamer.h"
#include "engine/gfx/VirtualTexturePrefetchAdapter.h"
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <thread>
#include <cstring>
using namespace nemi::gfx;
static uint64_t H = 1469598103934665603ull;
static void t(const char*, std::initializer_list<int64_t> v) {
    for (int64_t x : v) {
        H = (H ^ uint64_t(x)) * 1099511628211ull;
        H ^= H >> 29;
    }
}
static std::map<uint64_t, int64_t> IDS;
static int64_t nid(uint64_t v) {
    if (!v) return 0;
    return IDS.emplace(v, int64_t(IDS.size()) + 1).first->second;
}
static uint64_t R = 1;
static int rnd(int n) {
    R = R * 6364136223846793005ull + 1442695040888963407ull;
    return int((R >> 33) % uint64_t(n));
}
struct Gpu final : Device {
    bool atEnd = false;
    int64_t bye = 0;
    ~Gpu() { t("bye", {bye, int64_t(live.size())}); }
    DeviceInfo i{};
    std::string e = "refused";
    uint32_t next = 1;
    std::map<uint32_t, TextureDesc> live;
    int refuse = 0;
    bool quiet = false;
    const DeviceInfo& info() const override { return i; }
    const std::string& lastError() const override { return e; }
    bool supports(PixelFormat f) const override { return f != PixelFormat::RGBA16F; }
    bool supportsTextureDimension(TextureDimension d) const override { return d != TextureDimension::Cube; }
    BufferHandle createBuffer(const BufferDesc&) override { return {}; }
    void updateBuffer(BufferHandle, const void*, size_t, size_t) override {}
    void destroyBuffer(BufferHandle) override {}
    TextureHandle createTexture(const TextureDesc& d) override {
        if (!quiet)
            t("gpu.create", {d.width, d.height, int(d.format), d.mipLevels, d.arrayLayers, d.depth, int(d.dimension), d.data != nullptr, d.mipmaps,
                             d.repeat, int(d.filter)});
        if (refuse && !rnd(refuse)) return {};
        live[next] = d;
        return {next++};
    }
    void updateTexture(TextureHandle, int, int, int, int, const void*, int) override {}
    bool updateTextureRegion(TextureHandle h, const TextureUploadDesc& u) override {
        const bool ok = !(refuse && !rnd(refuse));
        if (quiet) return ok;
        const auto* p = static_cast<const uint8_t*>(u.data);
        const int64_t n = int64_t(u.rowPitchBytes ? u.rowPitchBytes : u.width * 4) * u.height;
        uint64_t s = 0;
        const int per = live[h.id].format == PixelFormat::R8 ? 1 : 4;
        (void)n;
        const int pitch = u.rowPitchBytes ? u.rowPitchBytes : u.width * per;
        const int slice = u.slicePitchBytes ? u.slicePitchBytes : pitch * u.height;
        for (int z = 0; z < u.depth; ++z)
            for (int y = 0; y < u.height; ++y)
                for (int x = 0; x < u.width * per; ++x) s = s * 31 + p[size_t(z) * slice + size_t(y) * pitch + x];
        t("gpu.region", {h.id, u.mipLevel, u.arrayLayer, u.x, u.y, u.z, u.width, u.height, u.depth, int64_t(s), ok});
        return ok;
    }
    void destroyTexture(TextureHandle h) override {
        if (atEnd) {
            bye += h.id * 7919 % 10007;
            live.erase(h.id);
            return;
        }
        t("gpu.destroy", {h.id, int64_t(live.erase(h.id))});
    }
    ShaderHandle createShader(const ShaderDesc&) override { return {}; }
    void destroyShader(ShaderHandle) override {}
    PipelineHandle createPipeline(const PipelineDesc&) override { return {}; }
    void destroyPipeline(PipelineHandle) override {}
    void beginFrame(int, int) override {}
    void endFrame() override {}
    void beginPass(const PassDesc&) override {}
    void endPass() override {}
    void setViewport(const Rect&) override {}
    void setScissor(const Rect&) override {}
    void setPipeline(PipelineHandle) override {}
    void setVertexBuffer(BufferHandle, size_t) override {}
    void setIndexBuffer(BufferHandle, size_t) override {}
    void setTexture(int, TextureHandle) override {}
    void setUniforms(int, const void*, size_t) override {}
    void draw(uint32_t, uint32_t) override {}
    void drawIndexed(uint32_t, uint32_t, int32_t, uint32_t) override {}
};
static void stats(const TextureStreamStats& s) {
    t("stats", {int64_t(s.gpuAllocatedBytes), int64_t(s.stagedBytes), int64_t(s.pendingUploads), int64_t(s.liveResources),
                int64_t(s.completedUploads), int64_t(s.failedUploads), int64_t(s.cancelledUploads)});
}
static void pstats(const VirtualPageStats& s) {
    t("pages", {int64_t(s.capacity), int64_t(s.free), int64_t(s.pending), int64_t(s.resident), int64_t(s.pinned), int64_t(s.evictions)});
}
static TextureStreamConfig limits() { return {size_t(1 + rnd(20000)), size_t(1 + rnd(6000)), size_t(1 + rnd(3000)), size_t(rnd(12))}; }
static TextureDesc desc() {
    static const PixelFormat f[] = {PixelFormat::RGBA8,   PixelFormat::R8,  PixelFormat::RGBA8_sRGB,
                                    PixelFormat::RGBA16F, PixelFormat::BC7, PixelFormat::Depth};
    TextureDesc d;
    d.width = rnd(20);
    d.height = 1 + rnd(20);
    d.format = f[rnd(8) < 6 ? rnd(2) : rnd(6)];
    d.mipLevels = rnd(5);
    if (int k = rnd(8); k == 1) {
        d.dimension = TextureDimension::Texture2DArray;
        d.arrayLayers = 1 + rnd(4);
    } else if (k == 2) {
        d.dimension = TextureDimension::Texture3D;
        d.depth = 1 + rnd(4);
    } else if (k == 3) {
        d.dimension = TextureDimension::Cube;
        d.arrayLayers = 6;
    }
    if (!rnd(12)) d.mipmaps = true;
    if (!rnd(12)) d.renderTarget = true;
    if (!rnd(12)) d.storage = true;
    if (!rnd(20)) d.sampleCount = 4;
    if (!rnd(20)) d.repeat = true;
    static int zero;
    if (!rnd(20)) d.data = &zero;
    return d;
}
static void queue() {
    Gpu g;
    g.refuse = rnd(3) ? 0 : 6;
    TextureStreamQueue q(g, limits());
    std::vector<TextureStreamId> ids;
    std::vector<TextureUploadTicket> ts;
    std::vector<uint8_t> px(1 << 16);
    for (auto& b : px) b = uint8_t(rnd(256));
    for (int i = 0; i < 80; ++i) {
        const auto id = ids.empty() ? TextureStreamId{} : ids[size_t(rnd(int(ids.size())))];
        switch (rnd(9)) {
            case 0: {
                auto n = q.createTexture(desc());
                t("create", {nid(n.value)});
                if (n.valid()) ids.push_back(n);
                break;
            }
            case 1:
            case 2:
            case 3:
            case 4: {
                TextureUploadDesc u;
                const TextureHandle h = q.texture(id);
                const TextureDesc d = g.live.count(h.id) ? g.live[h.id] : TextureDesc{};
                u.mipLevel = rnd(6) ? 0 : rnd(4);
                u.width = rnd(4) ? std::max(1, d.width >> u.mipLevel) : rnd(20);
                u.height = rnd(4) ? std::max(1, d.height >> u.mipLevel) : rnd(20);
                if (d.arrayLayers > 1) u.arrayLayer = rnd(d.arrayLayers + 1);
                if (d.depth > 1) u.depth = rnd(d.depth + 2);
                if (!rnd(6)) {
                    u.x = rnd(5) - 1;
                    u.y = rnd(5) - 1;
                }
                if (!rnd(4)) u.rowPitchBytes = u.width * 4 + rnd(9) - 2;
                if (!rnd(6)) u.slicePitchBytes = u.rowPitchBytes * u.height + rnd(20) - 4;
                if (!rnd(30)) u.data = px.data();
                size_t n = rnd(6) ? 60000 : size_t(rnd(500));
                auto k = q.enqueue(id, u, rnd(30) ? px.data() + rnd(100) : nullptr, n);
                t("enqueue", {int64_t(k.value), k.valid() ? 0 : int64_t(q.lastError().size())});
                if (k.valid()) ts.push_back(k);
                break;
            }
            case 5:
                t("cancel", {q.cancel(ts.empty() ? TextureUploadTicket{} : ts[size_t(rnd(int(ts.size())))])});
                break;
            case 6:
                if (!rnd(3)) t("destroy", {q.destroy(id)});
                break;
            case 7:
            case 8:
                t("drain",
                  {int64_t(q.drain([&](TextureUploadTicket k, TextureStreamId r, bool ok) { t("done", {int64_t(k.value), nid(r.value), ok}); }))});
                break;
        }
        t("state", {q.texture(id).id, q.failed(id)});
        stats(q.stats());
    }
    g.atEnd = true;
    if (rnd(2)) {
        q.shutdown();
        stats(q.stats());
    }
}
static void levels() {
    Gpu g;
    g.refuse = rnd(3) ? 0 : 8;
    TextureResidentStreamer q(g, limits());
    std::map<uint64_t, PixelFormat> fm;
    std::vector<TextureStreamId> ids;
    std::vector<TextureUploadTicket> ts;
    for (int i = 0; i < 80; ++i) {
        const auto id = ids.empty() ? TextureStreamId{} : ids[size_t(rnd(int(ids.size())))];
        switch (rnd(9)) {
            case 0: {
                const auto d = desc();
                auto n = q.create(d);
                fm[n.value] = d.format;
                t("create", {nid(n.value)});
                if (n.valid()) ids.push_back(n);
                break;
            }
            case 1:
            case 2:
            case 3:
            case 4: {
                const int bad = rnd(12);
                auto k = q.stageNext(id, [&](TextureMipRequest r, int w, int h, int d, std::vector<uint8_t>& out) {
                    t("fill", {r.mip, r.layer, w, h, d});
                    if (bad == 0) return false;
                    if (bad == 1) throw 1;
                    size_t per = fm[id.value] == PixelFormat::R8 ? 1 : 4;
                    if (bad == 2) per = 2;
                    out.assign(size_t(w) * h * d * per, uint8_t(i));
                    return true;
                });
                t("stage", {int64_t(k.value), k.valid() ? 0 : int64_t(q.lastError().size())});
                if (k.valid()) ts.push_back(k);
                break;
            }
            case 5:
                t("cancel", {q.cancel(ts.empty() ? TextureUploadTicket{} : ts[size_t(rnd(int(ts.size())))])});
                break;
            case 6:
                if (!rnd(3)) t("destroy", {q.destroy(id)});
                break;
            default:
                if (rnd(4))
                    t("drain", {int64_t(q.drain([&](TextureStreamId r, TextureMipRequest m, bool ok) {
                          t("done", {nid(r.value), m.mip, m.layer, ok, q.finestResidentMip(r)});
                          if (!rnd(20)) q.destroy(r);
                      }))});
                else
                    t("drain", {int64_t(q.drain())});
        }
        SamplerDesc s;
        q.residentSampler(id, {}, s);
        t("state",
          {q.sampledTexture(id).id, q.failed(id), q.finestResidentMip(id), int64_t(q.queuedMipCount(id)), int64_t(s.minLod), int64_t(s.maxLod)});
        stats(q.stats());
    }
    g.atEnd = true;
}
static VirtualTextureStreamConfig setup() {
    VirtualTextureStreamConfig c;
    c.tilesX = 1 + rnd(8);
    c.tilesY = 1 + rnd(8);
    c.mipLevels = 1 + rnd(4);
    c.virtualLayers = 1 + rnd(2);
    c.physicalPages = 1 + rnd(9);
    c.physicalPageSize = 4 << rnd(2);
    c.physicalMipLevels = 1 + rnd(3);
    c.indexedMipTable = rnd(2);
    if (!rnd(4)) c.pageTableBytesPerFlush = size_t(rnd(200));
    if (!rnd(20)) c.tilesX = 0;
    if (!rnd(20)) c.physicalPages = 0;
    if (!rnd(20)) c.physicalPageSize = 5;
    if (!rnd(20)) c.physicalMipLevels = 9;
    if (!rnd(20)) c.physicalFormat = PixelFormat::R8;
    return c;
}
static VirtualPageKey page(const VirtualTextureStreamConfig& c) {
    const int m = rnd(std::max(1, c.mipLevels) + (rnd(20) ? 0 : 1));
    return {m, rnd(std::max(1, (c.tilesX + (1 << m) - 1) >> m) + (rnd(20) ? 0 : 1)),
            rnd(std::max(1, (c.tilesY + (1 << m) - 1) >> m)) - (rnd(40) ? 0 : 1), rnd(std::max(1, c.virtualLayers))};
}
static void key(const char* n, VirtualPageKey k, int64_t v) { t(n, {k.mip, k.x, k.y, k.layer, v}); }
static TextureStreamConfig wide() { return {size_t(1) << (12 + rnd(8)), size_t(64) << rnd(8), size_t(64) << rnd(6), size_t(rnd(9))}; }
template <class S>
static void look(const S& q, const VirtualTextureStreamConfig& c) {
    const auto k = page(c);
    const auto a = q.resolve(k);
    t("look", {q.ready(), a.physicalSlice, int64_t(a.generation), a.ready, q.physicalAtlas().id, q.pageTableTexture().id,
               q.indexedMipPageTableTexture().id, q.indexedMipTableLevels()});
    if (q.ready())
        for (int y = -1; y <= c.tilesY; ++y)
            for (int x = 0; x < c.tilesX; ++x) {
                const auto e = q.encodedPageTable(x, y, 0);
                t("e", {e[0], e[1], e[2], e[3]});
            }
}
static void atlas() {
    Gpu g;
    g.refuse = rnd(3) ? 0 : 10;
    VirtualTextureStreamer q(g, wide());
    VirtualTextureStreamConfig c = setup();
    std::vector<TextureUploadTicket> ts;
    std::vector<uint8_t> px(4096);
    for (auto& b : px) b = uint8_t(rnd(256));
    t("init", {q.initialize(c)});
    for (int i = 0; i < 80; ++i) {
        const auto k = page(c);
        switch (rnd(12)) {
            case 0:
            case 1:
            case 2:
            case 3: {
                std::vector<VirtualTextureMipView> v;
                for (int m = 0; m < c.physicalMipLevels; ++m) {
                    size_t s = size_t(std::max(1, c.physicalPageSize >> m));
                    v.push_back({px.data() + 4 * rnd(200), s * s * 4});
                }
                if (!rnd(20))
                    v.pop_back();
                else if (!rnd(20))
                    v.back().bytes += 4;
                auto n = q.stageMipChain(k, v, !rnd(5));
                t("chain", {int64_t(n.value), n.valid() ? 0 : int64_t(q.lastError().size())});
                if (n.valid()) ts.push_back(n);
                break;
            }
            case 4: {
                auto n = q.stage(k, px.data() + 4 * rnd(200), size_t(c.physicalPageSize * c.physicalPageSize * 4 + (rnd(20) ? 0 : 4)), !rnd(5));
                t("stage", {int64_t(n.value), n.valid() ? 0 : int64_t(q.lastError().size())});
                if (n.valid()) ts.push_back(n);
                break;
            }
            case 5:
                t("cancel", {q.cancel(ts.empty() ? TextureUploadTicket{} : ts[size_t(rnd(int(ts.size())))])});
                break;
            case 6:
                key("evict", k, q.evict(k));
                break;
            case 7:
                key("touch", k, q.touch(k));
                break;
            case 8:
                key("pin", k, q.pin(k, rnd(2)));
                break;
            case 9:
                if (!rnd(12)) {
                    c = setup();
                    t("init", {q.initialize(c)});
                }
                break;
            default:
                t("drain", {int64_t(q.drain([&](VirtualPageKey x, bool ok) { key("done", x, ok); }))});
        }
        look(q, c);
        pstats(q.pageStats());
        stats(q.streamStats());
        t("bytes", {int64_t(q.estimatedGpuAllocatedBytes()), int64_t(q.resolveExact(k).physicalSlice)});
    }
}
struct Dir {
    std::filesystem::path p;
    Dir() {
        p = std::filesystem::temp_directory_path() / ("vtfuzz" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
        std::filesystem::create_directories(p);
    }
    ~Dir() {
        std::error_code e;
        std::filesystem::remove_all(p, e);
    }
};
struct Picky final : VirtualTexturePageValidator {
    bool accepts(VirtualPageKey k, std::span<const uint8_t> b) const noexcept override { return (k.x * 5 + k.y + int(b[0])) % 7 != 0; }
};
static void files(const Dir& dir) {
    Gpu g;
    g.refuse = rnd(3) ? 0 : 10;
    auto w = wide();
    w.stagingBudgetBytes = 1 << 14;
    w.uploadBytesPerFrame = 1 << 14;
    w.uploadsPerFrame = 100;
    VirtualTextureFileStreamer q(g, w);
    VirtualTextureStreamConfig c = setup();
    c.physicalPageSize = 4;
    c.tilesX = std::min(c.tilesX, 6);
    c.physicalPages = 200;
    c.pageTableBytesPerFlush = 1 << 16;
    VirtualDiskPageConfig d;
    d.assetRoot = dir.p;
    d.tilesX = c.tilesX;
    d.tilesY = c.tilesY;
    d.mipLevels = c.mipLevels;
    d.virtualLayers = c.virtualLayers;
    d.pageSize = 4;
    d.maxOutstanding = size_t(1 + rnd(20));
    d.maxReadyBytes = 1 << 14;
    if (!rnd(20)) d.tilesX++;
    if (!rnd(20)) d.maxReadyBytes = 3;
    t("init", {q.initialize(c, d, 100, rnd(2) ? std::make_shared<Picky>() : nullptr)});
    std::vector<VirtualDiskPageTicket> ts;
    VirtualTexturePrefetchPlanner pl;
    VirtualTexturePrefetchConfig pc;
    pc.tilesX = c.tilesX;
    pc.tilesY = c.tilesY;
    pc.mipLevels = c.mipLevels;
    pc.virtualLayers = c.virtualLayers;
    pc.maxRegions = size_t(1 + rnd(4));
    pc.maxCandidates = size_t(1 + rnd(20));
    pc.maxExaminedPages = size_t(1 + rnd(60));
    pc.maxRequestsPerFrame = size_t(1 + rnd(int(pc.maxCandidates)));
    pc.pinCoarsest = rnd(2);
    t("planner", {pl.initialize(pc)});
    for (int i = 0; i < 12; ++i) {
        if (rnd(2)) {
            std::vector<VirtualTextureVisibleRegion> v(size_t(rnd(6)));
            for (auto& r : v) {
                r.u0 = rnd(100) / 80.0 - 0.1;
                r.v0 = rnd(100) / 80.0 - 0.1;
                r.u1 = r.u0 + rnd(50) / 60.0;
                r.v1 = r.v0 + rnd(50) / 60.0;
                r.layer = rnd(3);
                r.desiredMip = rnd(4);
                r.priority = rnd(4);
            }
            const auto a = rnd(4) ? prefetchVisibleVirtualPages(q, pl, v)
                                  : prefetchWrappedVirtualPages(q, pl, v, SamplerAddressMode::Repeat, SamplerAddressMode::MirrorRepeat);
            const auto& s = a.planning;
            t("see", {int64_t(s.invalidRegions), int64_t(s.uniqueCandidates), int64_t(s.examinedPages), int64_t(s.alreadyResident),
                      int64_t(s.deferredByBudget), int64_t(s.produced), s.candidateLimitReached, int64_t(a.submittedNewRequests),
                      int64_t(a.refusedRequests), a.wrapRejected, int64_t(pl.stats().produced)});
            for (const auto k : a.tickets) {
                t("ticket", {int64_t(k.id)});
                ts.push_back(k);
            }
        }
        for (int n = rnd(9); n-- > 0;) {
            const auto k = page(c);
            auto r = q.requestPage(k, !rnd(4));
            key("ask", k, int64_t(r.id));
            if (r.valid()) ts.push_back(r);
        }
        if (!rnd(4) && !ts.empty()) t("cancel", {q.cancel(ts[size_t(rnd(int(ts.size())))])});
        for (const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(3); std::chrono::steady_clock::now() < until;) {
            const auto s = q.stats().disk;
            if (!s.queued && !s.active) break;
            std::this_thread::yield();
        }
        t("pump", {int64_t(q.pump(100, [&](VirtualDiskPageTicket k, VirtualPageKey p, bool ok, const std::string& why) {
              key("end", p, ok ? int64_t(k.id) : why.size() == 37 || why.size() == 7 ? -1 : -int64_t(why.size()));
          }))});
        const auto k = page(c);
        t("state", {q.pendingPage(k), q.exactResidentPage(k), q.pinPage(k, rnd(2)), q.ready()});
        look(q, c);
        const auto s = q.stats();
        pstats(s.pages);
        stats(s.gpu);
        t("disk", {int64_t(s.disk.outstanding), int64_t(s.disk.ready), int64_t(s.disk.delivered), int64_t(s.disk.failed), int64_t(s.disk.cancelled),
                   int64_t(s.gpuPendingPages), int64_t(s.trackedRequests)});
    }
}

int main() {
    const Dir dir;
    for (int m = 0; m < 4; ++m)
        for (int l = 0; l < 2; ++l)
            for (int y = 0; y < 8; ++y)
                for (int x = 0; x < 6; ++x) {
                    if ((x * 3 + y + m) % 5 == 0) continue;
                    const auto p = dir.p / VirtualTextureDiskQueue::relativePath({m, x, y, l});
                    std::filesystem::create_directories(p.parent_path());
                    std::ofstream(p, std::ios::binary) << std::string(size_t((x + y) % 6 ? 64 : 60), char(x * y + l));
                }
    const struct {
        const char* name;
        int seeds;
        std::function<void()> work;
        uint64_t was;
    } parts[] = {{"queue", 400, queue, 0xec56f94b5fbbf397}, {"levels", 400, levels, 0x3f7c2abd89192314}, {"atlas", 200, atlas, BY_ORDER(0x95615ae4455842c8, 0x92707cfd9a71bc2b)}, {"files", 40, [&] { files(dir); }, 0xe138a586456ad018}};
    int bad = 0;
    for (const auto& part : parts) {
        uint64_t all = 0;
        for (int seed = 1; seed <= part.seeds; ++seed) {
            R = uint64_t(seed) * 977;
            H = 1;
            IDS.clear();
            part.work();
            all = (all ^ H) * 1099511628211ull;
        }
        if (all == part.was) continue;
        ++bad;
        std::printf("%s: %016llx, not %016llx\n", part.name, (unsigned long long)all, (unsigned long long)part.was);
    }
    if (!bad) std::puts("texture streams ok");
    return bad;
}

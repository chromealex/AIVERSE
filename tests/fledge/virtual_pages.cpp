// Virtual texture pages in Fledge (engine/fledge/virtual_pages.fdg, page_mips.fdg, page_store.fdg, virtual_prefetch.fdg): random work whose results
// are those of the C++ before, as hashes.
#include "by_order.h"
#include "engine/gfx/VirtualTextureFeedback.h"
#include "engine/gfx/VirtualTextureArchiveManifest.h"
#include "engine/gfx/VirtualTexturePageTable.h"
#include "engine/gfx/VirtualTexturePhysicalMips.h"
#include "engine/gfx/VirtualTexturePrefetchWrap.h"
#include "engine/gfx/TextureMipResidency.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <limits>
#include <vector>

using namespace nemi::gfx;

namespace {

struct Random {
    uint64_t s;
    uint32_t next() { s = s * 6364136223846793005ULL + 1442695040888963407ULL; return uint32_t(s >> 33); }
    int below(int n) { return int(next() % uint32_t(n)); }
    double unit() { return next() / 2147483648.0; }
};

struct Hash {
    uint64_t h = 14695981039346656037ULL;
    void bytes(const void* p, size_t n) {
        for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 1099511628211ULL;
    }
    void add(uint64_t v) { bytes(&v, 8); }
    void add(double v) { bytes(&v, 8); }
    void add(VirtualPageKey k) { for (int v : {k.mip, k.x, k.y, k.layer}) add(uint64_t(uint32_t(v))); }
};

uint64_t pages() {
    Hash h;
    Random r{1};
    for (int round = 0; round < 60; ++round) {
        VirtualTexturePageCache cache;
        VirtualTexturePageTable single, indexed;
        const int tx = 1 + r.below(40), ty = 1 + r.below(24), levels = 1 + r.below(7), layers = 1 + r.below(3), slots = 1 + r.below(40);
        if (!cache.initialize(tx, ty, levels, layers, slots) || !single.initialize(tx, ty, levels, layers) ||
            !indexed.initialize(tx, ty, levels, layers, true)) std::abort();
        std::vector<std::pair<VirtualPageKey, VirtualPageAllocation>> waiting;
        uint64_t seen = cache.mappingRevision();
        for (int step = 0; step < 500; ++step) {
            const int mip = r.below(levels + (r.below(50) == 0));
            const VirtualPageKey key{mip, r.below((tx >> mip) + 2) - (r.below(60) == 0), r.below((ty >> mip) + 2), r.below(layers)};
            const int what = r.below(12);
            if (what < 6) {
                const auto a = cache.reserve(key, r.below(20) == 0);
                h.add(uint64_t(a.physicalSlice)); h.add(a.generation); h.add(uint64_t(a.ready + 2 * a.needsUpload));
                if (a.needsUpload) waiting.emplace_back(key, a);
            } else if (what < 10 && !waiting.empty()) {
                const size_t i = size_t(r.below(int(waiting.size())));
                h.add(uint64_t(cache.complete(waiting[i].first, waiting[i].second, r.below(8) != 0)));
                if (r.below(10)) waiting.erase(waiting.begin() + long(i));
            } else if (what == 10) {
                h.add(uint64_t(cache.evict(key) + 2 * cache.touch(key)));
            } else {
                h.add(uint64_t(cache.pin(key, r.below(3) == 0)));
            }
            for (const auto& a : {cache.resolve(key), cache.resolveWithCoarseFallback(key)}) { h.add(uint64_t(a.physicalSlice)); h.add(a.generation); }
            if (r.below(6) == 0) {
                h.add(uint64_t(single.rebuild(cache))); h.add(uint64_t(indexed.rebuild(cache)));
                h.add(uint64_t(single.pendingRows())); h.add(uint64_t(indexed.pendingRows()));
                for (int i = 0; i < 40; ++i) {
                    const int x = r.below(tx), y = r.below(ty), l = r.below(layers), m = r.below(levels);
                    const auto a = single.entry(x, y, l), b = indexed.entryForMip(x, y, l, m);
                    h.bytes(a.data(), 4); h.bytes(b.data(), 4);
                }
                std::vector<VirtualPageKey> changes;
                h.add(uint64_t(cache.mappingChangesSince(seen, changes, 1 + size_t(r.below(64)))));
                for (const auto& k : changes) h.add(k);
                if (r.below(2)) seen = cache.mappingRevision();
            }
        }
        const auto s = cache.stats();
        for (size_t v : {s.capacity, s.resident, s.pending, s.pinned, s.free, size_t(s.evictions)}) h.add(uint64_t(v));
    }
    return h.h;
}

uint64_t mips() {
    Hash h;
    Random r{2};
    std::vector<VirtualTextureMipLevel> out;
    for (int round = 0; round < 120; ++round) {
        const int side = round < 4 ? 256 : 1 + r.below(70), levels = 1 + r.below(maxTextureMipLevels(side, side));
        std::vector<uint8_t> page(size_t(side) * size_t(side) * 4);
        const int kind = r.below(4);
        for (size_t i = 0; i < page.size(); ++i) page[i] = kind == 0 && i % 4 == 3 ? 255 : kind == 1 && i % 4 == 3 && r.below(2) ? 0 : uint8_t(r.next());
        if (!buildVirtualTexturePhysicalMips(page.data(), page.size(), side, levels, r.below(2), out)) std::abort();
        h.add(uint64_t(virtualTexturePhysicalMipChainBytes(side, levels)));
        for (const auto& l : out) { h.add(uint64_t(l.width * 10000 + l.height)); h.bytes(l.rgba.data(), l.rgba.size()); }
    }
    for (int side : {0, 1, 5, 4096, 5000}) for (int levels : {0, 1, 3, 13, 14, 40}) h.add(uint64_t(virtualTexturePhysicalMipChainBytes(side, levels)));
    return h.h;
}

VirtualTextureVisibleRegion region(Random& r, int levels, int layers, double low, double high) {
    VirtualTextureVisibleRegion v;
    v.u0 = low + (high - low) * r.unit(); v.v0 = low + (high - low) * r.unit();
    v.u1 = v.u0 + r.unit() * (r.below(4) ? 0.2 : 1.5); v.v1 = v.v0 + r.unit() * (r.below(4) ? 0.2 : 1.5);
    if (r.below(12) == 0) { v.u0 = std::floor(v.u0); v.v1 = std::ceil(v.v1); }
    if (r.below(40) == 0) v.v0 = std::numeric_limits<double>::quiet_NaN();
    if (r.below(40) == 0) v.u1 = v.u0;
    v.layer = r.below(layers + (r.below(30) == 0)); v.desiredMip = r.below(levels + (r.below(30) == 0)); v.priority = r.below(5) - 1;
    return v;
}

void add(Hash& h, const std::vector<VirtualTextureVisibleRegion>& list) {
    for (const auto& v : list) {
        for (double d : {v.u0, v.v0, v.u1, v.v1}) h.add(d);
        for (int i : {v.layer, v.desiredMip, v.priority}) h.add(uint64_t(uint32_t(i)));
    }
}

uint64_t prefetch() {
    Hash h;
    Random r{3};
    for (int round = 0; round < 800; ++round) {
        VirtualTexturePrefetchConfig c;
        c.tilesX = 1 + r.below(60); c.tilesY = 1 + r.below(60); c.virtualLayers = 1 + r.below(3);
        int levels = 1;
        for (int n = std::max(c.tilesX, c.tilesY); n > 1; n = (n + 1) / 2) ++levels;
        c.mipLevels = 1 + r.below(levels);
        c.maxRegions = 1 + size_t(r.below(20)); c.maxCandidates = 1 + size_t(r.below(400)); c.maxExaminedPages = 1 + size_t(r.below(900));
        c.maxRequestsPerFrame = 1 + size_t(r.below(int(c.maxCandidates))); c.pinCoarsest = r.below(3);
        VirtualTexturePrefetchPlanner planner;
        if (!planner.initialize(c)) std::abort();
        std::vector<VirtualTextureVisibleRegion> views, flat;
        for (int i = r.below(24); i-- > 0;) views.push_back(region(r, c.mipLevels, c.virtualLayers, -0.2, 1.0));
        const int odd = 2 + r.below(9);
        for (const auto& q : planner.plan(views, [&](VirtualPageKey k) { return (k.x * 7 + k.y * 3 + k.mip) % odd == 0; })) {
            h.add(q.key); h.add(uint64_t(uint32_t(q.priority))); h.add(uint64_t(q.pin));
        }
        const auto& s = planner.stats();
        for (size_t v : {s.invalidRegions, s.uniqueCandidates, s.examinedPages, s.alreadyResident, s.deferredByBudget, s.produced, size_t(s.candidateLimitReached)}) h.add(uint64_t(v));
        views.clear();
        for (int i = r.below(12); i-- > 0;) {
            views.push_back(region(r, 5, 2, -4.0, 4.0));
            if (r.below(8)) { auto& v = views.back(); if (!(v.u1 > v.u0)) v.u1 = v.u0 + 1; if (!(v.v1 > v.v0)) { v.v0 = 0; v.v1 = 1; } }
        }
        h.add(uint64_t(normalizeWrappedVirtualTextureRegions(views, SamplerAddressMode(r.below(3)), SamplerAddressMode(r.below(3)), flat, 1 + size_t(r.below(60)))));
        add(h, flat);
        for (int i = 0; i < 20; ++i)
            h.add(virtualTextureFeedbackPageAtUV(r.unit() * 6 - 3, r.unit() * 6 - 3, r.below(8), r.below(17), c.tilesX, c.tilesY, SamplerAddressMode(r.below(3)), SamplerAddressMode(r.below(3))));
    }
    return h.h;
}

uint64_t feedback() {
    Hash h;
    Random r{4};
    for (int round = 0; round < 200; ++round) {
        VirtualTextureFeedbackConfig c;
        c.tilesX = 1 + r.below(60); c.tilesY = 1 + r.below(60); c.mipLevels = 1 + r.below(6); c.virtualLayers = 1 + r.below(4);
        c.maxUniquePages = 1 + size_t(r.below(200)); c.maxVisibleRegions = 1 + size_t(r.below(int(c.maxUniquePages)));
        VirtualTextureFeedbackDecoder d;
        if (!d.initialize(c)) std::abort();
        TextureReadbackResult image;
        image.format = PixelFormat::RGBA8; image.width = 1 + r.below(80); image.height = 1 + r.below(50);
        image.pixels.resize(size_t(image.width) * size_t(image.height) * 4);
        uint32_t id = 0;
        for (size_t i = 0; i < image.pixels.size(); i += 4) {
            if (r.below(4) == 0) {
                const int mip = r.below(c.mipLevels + 1);
                id = r.below(8) == 0 ? r.next() : encodeVirtualTextureFeedback({mip, r.below((c.tilesX >> mip) + 1), r.below((c.tilesY >> mip) + 1), r.below(c.virtualLayers)});
            }
            std::memcpy(&image.pixels[i], &id, 4);
        }
        std::vector<VirtualTextureVisibleRegion> out;
        std::string error;
        if (!d.decode(image, out, error)) std::abort();
        add(h, out);
        const auto& s = d.stats();
        for (size_t v : {s.sampledPixels, s.invalidIds, s.uniquePages, s.omittedUniquePages, s.outputRegions, s.omittedRegions}) h.add(uint64_t(v));
    }
    return h.h;
}

std::filesystem::path folder() { return std::filesystem::temp_directory_path() / ("nemi_virtual_pages_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count())); }

uint64_t archive() {
    Hash h;
    Random r{6};
    const auto root = folder();
    for (int round = 0; round < 24; ++round) {
        VirtualTextureArchivePackConfig c;
        c.gutter = r.below(4); c.pageSize = std::max(4, 2 * c.gutter + 1 + r.below(24));
        c.addressU = SamplerAddressMode(r.below(3)); c.addressV = SamplerAddressMode(r.below(3));
        VirtualTextureArchiveLayer layer;
        layer.width = 1 + r.below(70); layer.height = 1 + r.below(50);
        std::vector<uint8_t> image(size_t(layer.width) * size_t(layer.height) * 4);
        for (auto& b : image) b = uint8_t(r.next());
        layer.rgba = image;
        VirtualTextureArchiveVersion v;
        std::string error;
        if (!VirtualTexturePageArchiveWriter::pack(root, uint64_t(round), {&layer, 1}, c, v, error)) { std::puts(error.c_str()); std::abort(); }
        h.bytes(v.directory.filename().string().data(), v.directory.filename().string().size());
        for (int mip = 0; mip < v.mipLevels; ++mip) for (int y = 0; y < 64; ++y) for (int x = 0; x < 80; ++x) {
            std::ifstream f(v.directory / VirtualTextureDiskQueue::relativePath({mip, x, y, 0}), std::ios::binary);
            if (!f) break;
            const std::vector<char> page((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
            h.bytes(page.data(), page.size());
        }
    }
    std::filesystem::remove_all(root);
    return h.h;
}

// Good and spoiled archives as the reader sees them.
uint64_t manifests() {
    Hash h;
    Random r{7};
    const auto root = folder();
    const auto add = [&](const VirtualTextureArchiveVersion& v, const std::string& error) {
        h.bytes(error.data(), error.size());
        for (const uint64_t n : {v.revision, v.contentHash, uint64_t(v.width), uint64_t(v.height), uint64_t(v.baseTilesX), uint64_t(v.baseTilesY),
                                 uint64_t(v.mipLevels), uint64_t(v.virtualLayers), uint64_t(v.pageSize), uint64_t(v.gutter), uint64_t(v.addressU),
                                 uint64_t(v.addressV), uint64_t(v.pageCount), uint64_t(v.archiveBytes), uint64_t(v.directory.empty())}) h.add(n);
    };
    const char* names[] = {"schema", "format", "revision", "contentHashFNV64", "width", "height", "tilesX", "tilesY", "mipLevels", "virtualLayers",
                           "physicalPageSize", "gutter", "interiorPageSize", "pageCount", "archiveBytes", "addressU", "addressV", "sourceSha256"};
    const char* values[] = {"0", "1", "2", "-1", "1.5", "\"clamp\"", "\"mirror\"", "\"border\"", "\"00ff00ff00FF00ff\"", "null", "[]", "99999999999999999999"};
    for (int round = 0; round < 40; ++round) {
        VirtualTextureArchivePackConfig c;
        c.gutter = r.below(3); c.pageSize = 8 + r.below(16);
        c.addressU = SamplerAddressMode(r.below(3)); c.addressV = SamplerAddressMode(r.below(3));
        std::vector<VirtualTextureArchiveLayer> layers(size_t(1 + r.below(3)));
        const int w = 1 + r.below(60), height = 1 + r.below(40);
        std::vector<uint8_t> image(size_t(w) * size_t(height) * 4);
        for (auto& b : image) b = uint8_t(r.next());
        for (auto& l : layers) { l.width = w; l.height = height; l.rgba = image; }
        if (r.below(8) == 0) c.maxPages = 3;
        if (r.below(8) == 0) c.maxArchiveBytes = 4000;
        if (r.below(8) == 0) layers.back().width++;
        VirtualTextureArchiveVersion v;
        std::string error;
        const bool ok = VirtualTexturePageArchiveWriter::pack(root, uint64_t(round), layers, c, v, error);
        add(v, error);
        if (!ok) continue;
        const auto file = v.directory / "manifest.json";
        std::ifstream in(file, std::ios::binary);
        const std::string good((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        in.close();
        for (int k = 0; k < 30; ++k) {
            nemi::Json json = nemi::Json::parse(good);
            for (int n = k ? 1 + r.below(2) : 0; n > 0; --n) {
                const char* name = names[r.below(18)];
                json.set(name, nemi::Json::parse(values[r.below(12)]));
            }
            VirtualTextureArchiveVersion seen;
            const uint64_t revision = r.below(4) ? 0 : uint64_t(r.below(40));
            const size_t bytes = r.below(9) ? size_t(512) << 20 : size_t(3000), pages = r.below(9) ? 262144 : 4;
            importVirtualTextureArchiveManifest(json, v.directory, seen, error, bytes, pages, revision);
            add(seen, error);
            std::ofstream(file, std::ios::binary) << json.dump();
            loadVirtualTextureArchiveManifest(v.directory, seen, error, bytes, pages, revision);
            add(seen, error);
        }
        std::ofstream(file, std::ios::binary) << good;
        const auto page = v.directory / VirtualTextureDiskQueue::relativePath({v.mipLevels - 1, 0, 0, v.virtualLayers - 1});
        std::filesystem::resize_file(page, 5);
        VirtualTextureArchiveVersion seen;
        loadVirtualTextureArchiveManifest(v.directory, seen, error);
        add(seen, error);
        std::filesystem::remove(page);
        loadVirtualTextureArchiveManifest(v.directory, seen, error);
        add(seen, error);
        std::filesystem::remove(file);
        loadVirtualTextureArchiveManifest(v.directory, seen, error);
        add(seen, error);
    }
    std::filesystem::remove_all(root);
    return h.h;
}

uint64_t residency() {
    Hash h;
    Random r{5};
    for (int round = 0; round < 200; ++round) {
        TextureDesc d;
        d.width = 1 + r.below(64); d.height = 1 + r.below(64); d.mipLevels = 1 + r.below(maxTextureMipLevels(d.width, d.height));
        d.dimension = TextureDimension::Texture2DArray; d.arrayLayers = 1 + r.below(5);
        TextureMipResidency m;
        if (!m.initialize(d)) std::abort();
        for (int i = 0; i < 80; ++i) {
            const auto q = m.claimNext();
            h.add(uint64_t(uint32_t(q.mip)) << 32 | uint32_t(q.layer));
            if (q.valid()) m.complete(q, r.below(5) != 0);
            if (r.below(12) == 0) m.invalidate(r.below(d.mipLevels), r.below(d.arrayLayers));
            h.add(uint64_t(m.finestResidentMip()) * 4 + uint64_t(m.sampleable()) * 2 + uint64_t(m.fullyResident()));
        }
    }
    return h.h;
}

template <class F> void measure(const char* name, int times, F&& work) {
    double best = 1e18;
    for (int k = 0; k < 7; ++k) {
        const auto from = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) work(i);
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / times);
    }
    std::printf("%-28s %9.3f us\n", name, best);
}

void times() {
    Random r{9};
    VirtualTexturePageCache cache;
    VirtualTexturePageTable table;
    cache.initialize(128, 128, 8, 1, 512);
    table.initialize(128, 128, 8, 1, true);
    for (int i = 0; i < 480; ++i) {
        const int mip = r.below(8);
        const VirtualPageKey k{mip, r.below(128 >> mip), r.below(128 >> mip), 0};
        const auto a = cache.reserve(k);
        if (a.needsUpload) cache.complete(k, a, true);
    }
    int sink = 0;
    std::string error;
    measure("resolve", 100000, [&](int i) { sink += cache.resolve({i & 3, i >> 2 & 15, i >> 6 & 15, 0}).physicalSlice; });
    measure("resolve with fallback", 100000, [&](int i) { sink += cache.resolveWithCoarseFallback({0, i & 127, i >> 7 & 127, 0}).physicalSlice; });
    measure("reserve and complete", 20000, [&](int i) {
        const VirtualPageKey k{0, i & 127, i >> 7 & 127, 0};
        const auto a = cache.reserve(k);
        if (a.needsUpload) cache.complete(k, a, true);
    });
    measure("table, one page", 2000, [&](int i) {
        const VirtualPageKey k{2, i & 31, i >> 5 & 31, 0};
        const auto a = cache.reserve(k);
        if (a.needsUpload) cache.complete(k, a, true);
        sink += int(table.rebuild(cache));
    });
    VirtualTexturePageCache other = cache;
    measure("table, all", 40, [&](int i) { sink += int(table.rebuild(i & 1 ? cache : other)); });
    std::vector<uint8_t> page(128 * 128 * 4);
    for (auto& b : page) b = uint8_t(r.next());
    std::vector<VirtualTextureMipLevel> out;
    measure("mips of a page, sRGB", 60, [&](int) { sink += buildVirtualTexturePhysicalMips(page.data(), page.size(), 128, 8, true, out); });
    measure("mips of a page, linear", 60, [&](int) { sink += buildVirtualTexturePhysicalMips(page.data(), page.size(), 128, 8, false, out); });
    std::vector<uint8_t> picture(1024 * 1024 * 4, 7);
    VirtualTextureArchiveLayer layer{1024, 1024, picture};
    VirtualTextureArchiveVersion version;
    const auto root = folder();
    measure("archive of 1024x1024", 1, [&](int) { VirtualTexturePageArchiveWriter::pack(root, uint64_t(sink++), {&layer, 1}, {}, version, error); });
    std::filesystem::remove_all(root);
    VirtualTexturePrefetchConfig c;
    c.tilesX = c.tilesY = 128; c.mipLevels = 8;
    VirtualTexturePrefetchPlanner planner;
    planner.initialize(c);
    std::vector<VirtualTextureVisibleRegion> views;
    for (int i = 0; i < 64; ++i) views.push_back(region(r, 8, 1, 0.0, 0.8));
    measure("plan of 64 regions", 20, [&](int) { sink += int(planner.plan(views, [](VirtualPageKey k) { return (k.x ^ k.y) & 1; }).size()); });
    VirtualTextureFeedbackConfig f;
    f.tilesX = f.tilesY = 128; f.mipLevels = 8;
    VirtualTextureFeedbackDecoder d;
    d.initialize(f);
    TextureReadbackResult image;
    image.format = PixelFormat::RGBA8; image.width = 320; image.height = 180;
    image.pixels.resize(320 * 180 * 4);
    for (int y = 0; y < 180; ++y) for (int x = 0; x < 320; ++x) {
        const uint32_t id = encodeVirtualTextureFeedback({y / 60, x / 9, y / 7, 0});
        std::memcpy(&image.pixels[size_t(y * 320 + x) * 4], &id, 4);
    }
    std::vector<VirtualTextureVisibleRegion> seen;
    measure("decode 320x180", 20, [&](int) { sink += d.decode(image, seen, error); });
    std::printf("(%d)\n", sink & 1);
}

} // namespace

int main(int argc, char** argv) {
    if (argc > 1 && !std::strcmp(argv[1], "times")) { times(); return 0; }
    const struct { const char* name; uint64_t is, was; } results[] = {
        {"pages", pages(), 0x930e9c4e36e5bcf3}, {"mips", mips(), 0xe10514e3e919a6ee}, {"prefetch", prefetch(), BY_ORDER(0xd793e2929101c92f, 0xdf7ac760d692b249)},
        {"feedback", feedback(), 0x9acc467c2c25245a}, {"residency", residency(), BY_ORDER(0x23ed436d817bd40e, 0x5119d7253df7c05e)}, {"archive", archive(), 0xed26f01e5efe5664},
        {"manifests", manifests(), 0xdf36b4e8937e314f}};
    int bad = 0;
    for (const auto& r : results) {
        if (r.is == r.was) continue;
        ++bad;
        std::printf("%s: %016llx, not %016llx\n", r.name, (unsigned long long)r.is, (unsigned long long)r.was);
    }
    if (!bad) std::puts("virtual pages ok");
    return bad ? 1 : 0;
}

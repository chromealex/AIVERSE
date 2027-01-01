// The ground and the forests near the horizon (engine/render/TerraWeaveHorizonModel.h, TerraWeaveHorizonClip.h).
// The recorded results are those of the C++ before.
#include "engine/render/TerraWeaveHorizonModel.h"
#include "engine/render/TerraWeaveHorizonVertexPatch.h"
#include "engine/render/TerraWeaveHorizonWindCompression.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <string>
using namespace nemi;
using namespace nemi::render;
using namespace nemi::terraweave;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}

static uint32_t hash = 2166136261u;
static FILE* dump;
static void add(float v) {
    if (dump) std::fprintf(dump, "%.9g\n", double(v));
    uint32_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 4);
    for (int i = 0; i < 4; ++i) hash = (hash ^ ((bits >> (8 * i)) & 255u)) * 16777619u;
}
static void add(int v) { add(float(v)); }
static void add(const std::string& s) {
    for (char c : s) add(int(c));
}
static uint32_t taken(const char* what) {
    if (dump) std::fprintf(dump, "# %s\n", what);
    const uint32_t out = hash;
    hash = 2166136261u;
    return out;
}
static int failed = 0, refused = 0, done = 0;
static void expect(const char* what, uint32_t is, uint32_t want) {
    if (is != want) std::printf("FAIL %s: %08x, want %08x\n", what, is, want), failed = 1;
}
template <class F> static void run(F&& f) {
    try {
        f();
        ++done;
    } catch (const std::exception& e) {
        ++refused;
        add(std::string(e.what()));
    }
}
struct Device : gfx::Device {
    gfx::DeviceInfo inf{};
    std::string err;
    uint32_t serial= 1;
    int accepts= 1000; // shared writes until it refuses
    const gfx::DeviceInfo& info() const override{ return inf; }
    const std::string& lastError() const override{ return err; }
    gfx::BufferHandle createBuffer( const gfx::BufferDesc&) override{ return { serial++}; }
    void updateBuffer( gfx::BufferHandle, const void* d, size_t n, size_t o) override{
        add( int( n)), add( int( o));
        for( size_t i= 0; i<n; i+= 4)add( int( static_cast<const uint8_t*>( d)[i]));
    }
    bool updateSharedBufferChecked( gfx::BufferHandle h, const void* d,
                                   size_t n, size_t o) override {
        if( accepts--<= 0)return false;
        updateBuffer( h, d, n, o);
        return true;
    }
    void destroyBuffer( gfx::BufferHandle) override{}
    gfx::TextureHandle createTexture( const gfx::TextureDesc&) override{ return { serial++}; }
    void updateTexture( gfx::TextureHandle, int x, int y, int w, int h, const void* d, int row) override{
        add( x), add( y), add( w), add( h), add( row), add( int( *static_cast<const uint8_t*>( d)));
    }
    void destroyTexture( gfx::TextureHandle) override{}
    gfx::ShaderHandle createShader( const gfx::ShaderDesc&) override{ return { serial++}; }
    void destroyShader( gfx::ShaderHandle) override{}
    gfx::PipelineHandle createPipeline( const gfx::PipelineDesc&) override{ return { serial++}; }
    void destroyPipeline( gfx::PipelineHandle) override{}
    void beginFrame( int, int) override{}
    void endFrame() override{}
    void beginPass( const gfx::PassDesc&) override{}
    void endPass() override{}
    void setViewport( const gfx::Rect&) override{}
    void setScissor( const gfx::Rect&) override{}
    void setPipeline( gfx::PipelineHandle) override{}
    void setVertexBuffer( gfx::BufferHandle, size_t) override{}
    void setIndexBuffer( gfx::BufferHandle, size_t) override{}
    void setTexture( int, gfx::TextureHandle) override{}
    void setUniforms( int, const void*, size_t) override{}
    void draw( uint32_t, uint32_t) override{}
    void drawIndexed( uint32_t, uint32_t, int32_t, uint32_t) override{}
};
struct Quiet : Device {
    bool updateSharedBufferChecked(gfx::BufferHandle, const void*, size_t, size_t) override { return true; }
};

template <class F> static void timed(const char* what, int times, F&& f) {
    double best = 1e30;
    for (int r = 0; r < 15; ++r) {
        const auto from = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / times);
    }
    std::printf("%-24s %10.3f us\n", what, best);
}

static int64_t ground(int64_t x, int64_t z, int rough) { return int64_t(std::floor(2000 * std::sin(double(x) * 1e-4) + 1500 * std::cos(double(z) * 7e-5) + rough * std::sin(double(x + z) * 3e-3))); }

// A far ground of n x n squares with pieces of near ground on it, that touch, overlap its edges or lie in one square.
static HorizonBake bake(uint32_t n, uint32_t boxes, bool atOrigin, int rough) {
    HorizonBake b;
    const int64_t far = atOrigin ? 0 : 900000000;
    b.originXcm = far + int(below(100000)), b.originZcm = -far - int(below(100000));
    b.sideCm = int32_t(n * (400 + below(30000)));
    b.terrainResolution = n;
    b.cameraXcm = b.originXcm + b.sideCm / 2 + int(below(5000)), b.cameraZcm = b.originZcm + b.sideCm / 2 - int(below(5000));
    b.terrainBeginCm = int32_t(below(uint32_t(b.sideCm / 2 + 1)));
    b.atlasWidth = b.atlasHeight = 16u << below(3);
    b.atlasRgba.assign(size_t(b.atlasWidth) * b.atlasWidth * 4, 7);
    b.terrainSkirtDepthCm = below(3) ? int32_t(below(3000)) : 0;
    b.innerTerrainLipCm = below(3) ? int32_t(below(200)) : 0;
    b.maxNearClipTriangles = below(8) ? 4096 : below(60);
    b.maxNearWeldSlopePermille = below(3) ? 2500 : below(2) ? 100000 : 0;
    b.nearSeamNormalBlendPercent = below(5) ? 65 : below(101);
    const int64_t step = b.sideCm / int32_t(n);
    for (uint32_t z = 0; z <= n; ++z)
        for (uint32_t x = 0; x <= n; ++x) {
            HorizonTerrainVertex v;
            v.xCm = b.originXcm + int64_t(x) * step, v.zCm = b.originZcm + int64_t(z) * step;
            v.heightCm = int32_t(ground(v.xCm, v.zCm, rough));
            v.colorRgba = 0xff000000u | below(0x1000000);
            v.slopeXPermille = int(below(2001)) - 1000;
            v.slopeZPermille = int(below(2001)) - 1000;
            b.terrainVertices.push_back(v);
        }
    if (below(3)) {
        b.nearOwnedQuads.resize(size_t(n) * n);
        const uint32_t part = 1 + below(9);
        for (auto& q : b.nearOwnedQuads) q = below(10) >= part;
    }
    const int64_t tile = 100 + int(below(uint32_t(step) * 3));
    for (uint32_t i = 0; i < boxes; ++i) {
        RectCm r;
        r.minX = b.originXcm + int64_t(below(uint32_t(b.sideCm / tile + 2))) * tile - tile / 2;
        r.minZ = b.originZcm + int64_t(below(uint32_t(b.sideCm / tile + 2))) * tile - tile / 2;
        r.maxX = r.minX + tile, r.maxZ = r.minZ + tile;
        bool free = true;
        for (const RectCm& o : b.nearClipRects) free = free && !(o.minX == r.minX && o.minZ == r.minZ);
        if (free) b.nearClipRects.push_back(r);
    }
    for (uint32_t i = 0, count = below(20); i < count; ++i) {
        HorizonCluster c;
        c.centerXcm = b.originXcm + int(below(uint32_t(b.sideCm))), c.centerZcm = b.originZcm + int(below(uint32_t(b.sideCm)));
        c.tileSizeCm = int32_t(1000 + below(50000));
        c.bottomCm = int(below(4000)) - 2000, c.topCm = c.bottomCm + int(below(3000));
        c.atlasX = below(8), c.atlasY = below(8), c.atlasSideX = below(8), c.atlasSideY = below(8), c.atlasSize = 1 + below(8);
        b.clusters.push_back(c);
    }
    return b;
}

static void add(const HorizonBake& b) {
    add(int(b.continuousNearNormalSamples)), add(int(b.localFallbackNearNormalSamples)), add(int(b.nearNormalProvenanceAvailable)), add(int(b.nearWeldSlopeFallback));
    add(int(b.nearSeamSamples.size()));
    for (const auto& s : b.nearSeamSamples) {
        add(int((s.xQ16cm - b.originXcm * 65536) >> 8)), add(int((s.zQ16cm - b.originZcm * 65536) >> 8)), add(int(s.xQ16cm & 65535)), add(int(s.zQ16cm & 65535));
        add(s.nearHeightCm), add(s.nearSlopeXPermille), add(s.nearSlopeZPermille), add(int(s.nearNormalValid));
    }
}

static size_t cuts, sewn, steep, budget, matched;
static void add(const HorizonBake& b, bool casters) {
    HorizonModelBuildStats s;
    const auto m = makeHorizonModel(b, &s, casters);
    cuts += s.clippedTriangles, sewn += s.weldedVertices, steep += s.nearWeldSlopeFallback, budget += s.clipBudgetFallback, matched += s.matchedAuthoredNearNormals;
    for (const size_t v : {s.clippedQuads, s.clippedTriangles, size_t(s.clipBudgetFallback), s.weldedVertices, size_t(s.maxWeldHeightDeltaCm), s.smoothedNearNormals,
                           s.matchedAuthoredNearNormals, size_t(s.nearWeldSlopeFallback)})
        add(int(v));
    add(int(m != nullptr));
    if (!m) return;
    add(int(m->vertices.size())), add(int(m->indices.size())), add(int(m->meshes[0].primitives.size()));
    for (const auto& v : m->vertices) {
        for (const float f : {v.pos.x, v.pos.y, v.pos.z, v.nrm.x, v.nrm.y, v.nrm.z, v.uv.x, v.uv.y, v.tangent.x, v.tangent.w}) add(f);
        add(int(v.color & 0xffffu)), add(int(v.color >> 16u));
    }
    for (const uint32_t i : m->indices) add(int(i));
    for (const auto& p : m->meshes[0].primitives) add(p.material), add(int(p.firstVertex)), add(int(p.vertexCount)), add(int(p.firstIndex)), add(int(p.indexCount));
}

static HorizonSurfaceSources sources(uint32_t kind, int rough) {
    HorizonSurfaceSources s;
    if (kind % 5 == 4)
        s.nearGroundHeightAtCm = [=](int64_t x, int64_t z) { return std::optional<int32_t>(int32_t(ground(x, z, rough) + 7)); };
    else
        s.nearGroundHeightAtQ16Cm = [=](int64_t x, int64_t z) -> std::optional<int32_t> {
            if (kind == 11 && (((x >> 16) + (z >> 16)) & 1023) == 0) return std::nullopt;
            return int32_t(ground(x >> 16, z >> 16, rough) + int((x >> 20) & 31));
        };
    if (kind % 3 == 1)
        s.nearGroundContinuousSlopeAtQ16Cm = [](int64_t x, int64_t z) -> std::optional<std::pair<int32_t, int32_t>> {
            if ((x >> 24) & 1) return std::nullopt;
            return std::pair<int32_t, int32_t>{int32_t((x >> 16) & 1023) - 500, int32_t((z >> 16) & 1023) - 500};
        };
    return s;
}

static void grounds() {
    for (int i = 0; i < 400; ++i) {
        const int rough = below(4) ? int(below(60)) : int(below(4000));
        const uint32_t n = 1 + below(i % 40 ? 14 : 60), boxes = below(3) ? below(12) : below(60);
        HorizonBake b = bake(n, boxes, below(2) != 0, rough);
        const HorizonSurfaceSources s = sources(below(12), rough);
        populateHorizonNearSeamSamples(b, below(9) ? &s : nullptr);
        add(b);
        run([&] { add(b, below(2) != 0); });
        if (b.nearSeamSamples.size() > 3) { // a seam from a file: out of order, with a place twice
            std::swap(b.nearSeamSamples[0], b.nearSeamSamples[2]);
            b.nearSeamSamples.push_back(b.nearSeamSamples[1]);
            b.nearSeamSamples.back().nearHeightCm += 5;
            b.nearSeamSamples[1].nearNormalValid = false;
            run([&] { add(b, false); });
        }
    }
    expect("grounds", taken("grounds"), 0x49bc091cu);
}

static void refusals() {
    const auto spoiled = [](auto change) {
        HorizonBake b = bake(5, 4, true, 20);
        change(b);
        const HorizonSurfaceSources s = sources(1, 20);
        populateHorizonNearSeamSamples(b, &s);
        add(b);
        run([&] { add(b, false); });
    };
    spoiled([](HorizonBake& b) { b.atlasWidth = 0; });
    spoiled([](HorizonBake& b) { b.atlasRgba.pop_back(); });
    spoiled([](HorizonBake& b) { b.terrainVertices.pop_back(); });
    spoiled([](HorizonBake& b) { b.nearOwnedQuads.assign(3, 0); });
    spoiled([](HorizonBake& b) { b.terrainVertices.clear(); });
    spoiled([](HorizonBake& b) { b.terrainVertices.clear(), b.clusters.clear(); });
    spoiled([](HorizonBake& b) { b.clusters.clear(); });
    spoiled([](HorizonBake& b) { b.nearClipRects.assign(1100, b.nearClipRects[0]); });
    spoiled([](HorizonBake& b) { b.nearClipRects.assign(1, {b.originXcm - 9, b.originZcm - 9, b.originXcm + b.sideCm + 9, b.originZcm + b.sideCm + 9}); });
    expect("refusals", taken("refusals"), 0x9aabdc61u);
}


// The same land after a change of a few heights, colours, pixels or of anything else.
static HorizonBake changed(HorizonBake b) {
    const auto spots = [&](size_t count) { return count ? size_t(below(uint32_t(count))) : 0; };
    for (uint32_t i = 0, n = below(3) ? below(6) : below(60); i < n; ++i) {
        HorizonTerrainVertex& v = b.terrainVertices[spots(b.terrainVertices.size())];
        if (below(2)) v.heightCm -= int(below(9));
        else v.colorRgba ^= below(4);
    }
    for (uint32_t i = 0, n = below(4); i < n; ++i) {
        const size_t at = spots(b.atlasRgba.size());
        for (size_t k = 0; k < 1 + below(300) && at + k < b.atlasRgba.size(); ++k) b.atlasRgba[at + k] ^= 1;
    }
    switch (below(30)) {
    case 0: b.originXcm += 1; break;
    case 1: b.nearOwnedQuads.assign(b.nearOwnedQuads.size(), 1); break;
    case 2: if (!b.clusters.empty()) b.clusters[spots(b.clusters.size())].topCm += 1; break;
    case 3: if (!b.clusters.empty()) b.clusters[spots(b.clusters.size())].coverage ^= 1; break;
    case 4: if (!b.nearClipRects.empty()) b.nearClipRects[spots(b.nearClipRects.size())].maxZ += 1; break;
    case 5: if (!b.nearSeamSamples.empty()) b.nearSeamSamples[spots(b.nearSeamSamples.size())].nearSlopeZPermille += 1; break;
    case 6: b.maxNearWeldSlopePermille += 1; break;
    case 7: b.terrainVertices[spots(b.terrainVertices.size())].slopeXPermille += 1; break;
    case 8: b.nearSeamNormalBlendPercent += 1; break;
    default: break;
    }
    return b;
}

static size_t pictures, verticesSent, windsSent, full, refusedWrites;
static void updates() {
    for (int i = 0; i < 500; ++i) {
        const int rough = int(below(200));
        const uint32_t n = 1 + below(12), boxes = below(3) ? 0 : below(9);
        const bool atOrigin = below(2) != 0;
        HorizonBake a = bake(n, boxes, atOrigin, rough);
        const HorizonSurfaceSources s = sources(1, rough);
        populateHorizonNearSeamSamples(a, &s);
        const HorizonBake b = changed(a);
        add(int(horizonCanReuseHorizonLayout(a, b))), add(int(horizonCanReuseModelGeometry(a, b)));
        const uint32_t tile = below(9) ? 1u << below(4) : below(20), percent = below(9) ? 100 : below(110), parts = 1 + below(9), runs = 1 + below(30), share = 1 + below(100);
        const bool anyGround = below(3) != 0;
        const auto picture = planHorizonAtlasUpload(a, b, tile, parts, percent, anyGround);
        add(int(picture.has_value()));
        auto old = makeHorizonModel(a), now = makeHorizonModel(b);
        if (!old || !now) continue;
        Device device;
        old->vb = {1}, old->ib = {2}, old->images[0].tex = {3};
        if (picture) {
            for (const auto& r : picture->regions) add(int(r.x)), add(int(r.y)), add(int(r.width)), add(int(r.height));
            add(int(picture->updatedBytes)), add(int(picture->changedTiles));
            add(int(applyHorizonAtlasUpload(device, *old, b, *picture)));
            pictures += picture->regions.size();
        }
        old->boundsMin = old->boundsMin - float3{1, 1, 1}, old->boundsMax = old->boundsMax + float3{1, 1, 1};
        for (auto& p : old->meshes[0].primitives) p.boundsMin = p.boundsMin - float3{1, 1, 1}, p.boundsMax = p.boundsMax + float3{1, 1, 1};
        old->meshes[0].boundsMin = old->boundsMin, old->meshes[0].boundsMax = old->boundsMax;
        const auto ground = planHorizonVertexUpload(a, b, *old, old->vertices, old->indices, *now, runs, share);
        add(int(ground.has_value()));
        if (ground) {
            for (const auto& r : ground->ranges) add(int(r.firstVertex)), add(int(r.vertexCount));
            add(int(ground->changedVertices)), add(int(ground->updatedBytes));
            add(int(applyHorizonVertexUpload(device, *old, *now, *ground)));
            verticesSent += ground->changedVertices;
        }
        HorizonForestWindOverlay overlay = captureHorizonForestWindOverlay(a, *old);
        add(int(overlay.vertices.size())), add(int(overlay.firstVertex)), add(int(overlay.centersCm.size()));
        ForestWindField field;
        field.originXcm = a.originXcm - 1000, field.originZcm = a.originZcm - 1000;
        field.columns = field.rows = 4, field.spacingCm = uint32_t(a.sideCm / 4 + 1);
        for (int k = 0; k < 16; ++k) {
            ForestWindSample w;
            w.xCmPerSec = int(below(10001)) - 5000, w.zCmPerSec = int(below(10001)) - 5000, w.gustPermille = below(1001);
            field.samples.push_back(w);
        }
        const bool mirror = below(2) != 0;
        for (uint64_t step = 1; step < 5; ++step) {
            HorizonWindUploadPolicy policy;
            policy.maxSparseRanges = 1 + below(8), policy.fullFallbackPercent = 1 + below(100);
            device.accepts = below(3) ? 1000 : int(below(3));
            if (step > 2) field.samples[below(16)].gustPermille = below(1001);
            const auto r = applyHorizonForestWindOverlay(device, *old, overlay, step == 1 ? nullptr : &field, {}, step, below(5) ? 1u << 21 : 900, policy, mirror);
            add(int(r.ready)), add(int(r.uploaded)), add(int(r.bytes)), add(int(r.ranges)), add(int(r.changedClusters)), add(int(r.fullRangeFallback));
            add(int(overlay.appliedRevision)), add(int(horizonRetainedWindMirrorMatches(*old, overlay)));
            windsSent += r.ranges, full += r.fullRangeFallback, refusedWrites += !r.ready;
        }
        const auto kept = overlay.vertices;
        add(int(compressHorizonForestWindOverlay(overlay))), add(int(overlay.packedVertices.size()));
        for (const uint8_t byte : overlay.packedVertices) add(int(byte));
        const bool spoiled = !overlay.packedVertices.empty() && below(4) == 0;
        if (spoiled) overlay.packedVertices[below(uint32_t(overlay.packedVertices.size()))] ^= 0x81;
        run([&] { add(int(restoreHorizonForestWindOverlay(overlay))); });
        if (!spoiled && (overlay.vertices.size() != kept.size() || (!kept.empty() && std::memcmp(overlay.vertices.data(), kept.data(), kept.size() * sizeof(ModelVertex)) != 0)))
            std::printf("FAIL packed vertices came back other\n"), failed = 1;
    }
    for (int i = 0; i < 2000; ++i) {
        const int64_t x = (int64_t(below(2000001)) - 1000000) * 1000, z = (int64_t(below(2000001)) - 1000000) * 1000;
        const uint32_t colour = horizonSpatialWindVertexColor(x, z, i, i % 2 != 0);
        add(int(colour & 0xffffu)), add(int(colour >> 16u));
    }
    expect("updates", taken("updates"), 0x7ea30680u);
}

int main() {
    if (const char* to = std::getenv("NEMI_DUMP")) dump = std::fopen(to, "w");
    grounds();
    refusals();
    updates();
    std::printf("horizon: %d done, %d refused, %zu pieces, %zu corners sewn, %zu lit as the near ground, %zu too steep, %zu too many\n", done, refused, cuts, sewn, matched, steep, budget);
    std::printf("horizon updates: %zu parts of pictures, %zu vertices, %zu runs of winds, %zu whole, %zu not sent\n", pictures, verticesSent, windsSent, full, refusedWrites);
    if (std::getenv("NEMI_TIME")) {
        state = 5;
        HorizonBake b = bake(48, 0, false, 40);
        b.maxNearClipTriangles = 2048, b.maxNearWeldSlopePermille = 0, b.nearSeamNormalBlendPercent = 65, b.terrainSkirtDepthCm = 1200, b.innerTerrainLipCm = 40;
        b.nearOwnedQuads.assign(48 * 48, 0);
        const int64_t tile = b.sideCm / 48 * 7 / 10;
        for (int i = 0; i < 64; ++i) b.nearClipRects.push_back({b.originXcm + (20 + i % 8) * tile, b.originZcm + (20 + i / 8) * tile, b.originXcm + (21 + i % 8) * tile, b.originZcm + (21 + i / 8) * tile});
        while (b.clusters.size() < 800) b.clusters.push_back({b.originXcm + int64_t(b.clusters.size()) * 1000, b.originZcm, 12800, 0, 1800, 0, 0, 0, 0, 16, 9});
        const HorizonSurfaceSources s = sources(0, 40);
        size_t kept = 0;
        timed("cut", 1, [&] { kept += planHorizonNearGroundClipping(b)->triangles.size(); });
        timed("seam", 1, [&] { populateHorizonNearSeamSamples(b, &s), kept += b.nearSeamSamples.size(); });
        timed("model", 1, [&] { kept += makeHorizonModel(b)->vertices.size(); });
        const auto was = makeHorizonModel(b), now = makeHorizonModel(b);
        was->vb = {1}, was->ib = {2};
        b.atlasRgba.assign(size_t(2048) * 2048 * 4, 9), b.atlasWidth = b.atlasHeight = 2048;
        HorizonBake other = b;
        other.atlasRgba[5000000] = 1;
        timed("picture that changed", 1, [&] { kept += planHorizonAtlasUpload(b, other, 64)->updatedBytes; });
        now->vertices[70].pos.y += 0.001f;
        timed("ground that changed", 1, [&] { kept += planHorizonVertexUpload(b, other, *was, was->vertices, was->indices, *now)->updatedBytes; });
        HorizonForestWindOverlay overlay = captureHorizonForestWindOverlay(b, *was);
        ForestWindField field;
        field.columns = field.rows = 2, field.spacingCm = 2000000000, field.originXcm = b.originXcm - 1000, field.originZcm = b.originZcm - 1000, field.samples.resize(4);
        Quiet quiet;
        uint64_t step = 0;
        timed("winds by place", 1, [&] { kept += applyHorizonForestWindOverlay(quiet, *was, overlay, nullptr, {}, ++step, 1u << 21).bytes; });
        timed("winds of a field", 1, [&] { kept += applyHorizonForestWindOverlay(quiet, *was, overlay, &field, {}, ++step, 1u << 21).bytes; });
        timed("pack", 1, [&] { auto o = overlay; kept += compressHorizonForestWindOverlay(o); });
        compressHorizonForestWindOverlay(overlay);
        timed("unpack", 1, [&] { auto o = overlay; kept += restoreHorizonForestWindOverlay(o); });
        std::printf("%zu pieces, %zu places, %zu\n", planHorizonNearGroundClipping(b)->triangles.size(), b.nearSeamSamples.size(), kept & 1);
    }
    return failed;
}

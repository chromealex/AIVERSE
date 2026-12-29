#include "engine/render/LumaMixedCasterRoster.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/TextureCodec.h"
#include "engine/render/GeometryClipmapMaskedCoverage.h"
#if __has_include("engine/fledge/x_cast_game.fdg")
#define NEW 1
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#endif
#include "trace_device.h"
#include <random>
using namespace nemi;
using namespace nemi::render;
using RMat = nemi::render::mat4;
static std::mt19937 r;
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
static bool one(uint32_t n) { return below(n) == 0; }
static float real(double a, double b) { return float(a + (b - a) * (double(r() >> 8) / 16777216.)); }
static int calm = 1;
static bool quiet = false;
static int style = 0;   // 0: nothing is looked up, 1: holes, 2: fine too   // only draws that lists take
constexpr int GRAINS_KIND = -2, RELIEF_KIND = -3, PICTURE_KIND = 0;
static bool bad(uint32_t n) { return one(n * uint32_t(calm)); }   // something wrong
struct Card : TraceDevice {
    uint64_t frame = 1;
    bool alive = true;
    int slots = 16;
    uint64_t frameSerial() const override { return frame; }
    bool gpuHealthy() const override { return alive; }
    bool supportsStorageUniformCompute(uint32_t) const override { return true; }
    bool supportsStorageBufferCopy() const override { return true; }
    bool supportsComputeGeometryRead() const override { return true; }
    bool computeGeometryReadable(gfx::BufferHandle) const override { return true; }
    bool computeVertexStreamReadable(gfx::BufferHandle) const override { return true; }
    bool computeIndexStreamReadable(gfx::BufferHandle) const override { return true; }
    int maxFragmentTextureSlots() const override { return slots; }
};
struct Script {
    std::vector<double> v;
    template<class T> T operator()(T x) { v.push_back(double(x)); return x; }
    void f2(float2 a) { (*this)(a.x), (*this)(a.y); }
    void f3(float3 a) { (*this)(a.x), (*this)(a.y), (*this)(a.z); }
    void f4(float4 a) { (*this)(a.x), (*this)(a.y), (*this)(a.z), (*this)(a.w); }
    void m(const RMat& a) { for (float x : a.m) (*this)(x); }
    template<class T> void list(const std::vector<T>& a) { (*this)(a.size()); for (const auto& x : a) (*this)(x); }
};
static Script w;
struct Thing {
    Model m;
    std::vector<std::shared_ptr<std::vector<uint8_t>>> pixels;
    std::vector<double> numbers;
};
struct DrawBox {
    ModelDraw d;
    std::vector<RMat> places;
    std::vector<Material> looks;
    std::vector<int> node_looks;
    std::vector<NodePose> pose;
    std::vector<uint8_t> materials, nodes;
};
static uint64_t last = 100;
static std::shared_ptr<graph::Program> strange = std::make_shared<graph::Program>();
static std::shared_ptr<const graph::Program> program(int k) {
    switch (k) { case 1: return terraweave::canopyWindGraph(); case 2: return terraweave::horizonSpatialWindGraph(); case 3: return terraweave::horizonExactFieldWindGraph(); case 4: return wind::windRigGraph(); case 5: return strange; }
    return {};
}
static float3 turn3(float a, float b, float c) { return {a, b, c}; }
static RMat place(bool plain) {
    RMat m = RMat::identity();
    const float a = real(-3, 3), c = std::cos(a), s = std::sin(a);
    if (!plain || one(2)) m.m[0] = c, m.m[2] = s, m.m[8] = -s, m.m[10] = c;
    if (!plain && one(2)) { const float k = real(.3, 2); for (int i : {0, 1, 2, 4, 5, 6, 8, 9, 10}) m.m[i] *= k; }
    if (!plain && one(4)) m.m[4] = real(-1, 1);
    if (!plain && one(8)) m.m[5] = -m.m[5];
    m.m[12] = real(-20, 20), m.m[13] = real(-5, 5), m.m[14] = real(-20, 20);
    if (bad(80)) m.m[12] = 3e7f;
    if (bad(150)) m.m[13] = 1e30f;
    return m;
}
enum { HARD, SOFT, NEAR, NORMAL, HEIGHT, PARTS, MASKS, KINDS };
static int side(int k) { return k == NORMAL || k == HEIGHT ? 8 : k == PARTS || k == MASKS ? wind::kTextureWidth : 6; }
static void picture(Card& d, Thing& t, int k) {
    Image im;
    im.width = w(side(k)), im.height = w(k == PARTS || k == MASKS ? 2 : k == SOFT ? 5 : side(k));
    auto px = std::make_shared<std::vector<uint8_t>>(size_t(im.width * im.height * 4));
    const uint32_t solid = below(3);
    for (size_t i = 0; i < px->size(); ++i) (*px)[i] = uint8_t(r());
    if (k <= NEAR) for (size_t i = 3; i < px->size(); i += 4) (*px)[i] = below(3) < solid ? 255 : one(2) ? 0 : (*px)[i];
    if (k == PARTS) {
        const uint32_t n = 6;
        auto& b = *px;
        b[0] = uint8_t(n), b[1] = 0, b[2] = uint8_t(below(40)), b[3] = 1;
        for (uint32_t i = 0; i < n; ++i) {
            const size_t at = (1 + i * 4) * 4;
            const uint32_t up = i && !one(3) ? below(i) : wind::kNoNode;
            b[at + 10] = uint8_t(up), b[at + 11] = uint8_t(up >> 8), b[at + 12] = uint8_t(below(2));
            if (bad(200)) b[at + 10] = 5, b[at + 11] = 0;
        }
        if (bad(60)) b[3] = 2;
        if (bad(60)) b[0] = 0;
    }
    if (bad(60)) px->resize(px->size() - 4);
    const bool gone = bad(40);
    im.sourcePixelGeneration = px;
    if (gone) w(0); else w.list(*px);
    w(++last), t.numbers.push_back(double(last));
    t.pixels.push_back(gone ? nullptr : px);
    im.tex = {w(uint32_t(++d.made))};
    gfx::TextureInfo about;
    about.width = im.width + bad(60), about.height = im.height, about.format = bad(60) ? gfx::PixelFormat::R8 : gfx::PixelFormat::RGBA8;
    d.textures[d.made] = about;
    im.proceduralGraphRetired = w(bad(60));
    const bool mask = k == HARD || k == NEAR || k == PARTS || k == MASKS;
    im.repeat = w((k == SOFT || k == NEAR ? one(2) : k == NORMAL || k == HEIGHT) != bad(60)), im.nearest = w(mask != bad(60));
    im.borrowedTexture = w(bad(20));
    if (w(bad(3))) im.textureLease = std::make_shared<int>(1);
    if (w(bad(60))) im.compressed = std::make_shared<CompressedImage>();
    im.gpuCompressed = w(bad(60)), im.gpuNormalXY = w(bad(80)), im.importedLinearRadiance = w(bad(60)), im.virtualFallbackMaxDimension = w(bad(60) ? 4 : 0);
    if (w(bad(60))) im.virtualAlphaMask = {77};
    im.alphaCoverageMipmaps = w((k == SOFT) != bad(60)), im.alphaCoverageThreshold = uint8_t(w(bad(60) ? 3 : 0));
    if (w(k == HEIGHT ? !bad(20) : bad(9))) {
        auto g = std::make_shared<UploadedMacroHeightGeneration>();
        g->device = &d, g->texture = {w(im.tex.id + bad(60))}, g->width = uint32_t(w(im.width)), g->height = uint32_t(w(im.height + bad(60))), g->repeat = w(im.repeat != bad(60)), g->nearest = w(im.nearest != bad(60));
        g->channels.resize(size_t(im.width * im.height));
        const uint32_t flat = below(2);
        for (auto& x : g->channels) x = flat ? 128 : uint8_t(100 + below(56));
        w.list(g->channels);
        im.uploadedMacroHeightVisibility = g;
    }
    if (w(k == SOFT || k == NEAR ? !bad(20) : bad(5))) {
        auto g = std::make_shared<UploadedModelAlphaGeneration>();
        w(++last);
        g->texture = {w(im.tex.id + bad(60))};
        g->image.filter = GiCpuAlphaFilter(w((k == SOFT ? 2 : 0) + bad(60)));
        g->image.repeatU = w(im.repeat != bad(60)), g->image.repeatV = w(im.repeat);
        int n = k == SOFT ? 3 : 1;
        n = w(bad(60) ? 0 : n);
        int x = im.width, y = im.height;
        for (int i = 0; i < n; ++i) {
            GiCpuAlphaLevel l;
            l.width = uint32_t(w(x)), l.height = uint32_t(w(y));
            l.alpha.resize(size_t(x * y));
            for (auto& a : l.alpha) a = uint8_t(r());
            w.list(l.alpha);
            g->image.levels.push_back(l), x = std::max(1, x / 2), y = std::max(1, y / 2);
        }
        im.uploadedAlphaVisibility = g;
    }
    t.m.images.push_back(im);
}
static Material look(int style) {
    Material m;
    const bool cut = style >= 1 && style <= 3, fine = style == 4 || style == 5, blows = style == 6 || style == 7;
    m.shading = ShadingModel(w(bad(40) ? int(below(6)) : one(6) && !fine));
    int graph = blows ? 1 + int(below(4)) : 0;
    if (bad(60)) graph = 1 + int(below(5));
    m.shaderGraph = program(w(graph));
    std::vector<int> pics{PARTS, MASKS, -1, -1};
    if (bad(40)) pics[below(2)] = int(below(9)) - 1;
    for (int i = 0; i < 4; ++i) m.graphTextures[i] = pics[size_t(i)];
    w.list(pics);
    m.baseColor.w = w(cut && one(2) ? real(.5, 1.05) : bad(40) ? .5f : 1.f);
    m.normalScale = w(one(5) ? real(0, 2) : 1.f);
    m.alpha = AlphaMode(w(bad(60) ? int(below(5)) : cut || (blows && one(4))));
    m.alphaCutoff = w(bad(30) ? real(-.1, 1.2) : real(.2, .8));
    m.doubleSided = w(cut ? one(2) : bad(30)), m.vertexOcclusion = w(one(3)), m.vertexColors = w(cut && quiet ? one(9) : !one(3)), m.castShadow = w(!one(12)), m.transparent = w(bad(50)), m.coverageFringe = w(bad(50));
    if (w(bad(40))) m.team = TeamMode::Tint;
    m.baseTex = w(bad(40) ? int(below(9)) - 1 : cut ? style - 1 : blows ? HARD : one(3) ? int(below(3)) : -1);
    m.normalTex = w(bad(40) ? int(below(9)) - 1 : fine || one(3) ? NORMAL : -1);
    m.uvOffset = one(2) ? float2{real(-2, 2), real(-1, 1)} : float2{}, w.f2(m.uvOffset);
    m.uvScale = one(quiet && fine ? 20 : 4) ? float2{real(.2, 3), real(.2, 3)} : one(6) ? float2{-1, 1} : float2{1, 1}, w.f2(m.uvScale);
    m.uvRotation = w(one(quiet && fine ? 20 : 4) ? real(-3, 3) : bad(90) ? std::nanf("") : 0.f);
    m.thinTransmission = w(bad(40) ? .5f : 0.f), m.sssStrength = w(bad(40) ? .5f : 0.f);
    if (w(bad(40))) m.subsurface.mode = SubsurfaceMode::Wrap;
    m.macroDerivedHeightTex = w(style == 5 && one(3) ? HEIGHT : -1);
    m.roughness = w(one(3) ? real(0, 1) : .8f);
    auto& p = m.macro;
    p.mode = macro::MaterialMode(w(style == 4 ? 3 : style == 5 ? (one(4) ? 3 : 2) : bad(40) ? int(below(4)) : 0));
    p.maxDetail = uint8_t(w(bad(40) ? int(below(3)) : 3));
    p.tileMetresU = w(one(quiet ? 20 : 5) ? real(.5, 2) : 1.f), p.tileMetresV = w(one(quiet ? 20 : 5) ? real(.5, 2) : 1.f);
    p.maxDisplacementMetres = w(one(2) ? .002f : real(.0001, .003));
    p.heightTex = w(style == 5 ? HEIGHT : bad(20) ? HEIGHT : -1);
    p.density = w(one(3) ? real(.5, 1) : 1.f);
    p.grain.seed = w(uint64_t(below(1000)));
    p.grain.cellMetres = w(.0005f), p.grain.minDiameter = w(.00015f), p.grain.maxDiameter = w(one(3) ? .0003f : .00045f), p.grain.maxHeight = w(.0002f), p.grain.minAspect = w(.65f);
    p.grain.layoutVersion = uint8_t(w(quiet ? 1 + (one(8) ? below(10) : 0) : 1 + below(10))), p.grain.microShadowStrength = w(one(3) ? .4f : 0.f);
    return m;
}
static std::vector<Material> looks(int n) {
    std::vector<Material> all;
    w(n);
    for (int i = 0; i < n; ++i) all.push_back(look(i < 8 ? i : int(below(8))));
    return all;
}
constexpr int FLAT = 12, VERTS = 30;
static void thing(Card& d, Thing& t, int id) {
    auto& m = t.m;
    w(id), w(int(KINDS));
    for (int k = 0; k < KINDS; ++k) picture(d, t, k);
    m.materials = looks(8);
    w(VERTS);
    const float up = one(4) ? -1.f : 1.f, across = one(2) ? 1.f : -1.f;
    for (int i = 0; i < VERTS; ++i) {
        ModelVertex v;
        v.pos = i < FLAT ? float3{real(-1, 1), 0, real(-1, 1)} : float3{real(-3, 3), real(0, 4), real(-3, 3)};
        v.nrm = i < FLAT ? float3{0, up, 0} : normalize(float3{real(-1, 1), real(.1, 1), real(-1, 1)});
        v.uv = i < FLAT ? float2{v.pos.x, v.pos.z * across} : float2{real(-.3, 1.3), real(-.3, 1.3)};
        if (bad(900)) v.pos.x = std::nanf("");
        if (bad(900)) v.uv.x = 20000.f;
        w.f3(v.pos), w.f3(v.nrm), w.f2(v.uv);
        v.color = i < FLAT || one(2) ? 0xff000000u | (one(4) ? 65535u : below(7) == 6 ? 65535u : below(6)) | below(256) << 16 : r();
        if (quiet) v.color = 0xff000000u | below(6) | below(256) << 16;
        else if (one(3)) v.color = 0xff000000u | (r() & 0xffffffu);
        w(int64_t(v.color));
        v.joints[0] = uint8_t(below(2)), v.joints[1] = 1, v.weights[0] = uint8_t(below(256)), v.weights[1] = uint8_t(255 - v.weights[0]);
        uint32_t a, b;
        std::memcpy(&a, v.joints, 4), std::memcpy(&b, v.weights, 4);
        w(int64_t(a)), w(int64_t(b));
        m.vertices.push_back(v);
    }
    const bool blank = bad(30);
    for (int i = 0; i < 60; ++i) m.indices.push_back(i < 30 ? below(FLAT) : bad(900) ? 99 : below(VERTS));
    if (!one(5)) for (int i = 0; i < 30; i += 3) {
        auto* t = &m.indices[size_t(i)];
        t[0] = below(FLAT), t[1] = (t[0] + 1 + below(5)) % FLAT, t[2] = (t[1] + 1 + below(5)) % FLAT;
        const float3 a = m.vertices[t[0]].pos;
        if (cross(m.vertices[t[1]].pos - a, m.vertices[t[2]].pos - a).y * up < 0) std::swap(t[1], t[2]);
    }
    if (blank) m.indices.clear();
    w.list(m.indices);
    const bool skinned = one(quiet ? 12 : 4), bends = skinned || one(5);
    const int meshes = 1 + int(below(3));
    w(meshes);
    for (int i = 0; i < meshes; ++i) {
        MeshDef x;
        const int parts = 1 + int(below(3));
        w(parts);
        for (int j = 0; j < parts; ++j) {
            Primitive p;
            static const int fit[3][4] = {{1, 6, 7, 0}, {2, 3, 2, 3}, {2, 3, 4, 5}};
            const int look = one(3) ? 0 : quiet ? fit[style][below(4)] : int(below(8));
            const uint32_t n = 3 * (1 + below(4));
            p.firstIndex = w(look == 4 || look == 5 ? 3 * below(6) : below(48)), p.indexCount = w(bad(60) ? 0u : n + bad(90));
            p.firstVertex = w(bad(60) ? 3u : 0u), p.vertexCount = w(bad(60) ? 4u : uint32_t(VERTS)), p.material = w(bad(90) ? 9 : look);
            if (skinned && !one(3)) p.jointPalette = {0, uint16_t(bad(40) ? 7 : 1)};
            w.list(p.jointPalette);
            p.lightmapUv = w(bad(40));
            p.morphTargets = w(bends && one(2) ? 2 : bad(60) ? 1 : 0);
            p.morphDeltas.resize(bad(30) ? 5 : size_t(p.morphTargets) * p.vertexCount * 6);
            for (auto& q : p.morphDeltas) q = real(-.2, .2);
            w.list(p.morphDeltas);
            x.primitives.push_back(p);
        }
        std::vector<int> lods;
        if (one(quiet ? 12 : 5)) lods.push_back(int(below(uint32_t(meshes))));
        w.list(lods);
        for (int l : lods) x.lods.push_back({l, 10.f, {}});
        x.deformable = w(bends ? one(2) : bad(50));
        m.meshes.push_back(x);
    }
    const int nodes = 1 + int(below(4));
    w(nodes);
    for (int i = 0; i < nodes; ++i) {
        Node n;
        n.mesh = w(one(6) ? -1 : bad(150) ? 5 : int(below(uint32_t(meshes)))), n.skin = w(skinned && one(2) ? 0 : bad(90) ? 3 : -1), n.runtimeMutable = w(bad(20));
        std::vector<float> bent(kMaxMorphTargets, 0.f);
        if (one(3)) bent[0] = real(-1, 1), bent[1] = real(0, 1);
        std::copy(bent.begin(), bent.end(), n.weights), w.list(bent);
        m.nodes.push_back(n), m.order.push_back(i);
    }
    if (one(3)) std::reverse(m.order.begin(), m.order.end());
    if (bad(40)) m.order.back() = 0;
    if (bad(60)) m.order.pop_back();
    w.list(m.order);
    const int rest = w(nodes - bad(60));
    for (int i = 0; i < rest; ++i) m.bindWorld.push_back(place(true)), w.m(m.bindWorld.back());
    const int skins = w(skinned ? 1 : 0);
    if (skins) {
        Skin s;
        for (int i = 0; i < 2; ++i) s.joints.push_back(bad(60) ? 9 : int(below(uint32_t(nodes))));
        w.list(s.joints);
        const int back = w(2 - bad(60));
        for (int i = 0; i < back; ++i) s.inverseBind.push_back(place(false)), w.m(s.inverseBind.back());
        m.skins.push_back(s);
    }
    if (w(bad(60))) m.materialTechniques.bySource.resize(1);
    if (w(bad(20) ? 1 : 0)) m.clips.resize(1);
    m.vb = {w(bad(60) ? 0u : ++d.made)}, d.buffers[m.vb.id] = d.buffers[m.vb.id + 5000] = {VERTS * 60, 1, true};
    m.ib = {w(bad(60) ? 0u : ++d.made)}, d.buffers[m.ib.id] = {60 * 4, 1, true};
    if (w(bad(60))) m.geometry = std::make_shared<GeometryData>();
    m.gpuBaseVertex = w(bad(60) ? 3u : 0u), m.gpuFirstIndex = w(bad(60) ? 3u : 0u);
    m.morphTex = {w(bad(30) ? 0u : 55u)}, m.morphTexWidth = w(bad(30) ? 0 : 64);
    m.geometryRevision = w(++last), m.materialRevision = w(++last);
}
static void draw(DrawBox& b, std::vector<Thing>& all) {
    auto& d = b.d;
    const int at = w(int(below(uint32_t(all.size()))));
    const auto& m = all[size_t(at)].m;
    d.model = &m, d.world = place(quiet && style == 2 ? !one(12) : !one(3)), w.m(d.world);
    d.persistentId = w(one(3) ? 5 : 0);
    if (w(one(quiet && style == 2 ? 20 : 4))) {
        const int n = w(int(m.nodes.size()) + bad(30));
        for (int i = 0; i < n; ++i) b.places.push_back(place(!one(3))), w.m(b.places.back());
        d.nodeWorld = &b.places;
    }
    if (w(one(6))) {
        b.looks = looks(bad(20) ? 5 : 8 + int(below(2))), d.materials = &b.looks;
        if (one(2)) for (size_t i = 0; i < m.nodes.size(); ++i) b.node_looks.push_back(bad(30) ? 12 : int(below(9)) - 1);
        w.list(b.node_looks);
        if (!b.node_looks.empty()) d.nodeMaterial = &b.node_looks;
    }
    if (w(one(10))) {
        const int n = w(int(m.nodes.size()) + bad(20));
        for (int i = 0; i < n; ++i) {
            NodePose p{};
            if (one(2)) p.w[0] = real(-1, 1), p.w[1] = real(0, 1);
            w.list(std::vector<float>(p.w, p.w + kMaxMorphTargets)), b.pose.push_back(p);
        }
        d.pose = &b.pose;
    }
    d.tint.w = w(bad(20) ? real(.98, 1) : 1.f), d.dissolve = w(bad(60) ? .1f : 0.f);
    static const uint32_t good[] = {1, 4, 32, 64, 1024, 2, 16}, odd[] = {8, 128, 256, 512, 2048};
    d.flags = w((one(3) ? good[below(bad(3) ? 7 : 5)] : 0) | (bad(60) ? odd[below(5)] : 0));
    d.variant = w(bad(60) ? 0 : -1), d.primitiveMaterialFilter = w(one(15) ? int(below(8)) : -1);
    if (one(10)) { for (int i = 0; i < 8 - int(bad(4)); ++i) b.materials.push_back(!one(4)); d.materialMask = &b.materials; }
    w.list(b.materials);
    if (one(10)) { for (size_t i = 0; i < m.nodes.size() + bad(10); ++i) b.nodes.push_back(!one(3)); d.nodeMask = &b.nodes; }
    w.list(b.nodes);
    d.useVertexParameters = w(one(quiet && style ? 40 : 4)), d.vertexParameters = {real(-1, 1), real(-1, 1), real(0, 200), real(0, 1)};
    if (bad(30)) d.vertexParameters.x = 1.5f;
    w.f4(d.vertexParameters);
    d.maxVertexOffsetMetres = w(bad(20) ? .5f : 0.f), d.lodLevel = w(one(quiet ? 60 : 10) ? int(below(3)) : -1), d.hostSelectedRigidLod = w(one(quiet ? 30 : 8));
    d.layers = w(uint32_t(one(12) ? below(4) : 3));
    if (w(quiet ? one(12) : bad(12))) d.vertexOverride = {w(one(8) ? 4444u : one(12) ? m.vb.id : m.vb.id + 5000)}, d.vertexOverrideCount = w(uint32_t(VERTS - int(one(6))));
    if (w(bad(80))) d.rayTracingModel = &m;
    if (w(bad(40))) d.geometry.clusters = true; else d.geometry.clusters = d.geometry.shadowClusters = false;
}
static void draws(std::vector<std::unique_ptr<DrawBox>>& out, std::vector<Thing>& all) {
    const int n = w(int(below(4)));
    for (int i = 0; i < n; ++i) out.push_back(std::make_unique<DrawBox>()), draw(*out.back(), all);
}
using Casters = std::vector<GeometryClipmapLumaSceneCaster>;
static std::optional<GeometryClipmapTileKey> tile() {
    if (!w(one(2))) return {};
    GeometryClipmapTileKey k;
    k.x = w(int(below(9)) - 4), k.z = w(int(below(9)) - 4);
    return k;
}
static Casters tris(int most) {
    Casters out;
    const int n = w(int(below(uint32_t(most))));
    for (int i = 0; i < n; ++i) {
        GeometryClipmapLumaSceneCaster c;
        for (auto* p : {&c.triangle.a, &c.triangle.b, &c.triangle.c}) *p = {real(-9, 9), bad(300) ? std::nanf("") : real(-9, 9), real(-9, 9), 0}, w.f3({p->x, p->y, p->z});
        c.fallbackHeightfieldTile = tile();
        out.push_back(c);
    }
    return out;
}
static GeometryClipmapRenderOriginCm origin() { return {w(bad(40) ? 8 : 7), 0, 5}; }
static std::vector<double> said;
static void p(double x) { said.push_back(x); }
static void say(const Casters& x, size_t from, const std::vector<GiCpuAlphaTriangle>* covers) {
    p(double(x.size()));
    for (size_t i = from; i < x.size(); ++i) {
        for (const auto* q : {&x[i].triangle.a, &x[i].triangle.b, &x[i].triangle.c}) p(q->x), p(q->y), p(q->z);
        const auto& t = x[i].fallbackHeightfieldTile;
        p(t ? double(int64_t(t->x) * 4294967296 + t->z + 2147483648) : double(-9223372036854775807));
    }
    if (covers) for (size_t i = from; i < covers->size(); ++i) {
        const auto& c = (*covers)[i];
        if (c.image == c.Opaque) continue;
        const int kind = c.image == c.Grain ? GRAINS_KIND : c.image == c.Relief ? RELIEF_KIND : PICTURE_KIND;
        p(double(i)), p(kind), p(kind == PICTURE_KIND ? int(c.image) : kind == RELIEF_KIND ? int(c.reliefSource) : -1);
        for (const auto& u : c.uv) p(u.x), p(u.y);
        p(c.baseAlpha), p(c.cutoff);
        if (kind == GRAINS_KIND) { const auto& g = c.grain.grain; for (float v : {float(g.layoutVersion), g.cellMetres, g.minDiameter, g.maxDiameter, g.maxHeight, g.minAspect, c.grain.density, g.microShadowStrength}) p(v); }
    }
}
struct Knobs { bool on, levels, low, host, late; uint32_t layers; };
int main(int n, char** v) {
    const int first = n > 1 ? std::atoi(v[1]) : 0, end = n > 1 ? first + 1 : 3000;
    static Renderer3D renderers[2];
    static Card other;
    for (int game = first; game < end; ++game) {
        r.seed(uint32_t(game) + 7000);
        calm = game % 6 == 0 ? 1 : game % 6 == 1 ? 4 : game % 6 == 2 ? 40 : 1000000, quiet = game % 6 > 3;
        w.v.clear(), said.clear(), last = 100;
        Card d;
        d.about.backend = game % 9 == 4 ? gfx::Backend::GLES3 : game % 2 ? gfx::Backend::Vulkan : gfx::Backend::Metal;
        d.made = 1000, d.fence = 5;
        style = int(below(3));
        std::vector<Thing> all(1 + below(2));
        w(all.size());
        for (size_t i = 0; i < all.size(); ++i) thing(d, all[i], int(i) + 1);
        std::vector<std::function<void()>> turns;   // each turn: the card changes, then the roster is asked
        std::vector<Card> cards;
        cards.push_back(d);
        w(0);
        const size_t limit = size_t(w(bad(30) ? 0 : one(quiet ? 12 : 4) ? int(below(60)) : 5000));
        const uint32_t layers = w(1u);
        const bool levels = w(one(4));
        const auto at = origin();
        const uint64_t scene = w(uint64_t(bad(60) ? 0 : 3)), revision = w(uint64_t(4));
        std::optional<LumaMixedCasterRoster> q;
#ifndef NEW
        q.emplace(d, at, scene, revision, layers, levels, limit);
#endif
        const int ops = w(4 + int(below(14)));
        const auto play = [&](auto&& f) {
#ifndef NEW
            f();
#endif
        };
        Knobs k[2];
        for (auto& x : k) x = {true, levels, false, true, true, layers};
        for (int op = 1; op <= ops; ++op) {
            if (bad(80)) d.frame++;
            if (bad(80)) d.fence++;
            if (bad(100)) d.alive = false;
            if (bad(40)) d.slots = int(12 + below(5));
            if (bad(100)) d.textures.erase(1001 + below(7));
            cards.push_back(d);
            for (int i = 0; i < 2; ++i) {
                auto& x = k[i];
                auto& y = renderers[i];
                if (bad(60)) x.on = !x.on;
                if (bad(60)) x.levels = !x.levels;
                if (bad(60)) x.low = !x.low;
                if (bad(60)) x.host = !x.host;
                if (bad(60)) x.late = !x.late;
                if (bad(60)) x.layers = 2;
                y.dev_ = x.on ? static_cast<gfx::Device*>(&d) : &other, y.modelLod_.modelLodEnabled_ = x.levels, y.visibilityMask_ = x.layers, y.matQuality_ = x.low ? MaterialQuality::Low : MaterialQuality::High;
                w(x.on), w(x.levels), w(y.checkedTextureFreeVertexMotionAvailable()), w(y.checkedPackedWindRigAvailable()), w(y.checkedMacroReliefVisibilityAvailable()), w(x.layers), w(x.host), w(x.late);
            }
            int what = int(below(20));
            if (op == 1 && style) what = 0;
            if (op == 2 && style == 2) what = 1;
            if (op == 3) what = 2;
            if (what >= 15) what = 5;
            if (quiet && (what == 1 || what == 0) && op > 2) what = 4;
            if (what < 3 && op > 3 && !bad(5)) what = 4;
            if ((what == 10 || what == 9) && op < ops - 2) what = 4;
            if (what == 11 && op < ops - 3) what = 5;
            if (op == ops - 2) what = 10;
            const size_t before = q ? q->cpu_.size() : 0;
            w(what), p(-1000000. - op), p(what);
            const auto yes = [&](bool b) { p(b); };
            if (what == 0) play([&] { yes(q->enableAlphaVisibility()); });
            if (what == 1) { const bool relief = w(!one(4)); play([&] { yes(relief ? q->enableMacroReliefVisibility() : q->enableMacroVisibility()); }); }
            if (what == 2) play([&] { yes(q->setHostCurrent([&k] { return k[0].host; })); });
            if (what == 3) {
                const intptr_t owner = w(bad(20) ? 0 : 1 + int(below(20)));
                const int who = w(int(below(2)));
                const auto o = origin();
                play([&] { yes(q->beginDisjointOwner(reinterpret_cast<void*>(owner), renderers[who], o)); });
            }
            if (what == 4) { DrawBox b; draw(b, all); play([&] { yes(q->appendDraw(b.d)); }); }
            if (what == 5) {
                const int who = w(one(8) ? 1 : 0);
                std::vector<std::unique_ptr<DrawBox>> b;
                draws(b, all);
                auto& y = renderers[who];
                play([&] { yes(q->captureModelDraws(y, [&] { for (auto& x : b) if (y.modelPacketTap_) y.modelPacketTap_(x->d); })); });
            }
            if (what == 6) {
                const auto x = tris(5);
                const bool whole = w(!bad(30));
                const auto o = origin();
                play([&] { yes(q->appendCpuOwner({x, o, whole})); });
            }
            if (what == 7) {
                std::vector<GiGpuClusterCasterBatch> list(size_t(w(int(below(3)))));
                for (auto& c : list) {
                    c.stamp_ = {w(d.frame), w(d.fence + bad(30)), w(scene), w(revision)};
                    auto& u = c.uniforms_;
                    u.range[0] = 1 + below(20), u.range[1] = below(3), u.range[2] = 3 + below(50), u.range[3] = 1, u.identity[3] = bad(30) ? 0 : 1, u.indices[1] = 90, u.vertices[0] = 40;
                    int32_t words[sizeof(u) / 4];
                    std::memcpy(words, &u, sizeof u);
                    w.list(std::vector<int32_t>(words, words + sizeof(u) / 4));
                    gfx::BufferHandle h[5];
                    for (auto& b : h) b = {++d.made}, d.buffers[b.id] = {size_t(bad(60) ? 8 : 100000), 1, true};
                    if (bad(20)) h[4] = h[3];
                    w(5);
                    for (auto& b : h) w(b.id);
                    c.pool_ = h[0], c.metadata_ = h[1], c.ranges_ = h[2], c.counters_ = h[3], c.offsets_ = h[4];
                    const bool still = w(!bad(30));
                    c.ownerCurrent_ = [still](const gfx::Device&, uint64_t, uint64_t) { return still; };
                }
                cards.back().buffers = d.buffers, cards.back().made = d.made;
                play([&] { yes(q->appendClusterOwner(list)); });
            }
            if (what == 8) {
                const intptr_t owner = w(1 + int(below(20)));
                const auto x = tris(5);
                const bool good = w(!bad(30));
                const auto o = origin();
                play([&] { yes(q->setMaskedCpuOwner(reinterpret_cast<void*>(owner), renderers[0], o, [x, good](const GeometryClipmapMaskedPlan&, GeometryClipmapRenderOriginCm, Casters& out, size_t room) { if (x.size() <= room) out.insert(out.end(), x.begin(), x.end()); return good; }, [&k] { return k[0].late; })); });
            }
            if (what == 9) {
                auto out = tris(4);
                const int most = w(one(4) ? int(below(8)) : 4000);
                const auto o = origin();
                play([&] { yes(q->appendMaskedCpuOwner({}, o, out, size_t(most))), say(out, 0, nullptr); });
            }
            if (what == 10) { const bool whole = w(!bad(30)); play([&] { yes(q->seal(whole)); }); }
            if (what == 11) {
                auto& t = all[size_t(w(int(below(uint32_t(all.size())))))];
                const int kind = w(int(below(10))), at = w(int(below(KINDS)));
                auto& im = t.m.images[size_t(at)];
                switch (kind) {
                case 0: t.m.geometryRevision = ++last; break;
                case 1: t.m.materialRevision = ++last; break;
                case 2: ++last, im.tex = {uint32_t(last)}; break;
                case 3: ++last, t.pixels[size_t(at)] = std::make_shared<std::vector<uint8_t>>(4), im.sourcePixelGeneration = t.pixels[size_t(at)]; break;
                case 4: im.nearest = !im.nearest; break;
                case 5: im.repeat = !im.repeat; break;
                case 6: im.uploadedAlphaVisibility.reset(); break;
                case 7: im.virtualFallbackMaxDimension = 4; break;
                case 8: im.alphaCoverageMipmaps = !im.alphaCoverageMipmaps; break;
                case 9: t.m.vb = {uint32_t(++last)}; break;
                }
                w(kind == 6 ? at : int(last));
                if (n > 1) std::fprintf(stderr, "change %d of %d picture %d, holes %d cuts %d rigs %d grains %d reliefs %d\n", op, kind, at, q ? int(q->alphaSource_.receipts.size()) : 0, q ? int(q->nearestCutoutReceipts_.size()) : 0, q ? int(q->packedWindReceipts_.size()) : 0, q ? int(q->alphaSource_.grainReceipts.size()) : 0, q ? int(q->alphaSource_.reliefReceipts.size()) : 0);
            }
            if (what == 12) { const auto& m = all[size_t(w(int(below(uint32_t(all.size())))))].m; play([&] { yes(q->inspectRigidOwnerModel(m)); }); }
            if (what == 13) {
                auto out = tris(4);
                const int who = w(int(below(2)));
                const bool bends = w(!one(4));
                const int most = w(one(4) ? int(below(40)) : 4000);
                std::vector<std::unique_ptr<DrawBox>> b;
                draws(b, all);
                auto& y = renderers[who];
                play([&] { yes(captureLumaModelDraws(y, [&] { for (auto& x : b) if (y.modelPacketTap_) y.modelPacketTap_(x->d); }, out, size_t(most), bends)), say(out, 0, nullptr); });
            }
            if (what == 14) {
                const auto& m = all[size_t(w(int(below(uint32_t(all.size())))))].m;
                const auto world = place(!one(3));
                if (n > 1) { std::fprintf(stderr, "alone indices %zu skins %zu clips %zu\n", m.indices.size(), m.skins.size(), m.clips.size()); for (auto& x : m.nodes) { std::fprintf(stderr, "node mesh %d skin %d loose %d\n", x.mesh, x.skin, x.runtimeMutable); if (x.mesh >= 0 && x.mesh < int(m.meshes.size())) for (auto& p : m.meshes[size_t(x.mesh)].primitives) { const auto& l = m.materials[size_t(std::min(p.material, 7))]; std::fprintf(stderr, " part %u %u mat %d joints %zu shapes %d page %d bends %d casts %d alpha %d graph %d fine %d heights %d %d clear %d relief %d\n", p.firstIndex, p.indexCount, p.material, p.jointPalette.size(), p.morphTargets, p.lightmapUv, m.meshes[size_t(x.mesh)].deformable, l.castShadow, int(l.alpha), bool(l.shaderGraph), int(l.macro.mode), l.macro.heightTex, l.macroDerivedHeightTex, l.transparent, int(macro::heightReliefProfileEnabled(l.macro))); } } }
                w.m(world);
                const auto t = tile();
                auto out = tris(4);
                const int most = w(one(4) ? int(below(40)) : 4000);
                play([&] { yes(appendLumaRigidModelCasters(m, world, out, size_t(most), t)), say(out, 0, nullptr); });
            }
            play([&] {
                yes(q->failed()), yes(q->sealed()), yes(q->current(scene, revision)), yes(!q->failed() && q->hostOwnersCurrent()), yes(q->maskedCpuOwnerCurrent()), p(double(q->remainingTriangles()));
                if (q->failed()) return;
                const auto& s = q->stats();
                const auto& a = q->alphaSource_;
                for (size_t x : {s.triangles, s.modelDraws, s.skipped, s.cpuDraws, s.overrideDraws, s.externalCpuTriangles, s.externalClusterBatches, q->nearestCutoutReceipts_.size(), q->packedWindReceipts_.size(), a.receipts.size(), a.images.size(), a.grainReceipts.size(), a.reliefReceipts.size(), a.reliefTriangles, a.grainTriangles}) p(double(x));
                p(double(q->inspection_.used())), p(double(a.heightBytes));
                say(q->cpu_, before, a.device ? &q->alphaCoverage_ : nullptr);
            });
        }
#ifdef NEW
        gfx::DeviceDoor door(d);
        const fledge::detail::ThreadMemory memory;
        struct Hand { Card* d; std::vector<Card>* all; } hand{&d, &cards};
        const auto got = nemi_fdg_cast_game(door.door(), {w.v.data(), int64_t(w.v.size())}, {[](void* p, int32_t i) -> bool { auto& h = *static_cast<Hand*>(p); auto& c = (*h.all)[size_t(i)]; h.d->frame = c.frame, h.d->fence = c.fence, h.d->alive = c.alive, h.d->slots = c.slots, h.d->textures = c.textures, h.d->buffers = c.buffers; return true; }, &hand});
        said.assign(got.ptr, got.ptr + got.len);
#else
        p(0);
#endif
        if (q && std::getenv("NEMI_COUNT")) {
            const auto& t = q->stats();
            const auto& x = q->alphaSource_;
            size_t tiles = 0;
            for (const auto& c : q->cpu_) tiles += bool(c.fallbackHeightfieldTile);
            std::fprintf(stderr, "sum %d %zu %zu %zu %zu %zu %zu %zu %zu %zu %zu %zu\n", q->sealed(), t.cpuDraws, t.overrideDraws, t.externalClusterBatches, q->nearestCutoutReceipts_.size(), q->packedWindReceipts_.size(), x.receipts.size(), x.grainReceipts.size(), x.reliefReceipts.size(), x.grainTriangles, x.reliefTriangles, q->cpu_.size());
        }
        uint64_t h = 14695981039346656037ull;
        for (double x : said) { if (x == 0) x = 0; uint64_t b; std::memcpy(&b, &x, 8); if (x != x) b = 9; h = (h ^ b) * 1099511628211ull, h ^= h >> 29; }
        std::printf("%d %016llx %zu\n", game, (unsigned long long)h, said.size());
        if (n > 1) for (size_t i = 0; i < said.size(); ++i) std::printf(said[i] < -1000000 && said[i] > -1000100 ? "\n%.0f:" : " %.9g", said[i]);
        if (std::getenv("NEMI_COUNT")) for (size_t i = 0; i + 2 < said.size(); ++i) if (said[i] < -1000000 && said[i] > -1000100) std::fprintf(stderr, "op %g %g\n", said[i + 1], said[i + 2]);
        std::fflush(stdout);
    }
    std::fflush(stderr), std::_Exit(0);
}

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <deque>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <random>
#include <set>
#include <span>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>
#include "recorder.h"
#include "engine/data/Json.h"
#define private public
#include "engine/render/Renderer3D.h"
#include "engine/render/BakedLighting.h"
#undef private
#include "engine/render/BspVisibility.h"
#include "engine/render/Animation.h"
#include "engine/render/ModelHostRigidLod.h"
#include "engine/render/graph/ShaderGraph.h"
#include <dlfcn.h>
using namespace nemi; using namespace nemi::render;
struct Row { double* ptr; int64_t len; }; struct Words { int64_t* ptr; int64_t len; };
namespace nemi::render {
static bake::LightmapRegion region;
const bake::LightmapRegion* BakedLighting::find(const std::string&, int node, const mat4& w) const {
    if (node % 2) return nullptr;
    region.page = uint16_t(node); region.st[0] = w.m[0]; region.st[1] = w.m[12]; region.st[2] = .5f; region.st[3] = .25f; return &region;
}
bool ReflectionProbePass::captureKeeps(float3 lo, float3 hi) const { return lo.x + hi.y > 0; }
}
struct Card : Recorder {
    bool streamReads = true, vready = true, iready = true; int slots = 16; bool hdr = true, arrays = true;
    int maxFragmentTextureSlots() const override { return slots; }
    bool supports(gfx::PixelFormat f) const override { return f != gfx::PixelFormat::RGBA16F || hdr; }
    bool supportsTextureDimension(gfx::TextureDimension d) const override { return arrays || d == gfx::TextureDimension::Texture2D; }
    bool computeVertexStreamReadable(gfx::BufferHandle) const override { return vready; } bool computeIndexStreamReadable(gfx::BufferHandle) const override { return iready; }
    bool waitIdle() override { return true; } bool waitForSubmittedGpuWork() override { return true; } bool waitForResourceIdle() override { return true; }
};
static const double* at;
static float F() { return float(*at++); } static int64_t I() { return int64_t(*at++); } static bool B() { return *at++ != 0; }
static float3 V3() { float x = F(), y = F(), z = F(); return {x, y, z}; }
static float4 V4() { float x = F(), y = F(), z = F(), w = F(); return {x, y, z, w}; }
static mat4 M() { mat4 m; for (float& v : m.m) v = F(); return m; }
template <class T> static std::vector<T> ints() { std::vector<T> v; v.resize(size_t(I())); for (auto& x : v) x = T(I()); return v; }
static std::vector<float> floats() { std::vector<float> v; v.resize(size_t(I())); for (auto& x : v) x = F(); return v; }
static std::vector<mat4> mats() { std::vector<mat4> v; v.resize(size_t(I())); for (auto& x : v) x = M(); return v; }
static Material look() {
    Material m;
    if (B()) m.shading = ShadingModel::Unlit;
    if (int64_t g = I()) {
        const int q = int(I()); const bool moves = B();
        if (g == 1) { auto p = std::make_shared<graph::Program>(); p->minQuality = q; if (moves) p->outputs["vertexOffset"] = "x"; m.shaderGraph = p; }
        else m.shaderGraph = g == 2 ? wind::windRigGraph() : g == 3 ? terraweave::canopyWindGraph() : g == 4 ? terraweave::horizonSpatialWindGraph() : terraweave::horizonExactFieldWindGraph();
        if (g != 1 && (m.shaderGraph->minQuality || !m.shaderGraph->outputs.count("vertexOffset"))) puts("a graph is not as thought"), exit(2);
    }
    m.baseColor = V4(); m.metallic = F(); m.emissive = V3(); m.alpha = AlphaMode(I()); m.transparent = B(); m.doubleSided = B(); m.castShadow = B();
    m.team = TeamMode(I()); m.sssStrength = F(); m.baseTex = int(I()); m.macro.tileMetresU = F(); m.macro.tileMetresV = F();
    if (B()) { auto& p = m.macroParticleMix; p.material = int(I()); p.seed = uint32_t(I()); p.fraction = F(); p.cellMetres = F(); p.vertexAlpha = B(); }
    return m;
}
static std::vector<Material> looks() { std::vector<Material> v; v.resize(size_t(I())); for (auto& x : v) x = look(); return v; }
static Primitive readPart() {
    Primitive p; p.firstIndex = uint32_t(I()); p.indexCount = uint32_t(I()); p.firstVertex = uint32_t(I()); p.vertexCount = uint32_t(I()); p.material = int(I());
    p.jointPalette = ints<uint16_t>(); p.variantMaterial = ints<int>(); p.boundsMin = V3(); p.boundsMax = V3(); p.morphTargets = int(I()); p.lightmapUv = B(); p.shadowBatched = B(); return p;
}
static std::unique_ptr<Model> model(int64_t& id) {
    auto o = std::make_unique<Model>(); auto& m = *o;
    id = I(); if (B()) m.path = "model" + std::to_string(id);
    m.batching.independentShadowLod = B(); if (B()) m.geometry = std::make_shared<GeometryData>();
    m.vb.id = uint32_t(I()); m.ib.id = uint32_t(I()); m.morphTex.id = uint32_t(I());
    if (B()) m.geometryPoolPage = std::shared_ptr<GeometryPoolPage>(reinterpret_cast<GeometryPoolPage*>(16), [](auto*) {});
    m.gpuBaseVertex = uint32_t(I()); m.gpuFirstIndex = uint32_t(I()); m.gpuPoolIndexBytes = uint32_t(I());
    m.baked.skin = int(I()); m.baked.fps = F(); if (B()) m.baked.tex.id = 77;
    for (int64_t n = I(); n > 0; --n) { Model::Baked::Clip c; c.firstRow = int(I()); c.frames = int(I()); m.baked.clips.push_back(c); }
    m.batching.cullPixels = F(); m.boundsMin = V3(); m.boundsMax = V3();
    for (uint32_t t : ints<uint32_t>()) { Image i; i.tex.id = t; m.images.push_back(i); }
    m.materials = looks();
    m.nodes.resize(size_t(I()));
    for (auto& n : m.nodes) { n.mesh = int(I()); n.skin = int(I()); auto w = floats(); std::copy(w.begin(), w.end(), n.weights); m.order.push_back(int(&n - m.nodes.data())); }
    m.bindWorld = mats(); m.meshes.resize(size_t(I()));
    for (auto& x : m.meshes) {
        x.primitives.resize(size_t(I())); for (auto& p : x.primitives) p = readPart();
        x.shadowBatch = readPart(); x.materialBatches.resize(size_t(I())); for (auto& b : x.materialBatches) b.primitive = readPart(), b.parts = ints<size_t>();
        x.lods.resize(size_t(I())); for (auto& l : x.lods) l.mesh = int(I()), l.maxPixels = F(), l.morphSourceForTarget = ints<int>();
        x.boundsMin = V3(); x.boundsMax = V3(); x.deformable = B();
    }
    m.skins.resize(size_t(I())); for (auto& s : m.skins) s.joints = ints<int>(), s.inverseBind = mats();
    m.materialTechniques.bySource.resize(size_t(I()));
    for (auto& l : m.materialTechniques.bySource) { l.resize(size_t(I())); for (auto& r : l) { r.material = int(I()); if (B()) r.scheme = "far"; r.minDistance = *at++; r.maxDistance = *at++; r.required = unsigned(I()); } }
    if (B()) {
        auto s = std::make_shared<BspVisibility>(); auto f = floats(); for (size_t i = 0; i < f.size(); i += 4) s->planes.push_back({{f[i], f[i + 1], f[i + 2]}, f[i + 3]});
        auto b = ints<int>(); for (size_t i = 0; i < b.size(); i += 3) s->branches.push_back({uint32_t(b[i]), {b[i + 1], b[i + 2]}});
        s->leafClusters = ints<int32_t>(); s->primitiveClusters.resize(size_t(I())); for (auto& c : s->primitiveClusters) c = ints<uint32_t>();
        for (int i = 0; i < 4; ++i) s->rows.push_back(uint8_t(I())); s->rowBytes = 1; s->lightmapImages = ints<int>(); m.bspVisibility = s;
    }
    return o;
}
static GpuIndexedSelectionPacket chosen() {
    GpuIndexedSelectionPacket p; p.commands.id = uint32_t(I()); p.sourceMesh = uint32_t(I()); p.sourcePrimitive = uint32_t(I()); p.expectedMaterial = uint32_t(I());
    p.sourceFirstIndex = uint32_t(I()); p.sourceIndexCount = uint32_t(I()); p.vertex.id = p.index.id = 1; p.exclusive = true; p.frameSerial = 1; p.commandCapacity = 1; p.viewWidth = p.viewHeight = 1; return p;
}
struct Thing { ModelDraw d; std::vector<mat4> places; std::vector<Material> own; std::vector<int> per; std::vector<NodePose> pose; BakedSample baked; std::vector<uint8_t> mats, nodes; StaticModelCache still; };
static int64_t bits(float v) { return v == 0 ? 0 : int64_t(std::bit_cast<uint32_t>(v)); }

int main(int argc, char** argv) {
    const int keep = getenv("KEEP") ? atoi(getenv("KEEP")) : 0; const int from = atoi(argv[1]), to = atoi(argv[2]); const bool fades = !getenv("NEMI_GPU_ENCODED_ICB");
    void* so = dlopen(argv[3], RTLD_NOW | RTLD_LOCAL | RTLD_DEEPBIND); if (!so) return puts(dlerror()), 1;
    auto scene = (Row(*)(int, bool, bool, int))dlsym(so, "trial_scene"); auto items = (Words(*)(int, bool, bool, int))dlsym(so, "trial_items");
    auto counts = (Words(*)(int, bool, bool, int))dlsym(so, "trial_counts"); auto fits = (Words(*)(int, bool, bool, int))dlsym(so, "trial_fits");
    auto drawn = (Words(*)(int, bool, bool))dlsym(so, "trial_drawn"); uint64_t rows = 1469598103934665603ull;
    size_t total = 0, wrong = 0; std::map<std::string, size_t> seen;
    uint64_t sum = 1469598103934665603ull; auto fold = [&](const std::vector<int64_t>& v) { for (auto x : v) sum = (sum ^ uint64_t(x)) * 0x100000001b3ull; };
    for (int seed = from; seed < to; ++seed) for (bool lively : {false, true}) {
        const Row row = scene(seed, lively, fades, keep); std::vector<double> copy(row.ptr, row.ptr + row.len); at = copy.data();
        Card card; card.about.backend = gfx::Backend::Metal; Renderer3D r; r.dev_ = &card; int64_t streamBytes = 0, indexBytes = 0;
        if (keep == 4) {
            const bool streams = B(), trusts = B(); card.about.backend = trusts ? gfx::Backend::Metal : gfx::Backend::Vulkan; card.reads = streams; card.healthy = B(); card.vready = B(); card.iready = B();
            card.fence = uint64_t(I()); streamBytes = I(); indexBytes = I(); r.windDebugView_ = wind::WindDebugView(int(I())); auto& w = r.sceneWind_; w.x = F(); w.z = F(); w.seconds = F(); w.gust = F(); w.metresPerMps = F();
        }
        r.viewProj_ = M(); r.camPos_ = V3(); r.cam_.target = V3(); r.cam_.ortho = B(); r.sceneW_ = int(F()); r.sceneH_ = int(F()); card.about.clipDepthZeroToOne = B();
        r.matQuality_ = MaterialQuality(I()); r.modelCullingEnabled_ = B(); r.visibilityMask_ = uint32_t(I()); if (B()) r.materialScheme_ = "far"; else r.materialScheme_ = "";
        const auto able = I(); card.compute = able & 1; card.hdr = able & 2; card.arrays = able & 4; card.draws = true; card.slots = int(I()); r.gpuDraws_.gpuAuthoredDrawEnabled_ = B();
        auto& sun = r.sunShadow_; sun.quality_ = B() ? ShadowQuality::High : ShadowQuality::Off; sun.lightViewProj_ = M(); sun.farLightViewProj_ = M(); sun.farRenderThisFrame_ = B(); sun.shadowSize_ = int(F());
        auto& l = r.modelLod_; l.modelLodEnabled_ = B(); l.modelLodScale_ = F(); l.shadowLodScale_ = F(); l.modelLodFadeWidth_ = F(); l.rigidHeroTriangleBudget_ = uint64_t(I()); l.rigidHeroRadius_ = F();
        l.lodDiagnosticsEnabled_ = B(); l.lodDebugTarget_ = uint64_t(I()); l.modelLodReportEnabled_ = B();
        BakedLighting light; r.bakedGi_.bakedQuality_ = B() ? BakedQuality::High : BakedQuality::Off; if (B()) r.bakedGi_.baked_ = &light; if (B()) light.probeTex_.id = 5;
        r.probes_.probeCaptureKeep_ = true;
        static const int unused_ = 0; (void)unused_; r.staticModels_.staticModelCacheEnabled_ = keep & 1; r.staticModels_.staticRenderPacketsEnabled_ = keep & 2;
        std::map<int64_t, std::unique_ptr<Model>> models; std::map<const Model*, int64_t> ids;
        for (int64_t n = I(); n > 0; --n) { int64_t id; auto m = model(id); ids[m.get()] = id; models[id] = std::move(m); }
        const int64_t draws = I(); const Words fit = fits(seed, lively, fades, keep); std::vector<int64_t> fit2(fit.ptr, fit.ptr + fit.len);
        std::deque<Thing> things;
        for (int64_t k = 0; k < draws; ++k) {
            auto& t = things.emplace_back(); auto& d = t.d; const Model& m = *models[I()]; d.model = &m; d.persistentId = uint64_t(I()); d.world = M();
            t.places = mats(); if (!t.places.empty()) d.nodeWorld = &t.places;
            t.own = looks(); if (!t.own.empty()) d.materials = &t.own;
            t.per = ints<int>(); if (!t.per.empty()) d.nodeMaterial = &t.per;
            t.pose.resize(size_t(I())); for (auto& p : t.pose) { auto w = floats(); std::copy(w.begin(), w.end(), p.w); } if (!t.pose.empty()) d.pose = &t.pose;
            if (B()) { auto& b = t.baked; b.clipA = int(I()); b.clipB = int(I()); b.timeA = F(); b.timeB = F(); b.mix = F(); b.loopA = B(); b.loopB = B(); d.baked = &b; }
            d.tint = V4(); d.team = V3(); d.flash = F(); d.dissolve = F(); d.outline = V4(); d.flags = uint32_t(I()); d.variant = int(I()); d.primitiveMaterialFilter = int(I()); d.lodLevel = int(I());
            t.mats = ints<uint8_t>(); if (!t.mats.empty()) d.materialMask = &t.mats; t.nodes = ints<uint8_t>(); if (!t.nodes.empty()) d.nodeMask = &t.nodes;
            d.useVertexParameters = B(); d.vertexParameters = V4(); d.maxVertexOffsetMetres = F(); d.debugLodLevel = F(); d.hostSelectedRigidLod = B();
            d.vertexOverride.id = uint32_t(I()); d.vertexOverrideCount = uint32_t(I());
            if (B()) { auto& s = t.still; s.model = &m; s.world = d.world; s.transforms = mats(); s.primitiveOffsets = ints<size_t>(); s.min = V3(); s.max = V3(); s.displaced = B(); d.staticCache = &s; }
            const bool stream = B(), moves = B(), wind = B(), sure = B(); d.sunVsmImpostorCaster = sure;
            if (stream) { d.sunVsmSourceGeneration = 1; d.sunVsmVertexStreamRevision = 1; gfx::BufferInfo b{}; b.logicalBytes = 60u * d.vertexOverrideCount; card.buffers[d.vertexOverride.id] = b; }
            if (moves) { d.sunVsmSourceGeneration = 1; d.sunVsmAnimationRevision = 1; d.sunVsmAnimationBoundsMin = {-1, -1, -1}; d.sunVsmAnimationBoundsMax = {1, 1, 1}; } (void)wind;
            if (B()) d.gpuIndexed = chosen();
            for (auto* list : {&d.gpuIndexedPrimitives, &d.gpuShadowPrimitives}) for (int64_t n = I(); n > 0; --n) list->push_back(chosen());
            d.layers = uint32_t(I()); d.macroReceiverPersistentId = uint64_t(I());
            r.virtualShadows_.sunVsmCasterCollecting_ = stream || moves;
            if (keep == 4) {
                r.virtualShadows_.sunVsmCasterCollecting_ = true;
                d.sunVsmSourceGeneration = uint64_t(I()); d.sunVsmVertexStreamRevision = uint64_t(I()); d.sunVsmVertexStreamFrame = uint64_t(I()); d.sunVsmVertexStreamFence = uint64_t(I()); d.sunVsmVertexStreamGeometryRevision = uint64_t(I());
                d.sunVsmAnimationRevision = uint64_t(I()); const_cast<Model&>(m).geometryRevision = uint64_t(I()); d.sunVsmStaticCaster = B(); d.sunVsmImpostorCaster = B(); d.geometry.clusters = B(); d.sunVsmVertexStreamLocalOffset = F();
                d.sunVsmAnimationBoundsMin = V3(); d.sunVsmAnimationBoundsMax = V3(); if (B()) d.sunVsmVertexStreamSkinPose = std::make_shared<const std::vector<mat4>>(mats());
                gfx::BufferInfo b{}; b.logicalBytes = uint64_t(streamBytes); card.buffers[9000] = b; b.logicalBytes = uint64_t(indexBytes); card.buffers[m.ib.id] = b;
            }
            if (hostRigidLodDrawAdmitted(d) != bool(fit2[size_t(k)])) { if (++wrong < 20) printf("seed %d %d draw %d: own level %d\n", seed, lively, int(k), hostRigidLodDrawAdmitted(d)); }
            if (keep & 2) d.staticPacketRevision = d.materialMask || (d.staticCache && d.staticCache->displaced) ? 0 : 1;
            r.drawModelImpl(d, false);
            if (r.modelItems_.size() > 100000) return 3;
        }
        if (keep & 3) {
            const auto again = r.modelStats_; (void)again;
            r.modelItems_.clear(); r.jointData_.clear(); r.morphData_.clear(); r.modelStats_ = {}; r.profile_ = {}; r.bakedGi_.bakedCountLm_ = r.bakedGi_.bakedCountPr_ = 0; l.lodDebugSample_ = {}; l.modelLodReport_.clear();
            for (auto& t : things) { r.virtualShadows_.sunVsmCasterCollecting_ = t.d.sunVsmSourceGeneration != 0; r.drawModelImpl(t.d, false); }
            seen["places used"] += r.staticModels_.staticModelCacheStats_.hits; seen["parts used"] += r.staticModels_.staticRenderPacketStats_.hits;
        }
        if (at != copy.data() + copy.size()) return puts("rows do not fit"), 2;
        std::vector<int64_t> w;
        for (const auto& i : r.modelItems_) {
            const size_t start = w.size(); auto f = [&](std::initializer_list<float> v) { for (float x : v) w.push_back(bits(x)); };
            for (float x : i.world.m) f({x});
            for (float4 v : {i.tint, i.anim, i.outline, i.particleParams}) f({v.x, v.y, v.z, v.w});
            f({i.gpuLodBoundsMin.x, i.gpuLodBoundsMin.y, i.gpuLodBoundsMin.z, i.flash, i.gpuLodBoundsMax.x, i.gpuLodBoundsMax.y, i.gpuLodBoundsMax.z, i.dissolve, i.team.x, i.team.y, i.team.z, i.teamGlow});
            f({i.lodThreshold, i.lodTintLevel, i.depth, i.gpuLodMaxPixels, i.gpuLodError, i.gpuLodFadeWidth, i.gpuLodShadowPixels, 0});
            for (uint64_t v : {uint64_t(ids[i.model]), i.motionPersistentId, i.macroReceiverPersistentId, i.drawInvocation, uint64_t(i.geometryPrimitive), uint64_t(i.vertexOverride.id), uint64_t(i.vertexOverrideCount),
                               uint64_t(i.gpuIndexed.commands.id), uint64_t(i.gpuShadowIndexed.commands.id), uint64_t(i.firstIndex), uint64_t(i.indexCount), uint64_t(i.flashColor), uint64_t(i.gpuLodNear.firstIndex), uint64_t(i.gpuLodNear.indexCount)}) w.push_back(int64_t(v));
            for (int v : {i.materialIndex, i.sourceNode, int(i.meshIndex), int(i.primitiveIndex), int(i.flags), i.joints, i.morph, int(i.gi), int(i.lmPage), int(i.materialRole), int(i.shadowRole), int(i.particleSide), int(i.gpuLodBaseMesh), int(i.gpuLodPart)}) w.push_back(v);
            for (bool v : {i.paletteMaterials != nullptr, i.lodInvert, i.particleTraceEligible, i.displacedVertexSource, i.rigid, i.castShadow, i.baked, i.inView, i.inShadow, i.sunVsmCertifiedVertexStream}) w.push_back(v);
            if (w.size() - start != 90) return printf("words %zu\n", w.size() - start), 2;
            seen["items"]++; seen["batch"] += i.materialRole == 2; seen["shadow batch"] += i.shadowRole == 2; seen["grains"] += i.particleSide == 2; seen["joints"] += i.joints >= 0; seen["shapes"] += i.morph >= 0; seen["baked"] += i.baked;
            seen["fades"] += i.lodThreshold != 1; seen["card"] += i.gpuLodAvailable; seen["card fades"] += i.gpuLodPart > 0; seen["page"] += i.gi == 1; seen["points"] += i.gi == 2; seen["stream"] += i.vertexOverride.id != 0; seen["chosen"] += i.gpuIndexed.commands.id != 0;
            seen["chosen shadow"] += i.gpuShadowIndexed.commands.id != 0; seen["sure stream"] += i.sunVsmCertifiedVertexStream; seen["sure pose"] += i.sunVsmCertifiedShaderPose; seen["sure wind"] += i.sunVsmCertifiedWind; seen["bends"] += i.displacedVertexSource;
            seen["seen"] += i.inView; seen["shaded"] += i.inShadow;
        }
        const auto& s = r.modelStats_; const auto& p = r.profile_; const auto& x = l.lodDebugSample_;
        std::vector<int64_t> c{int64_t(s.nodes), int64_t(s.culledNodes), int64_t(s.cameraLodChains), int64_t(s.cameraNoLodChains), int64_t(s.cameraLodBlocked), int64_t(s.cameraShadowLimitedLod), int64_t(s.rigidHeroTriangles), int64_t(s.rigidHeroDenials),
            int64_t(p.lodNodes), int64_t(p.lodTransitionNodes), int64_t(p.cachedModels), r.bakedGi_.bakedCountLm_, r.bakedGi_.bakedCountPr_, x.matched, int64_t(x.visibleNodes), int64_t(x.withChain), int64_t(x.withoutChain), int64_t(x.shadowLimited)};
        for (size_t i = 0; i < 4; ++i) c.push_back(int64_t(s.lodNodes[i])), c.push_back(int64_t(s.cameraLodNodes[i])), c.push_back(int64_t(x.levels[i]));
        for (const auto& e : l.modelLodReport_) { for (uint64_t v : {e.persistentId, uint64_t(e.visibleNodes), uint64_t(e.transitions), uint64_t(e.withChain), uint64_t(e.maxChainLevels), e.cameraTriangles}) c.push_back(int64_t(v)); for (auto v : e.levels) c.push_back(v); }
        for (const auto& i : r.modelItems_) c.push_back((i.sunVsmCertifiedShaderPose ? 1 : 0) + (i.sunVsmCertifiedWind ? 2 : 0));
        for (float v : r.jointData_) c.push_back(bits(v)); for (float v : r.morphData_) c.push_back(bits(v));
        seen["held"] += s.cameraShadowLimitedLod; seen["denied"] += s.rigidHeroDenials; seen["still"] += p.cachedModels; seen["culled"] += s.culledNodes; seen["nodes"] += s.nodes; seen["refused"] += !r.modelError_.empty();
        fold(w); fold(c);
        const Words a = items(seed, lively, fades, keep); std::vector<int64_t> aw(a.ptr, a.ptr + a.len); const Words b = counts(seed, lively, fades, keep); std::vector<int64_t> bw(b.ptr, b.ptr + b.len);
        ++total; if (keep & 2) for (auto* v : {&aw, &w}) for (size_t i = 55; i < v->size(); i += 90) (*v)[i] = 0; // the number of the call: kept ones had an old one
        if (aw != w) { if (++wrong < 20) { size_t i = 0; while (i < aw.size() && i < w.size() && aw[i] == w[i]) ++i; printf("seed %d %d items %zu/%zu: item %zu word %zu: old %lld new %lld\n", seed, lively, w.size() / 90, aw.size() / 90, i / 90, i % 90, i < w.size() ? (long long)w[i] : -99, i < aw.size() ? (long long)aw[i] : -99); } }
        else if (bw != c) { if (++wrong < 20) { size_t i = 0; while (i < bw.size() && i < c.size() && bw[i] == c[i]) ++i; printf("seed %d %d counts %zu/%zu: %zu old %lld new %lld (items %zu)\n", seed, lively, c.size(), bw.size(), i, i < c.size() ? (long long)c[i] : -99, i < bw.size() ? (long long)bw[i] : -99, w.size() / 90); } }
        if (keep == 0) {
            const Words o = drawn(seed, lively, fades); std::vector<int64_t> n(o.ptr, o.ptr + o.len), v(n.begin(), n.begin() + 5);
            const int phase = int(v[0]); r.geometryMainView_ = true; r.selectionOutline_.selectionMaskPass_ = v[2]; r.studioDebugMode_ = v[3] ? Renderer3D::kStudioDebugLodLevels : 0; r.drawCallDebug_ = v[4];
            std::vector<uint32_t> all; for (uint32_t i = 0; i < r.modelItems_.size(); ++i) { all.push_back(i); float d[36]; r.packModelInstance(r.modelItems_[i], phase, Renderer3D::drawCallDebugColor(uint32_t(v[1])), d, i * 3); for (float x : d) v.push_back(bits(x)); }
            std::vector<gfx::DrawIndexedIndirectCommand> out; v.push_back(int64_t(r.packModelIndirectCommands(all.data(), uint32_t(all.size()), out)));
            for (const auto& c : out) for (uint32_t x : {c.indexCount, c.instanceCount, c.firstIndex, uint32_t(c.baseVertex), c.firstInstance}) v.push_back(x);
            seen["commands"] += out.size(); seen["merged"] += all.size() - out.size(); for (auto x : v) rows = (rows ^ uint64_t(x)) * 1099511628211ull;
            if (n != v && ++wrong < 20) { size_t i = 0; while (i < n.size() && i < v.size() && n[i] == v[i]) ++i; printf("rows %d %d phase %d: %zu/%zu, at %zu (item %zu word %zu): old %llx new %llx\n", seed, lively, phase, v.size(), n.size(), i, (i - 5) / 36, (i - 5) % 36, i < v.size() ? (long long)v[i] : -9, i < n.size() ? (long long)n[i] : -9); }
        }
        r.dev_ = nullptr;
    }
    printf("rows %016llx\n", (unsigned long long)rows);
    printf("%zu scenes, %zu wrong, sum %016llx\n", total, wrong, (unsigned long long)sum); for (auto& [k, v] : seen) printf("%s %zu, ", k.c_str(), v); puts("");
}

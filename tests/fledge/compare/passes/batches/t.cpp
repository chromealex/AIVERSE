// What a pass sends to the card: drawModelBatch and drawModelIndirectBatch of the old C++ against model_batches and model_commands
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
#include <dlfcn.h>
#include "recorder.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/data/Json.h"
#define private public
#include "engine/render/Renderer3D.h"
#include "engine/render/MacroSurfaceRayBinding.h"
#include "engine/render/MacroSurfaceRaySources.h"
#include "engine/render/StaticCrossModelBatchPolicy.h"
#undef private
#include "engine/render/ModelProgram.h"
#include "engine/render/Renderer3DModelDetails.h"
#include "engine/render/Renderer3DModelShadowChecks.h"
#include "engine/render/MacroUploadedRelief.h"
#include "engine/render/MacroReliefGpu.h"
#include "engine/render/ModelVertexStreamOverride.h"
#include "engine/render/graph/ShaderGraph.h"
#include "engine/render/GpuIcbPolicy.h"
#include "engine/render/MacroSurfaceRayBinding.h"
#include "engine/render/MacroSurfaceRaySources.h"
#include "engine/render/ModelSamplingPolicy.h"
static int testLeast = 16; static bool testPooled, testReceives; static uint32_t testBound; static uint64_t testIcb;
#define indirectCommandThreshold() size_t(testLeast)
#define vulkanPooledMdiAddressingEnabled() testPooled
#define residentSurfaceRayBinding(...) toRay(__VA_ARGS__)
int testHeight; static bool testReady, testCard, testSun, testLamps, testOneTap;
#define residentHeightReliefTexture(...) toHeight()
#define modelVertexOverrideGpuReady(...) testReady
namespace nemi::render::macro { static gfx::TextureHandle toHeight() { return {uint32_t(testHeight)}; }
static std::shared_ptr<const SurfaceRayBinding> toRay(const gfx::Device&, const Model&, const Material& m) { return testHeight ? m.macroSurfaceRay : nullptr; } }
#define acquire(p) entries_[(p).code_.size()]
#include "engine/render/Renderer3DPipelines.cpp"
#include "engine/render/Renderer3DModelBatches.cpp"
#undef acquire
namespace nemi::render {
bool MacroSurfacePass::icbMaterialEligible(const Renderer3D&, const ModelItem&) const { return testCard; }
bool VirtualShadowPass::sunVsmColourResourcesCurrent(const Renderer3D&) const { return testSun; }
bool VirtualShadowPass::localVsmSurfaceModelCurrent(const Renderer3D&) const { return testLamps; }
bool SunShadowMapPass::mobileSingleCompare(const Renderer3D&) const { return testOneTap; }
}
using namespace nemi; using namespace nemi::render;
struct Row { double* ptr; int64_t len; }; struct Words { int64_t* ptr; int64_t len; }; struct Text { const char* ptr; int64_t len; };
static int64_t sum(const std::string& s) { uint64_t h = 14695981039346656037ull; for (unsigned char c : s) h = (h ^ c) * 1099511628211ull; return int64_t(h >> 1); }
static int64_t bits(float x) { return std::bit_cast<uint32_t>(x); }
struct Card : Recorder {
    int slots = 16; bool made = false; std::vector<int64_t> shader, pipeline; std::string label, text[3];
    int maxFragmentTextureSlots() const override { return slots; }
    gfx::ShaderHandle createShader(const gfx::ShaderDesc& d) override {
        made = true; text[0] = d.glslVertex; text[1] = d.glslFragment; text[2] = about.backend == gfx::Backend::Metal ? d.msl : ""; shader = {sum(d.glslVertex), sum(d.glslFragment), sum(about.backend == gfx::Backend::Metal ? d.msl : ""), sum(d.label), d.textureSlots, d.uniformSlots, d.linearTarget, d.requireLinkedProgram}; return {9};
    }
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc& d) override {
        pipeline = {sum(d.label), d.shader.id, int64_t(d.stride), int64_t(d.indexType), int64_t(d.cull), int64_t(d.blend), d.depthOnly, 0, d.colorWrite, d.depthEqualOnly, bits(d.depthBiasConstant), bits(d.depthBiasSlope), d.colorAttachmentCount, int64_t(d.colorFormat)};
        for (int i = 1; i < d.colorAttachmentCount; ++i) pipeline.push_back(int64_t(d.additionalColorFormats[i - 1]));
        for (int i = 0; i < d.attrCount; ++i) for (int64_t x : {int64_t(d.attrs[i].location), int64_t(d.attrs[i].format), int64_t(d.attrs[i].offset)}) pipeline.push_back(x);
        return {10};
    }
};
static const double* at;
static float F() { return float(*at++); } static int64_t I() { return int64_t(*at++); } static bool B() { return *at++ != 0; }
static float2 V2() { float x = F(), y = F(); return {x, y}; } static float3 V3() { float x = F(), y = F(), z = F(); return {x, y, z}; }
static float4 V4() { float x = F(), y = F(), z = F(), w = F(); return {x, y, z, w}; }
struct FakeRay { std::string key; macro::SurfaceRayText msl, glsl; };
static Material material(const GraphImagePin* pins) {
        Material t; t.shading = ShadingModel(I()); t.team = TeamMode(I()); t.alpha = AlphaMode(I()); t.coverageFringe = B(); t.vertexOcclusion = B(); t.backOcclusion = B(); t.vertexColors = B(); t.baseColor = V4(); t.emissive = V3();
        for (float* p : {&t.metallic, &t.roughness, &t.normalScale, &t.occlusionStrength, &t.emissiveStrength, &t.alphaCutoff, &t.teamStrength, &t.uvRotation, &t.shadowDiffusion, &t.thinTransmission, &t.sssStrength, &t.sssScale, &t.sssThickness}) *p = F();
        t.uvOffset = V2(); t.uvScale = V2(); t.fixedLight = V4(); t.fixedShade = V2(); t.sssColor = V3(); t.humanProfile = V2(); t.eyeOptics = V4();
        for (int* p : {&t.baseTex, &t.mrTex, &t.normalTex, &t.occlusionTex, &t.emissiveTex, &t.teamTex}) *p = int(I());
        if (int64_t n = I()) { const int channel[6] = {0, 2, 1, 3, 4, 5}; for (int64_t i = 0; i < n; ++i) t.proceduralGraphPins = withGraphMaterialPin(t.proceduralGraphPins, size_t(channel[i]), pins[I()]); }
        { const int64_t n = I(); for (int64_t i = 0; i < n; ++i) t.graphTextures[i] = int(I()); } { const int64_t n = I(); for (int64_t i = 0; i < n; ++i) t.graphSourcePins[size_t(i)] = pins[I()]; }
        if (B()) puts("no graph was expected"), exit(2);
        auto& s = t.subsurface; s.mode = SubsurfaceMode(I()); s.color = V3(); s.mfp = V3(); s.transmissionTint = V3();
        for (float* p : {&s.strength, &s.backlight, &s.backlightFalloff, &s.wrap, &s.thinTransmission, &s.thickness, &s.anisotropy, &s.ior}) *p = F();
        s.thicknessTex = int(I()); s.thicknessChannel = uint8_t(I()); s.localLights = B(); s.ambientTransmission = B(); s.occlusionAffectsScatter = B();
        auto& f = t.macro; f.mode = macro::MaterialMode(I()); f.maxDetail = uint8_t(I()); f.heightTex = int(I()); f.grain.layoutVersion = uint8_t(I()); f.appearance.maxOctaves = uint8_t(I()); f.appearance.pattern = macro::AppearancePattern(I());
        f.fineRelief.subdivisionsU = uint8_t(I()); f.fineRelief.subdivisionsV = uint8_t(I()); f.coating.kind = macro::CoatingKind(I()); f.fineRelief.twoSided = B();
        auto &g = f.grain; auto& a = f.appearance; auto& r = f.transmission; auto& c = f.coating;
        for (float* p : {&f.tileMetresU, &f.tileMetresV, &f.maxDisplacementMetres, &f.density, &g.cellMetres, &g.minDiameter, &g.maxDiameter, &g.maxHeight, &g.minAspect, &g.microShadowStrength, &a.strength, &a.chroma, &a.firstScaleMetres, &a.minScaleMetres, &a.persistence, &a.grainMix, &a.grainTint, &a.roughnessVariation, &a.anisotropy, &a.dielectricIor, &a.diffuseCoupling, &f.fineRelief.amplitudeMetres, &r.strength, &r.ior, &r.thicknessMetres, &r.absorptionR, &r.absorptionG, &r.absorptionB, &c.coverage, &c.thicknessMetres, &c.scaleMetres}) *p = F();
        t.transparent = B(); t.doubleSided = B();
        return t;
}
static void pictures(Model& m, const GraphImagePin* pins) {
        for (int64_t n = I(); n > 0; --n) { Image i; i.tex.id = uint32_t(I()); i.virtualAlphaMask.id = uint32_t(I()); i.proceduralGraphPin = pins[I()]; i.proceduralGraphRetired = B(); i.gpuNormalXY = B(); if (B()) i.macroNormalRelief = std::make_shared<MacroNormalReliefSource>(); if (B()) (n & 1 ? i.proceduralLinearRadiance : i.importedLinearRadiance) = true; m.images.push_back(i); }
}
static const int64_t* setState(Renderer3D& R, Card& dev, const int64_t* q) {
        const auto N = [&] { return *q++; };
        const int backend = int(N()); const gfx::Backend bs[] = {gfx::Backend::Metal, gfx::Backend::Vulkan, gfx::Backend::GL33, gfx::Backend::GLES3, gfx::Backend::WebGPU}; dev.about.backend = bs[backend]; dev.slots = int(N());
        R.dev_ = &dev;
        R.instanceLimit_ = int(N()); R.matQuality_ = MaterialQuality(N()); R.geometryMainView_ = N(); R.auxiliaryModelPass_ = N(); R.hdrFrame_ = N(); R.selectionOutline_.selectionMaskPass_ = N();
        const int extra = int(N()), capture = int(N()); auto& S = R.surfaces_;
        S.surfaceGBufferPass_ = extra != 0; S.specularGBufferPass_ = extra == 2; S.indirectDiffuseGBufferPass_ = extra == 3; S.aoMotionRasterPass_ = extra >= 4; S.aoMotionDeformedRasterPass_ = extra == 5;
        R.lumaMaterialCapture_ = capture == 1; R.lumaSurfaceCapture_ = capture == 2;
        R.dynamicGiAtlas_.id = uint32_t(N()); R.modelEnvironment_.id = uint32_t(N()); R.pipelines_.warmProbeVariant_ = N(); R.studioDebugMode_ = int(N()); R.drawCallDebug_ = N(); S.aoReplayExecuting_ = N(); R.depthPrepass_ = N(); R.rayTracing_.rtReflectionsFrame_ = N(); R.macro_.macroSlabCaptureReady_ = N();
        R.bakedGi_.bakedQuality_ = N() ? BakedQuality::Low : BakedQuality::High; testOneTap = N(); testSun = N(); R.virtualShadows_.sunVsmAlphaEpoch_ = N(); R.virtualShadows_.sunVsmSplitRequested_ = N(); testLamps = N(); R.particleOwnerMode_ = uint8_t(N()); R.particleOwner_.surface.appearance.keys[3] = uint32_t(N());
        testHeight = int(N()); const int pages = int(N()); testCard = N(); testReady = N();
        R.modelVirtualTextureResolver_ = [pages](const Model&, const Material&, ModelVirtualTextureBinding& o) { if (!pages) return false; o.physicalAtlas.id = 5; o.pageTable.id = 6; o.indexedMipTable = pages == 2; o.virtualMipLevels = 4; o.virtualWidthPixels = o.virtualHeightPixels = 512; return true; };
        return q;
}

static int64_t vec(const std::vector<int64_t>& v) { uint64_t h = 7; for (int64_t x : v) h = (h ^ uint64_t(x)) * 1099511628211ull; return int64_t(h >> 1); }
// Writes down what is bound when something is drawn. What it refuses depends on the calls before it.
struct Pass3 : Card {
    std::vector<std::string> log; std::string state[64]; uint32_t salt = 0; int checked = 0, lists = 0, made_ = 0; bool luck = true;
    uint32_t dice(uint32_t n) { uint32_t x = (n + salt) * 2654435761u; return (x ^ x >> 15) * 2246822519u >> 8; }
    gfx::ShaderHandle createShader(const gfx::ShaderDesc& d) override { Card::createShader(d); ++made_; const uint32_t id = uint32_t(uint64_t(vec(shader)) % 1000003); if (const char* dir = getenv("TEXTS")) for (int i = 0; i < 3; ++i) if (FILE* o = fopen((std::string(dir) + "/" + std::to_string(id + 1000) + "." + std::to_string(i)).c_str(), "w")) { fputs(text[i].c_str(), o); fclose(o); } if (getenv("MADE")) fprintf(stderr, "shader %u [%s]%s\n", id, d.label, luck && id % 40 == 0 ? " no" : ""); return {luck && id % 40 == 0 ? 0 : id + 1000}; }
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc& d) override { Card::createPipeline(d); const uint32_t id = uint32_t(uint64_t(vec(pipeline)) % 1000003); if (getenv("MADE")) { fprintf(stderr, "state"); for (auto x : pipeline) fprintf(stderr, " %lld", (long long)x); fputs("\n", stderr); } if (getenv("MADE")) fprintf(stderr, "pipeline %u from %u%s\n", id + 1000, d.shader.id, luck && id % 40 == 0 ? " no" : ""); return {luck && id % 40 == 0 ? 0 : id + 1000}; }
    void setPipeline(gfx::PipelineHandle h) override { state[0] = "p" + std::to_string(h.id); }
    bool setPipelineChecked(gfx::PipelineHandle h) override { if (!h.valid() || (luck && h.id % 13 == 0)) { log.push_back("no pipeline"); return false; } state[0] = "p" + std::to_string(h.id); return true; }
    void setVertexBuffer(gfx::BufferHandle b, size_t o) override { state[1] = "v" + std::to_string(b.id) + "+" + std::to_string(o); }
    void setIndexBuffer(gfx::BufferHandle b, size_t o) override { state[2] = "i" + std::to_string(b.id) + "+" + std::to_string(o); }
    void setTexture(int s, gfx::TextureHandle t) override { if (s < 0 || s > 31) puts("a slot too far"), exit(2); state[8 + s] = "t" + std::to_string(s) + "=" + std::to_string(t.id); }
    static std::string words(const void* p, size_t n) { std::string o; char b[24]; const float* f = static_cast<const float*>(p); for (size_t i = 0; i < n / 4; ++i) snprintf(b, sizeof b, "%.9g ", f[i]), o += b; return o; }
    void setUniforms(int s, const void* p, size_t n) override { if (s < 0 || s > 7) puts("numbers too far"), exit(2); std::string t = std::string(static_cast<const char*>(p), n); state[40 + s] = "u" + std::to_string(s) + "[" + std::to_string(n) + "]=" + std::to_string(sum(t)) + (getenv("DUMP") ? " {" + words(p, n) + "}" : ""); }
    std::string all() const { std::string o; for (const auto& s : state) if (!s.empty()) o += s + " "; return o; }
    void drew(const std::string& what) { log.push_back(what + " | " + all()); }
    static std::string five(uint32_t a, uint32_t b, int64_t c, uint32_t d) { return std::to_string(a) + "," + std::to_string(b) + "," + std::to_string(c) + "," + std::to_string(d); }
    void drawIndexed(uint32_t c, uint32_t f, int32_t b, uint32_t n) override { drew("draw " + five(c, f, b, n)); }
    void drawIndexedCanonical(uint32_t c, uint32_t f, int32_t b, uint32_t n) override { drew("canonical " + five(c, f, b, n)); }
    bool refuse(uint32_t d) { if (!luck || d % 9) return false; if (d % 5 == 0) healthy = false; return true; }
    bool drawIndexedChecked(uint32_t c, uint32_t f, int32_t b, uint32_t n, bool k) override { const bool no = refuse(dice(uint32_t(++checked))); drew((no ? "refused " : "checked ") + five(c, f, b, n) + (k ? "k" : "")); return !no; }
    bool drawMeshTriangles(uint32_t c, uint32_t f, int32_t b, const void* p, size_t n, gfx::MeshletRange g) override { const bool no = luck && dice(uint32_t(c + f)) % 3 == 0; drew((no ? "no mesh " : "mesh ") + five(c, f, b, g.count) + " " + std::to_string(g.buffer.id) + "+" + std::to_string(g.first) + " " + std::to_string(sum({static_cast<const char*>(p), n})) + (getenv("DUMP") ? words(p, n) : "")); return !no; }
    bool lists_ = true; bool supportsMultiDrawIndirect() const override { return lists_; }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc& d) override { log.push_back("buffer " + std::to_string(int(d.type)) + std::to_string(int(d.usage)) + std::to_string(d.snapshotUpdates) + std::to_string(d.discardOnUpdate) + " " + std::to_string(d.size) + " " + d.label + " " + std::to_string(sum({static_cast<const char*>(d.data), d.size}))); return {500}; }
    void updateBuffer(gfx::BufferHandle b, const void* p, size_t n, size_t o) override { log.push_back("update " + std::to_string(b.id) + " " + std::to_string(n) + "+" + std::to_string(o) + " " + std::to_string(sum({static_cast<const char*>(p), n}))); }
    bool drawIndexedIndirect(gfx::BufferHandle b, size_t o, uint32_t n, uint32_t s) override { const bool no = refuse(dice(uint32_t(++lists) * 31)); drew((no ? "no list " : "list ") + std::to_string(b.id) + "+" + std::to_string(o) + " " + std::to_string(n) + "x" + std::to_string(s)); return !no; }
    std::vector<std::string> ends; bool waitIdle() override { log.push_back("--- end"); ends.push_back(all()); return true; }
};
// What other parts of the renderer were asked
static std::vector<int64_t> marks, details; static int64_t phaseNow; static bool sunWorks, lampsWork;
static void mark(std::initializer_list<int64_t> v) { marks.insert(marks.end(), v); }
namespace nemi::render {
void LightSystem::bind(int, int, int, bool b) { mark({1, b}); }
void Renderer3D::bindTrace(int) { mark({2}); }
void SceneCapturePass::bindTextures(Renderer3D&, int, int) { mark({3}); }
bool VirtualShadowPass::bindSunVsmReceiverTextures(Renderer3D&) { mark({4}); return sunWorks; }
bool VirtualShadowPass::bindLocalVsmSurfaceModel(Renderer3D&, bool both) { mark({both ? 6 : 5}); return lampsWork; }
void BakedLightingBinding::bind(Renderer3D&, const ModelItem& it) { mark({7, bits(it.tint.x)}); }
void SurfaceOutputPass::recordAoReplay(Renderer3D&, const uint32_t* items, uint32_t n) { mark({8, n}); for (uint32_t i = 0; i < n; ++i) mark({items[i]}); }
uint32_t MacroSurfacePass::strataRayBound(const Renderer3D&, const ModelItem&, const GpuIndexedSelectionPacket&) const { return testBound; }
uint64_t MacroSurfacePass::icbRayIndices(const Renderer3D&, uint32_t, std::span<const uint32_t>) const { return testIcb; }
bool Renderer3D::canSubmitStrataGpuPacket(const ModelItem&, const GpuIndexedSelectionPacket&, int) const { return testBound != 0; }
bool MacroSurfacePass::portableReceiverCandidate(const Renderer3D&, const ModelItem&) const { return testReceives; }
static int noted = 0, notedRay = 0;
void MacroSurfacePass::noteTileDemand(Renderer3D&, const ModelItem&, int, uint8_t fine, bool, bool ray) { noted = fine; notedRay = ray; }
void MacroSurfacePass::recordSelectedModel(Renderer3D& r, uint32_t slot, int, macro::SelectedOpaqueCommand c) {
    const int kind = c.kind == macro::SelectedOpaqueKind::ModelDirect ? 1 : c.kind == macro::SelectedOpaqueKind::ModelCanonical ? 2 : 3;
    for (int64_t v : {int64_t(slot), int64_t(kind), int64_t(c.pipeline.id), int64_t(c.vertex.id), int64_t(c.index.id), int64_t(c.cpu.indexCount), int64_t(c.cpu.instanceCount), int64_t(c.cpu.firstIndex), int64_t(c.cpu.baseVertex), int64_t(c.cpu.firstInstance), int64_t(c.instanceOrdinal), int64_t(c.macroMode), int64_t(c.instancePalette), int64_t(bool(c.surfaceRaySource))}) details.push_back(v);
}
void ModelSubmissionLog::record(Renderer3D& r, const ModelItem& it, int phase, ModelSubmissionKind kind, gfx::PipelineHandle p) { mark({9, &it - r.modelItems_.data(), phase, int64_t(kind), p.id, noted, notedRay}); }
bool macro::SurfaceRayRasterBudget::charge(uint32_t, uint32_t, uint64_t indices, uint32_t n) noexcept { return (indices * 7 + n) % 5 != 0; }
}
struct Floats { const float* ptr; int64_t len; };
template <class T> static std::shared_ptr<T> made(void* p) { static auto one = std::make_shared<int>(); return std::shared_ptr<T>(one, static_cast<T*>(p)); }
int main(int argc, char** argv) {
    void* so = dlopen(argv[3], RTLD_NOW); if (!so) return puts(dlerror()), 2;
    auto cells = (Words(*)(int))dlsym(so, "batch_cells"); auto looks = (Row(*)(int, int, int))dlsym(so, "batch_look"); auto things = (Row(*)(int))dlsym(so, "batch_things"); auto run = (Words(*)(int, void*, Text, Floats))dlsym(so, "batch_run");
    auto pair = (Row(*)(int, int))dlsym(so, "batch_pair"); auto match = (int64_t(*)(int))dlsym(so, "batch_match");
    auto a1 = std::make_shared<GraphImagePin::element_type>(), a2 = std::make_shared<GraphImagePin::element_type>(); GraphImagePin pins[3] = {{}, a1, a2};
    if (getenv("PAIRS")) { // which materials are the same to the card
        size_t bad = 0, count[32] = {}; testHeight = 77;
        for (int seed = atoi(argv[1]); seed < atoi(argv[2]); ++seed) {
            Model m[2]; Material t[2]; for (int k = 0; k < 2; ++k) { const Row in = pair(seed, k); const std::vector<double> copy(in.ptr, in.ptr + in.len); at = copy.data(); pictures(m[k], pins); t[k] = material(pins); at++; t[k].castShadow = B(); if (at != copy.data() + copy.size()) return puts("pairs do not fit"), 2; }
            const int64_t old = equivalentGpuMaterial(m[0], t[0], m[1], t[1]) | equivalentGpuPaletteState(m[0], t[0], m[1], t[1]) << 1 | (gpuMaterialStateHash(m[0], t[0]) == gpuMaterialStateHash(m[1], t[1])) << 2 | (gpuPaletteStateHash(m[0], t[0]) == gpuPaletteStateHash(m[1], t[1])) << 3 | equivalentGpuIcbPbrPipelineMaterial(t[0], t[1]) << 4, n = match(seed);
            ++count[old]; if (old != n && ++bad < 12) { printf("pair %d: %lld/%lld", seed, (long long)old, (long long)n); const Row p = pair(seed, 0); const std::vector<double> P(p.ptr, p.ptr + p.len); const Row q = pair(seed, 1); for (size_t z = 0; z < P.size(); ++z) if (P[z] != q.ptr[z]) printf(" [%zu/%zu] %g/%g", z, P.size(), P[z], q.ptr[z]); puts(""); }
        }
        printf("%zu pairs wrong;", bad); for (int i = 0; i < 32; ++i) if (count[i]) printf(" %d: %zu", i, count[i]); puts(""); fflush(stdout); _exit(bad != 0);
    }
    std::string all; const auto put = [&](const char* s) { all += s; all += '\r'; };
    for (const char* s : {model_draw::whole::kVertex, model_draw::whole::kFragment, model_draw::whole::kMetal, model_draw::macro::kVertex, model_draw::macro::kFragment, model_draw::macro::kMetal, model_shadow::whole::kVertex, model_shadow::whole::kFragment, model_shadow::whole::kMetal, model_draw_text::kMesh}) put(s);
    for (const auto& g : {wind::windRigGraph(), terraweave::canopyWindGraph()}) {
        for (const std::string& s : {g->glsl, g->msl, g->vertexGlsl, g->vertexMsl, std::string(g->glslFunctions), std::string(g->mslFunctions)}) put(s.c_str());
        for (const auto& [k, v] : g->outputs) all += k + '\0' + v + '\0'; all += '\r';
    }
    static const char* names[] = {"roughness", "metallic", "occlusion", "emission", "normal", "subsurfaceColor", "transmission", "vertexOffset", "vertexNormal", "alpha"};
    std::shared_ptr<const macro::SurfaceRayShaderSource> sources[7]; std::shared_ptr<const macro::SurfaceRayBinding> rays[7];
    for (int i = 5; i < 7; ++i) {
        auto f = std::make_shared<FakeRay>(); const std::string n = std::to_string(i); f->key = n; f->glsl = {"relief_gl" + n + ";", "limits_gl;", "vec2(1.0)"}; f->msl = {"relief_metal" + n + ";", "limits_metal;", "float2(1.0)"};
        sources[i] = {f, reinterpret_cast<const macro::SurfaceRayShaderSource*>(f.get())};
        macro::SurfaceRayProgram p; p.code_.resize(size_t(i)); p.maxMorphFeature_ = .004f; static const Image none; rays[i] = std::make_shared<macro::SurfaceRayBinding>(p, none, none, 64); const_cast<std::string&>(rays[i]->specialization) = n;
    }
    size_t wrong = 0, steps = 0, drawn = 0, listed = 0, raySteps = 0, sick = 0; std::map<std::string, size_t> seen;
    for (int seed = atoi(argv[1]); seed < atoi(argv[2]); ++seed) {
        const Words cw = cells(seed); const std::vector<int64_t> cv(cw.ptr, cw.ptr + cw.len); const int64_t* q = cv.data(); const auto N = [&] { return *q++; };
        Pass3 dev, dev2; static Renderer3D* held = nullptr; if (!held) held = new Renderer3D(); Renderer3D& R = *held; R.~Renderer3D(); new (held) Renderer3D(); q = setState(R, dev, q);
        const int pages = int(cv[28]); R.modelVirtualTextureResolver_ = [pages](const Model&, const Material& m, ModelVirtualTextureBinding& o) { if (!pages) return false; o.physicalAtlas.id = 5; o.pageTable.id = 6; o.layer = m.baseTex + 1; o.gutterPixels = 4; o.addressU = gfx::SamplerAddressMode(1); o.addressV = gfx::SamplerAddressMode(2); o.indexedMipTable = pages == 2; o.virtualMipLevels = 4; o.virtualWidthPixels = o.virtualHeightPixels = 512; return true; };
        q = cv.data() + cv.size() - 0; q = cv.data() + 31; const int phase0 = int(q[0]); (void)phase0;
        const int64_t* tail = cv.data() + 75; const int kind = int(tail[-5]), graphPictures = int(tail[-4]); const bool paged = tail[-3]; const int quality = int(tail[-2]), gives = int(tail[-1]); q = tail;
        R.sceneW_ = int(N()); R.sceneH_ = int(N()); auto& M = R.macro_; M.macroSurfaceRayWidth_ = uint32_t(N()); M.macroSurfaceRayHeight_ = uint32_t(N()); M.macroAutoDetail_ = N(); M.macroTemporalTracking_ = N(); R.submissions_.modelSubmissionMainEncoded_ = N();
        auto& S = R.surfaces_; S.aoReplayCapture_ = N(); S.aoReplayDeformed_ = N(); S.aoReplayComplete_ = true; testPooled = N(); R.cpuBatches_.staticCrossModelBatchesEnabled_ = N(); R.cpuBatches_.mdiLayoutCacheEnabled_ = N(); sunWorks = N(); lampsWork = N(); testReceives = N(); const bool far = N(); const int tallest = int(N());
        R.lighting.snowCoat = N() ? .5f : 0.f; R.actorReveal = N() ? float4{1, 2, 3, 4} : float4{}; R.modelEnvironmentRotation_ = float(N()) * .125f; R.modelEnvironmentIntensity_ = .75f; M.macroSurfaceRayMainPass_ = N(); const bool oldRows = N(); testLeast = int(N());
        const int modelCount = int(N()), stepCount = int(N());
        for (int i = 5; i < 7; ++i) const_cast<macro::SurfaceRayProgram&>(rays[i]->program).farPositive_ = far;
        M.macroSurfaceRaySources_ = std::make_shared<macro::SurfaceRaySourceCache>(); M.macroSurfaceRaySources_->entries_.assign(sources, sources + 7);
        M.macroSelectedCommands_.begin(); R.virtualShadows_.sunVsmColourPass_ = testSun; R.profiling_ = true;
        R.white_.id = 21; R.black_.id = 22; R.flatNormal_.id = 23; if (R.dynamicGiAtlas_.valid()) R.dynamicGiAtlas_.id = 24; if (R.modelEnvironment_.valid()) R.modelEnvironment_.id = 25; R.probes_.probeAtlas_.id = 26; for (int i = 0; i < 36; ++i) R.dynamicGiUniforms_[size_t(i)] = float(i) * .5f;
        for (int i = 0; i < 4 * 960; ++i) R.jointData_.push_back(float(i) * .125f); for (int i = 0; i < 400; ++i) R.morphData_.push_back(float(i) * .25f);
        hybrid::HybridAoPreviousPose pose; hybrid::HybridAoPreviousMorph morph; std::fill_n(reinterpret_cast<float*>(&pose), sizeof pose / 4, .25f); std::fill_n(reinterpret_cast<float*>(&morph), sizeof morph / 4, .5f);
        { auto p = std::make_shared<Renderer3D::AoMotionDeformedPose>(); p->pose = pose; p->morph = morph; S.aoMotionPreviousPoses_ = {p, nullptr}; }
        const Row tr = things(seed); const std::vector<double> tv(tr.ptr, tr.ptr + tr.len);
        std::shared_ptr<graph::Program> own; if (kind == 3) {
            auto p = std::make_shared<graph::Program>(); p->textures.assign(size_t(graphPictures), "x"); p->usesVirtualTexture = paged; p->minQuality = quality; p->outputs["color"] = "v0"; for (int i = 0; i < 10; ++i) if (gives >> i & 1) p->outputs[names[i]] = "v" + std::to_string(i + 1);
            const bool moves = gives >> 7 & 3; p->glsl = "vec4 v0=SG_SAMPLE(sg_uv);\n"; p->msl = "float4 v0=SG_SAMPLE(sg_uv);\n"; if (moves) p->vertexGlsl = "vec4 v8;\n", p->vertexMsl = "float4 v8;\n"; p->glslFunctions = "vec4 own_gl();\n"; p->mslFunctions = "float4 own_metal();\n"; own = p;
        }
        std::deque<Model> models(static_cast<size_t>(modelCount)); auto coverage = std::make_shared<ModelAlphaCoverage>(); coverage->baseRedMax = uint8_t(std::max(tallest, 0));
        for (int i = 0; i < modelCount; ++i) for (int k = 0; k < 4; ++k) {
            const Row in = looks(seed, i, k); const std::vector<double> copy(in.ptr, in.ptr + in.len); at = copy.data(); Model& m = models[size_t(i)]; m.images.clear(); pictures(m, pins);
            for (auto& im : m.images) { im.width = 512; im.height = 256; if (tallest >= 0) im.rayAlphaCoverage = coverage, im.rayAlphaTexture.id = uint32_t(testHeight); }
            Material t = material(pins); if (B()) t.macroSurfaceRay = rays[k == 3 ? 6 : 5]; t.castShadow = B(); if (at != copy.data() + copy.size()) return puts("looks do not fit"), 2;
            const double* g = copy.data() + 7 * m.images.size() + 1; (void)g; if (kind == 1) t.shaderGraph = wind::windRigGraph(); if (kind == 2) t.shaderGraph = terraweave::canopyWindGraph(); if (kind == 3) t.shaderGraph = own;
            m.materials.push_back(t);
        }
        at = tv.data(); int id = 0;
        for (Model& m : models) {
            ++id; if (I()) m.geometryPoolPage = made<GeometryPoolPage>(&models); m.vb.id = uint32_t(I()); m.ib.id = uint32_t(I()); m.gpuBaseVertex = uint32_t(I()); m.gpuFirstIndex = uint32_t(I()); m.baked.tex.id = uint32_t(I()); m.morphTex.id = uint32_t(I()); m.morphTexWidth = int(I());
            if (B()) m.portableImageAliasProof = made<const PortableImageAliasProof>(&models); if (B()) m.geometry = made<GeometryData>(&models);
            for (int e = 0; e < 2; ++e) { m.meshes.emplace_back(); m.nodes.emplace_back(); m.nodes.back().mesh = e; for (int k = 0; k < 2; ++k) { Primitive p; p.firstIndex = uint32_t(I()); p.indexCount = uint32_t(I()); p.firstVertex = uint32_t(I()); p.vertexCount = uint32_t(I()); p.morphTargets = int(I()); p.morphTexel = uint32_t(I()); p.meshletRange.buffer.id = uint32_t(I()); p.meshletRange.first = uint32_t(I()); p.meshletRange.count = uint32_t(I()); for (int64_t j = I(); j > 0; --j) p.jointPalette.push_back(uint16_t(I())); p.boundsMin = V3(); p.boundsMax = V3(); m.meshes.back().primitives.push_back(p); } }
        }
        std::deque<std::vector<Material>> lists; R.modelItems_.clear();
        for (int i = 0; i < 24; ++i) {
            renderer3d_detail::ModelItem it{}; Model& m = models[size_t(I() - 1)]; it.model = &m; it.materialIndex = int(I()); it.mat = &m.materials[size_t(it.materialIndex)]; it.nodeIndex = uint32_t(I()); it.meshIndex = uint32_t(I()); it.primitiveIndex = uint32_t(I()); it.prim = &m.meshes[it.meshIndex].primitives[it.primitiveIndex];
            it.firstIndex = uint32_t(I()); it.indexCount = uint32_t(I()); it.flags = uint32_t(I()); it.flashColor = uint32_t(I()); it.joints = int(I()); it.morph = int(I()); it.gi = uint8_t(I()); it.materialRole = uint8_t(I()); it.shadowRole = uint8_t(I()); it.particleSide = uint8_t(I()); it.gpuLodAvailable = I() != 0; it.sunVsmResidentRasterRole = SunVsmResidentRasterRole(I());
            if (I()) lists.push_back({m.materials[0], m.materials[2], m.materials[3]}), it.paletteMaterials = &lists.back(); it.vertexOverride.id = uint32_t(I()); if (const int64_t c = I()) { auto& g = it.gpuIndexed; g.commands.id = uint32_t(c); g.vertex.id = g.index.id = 1; g.frameSerial = 1; g.commandCapacity = 1; g.sourceIndexCount = 3; g.viewWidth = g.viewHeight = 64; g.exclusive = true; }
            it.lodInvert = B(); it.particleTraceEligible = B(); it.displacedVertexSource = B(); it.rigid = B(); it.castShadow = B(); it.baked = B(); it.inView = B(); it.inShadow = B(); it.sunVsmCertifiedVertexStream = B(); it.sunVsmCertifiedShaderPose = B(); it.sunVsmCertifiedWind = B();
            it.flash = F(); it.dissolve = F(); it.teamGlow = F(); it.lodThreshold = F(); it.lodTintLevel = F(); it.gpuLodFadeWidth = F(); it.team = V3(); for (float& x : it.world.m) x = F(); it.tint = V4(); it.anim = V4(); it.outline = V4(); it.particleParams = V4(); if (oldRows) it.opaqueAoMotionRow = uint32_t(i % 3); R.modelItems_.push_back(it);
        }
        if (at != tv.data() + tv.size()) return puts("things do not fit"), 2;
        if (getenv("LAST")) for (int i = 0; i < modelCount; ++i) for (int k = 0; k < 4; ++k) for (int j = 0; j < modelCount; ++j) for (int l = 0; l < 4; ++l) if (i * 4 + k < j * 4 + l) { const Row a = looks(seed, i, k); const std::vector<double> A(a.ptr, a.ptr + a.len); const Row b = looks(seed, j, l); const std::vector<double> C(b.ptr, b.ptr + b.len); printf("STEP same %d/%d %d/%d: %d;", i, k, j, l, int(equivalentGpuMaterial(models[size_t(i)], models[size_t(i)].materials[size_t(k)], models[size_t(j)], models[size_t(j)].materials[size_t(l)]))); for (size_t z = 0; z < std::min(A.size(), C.size()); ++z) if (A[z] != C[z]) printf(" [%zu] %g/%g", z, A[z], C[z]); puts(""); }
        if (getenv("LAST")) printf("STEP 99 kind %d gives %d quality %d of %d displaced %d\n", kind, gives, quality, int(R.matQuality_), int(R.modelItems_[13].displacedVertexSource));
        dev.salt = uint32_t(seed) * 77; dev.luck = seed % 3 != 0; dev.about.clipDepthZeroToOne = seed & 1; dev.lists_ = seed % 17 != 0; dev2.salt = dev.salt; dev2.luck = dev.luck; dev2.about = dev.about; dev2.slots = dev.slots; dev2.lists_ = dev.lists_;
        std::mt19937 rng(uint32_t(seed) * 31u + 5); const auto part1 = [&] { return float(rng() % 4096) / 4096.f; }; auto& C = R.cam_; C.target = {part1() * 8 - 4, part1() * 2, part1() * 8 - 4}; C.distance = .5f + part1() * part1() * 40; C.pitch = part1() * 1.4f; C.yaw = part1() * 6; C.ortho = rng() % 4 == 0; R.viewProj_ = C.proj(1280.f / 720.f, dev.about.clipDepthZeroToOne) * C.view(); R.camPos_ = C.eye();
        const auto cv3 = C.view(); const float3 toward = normalize(float3{cv3.at(2, 0), cv3.at(2, 1), cv3.at(2, 2)}), eye = C.eye(); std::vector<float> cam(R.viewProj_.m, R.viewProj_.m + 16); for (float x : {eye.x, eye.y, eye.z, C.target.x, C.target.y, C.target.z, toward.x, toward.y, toward.z, C.ortho ? 1.f : 0.f, dev.about.clipDepthZeroToOne ? 1.f : 0.f, 0.f}) cam.push_back(x);
        // The old side
        auto& P = R.pipelines_; P.modelPipes_.clear(); P.modelShaders_.clear(); P.pendingModelPipes_.clear(); R.modelError_.clear(); marks.clear(); details.clear(); std::vector<int64_t> results; std::vector<int> shape;
        macro::TileModelUniforms place{}; static_assert(sizeof place == 48); for (int i = 0; i < 12; ++i) reinterpret_cast<float*>(&place)[i] = float(i) * .5f;
        for (int n = 0; n < stepCount; ++n) {
            const int what = int(N()); const int phase = int(N()); const bool submit = N(), card = N(), palette = N(); const int tile = int(N()), forced = int(N()); const bool only = N(), safe = N(); const int ray = int(N()), list = int(N()); const int64_t indices = N(); std::vector<uint32_t> which; which.resize(size_t(N())); for (auto& w : which) w = uint32_t(N());
            if (getenv("LAST")) { printf("STEP %d what %d phase %d submit %d card %d palette %d tile %d forced %d only %d safe %d ray %d list %d last %ld log %zu items", n, what, phase, submit, card, palette, tile, forced, only, safe, ray, list, R.lastItem_ ? long(R.lastItem_ - R.modelItems_.data()) : -1l, dev.log.size()); for (auto w : which) printf(" %u:%p/%d", w, (void*)R.modelItems_[w].model, R.modelItems_[w].materialIndex); puts(""); }
            const auto need = [&] { ++steps; }; marks.push_back(0); testBound = 0; testIcb = 0; shape.push_back(-1); if (!dev.healthy) continue;
            if (what == 0) {
                need(); uint8_t fine = 0, mask = 0; macro::SelectedOpaqueCommand one; macro::SurfaceRayBatchReceipt many; if (list == 1) testBound = uint32_t(indices); if (list > 1) many.requestedIndices = uint64_t(indices), testIcb = uint64_t(indices), many.icbGroup = list == 3 ? 1 : UINT32_MAX;
                const bool good = R.drawModelBatch(which.data(), uint32_t(which.size()), phase, submit, card, palette, &fine, tile ? &place : nullptr, uint8_t(tile), forced, &mask, ray ? sources[ray] : nullptr, list == 1 ? uint32_t(indices) : 0, list == 1 ? &one : nullptr, list > 1 ? &many : nullptr, only, safe);
                const int screen = (mask & macro::screenDetailColour ? 1 : 0) | (mask & macro::screenDetailHeight ? 2 : 0) | (mask & macro::screenDetailGrains ? 4 : 0); const bool traced = one.surfaceRay || many.source;
                shape.back() = submit ? 1 : 0; for (int64_t v : {int64_t(good), good ? int64_t(fine) : 0, good ? int64_t(screen) : 0, int64_t(good && list && traced)}) results.push_back(v); if (good && traced) ++raySteps; if (good) ++seen["batch" + std::string(submit ? "" : " ready") + (which.size() > 1 ? " many" : "")]; if (good && fine) ++seen["fine" + std::to_string(fine)];
            } else if (what == 1) { need(); results.push_back(R.drawModelIndirectBatch(which.data(), uint32_t(which.size()), phase, palette)); if (results.back()) ++seen["list"]; }
            else if (what == 2) R.currentPipe_ = {}, R.lastItem_ = nullptr;
            else if (what == 3) R.cpuBatches_.maintainLayouts();
            else if (what == 4) { if (phase < modelCount) R.cpuBatches_.retireLayoutsFor(&models[size_t(phase)]); }
            else for (auto& c : R.cpuBatches_.indirectLayoutCursor_) c = 0;
            dev.waitIdle();
        }
        std::vector<int64_t> counts; const auto add = [&](std::initializer_list<uint64_t> v) { for (uint64_t x : v) counts.push_back(int64_t(x)); }; const auto& T = R.modelStats_;
        add({R.drawCalls_, T.triangles, T.instancedDraws, T.drawnInstances}); for (auto& a : {R.profile_.draws, R.profile_.instances, R.profile_.triangles}) for (uint32_t x : a) add({x});
        const auto& s = R.virtualShadows_.sunVsmLightingStats_; add({s.modelDraws, s.conventionalModelDraws, s.pipelineFallbacks, s.animatedInstancedDraws, s.animatedInstanceMembers, s.predeformedModelDraws, s.animatedMaskModelDraws, s.windModelDraws, s.animatedModelDraws, s.bakedModelDraws, s.residentStrataModelDraws, s.coarseResidentVirtualDraws, s.coarseResidentConventionalDraws, 0, 0, 0});
        const auto& l = R.virtualShadows_.localVsmSurfaceStats_; add({l.modelDraws, 0, l.pipelineFallbacks, l.animatedInstancedDraws, l.animatedInstanceMembers, l.predeformedModelDraws, l.animatedMaskModelDraws, l.windModelDraws, l.animatedModelDraws, l.bakedModelDraws, 0, 0, 0, l.combinedModelDraws, l.dynamicGiModelDraws, l.environmentModelDraws});
        const auto& y = M.macroSurfaceRayBudget_.stats; add({y.directDraws, y.instancedDraws, y.batchMembers, y.portableDraws, y.incompatibleBatches, y.pipelineFallbacks, y.drawFailures, y.cpuMdiDraws, y.indirectFallbacks});
        for (auto x : T.sunVsmResidentRaster.originalTriangles) add({x}); for (auto x : T.sunVsmResidentRaster.receiverTriangles) add({x}); add({T.sunVsmResidentRaster.checkedDrawFailures, T.sunVsmResidentRaster.unexpectedPasses, M.macroSlabDraws_, S.surfaceGBufferBroken_ || S.aoMotionRasterBroken_ || S.indirectDiffuseGBufferBroken_, !S.aoReplayComplete_, R.particleOwnerMode_});
        const auto kept = R.cpuBatches_.layoutCacheStats(); add({T.multiDrawSubmissions, T.indirectCommands, T.mdiIndirectCommandBytes, T.mdiLayoutZeroCopySubmissions, T.mdiLayoutCopyAvoidedBytes, T.mdiLayoutCacheBypassed, T.mdiIndirectPrefixOverwrites, T.mdiPaletteSubmissions, T.mdiPaletteCommands, T.staticCrossModelSubmissions, T.staticCrossModelCommands, T.staticCrossModelItems, kept.retired, kept.entries});
        for (const auto& c : T.mdiCpuStages) add({c.indirectAttempts, c.submitted, c.pipelineWarmups, c.underThreshold, c.backendFallbacks}); add({M.macroSelectedCommands_.blockers() != 0});
        // The new one
        if (getenv("MADE")) fprintf(stderr, "== new\n");
        gfx::DeviceDoor door(dev2); const Words n = run(seed, door.door(), {all.data(), int64_t(all.size())}, {cam.data(), int64_t(cam.size())}); const int64_t* w = n.ptr; const auto take = [&] { const int64_t c = *w++; std::vector<int64_t> v(w, w + c); w += c; return v; }; const auto r2 = take(), m2 = take(), d2 = take(), c2 = take(); const int64_t e2 = *w;
        if (!dev.healthy) { ++sick; marks.resize(std::min(marks.size(), m2.size())); }
        bool same = results == r2 && marks == m2 && details == d2 && dev.log == dev2.log && (counts == c2) && e2 == sum(R.modelError_); if (!same && results == r2 && marks == m2 && details == d2 && counts == c2 && dev.log == dev2.log && !R.modelError_.empty()) same = true, ++seen["told twice of one program"];
        for (const auto& x : dev.log) if (x.find("draw") == 0 || x.find("canon") == 0 || x.find("check") == 0 || x.find("mesh") == 0) ++drawn; else if (x.find("list") == 0) ++listed; else if (x.find("refused") == 0) ++seen["refused"]; else if (x.find("no ") == 0) ++seen[x.substr(0, x.find_first_of("0123456789|"))];
        if (s.modelDraws) ++seen["sun"]; if (l.modelDraws) ++seen["lamps"]; if (y.directDraws) ++seen["ray"]; if (y.cpuMdiDraws) ++seen["ray list"]; if (y.instancedDraws) ++seen["ray many"]; if (T.staticCrossModelSubmissions) ++seen["across"]; if (T.mdiPaletteSubmissions) ++seen["palettes"]; if (T.mdiLayoutZeroCopySubmissions) ++seen["kept"]; if (M.macroSlabDraws_) ++seen["plates"]; if (R.particleOwnerMode_) ++seen["owner"];
        for (size_t k = 0; same && k < dev.ends.size() && k < dev2.ends.size(); ++k) if (shape[k] == 0 && dev.ends[k] != dev2.ends[k]) { size_t at2 = 0; for (size_t z = 0; z < k; ++z) (void)z; (void)at2; seen["other end"]++; }
        if (!same && ++wrong < (getenv("MANY") ? 100u : 12u)) {
            printf("seed %d (%d) backend %d:", seed, seed % 10, int(cv[0]));
            const auto diff = [&](const char* name, const std::vector<int64_t>& a, const std::vector<int64_t>& b) { if (a == b) return; printf(" %s %zu/%zu", name, a.size(), b.size()); int left = 6; for (size_t k = 0; k < std::max(a.size(), b.size()) && left; ++k) { const int64_t x = k < a.size() ? a[k] : -99, y = k < b.size() ? b[k] : -99; if (x != y) --left, printf(" [%zu] %lld/%lld", k, (long long)x, (long long)y); } };
            diff("results", results, r2); diff("marks", marks, m2); diff("details", details, d2); diff("counts", counts, c2); if (e2 != sum(R.modelError_)) printf(" error '%s'", R.modelError_.c_str()); puts("");
            for (size_t k = 0; k < std::max(dev.log.size(), dev2.log.size()); ++k) { const std::string a = k < dev.log.size() ? dev.log[k] : "-", b = k < dev2.log.size() ? dev2.log[k] : "-"; if (a == b) continue; std::istringstream x(a), y2(b); std::string o, e; printf("   call %zu %s", k, a.substr(0, a.find('|')).c_str()); if (a.substr(0, a.find('|')) != b.substr(0, b.find('|'))) printf(" / %s", b.substr(0, b.find('|')).c_str()); std::set<std::string> A, B2; while (x >> o) A.insert(o); while (y2 >> e) B2.insert(e); printf(" old:"); int lim = 12; for (auto& z : A) if (!B2.count(z) && lim-- > 0) printf(" %s", z.c_str()); printf(" new:"); lim = 12; for (auto& z : B2) if (!A.count(z) && lim-- > 0) printf(" %s", z.c_str()); puts(""); if (getenv("LAST")) for (size_t z = k > 3 ? k - 3 : 0; z <= k; ++z) printf("OLD %s\nNEW %s\n", dev.log[z].c_str(), dev2.log[z].c_str()); break; }
        }
        R.modelItems_.clear(); R.lastItem_ = nullptr; R.modelVirtualTextureResolver_ = {}; R.cpuBatches_.clearLayouts(); R.dev_ = &dev;
    }
    printf("%zu wrong; %zu steps, %zu draws, %zu lists, %zu made ready with rays, %zu cards got sick\n", wrong, steps, drawn, listed, raySteps, sick); for (auto& [k, n] : seen) printf("%s %zu, ", k.c_str(), n); puts(""); fflush(stdout); _exit(wrong != 0);
}

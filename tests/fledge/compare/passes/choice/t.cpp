// Which program draws a thing: ModelPipelineCache::get of the old C++ against model_choice, model_texts and model_programs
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
static int testHeight; static bool testReady, testCard, testSun, testLamps, testOneTap;
#define residentHeightReliefTexture(...) toHeight()
#define modelVertexOverrideGpuReady(...) testReady
namespace nemi::render::macro { static gfx::TextureHandle toHeight() { return {uint32_t(testHeight)}; } }
#include "engine/render/Renderer3DPipelines.cpp"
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
        pipeline = {sum(d.label), d.shader.id, int64_t(d.stride), int64_t(d.indexType), int64_t(d.cull), int64_t(d.blend), d.depthOnly, d.depthWrite, d.colorWrite, d.depthEqualOnly, bits(d.depthBiasConstant), bits(d.depthBiasSlope), d.colorAttachmentCount, int64_t(d.colorFormat)};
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
        for (int64_t n = I(); n > 0; --n) I(); for (int64_t n = I(); n > 0; --n) I();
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

// Makes programs beside the frame: which of them are ready depends on the frame alone.
struct Slow : Recorder {
    int slots = 16, frame = 0; std::vector<std::string> log; std::multiset<uint32_t> alive; std::map<uint32_t, int> due; size_t destroyed = 0, twice = 0; uint32_t salt = 0; bool luck = true;
    int maxFragmentTextureSlots() const override { return slots; }
    uint32_t dice(uint32_t n) { uint32_t x = (n + salt) * 2654435761u; return (x ^ x >> 15) * 2246822519u >> 8; }
    gfx::Device::ShaderJob createShaderAsync(const gfx::ShaderDesc& d) override {
        const uint32_t id = ++next; const int ready = frame + int(dice(id) % 3); const bool bad = luck && dice(id * 7) % 100 < 2; if (!bad) alive.insert(id);
        std::string head; std::istringstream in(d.glslVertex); for (std::string l; std::getline(in, l) && l.rfind("#define ", 0) == 0;) head += l.substr(8) + ";"; log.push_back("shader " + head + " " + std::string(d.label) + " " + std::to_string(sum(d.glslVertex)) + " " + std::to_string(sum(d.glslFragment)) + " " + std::to_string(sum(about.backend == gfx::Backend::Metal ? d.msl : "")) + " " + std::to_string(d.textureSlots) + " " + std::to_string(d.uniformSlots) + (d.linearTarget ? " linear" : ""));
        return [=, this](gfx::ShaderHandle& out) { if (frame < ready) return false; error = "no luck"; out.id = bad ? 0 : id; return true; };
    }
    gfx::Device::PipelineJob createPipelineAsync(const gfx::PipelineDesc& d) override {
        const uint32_t id = ++next; const int ready = frame + int(dice(id) % 3); const bool bad = luck && dice(id * 5) % 100 < 2; if (!bad) alive.insert(id);
        log.push_back("pipeline " + std::string(d.label) + " " + std::to_string(d.shader.id) + " " + std::to_string(int(d.cull)) + " " + std::to_string(int(d.blend)) + " " + std::to_string(d.depthWrite) + std::to_string(d.colorWrite) + std::to_string(d.depthOnly) + std::to_string(d.colorAttachmentCount) + " " + std::to_string(int(d.colorFormat)));
        return [=, this](gfx::PipelineHandle& out) { if (frame < ready) return false; error = "no pipeline"; out.id = bad ? 0 : id; return true; };
    }
    PipelineColorWarmStatus warmPipelineColorStatus(gfx::PipelineHandle h, gfx::PixelFormat f) override {
        if (f != gfx::PixelFormat::RGBA16F) puts("another format"); const uint32_t x = dice(h.id * 3); if (!due.count(h.id)) due[h.id] = frame + int(x % 3); if (frame < due[h.id]) return PipelineColorWarmStatus::Pending;
        error = "no light"; return luck && x / 3 % 100 < 2 ? PipelineColorWarmStatus::Failed : PipelineColorWarmStatus::Ready;
    }
    void gone(uint32_t id) { const auto i = alive.find(id); if (i == alive.end()) ++twice; else alive.erase(i), ++destroyed; }
    void destroyShader(gfx::ShaderHandle h) override { gone(h.id); } void destroyPipeline(gfx::PipelineHandle h) override { gone(h.id); }
    bool waitIdle() override { ++frame; return true; } bool waitForResourceIdle() override { return true; }
    int marks = 0; uint64_t beginResourceRetirement() override { return marks++ ? 77 : 0; } bool resourceRetirementComplete(uint64_t) override { return marks > 1; }
};
static int warms(void* so, int from, int to, const std::string& all, const GraphImagePin* pins) {
    auto cells = (Words(*)(int))dlsym(so, "warm_cells"); auto looks = (Row(*)(int, int))dlsym(so, "warm_look"); auto words = (Words(*)(int, void*, Text))dlsym(so, "warm_words"); size_t wrong = 0, programs = 0, loose = 0, more = 0; std::map<int, int> ends;
    for (int seed = from; seed < to; ++seed) {
        const Words cw = cells(seed); std::vector<int64_t> cv(cw.ptr, cw.ptr + cw.len); const int64_t* w = cv.data() + cv.size() - 13;
        Model m; for (int64_t i = 0; i < w[12]; ++i) { const Row in = looks(seed, int(i)); std::vector<double> copy(in.ptr, in.ptr + in.len); at = copy.data(); m.images.clear(); pictures(m, pins); Material t = material(pins); m.materials.push_back(t); }
        Card about; Slow dev, dev2; static Renderer3D* held = nullptr; if (!held) held = new Renderer3D(); Renderer3D& R = *held; setState(R, about, cv.data()); const bool rooms = R.pipelines_.warmProbeVariant_; R.pipelines_.warmProbeVariant_ = false;
        R.probes_.reflectionProbesEnabled_ = rooms; R.probes_.reflectionProbes_.assign(rooms ? 1 : 0, {});
        dev.about = dev2.about = about.about; dev.slots = dev2.slots = about.slots; dev.salt = dev2.salt = uint32_t(seed); dev.luck = dev2.luck = seed % 3 != 0; R.dev_ = &dev;
        if (w[8]) m.skins.emplace_back(); if (w[9]) m.baked.tex.id = 3; m.meshes.emplace_back(); if (w[10]) m.meshes[0].lods.emplace_back(); if (w[11]) m.meshes[0].materialBatches.emplace_back();
        m.nodes.emplace_back(); m.nodes.back().mesh = 0;
        auto& P = R.pipelines_; P.modelPipes_.clear(); P.modelShaders_.clear(); P.pendingModelPipes_.clear(); P.pendingColorWarms_.clear(); P.failedColorWarms_.clear(); P.colorWarmPollAttempts_ = P.colorWarmReady_ = P.colorWarmFailed_ = 0; R.modelError_.clear();
        P.warmVariants_ = {w[4] != 0, w[5] != 0, w[6] != 0, w[7] != 0}; const ModelPipelineCache::PipelineWarmForms f{w[0] != 0, w[1] != 0, w[2] != 0, w[3] != 0};
        std::vector<int64_t> o; for (int frame = 0; frame < 12; ++frame) {
            o.push_back(int64_t(P.warmChecked(R, m, &m.materials, f))); o.push_back(P.pollPendingJobs(R)); const auto n = P.gpuWarmStats(); for (uint64_t v : {uint64_t(n.shaderJobs), uint64_t(n.pipelineJobs), uint64_t(n.colorVariants), n.colorPollAttempts, n.colorVariantsReady, n.colorVariantsFailed}) o.push_back(int64_t(v));
            o.push_back(sum(R.modelError_)); dev.waitIdle();
        }
        ++ends[int(o[99])]; o.push_back(0);
        gfx::DeviceDoor door(dev2); const Words n = words(seed, door.door(), {all.data(), int64_t(all.size())}); std::vector<int64_t> v(n.ptr, n.ptr + n.len); programs += dev.log.size();
        const bool clean = dev2.alive.empty() && !dev2.twice;
        const auto set = [](const std::vector<std::string>& log) { std::vector<std::string> texts; std::set<std::string> out; std::map<int, std::string> by; int id = 100; for (const auto& l : log) { ++id; if (l[0] == 's') by[id] = l, out.insert(l); else { const size_t a = l.find_last_of(' ', l.size()); (void)a; std::istringstream in(l); std::string word, text; while (in >> word) text += (word.size() == 3 && std::isdigit(word[0]) && by.count(std::stoi(word)) ? by[std::stoi(word)] : word) + " "; out.insert(text); } } return out; };
        bool same = v == o && dev.log == dev2.log; if (!same && seed % 3 == 0) { const auto a = set(dev.log), b = set(dev2.log); ++loose; same = std::includes(b.begin(), b.end(), a.begin(), a.end()); for (const auto& x : b) if (!a.count(x)) { ++more; const bool blended = x[0] == 'p' && [&] { std::istringstream in(x.substr(0, x.size() - 1)); std::vector<std::string> f; for (std::string y; in >> y;) f.push_back(y); return f[f.size() - 3] != "0"; }(); if (!(blended && w[9] && w[1]) && x.find("SELECTION_MASK") == std::string::npos) same = false, printf("  not known: %s\n", x.c_str()); } }
        if ((!same || !clean) && ++wrong < 12) {
            printf("seed %d: %zu/%zu words, %zu/%zu calls, %zu left, %zu twice\n", seed, o.size(), v.size(), dev.log.size(), dev2.log.size(), dev2.alive.size(), dev2.twice);
            for (size_t k = 0; k < std::max(dev.log.size(), dev2.log.size()); ++k) { const std::string a = k < dev.log.size() ? dev.log[k] : "-", b = k < dev2.log.size() ? dev2.log[k] : "-"; if (a != b) { printf("  call %zu\n    old %s\n    new %s\n", k, a.c_str(), b.c_str()); break; } }
            for (size_t k = 0; k < std::min(v.size(), o.size()); ++k) if (v[k] != o[k]) { printf("  frame %zu number %zu old %lld new %lld (%s)\n", k / 9, k % 9, (long long)o[k], (long long)v[k], R.modelError_.c_str()); break; }
        }
        R.modelVirtualTextureResolver_ = {}; P.modelPipes_.clear(); P.modelShaders_.clear(); P.pendingModelPipes_.clear(); P.pendingColorWarms_.clear(); R.probes_.reflectionProbesEnabled_ = false; R.probes_.reflectionProbes_.clear();
    }
    printf("%zu wrong; %zu shaders and pipelines; %zu cases by sets, %zu more programs for kept clips", wrong, programs, loose, more); for (auto& [k, n] : ends) printf(", %d ended %s", n, k == 0 ? "ready" : k == 1 ? "later" : "failed"); puts(""); fflush(stdout); _exit(wrong != 0);
}
int main(int argc, char** argv) {
    void* so = dlopen(argv[3], RTLD_NOW); if (!so) return puts(dlerror()), 2;
    auto cells = (Words(*)(int))dlsym(so, "choice_cells"); auto looks = (Row(*)(int))dlsym(so, "choice_look"); auto words = (Words(*)(int, Text))dlsym(so, "choice_words");
    auto a1 = std::make_shared<GraphImagePin::element_type>(), a2 = std::make_shared<GraphImagePin::element_type>(); GraphImagePin pins[3] = {{}, a1, a2};
    std::string all; const auto put = [&](const char* s) { all += s; all += '\r'; };
    using namespace nemi::render;
    for (const char* s : {model_draw::whole::kVertex, model_draw::whole::kFragment, model_draw::whole::kMetal, model_draw::macro::kVertex, model_draw::macro::kFragment, model_draw::macro::kMetal, model_shadow::whole::kVertex, model_shadow::whole::kFragment, model_shadow::whole::kMetal, model_draw_text::kMesh}) put(s);
    for (const auto& g : {wind::windRigGraph(), terraweave::canopyWindGraph()}) {
        for (const std::string& s : {g->glsl, g->msl, g->vertexGlsl, g->vertexMsl, std::string(g->glslFunctions), std::string(g->mslFunctions)}) put(s.c_str());
        for (const auto& [k, v] : g->outputs) all += k + '\0' + v + '\0'; all += '\r';
    }
    printf("wind: %zu pictures, quality %d; canopy: %zu, %d\n", wind::windRigGraph()->textures.size(), wind::windRigGraph()->minQuality, terraweave::canopyWindGraph()->textures.size(), terraweave::canopyWindGraph()->minQuality);
    static const char* names[] = {"roughness", "metallic", "occlusion", "emission", "normal", "subsurfaceColor", "transmission", "vertexOffset", "vertexNormal", "alpha"};
    auto fake = std::make_shared<FakeRay>(); fake->glsl = {"relief_gl;", "limits_gl;", "vec2(1.0)"}; fake->msl = {"relief_metal;", "limits_metal;", "float2(1.0)"};
    const std::shared_ptr<const macro::SurfaceRayShaderSource> ray(fake, reinterpret_cast<const macro::SurfaceRayShaderSource*>(fake.get()));
    if (argc > 4) return warms(so, atoi(argv[1]), atoi(argv[2]), all, pins);
    size_t wrong = 0, drawn = 0, none = 0, trouble = 0; std::map<std::string, int> seen;
    uint64_t h = 1469598103934665603ull, plain = h;
    for (int seed = atoi(argv[1]); seed < atoi(argv[2]); ++seed) {
        const Row in = looks(seed); std::vector<double> copy(in.ptr, in.ptr + in.len); at = copy.data();
        Model m; pictures(m, pins);
        Material t = material(pins);
        if (at != copy.data() + copy.size()) return puts("looks do not fit"), 2;
        const Words cw = cells(seed); std::vector<int64_t> cv(cw.ptr, cw.ptr + cw.len); const int64_t* q = cv.data(); const auto N = [&] { return *q++; };
        Card dev; static Renderer3D* held = nullptr; if (!held) held = new Renderer3D(); Renderer3D& R = *held; q = setState(R, dev, q);
        const int phase = int(N()); const bool many = N(), card = N(), palette = N(), fine = N(), close = N(); const int screen = int(N()), tile = int(N()), forced = int(N()); const bool checked = N(), hasRay = N(), sun = N(), lamps = N();
        renderer3d_detail::ModelItem it{}; it.model = &m; it.mat = &t; static const Primitive prim{}; it.prim = &prim; const std::vector<Material> list{t};
        it.joints = int(N()); it.baked = N(); it.morph = int(N()); it.gi = uint8_t(N()); it.tint = {1, 1, 1, float(N()) * .01f}; it.flags = uint32_t(N()); it.lodThreshold = float(N()) * .01f; it.lodInvert = N(); it.gpuLodFadeWidth = float(N()) * .01f; it.gpuLodAvailable = N() != 0;
        if (N()) it.paletteMaterials = &list; it.vertexOverride.id = uint32_t(N()); it.particleSide = uint8_t(N()); it.particleTraceEligible = N(); it.rigid = N(); it.dissolve = float(N()) * .01f; it.sunVsmCertifiedVertexStream = N(); it.sunVsmCertifiedShaderPose = N(); it.sunVsmCertifiedWind = N(); it.displacedVertexSource = N(); it.inView = N(); it.materialRole = uint8_t(N()); it.shadowRole = uint8_t(N());
        const uint32_t chosen = uint32_t(N()); if (chosen) { auto& c = it.gpuIndexed; c.commands.id = chosen; c.vertex.id = c.index.id = 1; c.frameSerial = 1; c.commandCapacity = 1; c.sourceIndexCount = 3; c.viewWidth = c.viewHeight = 64; c.exclusive = true; } it.nodeIndex = uint32_t(N()); it.meshIndex = uint32_t(N());
        for (int i = 0; i < 2; ++i) { m.nodes.emplace_back(); m.nodes.back().mesh = i; }
        const int kind = int(N()), pictures = int(N()); const bool paged = N(); const int quality = int(N()), gives = int(N());
        if (q != cv.data() + cv.size()) return puts("cells do not fit"), 2;
        if (kind == 1) t.shaderGraph = wind::windRigGraph(); if (kind == 2) t.shaderGraph = terraweave::canopyWindGraph();
        if (kind == 3) {
            auto p = std::make_shared<graph::Program>(); p->textures.assign(size_t(pictures), "x"); p->usesVirtualTexture = paged; p->minQuality = quality; p->outputs["color"] = "v0"; for (int i = 0; i < 10; ++i) if (gives >> i & 1) p->outputs[names[i]] = "v" + std::to_string(i + 1);
            const bool moves = gives >> 7 & 3; p->glsl = "vec4 v0=SG_SAMPLE(sg_uv);\n"; p->msl = "float4 v0=SG_SAMPLE(sg_uv);\n"; if (moves) p->vertexGlsl = "vec4 v8;\n", p->vertexMsl = "float4 v8;\n"; p->glslFunctions = "vec4 own_gl();\n"; p->mslFunctions = "float4 own_metal();\n"; t.shaderGraph = p;
        }
        auto& P = R.pipelines_; P.modelPipes_.clear(); P.modelShaders_.clear(); P.pendingModelPipes_.clear(); R.macro_.macroRefusals_.clear(); R.modelError_.clear();
        uint8_t applied = 0, mask = 0; bool slab = false; mask = uint8_t((screen & 1 ? macro::screenDetailColour : 0) | (screen & 2 ? macro::screenDetailHeight : 0) | (screen & 4 ? macro::screenDetailGrains : 0));
        const auto pipe = P.get(R, it, phase, many, card, palette, fine, &applied, close, uint8_t(tile), forced, mask, &slab, hasRay ? ray : nullptr, checked, sun, lamps);
        std::string why; for (const auto& [k, n] : R.macro_.macroRefusals_) for (uint64_t i = 0; i < n; ++i) why += (why.empty() ? "" : " ") + k;
        std::vector<int64_t> w{sum(why)};
        if (dev.made) { ++drawn; w.push_back(sum("")); w.push_back(applied); w.push_back(slab); w.insert(w.end(), dev.shader.begin(), dev.shader.end()); w.insert(w.end(), dev.pipeline.begin(), dev.pipeline.end());
            ++seen["fine" + std::to_string(applied)]; if (slab) ++seen["plate"]; if (sun) ++seen["sun"]; if (lamps) ++seen["lamps"]; if (hasRay) ++seen["ray"]; if (tile) ++seen["tile"]; if (checked) ++seen["checked"]; if (t.shaderGraph) ++seen["graph" + std::to_string(kind)]; if (it.particleSide) ++seen["side"]; if (cv[8]) ++seen["extra"]; if (cv[9]) ++seen["capture"]; }
        else if (!R.modelError_.empty()) ++trouble, w.push_back(sum(R.modelError_)); else ++none, w.push_back(-1);
        const Words n = words(seed, {all.data(), int64_t(all.size())}); const std::vector<int64_t> v(n.ptr, n.ptr + n.len); for (auto x : w) h = (h ^ uint64_t(x)) * 1099511628211ull; for (size_t k = 0; k < w.size(); ++k) if (k < 4 || k > 6) plain = (plain ^ uint64_t(w[k])) * 1099511628211ull;
        if (v != w && ++wrong < 25) { printf("seed %d (%d) old %zu new %zu words:", seed, seed % 10, w.size(), v.size()); int left = 8; for (size_t k = 0; k < std::max(v.size(), w.size()) && left; ++k) if (k >= v.size() || k >= w.size() || v[k] != w[k]) --left, printf(" [%zu] %lld/%lld", k, k < w.size() ? (long long)w[k] : -9, k < v.size() ? (long long)v[k] : -9); printf(" why '%s' error '%s'\n", why.c_str(), R.modelError_.c_str()); }
        if (v != w && getenv("DUMP")) for (int i = 0; i < 3; ++i) { auto f = (Text(*)(int, int, Text))dlsym(so, "choice_text"); const Text x = f(seed, i, {all.data(), int64_t(all.size())}); std::ofstream("new" + std::to_string(i), std::ios::binary).write(x.ptr, x.len); std::ofstream("old" + std::to_string(i)) << dev.text[i]; }
        R.modelVirtualTextureResolver_ = {}; P.modelPipes_.clear(); P.modelShaders_.clear();
    }
    printf("%zu wrong; %zu drawn, %zu not, %zu refused with a message; sums %016llx, without texts %016llx\n", wrong, drawn, none, trouble, (unsigned long long)h, (unsigned long long)plain); for (auto& [k, n] : seen) printf("%s %d, ", k.c_str(), n); puts(""); if (getenv("DUMP")) { static const char* n[] = {"backend","slots","instances","quality","main","aside","lit","mask","extra","capture","around","sky","rooms","view","calls","again","depth_first","rays","plates","coarse","one_tap","sun_pages","sun_cuts","sun_split","lamp_pages","owner","owner_grains","heights","pages","card_fine","stream_ready","phase","many","card","palette","fine","close","screen","tile","forced","checked","ray","sun","lamps","joints","baked","shapes","light","tint","flags","fade","fades_out","card_fade","card_count","looks","stream","side","traced","rigid","burnt","sure_stream","sure_pose","sure_wind","bends","in_view","colour_role","shadow_role","chosen","node","mesh","graph","graph_pictures","graph_paged","graph_quality","graph_gives"}; const Words x = cells(atoi(argv[1])); for (int i = 0; i < x.len; ++i) if (x.ptr[i]) printf("%s=%d ", n[i], int(x.ptr[i])); puts(""); } fflush(stdout); _exit(wrong != 0);
}

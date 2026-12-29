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
#include <list>
#include <map>
#include <memory>
#include <mutex>
#include <numbers>
#include <optional>
#include <queue>
#include <random>
#include <set>
#include <span>
#include <sstream>
#include <string>
#include <thread>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>
#include <dlfcn.h>
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/data/Json.h"
#define private public
#include "engine/render/Renderer3D.h"
#undef private
#include "engine/render/MobileGlslPolicy.h"
#include "engine/render/Renderer3DRipples.cpp"
#include "engine/render/Renderer3DTransparent.cpp"
using namespace nemi; using namespace nemi::render;
struct Row { const double* ptr; int64_t len; }; struct Words { int64_t* ptr; int64_t len; }; struct Text { const char* ptr; int64_t len; };
static uint64_t sum(const void* p, size_t n) { uint64_t h = 14695981039346656037ull; for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 1099511628211ull; return h >> 20; }
static std::string S(uint64_t v) { return std::to_string(v); }
static bool dump = getenv("DUMP");
struct Dev : gfx::Device {
    gfx::DeviceInfo about; std::string error; std::vector<std::string> log; std::string state[64]; int slots = 16, refuses = 0; bool later = false, coarse = false, healthy = true;
    uint32_t next = 1000, calls = 0; uint64_t fence = 1, done = 0, frame = 0; std::vector<std::pair<uint64_t, uint64_t>> asked; bool open = false;
    std::vector<std::array<int, 3>> plan;
    bool accepts() { return !refuses || (++calls * 2654435761u >> 7) % uint32_t(refuses) != 0; }
    void add(std::string s) { log.push_back(std::move(s)); }
    static std::string str(const char* s) { return s && *s ? S(sum(s, strlen(s))) : "-"; }
    const gfx::DeviceInfo& info() const override { return about; } const std::string& lastError() const override { return error; }
    int maxFragmentTextureSlots() const override { return slots; } bool deferredShaderBuild() const override { return later; }
    bool supports(gfx::PixelFormat f) const override { return f != gfx::PixelFormat::RGBA32F || !coarse; }
    bool supportsCompute() const override { return true; } bool supportsGlesComputeResources(uint32_t, uint32_t) const override { return true; } bool supportsStorageTexture(gfx::PixelFormat, gfx::TextureDimension) const override { return true; }
    gfx::ShaderHandle createShader(const gfx::ShaderDesc& d) override {
        const bool yes = accepts(); add("shader " + str(d.glslVertex) + " " + str(d.glslFragment) + " " + (about.backend == gfx::Backend::Metal ? str(d.msl) : "") + " " + S(d.textureSlots) + S(d.uniformSlots) + S(d.requireLinkedProgram) + S(d.linearTarget) + " " + (d.label ? d.label : "") + (yes ? "" : " no"));
        return {yes ? ++next : 0};
    }
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc& d) override {
        const bool yes = accepts(); std::string s = "pipeline " + S(d.shader.id) + " " + S(d.stride) + " " + S(int(d.indexType)) + S(int(d.cull)) + S(int(d.blend)) + S(d.depthTest) + S(d.depthWrite) + S(d.colorWrite) + S(d.depthOnly);
        for (int i = 0; i < d.attrCount; ++i) s += " " + S(d.attrs[i].location) + "," + S(int(d.attrs[i].format)) + "," + S(d.attrs[i].offset);
        add(s + (yes ? "" : " no")); return {yes ? ++next : 0};
    }
    PipelineColorWarmStatus warmPipelineColorStatus(gfx::PipelineHandle h, gfx::PixelFormat f) override {
        const uint32_t x = uint32_t(h.id * 31 + frame * 7) * 2654435761u >> 9; const int r = !refuses || x % 3 ? 0 : x % 5 == 0 ? 2 : 1; add("warm " + S(h.id) + " " + S(int(f)) + " " + S(r)); return PipelineColorWarmStatus(r);
    }
    void destroyShader(gfx::ShaderHandle h) override { add("shader gone " + S(h.id)); } void destroyPipeline(gfx::PipelineHandle h) override { add("pipeline gone " + S(h.id)); }
    void destroyBuffer(gfx::BufferHandle h) override { add("buffer gone " + S(h.id)); } void destroyTexture(gfx::TextureHandle h) override { add("texture gone " + S(h.id)); } void destroyCompute(gfx::ComputeHandle h) override { add("kernel gone " + S(h.id)); }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc& d) override { const bool yes = accepts(); add("buffer " + S(int(d.type)) + S(int(d.usage)) + " " + S(d.size) + " " + d.label + (yes ? "" : " no")); return {yes ? ++next : 0}; }
    void updateBuffer(gfx::BufferHandle, const void*, size_t, size_t) override { add("plain write"); }
    bool updateStorageBufferChecked(gfx::BufferHandle b, const void* p, size_t n, size_t o) override { const bool yes = accepts(); add("write " + S(b.id) + " " + S(n) + "+" + S(o) + " " + S(sum(p, n)) + (yes ? "" : " no")); return yes; }
    gfx::TextureHandle createTexture(const gfx::TextureDesc& d) override { const bool yes = accepts(); add("texture " + S(d.width) + "x" + S(d.height) + " " + S(int(d.format)) + S(int(d.filter)) + S(d.storage) + S(d.renderTarget) + " " + d.label + (yes ? "" : " no")); return {yes ? ++next : 0}; }
    void updateTexture(gfx::TextureHandle, int, int, int, int, const void*, int) override { add("plain picture"); }
    bool updateTextureRegion(gfx::TextureHandle t, const gfx::TextureUploadDesc& d) override {
        const bool yes = accepts(); uint64_t h = 0; for (int y = 0; y < d.height; ++y) h = h * 31 + sum(static_cast<const char*>(d.data) + size_t(y) * size_t(d.rowPitchBytes), size_t(d.width) * 16);
        add("region " + S(t.id) + " " + S(d.x) + "," + S(d.y) + " " + S(d.width) + "x" + S(d.height) + " " + S(h) + (yes ? "" : " no")); return yes;
    }
    gfx::ComputeHandle createCompute(const gfx::ComputeDesc& d) override { const bool yes = accepts(); add(std::string("kernel ") + str(d.glsl) + " " + d.label + (yes ? "" : " no")); return {yes ? ++next : 0}; }
    bool beginCompute(gfx::ComputeHandle h) override { const bool yes = accepts(); add("begin " + S(h.id) + (yes ? "" : " no")); return yes; }
    void setComputeBuffer(int s, gfx::BufferHandle b) override { add("cb " + S(s) + " " + S(b.id)); } void setComputeTexture(int s, gfx::TextureHandle b) override { add("ct " + S(s) + " " + S(b.id)); }
    bool bindComputeStorageTexture(int s, gfx::TextureHandle t) override { const bool yes = accepts(); add("ci " + S(s) + " " + S(t.id) + (yes ? "" : " no")); return yes; }
    void setComputeUniforms(const void* p, size_t n) override { add("cu " + S(n) + " " + S(sum(p, n))); }
    bool dispatchChecked(uint32_t x, uint32_t y) override { const bool yes = accepts(); add("dispatch " + S(x) + " " + S(y) + (yes ? "" : " no")); return yes; } void dispatch(uint32_t, uint32_t) override { add("plain dispatch"); } void endCompute() override { add("end"); }
    bool gpuHealthy() const override { return healthy; } uint64_t frameSerial() const override { return fence; } uint64_t gpuSubmissionFence() const override { return fence; } uint64_t gpuCompletedFence() const override { return done; }
    bool beginGpuScope(uint64_t tag) override { const bool yes = accepts(); add("scope " + S(tag) + (yes ? "" : " no")); if (yes) asked.push_back({tag, frame}), open = true; return yes; } void endGpuScope() override { add("scope end"); open = false; }
    std::vector<GpuTiming> takeGpuScopeTimings() override { std::vector<GpuTiming> out; for (size_t i = 0; i < asked.size();) if (asked[i].second + 1 < frame) { out.push_back({asked[i].first, asked[i].first % 7 == 0 ? 2000. : 500., asked[i].first % 5 != 0}); asked.erase(asked.begin() + long(i)); } else ++i; return out; }
    void beginFrame(int, int) override {} void endFrame() override {} void beginPass(const gfx::PassDesc&) override {} void endPass() override {} void setViewport(const gfx::Rect&) override {} void setScissor(const gfx::Rect&) override {}
    void setPipeline(gfx::PipelineHandle h) override { state[0] = "p" + S(h.id); }
    bool setPipelineChecked(gfx::PipelineHandle h) override { const bool yes = accepts(); add("take " + S(h.id) + (yes ? "" : " no")); if (yes) state[0] = "p" + S(h.id); return yes; }
    void setVertexBuffer(gfx::BufferHandle b, size_t o) override { state[1] = "v" + S(b.id) + "+" + S(o); } void setIndexBuffer(gfx::BufferHandle b, size_t o) override { state[2] = "i" + S(b.id) + "+" + S(o); }
    void setTexture(int s, gfx::TextureHandle t) override { state[8 + s] = "t" + S(s) + "=" + S(t.id); }
    void setUniforms(int s, const void* p, size_t n) override { std::string o = "u" + S(s) + "[" + S(n) + "]=" + S(sum(p, n)); if (dump) { char b[24]; for (size_t i = 0; i < n / 4; ++i) snprintf(b, 24, " %.9g", static_cast<const float*>(p)[i]), o += b; } state[40 + s] = o; }
    void drew(std::string s) { for (const auto& x : state) if (!x.empty()) s += " " + x; add(std::move(s)); }
    void draw(uint32_t, uint32_t) override { drew("plain"); } void drawIndexed(uint32_t c, uint32_t f, int32_t b, uint32_t n) override { drew("draw " + S(c) + "," + S(f) + "," + S(uint64_t(b)) + "," + S(n)); }
    bool drawIndexedChecked(uint32_t c, uint32_t f, int32_t b, uint32_t n, bool k) override { const bool yes = accepts(); if (!yes && calls % 5 == 0) healthy = false; drew((yes ? "checked " : "refused ") + S(c) + "," + S(f) + "," + S(uint64_t(b)) + "," + S(n) + S(k)); return yes; }
    // The next picture
    bool waitIdle() override { add("--- " + S(frame)); healthy = true; const auto p = frame < plan.size() ? plan[frame] : std::array<int, 3>{0, 0, 0}; ++frame; fence += 2; done = p[2] ? 1 : p[1] ? fence - 6 * (fence > 6) : fence - 1; if (p[0]) done = fence; return true; }
};
static bool testSingle, testThere, testBound, testSun; static Renderer3D* now; static uint64_t others;
static void mark(int what) { now->dev_->setTexture(20, {uint32_t(what)}); }
namespace nemi::render {
bool SunShadowMapPass::mobileSingleCompare(const Renderer3D&) const { return testSingle; }
bool Renderer3D::mobileGlslBackend(const gfx::Device& d) { return nemi::render::detail::mobileGlslBackend(d); }
float4 Renderer3D::drawCallDebugColor(uint32_t drawId) {
    const float h = std::fmod(float(drawId) * 0.61803398875f, 1.0f) * 6.0f;
    const float x = 0.76f * (1.0f - std::fabs(std::fmod(h, 2.0f) - 1.0f));
    float r = 0, g = 0, b = 0;
    if (h < 1) { r = .76f; g = x; }
    else if (h < 2) { r = x; g = .76f; }
    else if (h < 3) { g = .76f; b = x; }
    else if (h < 4) { g = x; b = .76f; }
    else if (h < 5) { r = x; b = .76f; }
    else { r = .76f; b = x; }
    return {r + .17f, g + .17f, b + .17f, 1.0f};
}

void SunShadowMapPass::bind(Renderer3D&, int) {} void SceneCapturePass::bindTraceTextures(Renderer3D&) {}
void Renderer3D::uploadFrameUniforms(bool, CustomSunFrame*) { mark(others++ ? 1 : 2); }
void LightSystem::bind(int, int, int, bool) {} void LightSystem::bindNereidSecondaryReflection(int) { mark(3); }
bool VirtualShadowPass::prepareSunVsmColour(Renderer3D&, const gfx::PassDesc&, int, int) { return testSun; }
gfx::PipelineHandle VirtualShadowPass::sunVsmLitPipeline(Renderer3D&, bool, bool) { return {901}; }
bool VirtualShadowPass::sunVsmColourResourcesCurrent(const Renderer3D&) const { return testThere; }
bool VirtualShadowPass::bindSunVsmReceiverTextures(Renderer3D&) { return testBound; }
void Renderer3D::drawMainMeshItem(MainViewFrame&, const DrawItem& it, uint32_t merged) { // its end, for what is seen through
    if (!bindMeshDrawState(it)) return;
    dev_->setVertexBuffer(it.mesh->vb); dev_->setIndexBuffer(it.mesh->ib);
    dev_->drawIndexed(merged ? merged : it.waterIndexCount ? it.waterIndexCount : it.mesh->indexCount, it.waterFirstIndex); ++drawCalls_;
}
}
static const double* at; static double D() { return *at++; } static float F() { return float(*at++); } static int I() { return int(*at++); } static bool B() { return *at++ != 0; }
static float3 V3() { float x = F(), y = F(), z = F(); return {x, y, z}; } static float4 V4() { float x = F(), y = F(), z = F(), w = F(); return {x, y, z, w}; }
static void report(const NereidRippleAtlasStats& t, std::vector<int64_t>& o) {
    for (int64_t x : {int64_t(t.requested), int64_t(t.prepared), int64_t(t.active), int64_t(t.fallback), int64_t(t.gpuCullRequested), int64_t(t.gpuCullEncoded), int64_t(t.gpuCullFallback), int64_t(t.gpuSelectionRequested), int64_t(t.gpuSelectionEncoded), int64_t(t.gpuSelectionFallback), int64_t(t.scheduler.gpu), int64_t(t.feedbackEnabled),
        int64_t(t.events), int64_t(t.uniquePackets), int64_t(t.draws), int64_t(t.allocations), int64_t(t.reuses), int64_t(t.unchangedHits), int64_t(t.uploadRegions), int64_t(t.poolBusy), int64_t(t.uploadFailures), int64_t(t.gpuCullRows), int64_t(t.gpuCullCertifiedRows), int64_t(t.gpuSelectionRows), int64_t(t.gpuSelectionEvents), int64_t(t.gpuSelectionDraws), int64_t(t.cpuDeferredPackets),
        int64_t(t.cpuFallbackPackets), int64_t(t.schedulerMode), int64_t(t.scheduler.reason), int64_t(t.schedulerUniqueQueries), int64_t(t.schedulerEligibleRows), int64_t(t.schedulerDispatchRows), int64_t(t.feedbackCpuSamples), int64_t(t.feedbackGpuSamples), int64_t(t.feedbackPending),
        int64_t(t.textureBytes), int64_t(t.uniformBytes), int64_t(t.legacyUniformBytes), int64_t(t.residentBytes), int64_t(t.gpuCullInputBytes), int64_t(t.gpuCullResidentBytes), int64_t(t.gpuSelectionUploadBytes), int64_t(t.scheduler.candidatePairs), int64_t(t.scheduler.uploadBytes)}) o.push_back(x);
}
static const char* names[] = {"NEMI_NEREID_WAVE_LOD", "NEMI_NEREID_OPTICS_LOD", "NEMI_NEREID_MOBILE_LITE", "NEMI_NEREID_RIPPLE_ATLAS", "NEMI_NEREID_RIPPLE_GPU_SELECTION", "NEMI_NEREID_RIPPLE_GPU_CULL", "NEMI_NEREID_RIPPLE_FEEDBACK"};
int main(int argc, char** argv) {
    void* so = dlopen(argv[3], RTLD_NOW); if (!so) return puts(dlerror()), 2;
    auto scene = (Row(*)(int))dlsym(so, "water_scene"); auto run = (Words(*)(void*, Row, bool, Text, void*, void*))dlsym(so, "water_run");
    const std::string texts = std::string("vertex text\n") + "\r" + "fragment text\n" + "\r" + "metal text\n" + "\r" + lit::whole::kVertex + "\r" + lit::whole::kFragment + "\r" + lit::whole::kMetal;
    auto pick = compute::ripples::nearest(), cull = compute::ripples::seen();
    size_t wrong = 0; std::map<std::string, size_t> seen; double oldTime = 0, newTime = 0;
    for (int seed = atoi(argv[1]); seed < atoi(argv[2]); ++seed) {
        const Row in = scene(seed); const std::vector<double> cells(in.ptr, in.ptr + in.len); at = cells.data();
        Dev dev[2]; const int backend = I(), slots = I(); const bool later = B(), diagnostic = B(), coarse = B(); const int refuses = I(); const bool zero = B();
        for (int i = 0; i < 7; ++i) { const int v = I(); static const char* two[] = {"1", "0"}; static const char* three[] = {"1", "", "0"}; static const char* six[] = {"1", "1", "adaptive", "adaptive", "", "0"}; setenv(names[i], i < 2 ? three[v] : i == 4 ? six[v] : two[v], 1); }
        for (Dev& d : dev) { d.about.backend = std::array{gfx::Backend::Metal, gfx::Backend::GLES3, gfx::Backend::Vulkan, gfx::Backend::Vulkan}[size_t(backend)]; d.about.name = backend == 2 ? "Mali-G78" : backend == 1 ? "Adreno (TM) 740" : "Some card"; d.about.clipDepthZeroToOne = zero; d.slots = slots; d.later = later; d.coarse = coarse; d.refuses = refuses; }
        std::array<std::array<float4, 16>, 5> rings, shapes; for (int p = 0; p < 5; ++p) for (int i = 0; i < 16; ++i) rings[p][i] = V4(), shapes[p][i] = V4();
        std::shared_ptr<NereidRippleSelectionSource> sources[3];
        for (auto& s : sources) { s = std::make_shared<NereidRippleSelectionSource>(); const int n = I(); const bool blind = B(); for (int i = 0; i < n; ++i) { NereidRippleSelectionEvent e; for (float& v : e.ring) v = F(); for (float& v : e.shape) v = F(); e.body[0] = uint32_t(I()); e.body[1] = uint32_t(I()); s->events.push_back(e); NereidRippleExactEvent x; x.x = D(); x.z = D(); x.radius = D(); if (!blind) s->exact.push_back(x); } }
        const int frames = I(); const double* first = at;
        static void* room = malloc(sizeof(Renderer3D)); memset(room, 0, sizeof(Renderer3D)); Renderer3D& R = *static_cast<Renderer3D*>(room); now = &R; new (&R.water_) NereidWaterPass(); auto& W = R.water_; new (&R.items_) decltype(R.items_)();
        R.dev_ = &dev[0]; R.white_ = {7}; R.litBlendPipe_ = {900};
        // the plan of fences needs all pictures first
        const auto flags = std::array{std::make_shared<const std::atomic<bool>>(true), std::make_shared<const std::atomic<bool>>(false), std::make_shared<const std::atomic<bool>>(true)};
        std::vector<std::array<int, 3>> plan; { const double* q = first; for (int f = 0; f < frames; ++f) { plan.push_back({int(q[19]), int(q[20]), int(q[21])}); q += 22 + 16; const int n = int(*q++); q += n * 74; } if (q != cells.data() + cells.size()) return puts("the scene does not fit"), 2; }
        dev[0].plan = dev[1].plan = plan; std::vector<int64_t> a;
        gfx::ShaderDesc ls; ls.glslVertex = "vertex text\n"; ls.glslFragment = "fragment text\n"; ls.msl = "metal text\n"; ls.label = "lit"; ls.textureSlots = 7; ls.uniformSlots = 3;
        gfx::PipelineDesc mp; mp.shader = {1}; mp.attrs[0] = {0, gfx::VertexFormat::Float3, 0}; mp.attrs[1] = {1, gfx::VertexFormat::Float3, 12}; mp.attrCount = 2; mp.stride = 28; mp.indexType = gfx::IndexType::UInt32; mp.blend = gfx::BlendMode::Alpha; mp.depthWrite = false;
        const bool phone = nemi::render::detail::mobileGlslBackend(dev[0]); unsetenv("NEMI_NEREID_DIAGNOSTIC");
        auto t0 = std::chrono::steady_clock::now();
        W.initPrograms(dev[0], ls, mp, diagnostic);
        for (bool x : {W.mobileWaveLod_, W.mobileOpticsLod_, W.nereidMobilePending_, W.nereidLitePending_, W.rippleAtlasRequested_, W.rippleSelectionRequested_, W.rippleGpuCullRequested_, W.mobileBlendPipe_.valid(), W.mobileLitePipe_.valid(), W.rippleAtlasPipe_.valid()}) a.push_back(x);
        dev[0].waitIdle(); Mesh mesh[3]; for (int i = 0; i < 3; ++i) { const float s = float(1 + i); mesh[i].vb = {uint32_t(11 + i)}; mesh[i].ib = {uint32_t(21 + i)}; mesh[i].indexCount = uint32_t(600 + 300 * i); mesh[i].boundsMin = {-s, 0, -s}; mesh[i].boundsMax = {s, s, s}; }
        for (int f = 0; f < frames; ++f) {
            testSingle = B(); const auto format = std::array{gfx::PixelFormat::RGBA8, gfx::PixelFormat::RGBA16F, gfx::PixelFormat::RGBA32F}[size_t(I())]; W.waterGovernorBudget_.footprintScale = F(); R.studioDebugMode_ = I(); R.drawCallDebug_ = B();
            W.nereidRangeCullingEnabled_ = B(); W.nereidRangeBatchingEnabled_ = B(); W.nereidCaptureOnlyDiagnostic_ = B(); new (&R.lights.interiorVolumes_) std::remove_reference_t<decltype(R.lights.interiorVolumes_)>(); if (B()) R.lights.interiorVolumes_.resize(1);
            const bool two = B(), changes = B(); R.lights.reflReady_ = R.lights.secondaryReady_ = R.lights.stats_.nereidDualReflection = two; W.waterGovernorBudget_.reflectionSecondaryDivisor = changes ? 3 : 0; W.nereidTaggedReflectionSeen_ = B(); W.reflectionPlaneValid_ = B(); W.reflectionPlaneY_ = F();
            W.rippleSchedulerLoad_.cpu = F(); W.rippleSchedulerLoad_.gpu = F(); testSun = R.virtualShadows_.sunVsmColourRequested_ = B(); testThere = B(); testBound = B(); at += 3; for (int i = 0; i < 16; ++i) R.viewProj_.m[i] = F();
            const int n = I(); R.items_.clear();
            for (int i = 0; i < n; ++i) {
                renderer3d_detail::DrawItem it{}; it.mesh = &mesh[I()]; for (int k = 0; k < 16; ++k) it.model.m[k] = F(); it.color = V4(); it.flags = 0; if (B()) it.flags |= kDrawWaterSurface; if (B()) it.flags |= kDrawNereidCascade; if (B()) it.flags |= kDrawUnlit; if (B()) it.flags |= kDrawNoReceiveShadow; it.specular = F(); it.emissive = F();
                const int p = I(); it.waterRipples = rings[size_t(p)]; it.waterWakeShapes = shapes[size_t(p)]; it.waterWind = V4(); it.waterHydraulics = V4(); it.waterRapidColor = V4(); at += 1; it.waterFirstIndex = uint32_t(I()); it.waterIndexCount = uint32_t(I()); it.waterFlow.texture = {uint32_t(I())}; it.waterFlow.rect = V4(); if (const int l = I()) it.waterFlow.lifetime = flags[size_t(l - 1)];
                at += 3; it.waterBounds.valid = B(); it.waterBounds.lo = V3(); it.waterBounds.hi = V3(); const int s = I(); NereidRippleSelectionQuery q; for (float& v : q.row.bounds) v = F(); q.row.bodyBudget[0] = uint32_t(I()); q.row.bodyBudget[1] = uint32_t(I()); q.row.bodyBudget[2] = uint32_t(I()); q.row.bodyBudget[3] = B();
                const double west = D(), east = D(), south = D(), north = D(); q.exactBounds = {west, south, east, north}; q.deferred = B(); if (s >= 0) q.source = sources[s], it.rippleSelection = q; it.waterDiscMorph = F(); R.items_.push_back(it);
            }
            W.resolveMobilePrograms(R, format); W.nereidDualReflectionPipelineReady_ = W.prepareDualReflectionPipeline(R, format); W.prepareAtlas(R, format); report(W.rippleAtlasStats_, a);
            W.nereidCaptureControlStats_ = {}; W.mobileLiteDraws_ = W.mobileLiteFallbackDraws_ = 0; R.drawCalls_ = 0; R.debugMainDrawId_ = 0; others = 0; R.virtualShadows_.sunVsmColourPass_ = false;
            static auto* frame = static_cast<Renderer3D::MainViewFrame*>(calloc(1, 65536)); R.renderTransparentMeshes(*frame);
            const auto& c = W.nereidCaptureControlStats_; for (int64_t x : {int64_t(c.drawn), int64_t(c.skipped), int64_t(c.culled), int64_t(c.encodedDraws), int64_t(c.encodedTriangles), int64_t(W.mobileLiteDraws_), int64_t(W.mobileLiteFallbackDraws_), int64_t(R.drawCalls_)}) a.push_back(x);
            report(W.rippleAtlasStats_, a); dev[0].waitIdle();
        }
        W.shutdown(R); auto t1 = std::chrono::steady_clock::now();
        std::vector<int64_t> b; { gfx::DeviceDoor door(dev[1]); const Words w = run(door.door(), {cells.data(), int64_t(cells.size())}, phone, {texts.data(), int64_t(texts.size())}, &pick, &cull); b.assign(w.ptr, w.ptr + w.len); if (!w.len) if (const char* e = ((const char* (*)())dlsym(so, "water_compare_error"))()) printf("%s\n", e); }
        auto t2 = std::chrono::steady_clock::now(); oldTime += std::chrono::duration<double>(t1 - t0).count(); newTime += std::chrono::duration<double>(t2 - t1).count();
        for (const auto& s : dev[0].log) { std::string k = s.substr(0, s.find(' ')); if (k == "draw") { const size_t p = s.find(" p"); k += s.substr(p, s.find(' ', p + 1) - p) > " p1000" ? " special" : " usual"; } if (s.find("t20=3") != std::string::npos) k = "two mirrors"; if (s.size() > 3 && s.compare(s.size() - 3, 3, " no") == 0) k += " no"; ++seen[k]; }
        for (size_t i = 0; i + 97 < a.size() && a.size() > 10; ++i) if ((i - 10) % 98 == 0 && i >= 10) { if (a[i + 5]) ++seen["culled"]; if (a[i + 8]) ++seen["picked"]; ++seen["why " + S(uint64_t(a[i + 29]))]; seen["least"] += size_t(a[i + 50]); }
        const auto &x = dev[0].log, &y = dev[1].log; size_t l = 0; while (l < x.size() && l < y.size() && x[l] == y[l]) ++l; size_t m = 0; while (m < a.size() && m < b.size() && a[m] == b[m]) ++m;
        if (l < x.size() || l < y.size() || m < a.size() || m < b.size()) if (++wrong < 6) { printf("scene %d: call %zu of %zu/%zu, count %zu of %zu/%zu (picture %zu, %zu)", seed, l, x.size(), y.size(), m, a.size(), b.size(), (m - 10) / 98, (m - 10) % 98); if (m < a.size() && m < b.size()) printf(" %lld/%lld", (long long)a[m], (long long)b[m]); puts(""); for (size_t i = l > 2 ? l - 2 : 0; i < l; ++i) printf("    %.200s\n", x[i].c_str()); if (l < x.size() || l < y.size()) printf("  - %.1500s\n  + %.1500s\n", l < x.size() ? x[l].c_str() : "", l < y.size() ? y[l].c_str() : ""); }
    }
    printf("%zu wrong; old %.2f s, Fledge %.2f s;", wrong, oldTime, newTime); for (const auto& [k, v] : seen) printf(" %s: %zu,", k.c_str(), v); puts(""); fflush(stdout); _exit(wrong != 0);
}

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
#include "engine/render/Renderer3DSurfaces.cpp"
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
    bool supportsCompute() const override { return true; } bool supportsGlesComputeResources(uint32_t, uint32_t) const override { return true; } bool supportsStorageTexture(gfx::PixelFormat f, gfx::TextureDimension d) const override { return stores && f == gfx::PixelFormat::RGBA16F && d == gfx::TextureDimension::Texture2D; }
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
    void beginFrame(int, int) override {} void endFrame() override {}
    void beginPass(const gfx::PassDesc& d) override { add("pass " + S(d.colorTarget.id) + " " + S(d.depthTarget.id) + " " + S(d.clearColorEnabled) + S(d.clearDepthEnabled) + S(d.requireLinkedPrograms) + " " + S(uint64_t(d.clearDepth * 8))); }
    bool passes = true, stores = true; bool supportsRenderTargetPasses() const override { return passes; }
    static std::string to(const gfx::RenderTargetAttachment& a) { return " " + S(a.texture.id) + "/" + S(uint64_t(a.mipLevel)) + S(uint64_t(a.arrayLayer)) + S(a.clear) + ":" + S(sum(a.clearColor, 16)) + "r" + S(a.resolveTexture.id); }
    bool beginRenderTargets(const gfx::RenderTargetPassDesc& d) override { const bool yes = accepts(); std::string s = "targets"; for (int i = 0; i < d.colorCount; ++i) s += to(d.colors[size_t(i)]); s += " depth " + S(d.depth.texture.id) + S(d.depth.clear) + S(d.requireLinkedPrograms); add(s + (yes ? "" : " no")); return yes; }
    void endPass() override { add("pass end"); } void setViewport(const gfx::Rect& r) override { add("view " + S(uint64_t(r.x)) + "," + S(uint64_t(r.y)) + "," + S(uint64_t(r.w)) + "," + S(uint64_t(r.h))); } void setScissor(const gfx::Rect&) override {}
    void setPipeline(gfx::PipelineHandle h) override { state[0] = "p" + S(h.id); }
    bool setPipelineChecked(gfx::PipelineHandle h) override { const bool yes = accepts(); add("take " + S(h.id) + (yes ? "" : " no")); if (yes) state[0] = "p" + S(h.id); return yes; }
    void setVertexBuffer(gfx::BufferHandle b, size_t o) override { state[1] = "v" + S(b.id) + "+" + S(o); } void setIndexBuffer(gfx::BufferHandle b, size_t o) override { state[2] = "i" + S(b.id) + "+" + S(o); }
    void setTexture(int s, gfx::TextureHandle t) override { add("mark " + S(uint64_t(s)) + " " + S(t.id)); if (s == 28) healthy = false; }
    void setUniforms(int s, const void* p, size_t n) override { std::string o = "u" + S(s) + "[" + S(n) + "]=" + S(sum(p, n)); if (dump) { char b[24]; for (size_t i = 0; i < n / 4; ++i) snprintf(b, 24, " %.9g", static_cast<const float*>(p)[i]), o += b; } state[40 + s] = o; }
    void drew(std::string s) { for (const auto& x : state) if (!x.empty()) s += " " + x; add(std::move(s)); }
    void draw(uint32_t, uint32_t) override { drew("plain"); } void drawIndexed(uint32_t c, uint32_t f, int32_t b, uint32_t n) override { drew("draw " + S(c) + "," + S(f) + "," + S(uint64_t(b)) + "," + S(n)); }
    bool drawIndexedChecked(uint32_t c, uint32_t f, int32_t b, uint32_t n, bool k) override { const bool yes = accepts(); if (!yes && calls % 5 == 0) healthy = false; drew((yes ? "checked " : "refused ") + S(c) + "," + S(f) + "," + S(uint64_t(b)) + "," + S(n) + S(k)); return yes; }
    // The next picture
    bool waitIdle() override { add("--- " + S(frame)); healthy = true; const auto p = frame < plan.size() ? plan[frame] : std::array<int, 3>{0, 0, 0}; ++frame; fence += 2; done = p[2] ? 1 : p[1] ? fence - 6 * (fence > 6) : fence - 1; if (p[0]) done = fence; return true; }
};

static Renderer3D* now; static int drawn, failsAt, breaksThen; static bool ownFails;
static void mark(int what, std::initializer_list<uint64_t> list) { for (uint64_t x : list) now->dev_->setTexture(what, {uint32_t(x)}); }
static const char* whys[] = {"", "surface G-buffer needs an HDR (RGBA16F) post-process scene target", "surface G-buffer model pipeline unavailable (see modelError)", "device has no multi-target render passes", "scene renders directly to the screen",
    "surface G-buffer allocation failed", "specular G-buffer allocation failed", "multi-target pass rejected by the device", "indirect diffuse MRT pipeline unavailable", "custom AO receiver replay unavailable", "combined replay not admitted by capability or budget",
    "AO replay resources unavailable", "opaque replay incomplete or over budget", "AO replay MRT unavailable", "AO replay shader/draw failed"};
static int why(const std::string& s) { for (int i = 0; i < 15; ++i) if (s == whys[i]) return i; return -1; }
static uint64_t word(uint64_t s, uint32_t x) { if (x == 0x80000000u) x = 0; return (s ^ x) * 1099511628211ull; }
static uint64_t brief(uint64_t s) { return (s >> 20) & 268435455; }
template<class T> static uint64_t words(uint64_t s, const T* p, size_t n) { for (size_t i = 0; i < n; ++i) { uint32_t x; memcpy(&x, p + i, 4); s = word(s, x); } return s; }
static const uint64_t START = 14695981039346656037ull;
static uint64_t rowsSum(std::span<const hybrid::HybridAoRigidMotionRow> r) { uint64_t s = START; for (const auto& x : r) s = words(s, reinterpret_cast<const uint32_t*>(&x), 24); return brief(s); }
static void breakIt(int what) { auto& s = now->surfaces_; if (what == 1) s.setIndirectDiffuseGBufferBroken(true); if (what == 2) s.setAoMotionRasterBroken(true); if (what == 3) s.setSurfaceGBufferBroken(true); if (what == 4) mark(28, {1}); }
namespace nemi::render {
void Renderer3D::retireRenderTargets(gfx::TextureHandle a, gfx::TextureHandle b) { if (a.valid()) mark(21, {a.id}); if (b.valid()) mark(21, {b.id}); }
void SunShadowMapPass::bind(Renderer3D&, int) {} void Renderer3D::uploadFrameUniforms(bool, CustomSunFrame*) { mark(20, {1}); }
void Renderer3D::renderModels(int phase) { mark(26, {uint64_t(phase)}); }
bool Renderer3D::drawModelBatch(const uint32_t* items, uint32_t n, int , bool , bool , bool instancePalette ,uint8_t* appliedMacro, const macro::TileModelUniforms* tileUniforms,uint8_t tilePass,int forcedMacroMode, uint8_t* appliedScreenDetail, std::shared_ptr<const macro::SurfaceRayShaderSource> forcedSurfaceRay, uint32_t selectedRayIndexBound,macro::SelectedOpaqueCommand* boundGraph, macro::SurfaceRayBatchReceipt* batchGraph,bool checkedMacro, bool checkedStrataIcb) {
    for (uint32_t i = 0; i < n; ++i) mark(25, {items[i]}); const auto& it = modelItems_[items[0]];
    mark(25, {it.firstIndex, it.indexCount, surfaces_.aoMotionRasterPass(), surfaces_.aoMotionDeformedRasterPass(), surfaces_.aoReplayExecuting()}); if (++drawn == 1) breakIt(breaksThen); return drawn - 1 != failsAt;
}
}
struct Post : PostProcess {
    bool surface, mirror; uint64_t light; hybrid::HybridAoReflectionReplayRequest replay; hybrid::HybridAoMotionRasterRequest things; uint32_t first = 0, picture = 0; std::vector<hybrid::HybridAoRigidMotionRow> rows;
    bool active() const override { return true; } gfx::PassDesc scenePass(const gfx::PassDesc& o, int, int) override { return o; } void resolve(gfx::Device&, const gfx::PassDesc&, const PostFrame&) override {}
    bool wantsSurfaceGBuffer() const override { return surface; } bool wantsSpecularGBuffer() const override { return mirror; } uint64_t opaqueIndirectDiffuseTargetBudget() const override { return light; }
    hybrid::HybridAoReflectionReplayRequest opaqueAoReflectionReplayRequest() const override { return replay; } hybrid::HybridAoMotionRasterRequest opaqueAoMotionRasterRequest(int, int) const override { return things; }
    void acceptSurfaceGBuffer(gfx::TextureHandle t, int w, int h) override { mark(22, {t.id, uint64_t(w), uint64_t(h)}); } void acceptSpecularGBuffer(gfx::TextureHandle a, gfx::TextureHandle b, int w, int h) override { mark(23, {a.id, b.id, uint64_t(w), uint64_t(h)}); }
    void acceptOpaqueAoReplayReference(gfx::TextureHandle t) override { first = t.id; } void acceptOpaqueAoMotionRaster(gfx::TextureHandle t, std::span<const hybrid::HybridAoRigidMotionRow> r) override { picture = t.id; rows.assign(r.begin(), r.end()); }
    void resolveOpaqueIndirectDiffuse(gfx::Device&, gfx::TextureHandle c, gfx::TextureHandle d, gfx::TextureHandle s, gfx::TextureHandle l, gfx::TextureHandle o, const mat4&, int w, int h) override {
        mark(24, {c.id, d.id, s.id, l.id, o.id, uint64_t(w), uint64_t(h), first, picture, rows.size(), rowsSum(rows)});
    }
};
static const double* at; static double D() { return *at++; } static float F() { return float(*at++); } static int I() { return int(*at++); } static uint64_t U() { return uint64_t(*at++); } static bool B() { return *at++ != 0; }
int main(int argc, char** argv) {
    void* so = dlopen(argv[3], RTLD_NOW); if (!so) return puts(dlerror()), 2;
    auto scene = (Row(*)(int))dlsym(so, "surfaces_scene"); auto run = (Words(*)(void*, Row))dlsym(so, "surfaces_run");
    size_t wrong = 0; std::map<std::string, size_t> seen; std::array<uint64_t, 20> reach{}; double oldTime = 0, newTime = 0;
    for (int seed = atoi(argv[1]); seed < atoi(argv[2]); ++seed) {
        const Row in = scene(seed); const std::vector<double> cells(in.ptr, in.ptr + in.len); at = cells.data(); Dev dev[2]; const int card = I(), refuses = I(); const bool stores = B(), passes = B(), fine = B();
        for (Dev& d : dev) { d.about.backend = card == 0 ? gfx::Backend::Metal : card == 1 ? gfx::Backend::GLES3 : gfx::Backend::Vulkan; d.refuses = refuses; d.stores = stores; d.passes = passes; d.coarse = !fine; }
        static void* room = malloc(sizeof(Renderer3D)); memset(room, 0, sizeof(Renderer3D)); Renderer3D& R = *static_cast<Renderer3D*>(room); now = &R; new (&R.surfaces_) SurfaceOutputPass(); new (&R.customDraws_) CustomDrawQueue(); new (&R.modelItems_) decltype(R.modelItems_)(); new (&R.jointData_) std::vector<float>(); new (&R.morphData_) std::vector<float>();
        auto& P = R.surfaces_; R.dev_ = &dev[0]; P.aoMotionNextSurfaceId_ = uint32_t(D());
        std::array<std::array<Material, 4>, 6> mats; for (int l = 0; l < 4; ++l) { const bool graph = B(), clear = B(), holes = B(), bumps = B(), both = B(); for (auto& m : mats) { if (graph) m[l].shaderGraph = std::make_shared<nemi::render::graph::Program>(); m[l].transparent = clear; if (holes) m[l].alpha = AlphaMode::Mask; if (bumps) m[l].normalTex = 0; m[l].doubleSided = both; } }
        std::array<Model, 6> models; std::vector<int64_t> a; const int frames = I(); auto t0 = std::chrono::steady_clock::now(); static std::vector<Material> many(1);
        for (int f = 0; f < frames; ++f) {
            std::array<int, 3> pick; for (int i = 0; i < 3; ++i) { pick[i] = i + 3 * I(); Model& m = models[pick[i]]; m.geometry = B() ? std::shared_ptr<GeometryData>(std::shared_ptr<void>(), reinterpret_cast<GeometryData*>(16)) : nullptr; m.baked.tex = {uint32_t(I())}; m.morphTex = {uint32_t(I())}; m.morphTexWidth = I(); m.baked.rows = I(); m.geometryRevision = U(); m.materialRevision = U(); }
            R.jointData_.clear(); R.morphData_.clear();
            for (int b = 0; b < 2; ++b) { const int step = I(), more = I(); const bool odd = B(); for (int i = 0; i < 960; ++i) R.jointData_.push_back(odd && i == 777 ? NAN : float((i * step + more) % 97) / 16.f); }
            if (B()) R.jointData_.pop_back();
            for (int b = 0; b < 3; ++b) { const int step = I(), more = I(); const float used = F(); const int odd = I(); for (int i = 0; i < 64; ++i) R.morphData_.push_back(odd == 1 && i == 0 ? NAN : float((i * step + more) % 17) / 16.f); for (int i = 0; i < 64; ++i) R.morphData_.push_back(i || odd < 2 ? float((i * more) % 7) : odd == 2 ? 9.f : .5f); R.morphData_.push_back(used); }
            const int n = I(); std::vector<Primitive> parts(size_t(n) + 1); R.modelItems_.clear();
            for (int k = 0; k < n; ++k) {
                const double* c = at; at += 51; Primitive& p = parts[size_t(k)]; const int m = pick[int(c[0])]; renderer3d_detail::ModelItem it{&models[m], &p, &mats[m][int(c[1])]}; it.motionPersistentId = uint64_t(c[2]); it.motionNodeIndex = int(c[3]); it.meshIndex = uint32_t(c[4]); it.primitiveIndex = uint32_t(c[5]);
                it.rigid = c[6] != 0; it.baked = c[7] != 0; it.inView = c[8] != 0; it.joints = int(c[9]); it.morph = int(c[10]); it.firstIndex = uint32_t(c[11]); it.indexCount = uint32_t(c[12]); for (int i = 0; i < 16; ++i) it.world.m[i] = float(c[13 + i]);
                it.tint = {1, 1, 1, float(c[29])}; it.dissolve = float(c[30]); it.lodThreshold = float(c[31]); it.lodInvert = c[32] != 0; it.flags = uint32_t(c[33]); it.gi = uint8_t(c[34]); it.displacedVertexSource = c[35] != 0; if (c[36] != 0) { auto& g = it.gpuIndexed; g.exclusive = true; g.commands = g.vertex = g.index = {5}; g.frameSerial = 1; g.commandCapacity = 1; g.sourceIndexCount = 3; g.viewWidth = g.viewHeight = 1; } it.gpuLodAvailable = c[37] != 0; if (c[38] != 0) it.paletteMaterials = &many;
                it.materialRole = uint8_t(c[39]); it.shadowRole = uint8_t(c[40]); if (c[41] != 0) it.vertexOverride = {77}; it.anim = {float(c[42]), float(c[43]), float(c[44]), float(c[45])}; p.morphTargets = int(c[46]); p.morphTexel = uint32_t(c[47]); p.firstVertex = uint32_t(c[48]); p.vertexCount = uint32_t(c[49]); p.jointPalette.resize(size_t(c[50])); R.modelItems_.push_back(it);
            }
            const int w = I(), h = I(); const gfx::TextureHandle color{uint32_t(I())}, depth{uint32_t(I())}; Post post; const bool effects = B(); post.surface = B(); post.mirror = B(); post.light = U(); post.replay.targetBudget = U(); post.replay.triangleBudget = U(); post.replay.maxDraws = uint32_t(U()); post.replay.maxInstances = uint32_t(U());
            auto& q = post.things; q.world = U(); q.camera = U(); q.epoch = U(); q.sceneRevision = U(); q.sequence = U(); q.maxRows = uint32_t(U()); q.targetBudget = U(); q.includeDeformed = B(); q.maxDeformedRows = uint32_t(U()); R.post_ = effects ? &post : nullptr;
            R.hdrFrame_ = B(); const bool plain = B(); R.studioDebugMode_ = plain && f % 2 ? 2 : 0; R.drawCallDebug_ = plain && f % 2 == 0; R.modelEnvironment_ = {B() ? 0u : 3u}; P.surfaceGBufferRequested_ = B();
            const int others = I(); ownFails = B(); R.customDraws_.customAoReplays_.clear(); for (int i = 0; i < others; ++i) R.customDraws_.customAoReplays_.push_back([](gfx::Device&) { mark(27, {1}); return !ownFails; }); drawn = 0; failsAt = -1; breaksThen = 0;
            const bool good = P.beginPass(R, color, depth, w, h);
            for (bool x : {good, P.surfaceGBufferPass_, P.specularGBufferPass_, P.indirectDiffuseGBufferPass_, P.aoMotionRasterPass_, P.aoMotionDeformedRasterPass_, P.aoReplayCapture_, P.aoReplayMotion_, P.aoReplayDeformed_, R.customDraws_.customAoReplayFailed()}) a.push_back(x);
            a.push_back(int64_t(P.aoMotionRows_.size())); if (getenv("ROWS")) for (const auto& x : P.aoMotionRows_) { printf("o %d", f); for (int i = 0; i < 24; ++i) printf(" %x", reinterpret_cast<const uint32_t*>(&x)[i]); puts(""); } a.push_back(int64_t(rowsSum(P.aoMotionRows_))); uint64_t s = START;
            for (size_t i = 0; i < P.aoMotionRows_.size(); ++i) if (const auto& x = P.aoMotionPreviousPoses_[i]) { s = words(s, x->pose.world, 16); if (x->skinned) s = words(s, x->pose.joints, 960); if (x->baked) s = words(s, x->pose.anim, 4); if (x->morphed) s = words(s, x->morph.values, 136); s = word(word(s, x->bakedAtlas.id), x->morphAtlas.id); } else s = word(s, 7);
            a.push_back(int64_t(brief(s))); if (P.aoMotionIdentity_.valid()) for (const auto& it : R.modelItems_) a.push_back(it.opaqueAoMotionRow); a.push_back(P.aoMotionNextSurfaceId_);
            const int breaks = I(); if (good) breakIt(breaks); const int draws = I(); for (int i = 0; i < draws; ++i) { std::vector<uint32_t> list; const int count = I(); for (int k = 0; k < count; ++k) list.push_back(uint32_t(I())); if (good) P.recordAoReplay(R, list.data(), uint32_t(count)); }
            failsAt = I(); breaksThen = I(); if (good) P.endPass(R, color, depth, w, h); const auto& t = P.surfaceGBufferStatus_;
            for (int64_t x : {int64_t(t.requested), int64_t(t.written), int64_t(t.aoReplayRequested), int64_t(t.aoReplayEncoded), int64_t(t.width), int64_t(t.height), int64_t(why(t.reason)), int64_t(t.aoReplayDraws), int64_t(t.aoReplayTriangles), int64_t(why(t.aoReplayReason))}) a.push_back(x);
            for (auto x : {P.surfaceGBuffer_, P.specularGBuffer_[0], P.specularGBuffer_[1], P.indirectDiffuseGBuffer_, P.indirectDiffuseOutput_, P.aoReplaySurface_, P.aoMotionIdentity_}) a.push_back(x.id); if (B()) P.shutdown(R); dev[0].waitIdle();
        }
        R.post_ = nullptr; P.shutdown(R); auto t1 = std::chrono::steady_clock::now(); if (at != cells.data() + cells.size()) return puts("the scene does not fit"), 2;
        std::vector<int64_t> b; { gfx::DeviceDoor door(dev[1]); const Words w = run(door.door(), {cells.data(), int64_t(cells.size())}); b.assign(w.ptr, w.ptr + w.len); if (!w.len) { if (const char* e = ((const char* (*)())dlsym(so, "surfaces_compare_error"))()) printf("%s\n", e); return 3; } }
        for (size_t i = 0; i < 20; ++i) reach[i] += uint64_t(b[b.size() - 20 + i]); b.resize(b.size() - 20); auto t2 = std::chrono::steady_clock::now(); oldTime += std::chrono::duration<double>(t1 - t0).count(); newTime += std::chrono::duration<double>(t2 - t1).count();
        for (const auto& s : dev[0].log) { std::string k = s.substr(0, s.find(' ')); if (k == "mark") k = s.substr(0, 7); if (s.size() > 3 && s.compare(s.size() - 3, 3, " no") == 0) k += " no"; ++seen[k]; }
        const auto &x = dev[0].log, &y = dev[1].log; size_t l = 0; while (l < x.size() && l < y.size() && x[l] == y[l]) ++l; size_t m = 0; while (m < a.size() && m < b.size() && a[m] == b[m]) ++m;
        if (l < x.size() || l < y.size() || m < a.size() || m < b.size()) if (++wrong < 6) { printf("scene %d: call %zu of %zu/%zu, count %zu of %zu/%zu", seed, l, x.size(), y.size(), m, a.size(), b.size()); if (m < a.size() && m < b.size()) { printf(":"); for (size_t i = m > 9 ? m - 9 : 0; i < m + 5 && i < a.size() && i < b.size(); ++i) printf(" %lld/%lld", (long long)a[i], (long long)b[i]); } puts(""); for (size_t i = l > 2 ? l - 2 : 0; i < l; ++i) printf("    %.200s\n", x[i].c_str()); if (l < x.size() || l < y.size()) printf("  - %.300s\n  + %.300s\n", l < x.size() ? x[l].c_str() : "", l < y.size() ? y[l].c_str() : ""); }
    }
    printf("%zu wrong; old %.2f s, Fledge %.2f s;", wrong, oldTime, newTime); for (const auto& [k, v] : seen) printf(" %s: %zu,", k.c_str(), v); printf("\nreach:"); for (uint64_t x : reach) printf(" %llu", (unsigned long long)x); puts(""); fflush(stdout); _exit(wrong != 0);
}

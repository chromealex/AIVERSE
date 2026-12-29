// Every call that PRISMA makes to a graphics device in many frames of any chains of effects, sizes, views and refusals, as one sum. The
// sum was recorded with the C++ that engine/fledge/post_*.fdg replaced. `wide` scenes also have the lens of close views, traced reflections, what
// moves by itself and a foreign program that makes pictures larger. Scenes of `surfaces` bring frames together with reliefs that find their place one
// by one and look for their points with rays. Scenes of `ends` try the last pass: graphs with pictures, dirt, water, larger scenes.
#include "recorder.h"
#include "relief_receivers.h"
#include "engine/platform/Platform.h"
#include "engine/render/Prisma.h"
#include "engine/render/PrismaData.h"
#include "engine/render/RtReflections.h"
#include "engine/render/graph/ShaderGraph.h"
#include <chrono>
#include <vector>

using namespace nemi;
using namespace nemi::render;

static double now = 100;
#ifdef __GLIBCXX__   // the time of the frames is that of the test
namespace std::chrono { inline namespace _V2 {
steady_clock::time_point steady_clock::now() noexcept { return time_point(duration(int64_t(::now * 1e9))); }
} }
#endif

namespace {

bool chance(uint32_t percent) { return random(100) < percent; }

struct Screen : Recorder {
    bool hdr = true, targets = false;
    size_t uniforms = 4096;
    size_t maxUniformBytes() const override { return uniforms; }
    bool canUpdateSharedBuffers() const override { return true; }
    bool supportsRenderTargetPasses() const override { return true; }
    void word(const char* name, uint64_t a = 0, uint64_t b = 0) { add(name), add(a), add(b); }
    bool supports(gfx::PixelFormat f) const override { return f != gfx::PixelFormat::RGBA16F || hdr; }
    gfx::ShaderHandle createShader(const gfx::ShaderDesc& d) override {
        word("shader", uint64_t(d.textureSlots), uint64_t(d.uniformSlots)), word(d.label, d.linearTarget, d.glslFragment != nullptr);
        if (!accepts()) return {};
        return {++next};
    }
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc& d) override {
        word("pipeline", d.shader.id, uint64_t(d.colorFormat)), word(d.label, uint64_t(d.stride), d.depthWrite);
        if (!accepts()) return {};
        return {++next};
    }
    void beginPass(const gfx::PassDesc& p) override {
        word("pass", p.colorTarget.id, p.depthTarget.id), word("", p.clearColorEnabled, p.clearDepthEnabled);
        if (p.clearColorEnabled) add(p.clearColor, sizeof p.clearColor);
    }
    bool beginRenderTargets(const gfx::RenderTargetPassDesc& p) override {
        if (!targets) return false;
        word("targets", uint64_t(p.colorCount), p.depth.texture.id), add(&p.clearDepth, 4);
        for (int i = 0; i < p.colorCount; ++i) word("color", p.colors[size_t(i)].texture.id, p.colors[size_t(i)].clear), add(p.colors[size_t(i)].clearColor, 16);
        return accepts();
    }
    bool setPipelineChecked(gfx::PipelineHandle h) override {
        if (!targets) return false;
        word("use checked", h.id);
        return accepts();
    }
    void endPass() override { word("end pass"); }
    void setViewport(const gfx::Rect& r) override { add(&r, sizeof r); }
    void setPipeline(gfx::PipelineHandle h) override { word("use pipeline", h.id); }
    void setVertexBuffer(gfx::BufferHandle h, size_t at) override { word("vertices", h.id, at); }
    void setTexture(int slot, gfx::TextureHandle h) override { word("texture", uint64_t(slot), h.id); }
    void setUniforms(int slot, const void* data, size_t size) override { word("numbers", uint64_t(slot), size), add(data, size); }
    void draw(uint32_t n, uint32_t first) override { word("draw", n, first); }
    // The order in which things go was never fixed.
    void destroyTexture(gfx::TextureHandle h) override { gone += 1000003ull * h.id, pictures.erase(h.id); }
};

std::string number(double v) { return std::to_string(v); }

std::string effect(const PrismaTypeDef& d) {
    std::string out = "{\"type\": \"" + std::string(d.id) + "\"";
    if (d.type == PrismaType::ShaderGraph) out += ", \"graph\": " + graph::makeDefault("postfx").dump(-1);
    for (const auto& p : d.params) {
        if (p.kind == PrismaParamKind::Text || chance(50)) continue;
        out += ", \"" + std::string(p.name) + "\": ";
        if (p.kind == PrismaParamKind::Bool) out += random(2) ? "true" : "false";
        else if (p.kind == PrismaParamKind::Number) out += number(p.lo + (p.hi - p.lo) * part());
        else {
            const float r = part(), g = part(), b = part();
            out += "[" + number(r) + ", " + number(g) + ", " + number(b) + "]";
        }
    }
    if (d.type == PrismaType::Lut) out += ", \"path\": \"a\"";
    return out + "}";
}

const char* kCompositor = R"({"targets": [{"id": "half", "divisor": 2}, {"id": "soft", "divisor": 2}, {"id": "quarter", "divisor": 4}, {"id": "all"}],
    "output": "all", "passes": [{"id": "a", "op": "add", "inputs": ["scene", "soft"], "target": "all", "amount": 0.5},
    {"id": "b", "op": "bright", "inputs": ["scene"], "target": "half"}, {"id": "d", "op": "downsample", "inputs": ["half"], "target": "quarter"},
    {"id": "x", "op": "blurX", "inputs": ["quarter"], "target": "soft", "amount": 2}]})";

PrismaSettings chain(bool wide = false) {
    std::string text = "{\"hdr\": \"" + std::string(chance(80) ? "on" : "off") + "\", \"effects\": [";
    bool first = true;
    const uint32_t many = 5 + random(wide ? 25 : 70);
    for (const auto& d : prismaCatalog()) if (chance(wide && d.type == PrismaType::RayTracedReflections ? 50 : many)) {
        text += first ? "" : ", ";
        text += effect(d), first = false;
    }
    text += "]";
    if (chance(20)) {
        std::string c = kCompositor;
        if (chance(30)) {
            c.replace(c.find("{\"targets\""), 1, "{\"sources\": [{\"id\": \"cam\", \"cameraInput\": 1}], ");
            c.replace(c.find("[\"half\"]"), 8, "[\"cam\"]"), c.replace(c.find("\"scene\"], \"target\": \"half\""), 7, "\"scene\"");
        }
        text += ", \"compositor\": " + c;
    }
    return parsePrisma(Json::parse(text + "}"), {});
}

void flag(const char* name, uint32_t percent, const char* value = "1") {
    if (chance(percent)) setenv(name, value, 1);
    else unsetenv(name);
}

void stats(const Prisma& p) {
    const auto r = p.retirementStats();
    for (const uint64_t v : {uint64_t(r.activeSizes), uint64_t(r.retiredSizes), uint64_t(r.exposureViews), uint64_t(r.temporalViews), uint64_t(r.fencedTextures),
                             uint64_t(r.unfencedTextures), uint64_t(r.graphLiveTextures), uint64_t(r.graphRetiredTextures), r.graphLiveKnownBytes,
                             r.graphPendingKnownBytes, r.knownPendingBytes, r.lastGpuCompletedFence, uint64_t(p.pendingTargetRetirements())}) add(v);
    const auto m = p.memoryStats();
    for (const uint64_t v : {uint64_t(m.activeSizeCaches), uint64_t(m.unreferencedSizeCaches), uint64_t(m.liveTextures), uint64_t(m.unknownTextures), m.liveKnownBytes,
                             m.sharedSizeKnownBytes, m.unreferencedSizeKnownBytes, m.viewHistoryKnownBytes, m.temporalHistoryKnownBytes,
                             m.otherLiveKnownBytes, m.graphPendingKnownBytes}) add(v);
    for (const auto& v : m.views)
        for (const uint64_t n : {v.viewId, uint64_t(v.width), uint64_t(v.height), uint64_t(v.sharedSizeViews), uint64_t(v.sharedTextures),
                                 uint64_t(v.ownedHistoryTextures), uint64_t(v.ownedTemporalTextures), uint64_t(v.unknownTextures), v.sharedKnownBytes,
                                 v.ownedHistoryKnownBytes, v.ownedTemporalKnownBytes, v.graphLiveKnownBytes, uint64_t(v.graphLiveTextures)}) add(n);
}

// Makes pictures larger, if it is not in a bad mood.
struct Foreign : PrismaExternalUpscaler {
    const char* id() const override { return "foreign"; }
    bool supported(gfx::Device&, std::string& reason) override { return chance(90) || (reason = "not today", false); }
    bool evaluate(gfx::Device&, const PrismaUpscaleInputs& in, std::string& error) override {
        add("larger"), add(in.viewId), add(in.color.id), add(in.depth.id), add(in.velocity.id), add(in.output.id);
        for (const int v : {in.renderWidth, in.renderHeight, in.outputWidth, in.outputHeight, int(in.reset), int(in.depthZeroToOne)}) add(uint64_t(v));
        for (const float v : {in.jitterPixelsX, in.jitterPixelsY, in.sharpness, in.frameSeconds, in.depthNear, in.depthFar}) add(&v, 4);
        if (chance(90)) return true;
        if (chance(50)) error = "no luck";
        return false;
    }
    void releaseView(uint64_t id) override { add("forget"), add(id); }
};

RtFrameResources traced() {
    RtFrameResources r;
    r.available = chance(95), r.reason = chance(50) ? "nothing to trace" : "";
    r.tlas = {500}, r.materials = {501}, r.instances = {502}, r.textures = {503}, r.textureCapacity = 256, r.geometry = {{504}, {505}};
    if (chance(50)) r.environment = {506};
    r.instanceRecords = random(1000), r.materialRecords = random(500), r.instanceCount = random(1000), r.lights = random(2);
    for (float& x : r.lightBlock) x = around(10);
    return r;
}

// What a view gets besides: the lens, times of the card, what moves by itself, the scene for rays.
void more(Prisma& p, PostFrame& f, int w, int h) {
    const uint64_t id = p.viewId();
    if (chance(70)) p.acceptViewGpuTiming(id, 4 + 40 * part());
    if (chance(6)) {
        Prisma::MacroFocusSettings s;
        s.strength = part(), s.maxBlurPixels = 30 * part(), s.focusDistanceMetres = chance(30) ? part() : 0, s.responseSeconds = chance(80) ? part() : 0;
        s.autofocusSpotPixels = 8 * part(), s.bokehTargetGpuMs = chance(80) ? 4 + 30 * part() : 0, s.focalPlaneSlope = around(1);
        s.bokehMode = macro::MacroBokehMode(random(3)), s.bokehBudget = macro::MacroBokehBudget(random(3)), s.autofocus = chance(80), s.enabled = chance(90);
        s.gradualFarDefocus = random(2);
        p.setViewMacroFocus(id, s);
    }
    if (chance(3)) p.clearViewMacroFocus(id);
    if (chance(3)) p.setViewDepthOfField(id, {bool(random(2)), 5, 3, 6});
    if (chance(10)) p.clearViewDepthOfField(id);
    f.macroFocus.targetDistanceMetres = 0.6f + part(), f.macroFocus.projectionY = 1 + part(), f.macroFocus.tier = uint8_t(random(4));
    f.macroFocus.valid = chance(95), f.macroFocus.orthographic = f.orthographic = chance(5);
    if (chance(5)) f.resolvedJitter = {0.001f, 0};
    if (chance(40)) p.setObjectMotionVectors(id, MotionTextureInput::declared({9000}, chance(90) ? w : 5, h, gfx::PixelFormat::RGBA16F));
    if (chance(30)) p.setMotionReactiveMask(id, MotionTextureInput::declared({9001}, w, h, chance(90) ? gfx::PixelFormat::RGBA8 : gfx::PixelFormat::RGBA16F));
    if (chance(95)) p.acceptRayTracing(traced());
    if (chance(95)) p.acceptSurfaceGBuffer({9002}, w, h);
    if (chance(97)) p.acceptSpecularGBuffer({9003}, {9004}, w, h);
    f.lighting.fogDensity = part(), f.forwardModelReflections = random(2);
}

void more(const PrismaStats& s) {
    for (const uint64_t v : {uint64_t(s.macroFocusEncoded), uint64_t(s.macroFocusAutoDepth), uint64_t(s.macroFocusMeterEncoded), uint64_t(s.macroFocusHistoryUsed),
                             uint64_t(s.macroFocusTier), uint64_t(s.macroFocusBokehMode), uint64_t(s.macroFocusBokehTapLimit), uint64_t(s.macroFocusBokehBudget),
                             uint64_t(s.macroFocusBokehCompact), uint64_t(s.macroFocusBokehCeiling), uint64_t(s.macroFocusBokehTimingAdaptive),
                             uint64_t(s.macroFocusBokehTimingUsed), uint64_t(s.macroFocusBokehTimingLimited), uint64_t(s.rtReflections), uint64_t(s.rtHybrid),
                             uint64_t(s.rtTemporal), uint64_t(s.rtDenoise), uint64_t(s.rtHistoryReset), uint64_t(s.rtSsrFallback), uint64_t(s.rtGlass), uint64_t(s.rtHitAo),
                             uint64_t(s.rtWidth), uint64_t(s.rtHeight), uint64_t(s.rtInstances), uint64_t(s.rtBounces), uint64_t(s.rtBouncesRequested),
                             uint64_t(s.rtSamplesPerPixel), uint64_t(s.rtDenoiseIterations), uint64_t(s.rtDenoisePasses), uint64_t(s.rtGovernorLevel),
                             uint64_t(s.rtGovernorChanges), uint64_t(s.rtAppliedIterations), uint64_t(s.rtAppliedShadowRays), uint64_t(s.externalUpscaled),
                             uint64_t(s.reactiveUsed), uint64_t(s.ssrSurfaceGBuffer), uint64_t(s.ssrSkipsModelPixels)}) add(v);
    for (const float v : {float(s.macroFocusSpotPixels), float(s.macroFocusBokehGpuMs), s.macroFocusRadiusCapPixels, s.macroFocusReferenceRadiusPixels,
                          s.macroFocusReferenceDistanceMetres, s.macroFocusReferenceSharpRangeMetres, float(s.rtGovernorGpuMs), float(s.rtAppliedScale),
                          float(s.rtAppliedMaxRoughness)}) add(&v, 4);
    for (const std::string& v : {std::string(s.rtReason), std::string(s.rtDenoiseReason), std::string(s.rtGovernorTimer), std::string(s.rtTier), std::string(s.rtTierCeiling),
                                 std::string(s.rtQualityPreset)}) add(v.c_str());
}

void scene(int k, bool wide) {
    Screen dev;
    dev.about.name = chance(20) ? "Adreno (TM) 610" : "Test";
    dev.about.clipDepthZeroToOne = random(2), dev.about.renderTargetFlipY = random(2);
    if (chance(60)) dev.about.backend = gfx::Backend::Vulkan;
    dev.hdr = chance(90), dev.compute = random(2);
    flag("NEMI_PRISMA_AUTO_EXPOSURE", 70), flag("NEMI_PRISMA_JITTER", 50), flag("NEMI_PRISMA_UPSCALE", 40), flag("NEMI_PRISMA_ADAPTIVE", 30);
    flag("NEMI_PRISMA_TEMPORAL", 20, "0"), flag("NEMI_PRISMA_DOF", 15, "0"), flag("NEMI_PRISMA_MOTION_BLUR", 15, "0");
    for (const char* name : {"NEMI_PRISMA_GRAPH_BLOOM_CHAIN", "NEMI_PRISMA_GRAPH_BLOOM_POOL", "NEMI_PRISMA_GRAPH_BLOOM_PREFILTER", "NEMI_PRISMA_GRAPH_FXAA",
                             "NEMI_PRISMA_GRAPH_SUN_SHAFTS", "NEMI_PRISMA_GRAPH_TILT_SHIFT"}) flag(name, 40);
    flag("NEMI_MACRO_TEMPORAL_RECEIVERS", 60);
    if (wide) {
        dev.targets = chance(90), dev.about.rayTracing = chance(80), dev.compute = chance(90);
        flag("NEMI_PRISMA_MACRO_FOCUS", 80), flag("NEMI_PRISMA_TEMPORAL", 40, "0");
        if (chance(20)) dev.about.name = "Apple M1";
    } else unsetenv("NEMI_PRISMA_MACRO_FOCUS");
    Prisma p;
    if (wide && chance(40)) p.setExternalUpscaler(std::make_shared<Foreign>());
    if (!p.init(dev)) add("no start");
    p.setImageLoader([](const std::string&, int& w, int& h, std::vector<uint8_t>& out) {
        w = 256, h = 16, out.assign(256 * 16 * 4, 7);
        return true;
    });
    p.setSettings(chain(wide));
    p.setQuality(PrismaQuality(1 + random(3)));
    if (chance(50)) p.enableLiveTuning(1);
    PrismaHdrLiveTarget before;
    if (chance(30)) dev.refuses = 8 + random(60);
    const int sizes[][2] = {{320, 180}, {64, 64}, {641, 359}, {33, 7}, {320, 180}};
    int size = int(random(5));
    float turn = 0;
    Prisma::CameraInputs cameras{};
    if (chance(70)) cameras[1] = {7}, dev.depth = {128, 64, gfx::PixelFormat::RGBA16F};
    for (int frame = 0, last = 6 + int(random(12)); frame < last; ++frame) {
        dev.next_frame(), now += 0.004 + 0.03 * part();
        if (chance(8)) size = int(random(5));
        if (chance(6)) p.setSettings(chain(wide));
        if (chance(4)) p.setQuality(PrismaQuality(1 + random(3)));
        if (chance(3)) dev.healthy = random(2);
        p.setViewId(random(4) ? 1 : 2 + random(2));
        if (chance(4)) p.retireView(1 + random(3));
        if (chance(4)) p.retireUnreferencedSizeCaches();
        if (chance(3)) p.releaseRetiredSizesAfterGpuIdle();
        if (chance(10)) p.setViewExposureFreeze(1, random(2));
        if (chance(10)) { const bool on = random(2); p.setViewManualExposure(2, on, around(4)); }
        if (chance(10)) p.setShockwaves(1, {{{around(5), 1, around(5)}, 2 + part(), 0.6f, part()}});
        const auto drawn = p.renderSizeForOutput(sizes[size][0], sizes[size][1]);
        add(uint64_t(drawn.first)), add(uint64_t(drawn.second));
        Camera camera;
        turn += chance(3) ? 40 : 0.02f;
        camera.target = {turn, 0, 0};
        camera = p.jitteredCamera(camera, drawn.first, drawn.second);
        if (!p.active()) { add("off"); continue; }
        p.setCompositorCameraInputs(cameras);
        if (chance(25)) p.requestMacroTileComposition(true);
        gfx::PassDesc out;
        const gfx::PassDesc into = p.scenePass(out, drawn.first, drawn.second);
        dev.beginPass(into), dev.endPass();
        add(p.macroTileCompositionTarget().id);
        const bool native = random(2);
        const auto seen = native ? p.macroReceiverNativeTargets(drawn.first, drawn.second, into.depthTarget)
                                 : p.macroReceiverReplayTargets(drawn.first, drawn.second, into.depthTarget);
        add(seen.metadata.id), add(seen.scratchDepth.id);
        PostFrame f;
        f.viewProj = camera.proj(float(drawn.first) / float(drawn.second), dev.about.clipDepthZeroToOne) * camera.view(), f.cameraPos = camera.eye();
        f.width = drawn.first, f.height = drawn.second;
        f.lighting.sunDir = {0.3f, 0.5f, 0.8f}, f.depthNear = 0.5f, f.depthFar = 500;
        if (wide) more(p, f, drawn.first, drawn.second);
        p.resolve(dev, out, f);
        dev.endPass();
        add(uint64_t(p.stats().passes)), add(uint64_t(p.stats().effects)), add(p.lastError().c_str());
        if (wide) more(p.stats());
        if (const auto* r = p.effectReport(p.viewId())) {
            add(uint64_t(r->compositorPasses)), add(uint64_t(int64_t(r->autoExposureTextureSlot))), add(r->compositeEncoded);
            for (const auto& e : r->effects) add(uint64_t(e.type)), add(e.requested), add(e.pipelinePrepared), add(e.encoded), add(e.degraded), add(e.reason.c_str());
        }
        if (const auto t = p.liveTuning().hdrTarget(); t && chance(30)) {
            const auto mode = HdrMode(random(3));
            before = random(3) ? *t : before;
            switch (random(4)) {
            case 0: add(p.prepareLiveHdr(t->publication, t->version, mode)); break;
            case 1: case 2: add(p.publishLiveHdr(t->publication, t->version, mode)); break;
            default: p.releaseLiveHdrReserve();
            }
        } else if (chance(10)) add(p.restoreLiveHdr(before.publication, before.version + 1, before));
        stats(p);
        if (std::getenv("STEPS")) std::printf("%d %d %08x\n", k, frame, digest);
    }
    p.shutdown();
    add(dev.gone), add(dev.pictures.size());
}

void receiver_stats(const PrismaStats& s) {
    for (const uint64_t v : {uint64_t(s.macroReceiverReplayEncoded), uint64_t(s.macroReceiverMrtEncoded), uint64_t(s.macroReceiverSources), uint64_t(s.macroReceiverHistoryStored),
                             uint64_t(s.macroReceiverHistoryUsed), uint64_t(s.macroReceiverMatchedSources), uint64_t(s.macroSurfaceRayHistoryMappedSources),
                             uint64_t(s.macroSurfaceRayPointHistoryMappedSources), uint64_t(s.macroSurfaceRayJitterHistoryMappedSources),
                             uint64_t(s.macroSurfaceRayReintersectionMappedSources), uint64_t(s.macroSurfaceRayReintersectionSites), uint64_t(s.macroSurfaceRayReintersectionCap),
                             uint64_t(s.macroSurfaceRayReintersectionStride), uint64_t(s.macroSurfaceRayReintersectionPhaseCode), uint64_t(s.macroSurfaceRayReintersectionAdaptive),
                             uint64_t(s.macroSurfaceRayReintersectionTimingUsed), uint64_t(s.macroSurfaceRayReintersectionMulti),
                             uint64_t(s.macroSurfaceRayReintersectionTriangleFaces), uint64_t(s.macroSurfaceRayReintersectionTriangleTestLimit),
                             uint64_t(s.macroSurfaceRayReintersectionVirtualNodeLimit), uint64_t(s.macroSurfaceRayReintersectionVirtualPageBytes),
                             uint64_t(s.macroSurfaceRayReintersectionVirtualPageReused), uint64_t(s.macroSurfaceRayReintersectionOwners[0]),
                             uint64_t(s.macroSurfaceRayReintersectionOwners[1]), uint64_t(s.macroSurfaceRayReintersectionProjectedPixels[0]),
                             uint64_t(s.macroSurfaceRayReintersectionProjectedPixels[1]), uint64_t(s.macroReceiverReplayThrottled), uint64_t(s.macroTemporalHistoryEligible),
                             uint64_t(s.macroTemporalHistoryRejected), uint64_t(s.macroRigidMotionUsed), uint64_t(s.temporalResolved), uint64_t(s.temporalUpscaled),
                             uint64_t(s.temporalJittered)}) add(v);
    for (const float v : {float(s.macroSurfaceRayReintersectionGpuMs), s.jitterPixelX, s.jitterPixelY}) add(&v, 4);
}

int seen[8]; // frames with receivers, that used those before, with rays: one piece, two, few triangles, many, a picture of them, shifted

void surfaces() {
    static const relief::Scene reliefs = relief::scene();
    Screen dev;
    dev.about.clipDepthZeroToOne = random(2), dev.about.renderTargetFlipY = random(2), dev.targets = chance(98);
    dev.about.backend = chance(50) ? gfx::Backend::Vulkan : gfx::Backend::Metal;
    dev.uniforms = chance(90) ? 4096 : 2800 + random(1200);
    flag("NEMI_MACRO_TEMPORAL_RECEIVERS", 97), flag("NEMI_PRISMA_TEMPORAL", 2, "0"), flag("NEMI_PRISMA_JITTER", 35), flag("NEMI_PRISMA_ADAPTIVE", 5);
    flag("NEMI_PRISMA_UPSCALE", 5), flag("NEMI_PRISMA_MACRO_FOCUS", 20), flag("NEMI_PRISMA_DOF", 95, "0"), flag("NEMI_PRISMA_MOTION_BLUR", 95, "0");
    flag("NEMI_MACRO_SURFACE_RAY_POINT_HISTORY", 90), flag("NEMI_MACRO_SURFACE_RAY_JITTER_HISTORY", 85), flag("NEMI_MACRO_SURFACE_RAY_REINTERSECTION", 90);
    flag("NEMI_MACRO_SURFACE_RAY_REINTERSECTION_RESOLVE", 90), flag("NEMI_MACRO_SURFACE_RAY_REINTERSECTION_ADAPTIVE", 50);
    flag("NEMI_MACRO_SURFACE_RAY_REINTERSECTION_MULTI", 50), flag("NEMI_MACRO_SURFACE_RAY_TRIANGLE_RESOLVE", 60), flag("NEMI_MACRO_SURFACE_RAY_TRIANGLE_REPLAY", 95);
    flag("NEMI_MACRO_SURFACE_RAY_TRIANGLE_LARGE_RESOLVE", 60), flag("NEMI_MACRO_SURFACE_RAY_TRIANGLE_VIRTUAL_CAPTURE", 60);
    flag("NEMI_MACRO_SURFACE_RAY_TRIANGLE_VIRTUAL_RESOLVE", 60);
    Prisma p;
    if (!p.init(dev)) add("no start");
    std::string text = "{\"hdr\": \"on\", \"effects\": [{\"type\": \"temporalResolve\"";
    text += chance(50) ? ", \"targetGpuMs\": 6}" : "}";
    if (chance(20)) text += ", {\"type\": \"bloom\"}";
    if (chance(10)) text += ", {\"type\": \"depthOfField\"}";
    p.setSettings(parsePrisma(Json::parse(text + "]}"), {}));
    p.setQuality(PrismaQuality::High);
    if (chance(15)) dev.refuses = 20 + random(200);
    const uint32_t many = 1 + random(chance(10) ? 32 : 6);
    std::vector<macro::TemporalReceiverSource> now, sent;
    relief::Shot shot = relief::shot(nullptr);
    int w = 64 + int(random(64)), h = 64 + int(random(64));
    for (int frame = 0, last = 4 + int(random(8)); frame < last; ++frame) {
        dev.next_frame(), ::now += 0.016;
        if (chance(3)) dev.healthy = random(4);
        if (chance(3)) w += 8;
        p.setViewId(random(12) ? 1 : 2);
        if (chance(1)) p.retireView(1);
        if (chance(3)) p.setObjectMotionVectors(1, MotionTextureInput::declared({9000}, w, h, gfx::PixelFormat::RGBA16F));
        if (chance(10)) p.setMotionReactiveMask(1, MotionTextureInput::declared({9001}, w, h, gfx::PixelFormat::RGBA8));
        if (chance(60)) p.acceptViewGpuTiming(p.viewId(), 2 + 8 * part());
        if (chance(60)) shot = relief::shot(&shot);
        const Camera camera = p.jitteredCamera(shot.camera, w, h);
        gfx::PassDesc out;
        const gfx::PassDesc into = p.scenePass(out, w, h);
        dev.beginPass(into), dev.endPass();
        PostFrame f;
        f.viewProj = camera.proj(float(w) / float(h), dev.about.clipDepthZeroToOne) * camera.view(), f.cameraPos = camera.eye(), f.width = w, f.height = h;
        f.depthNear = camera.zNear, f.depthFar = camera.zFar, f.orthographic = camera.ortho;
        shot.projection = f.viewProj, shot.width = uint32_t(w), shot.height = uint32_t(h), shot.zero = dev.about.clipDepthZeroToOne;
        shot.jitter = {camera.jitter.x / 2, camera.jitter.y / 2}, shot.jittered = camera.jitter.x != 0 || camera.jitter.y != 0;
        const bool native = chance(15);
        f.macroReceivers.targets = native ? p.macroReceiverNativeTargets(w, h, into.depthTarget) : p.macroReceiverReplayTargets(w, h, into.depthTarget);
        f.macroReceivers.encoded = f.macroReceivers.targets.metadata.valid();
        if (now.empty() || chance(4)) {
            now.clear();
            for (uint32_t i = 1; i <= many; ++i) now.push_back(relief::receiver(reliefs, shot, i));
        }
        const bool turned = chance(30);
        for (uint32_t i = 0; i < many; ++i) {
            auto& r = now[i];
            auto& g = r.graphHistory;
            r.owner = turned ? many - i : 1 + i;
            if (chance(10)) r.world.m[12] += relief::real(-1e-6, 1e-6);
            if (!g.generation) continue;
            g.projection = shot.projection, g.ray = relief::eyeOf(camera), g.width = shot.width, g.height = shot.height;
            g.orthographic = camera.ortho, g.zeroToOne = shot.zero, g.nativeJitterGrid = shot.jittered, g.jitterUv = shot.jitter;
        }
        sent = now;
        if (native) std::erase_if(sent, [](const auto& r) { return r.graphHistory.generation != nullptr; });
        if (chance(3) && !sent.empty()) relief::spoil(sent[random(uint32_t(sent.size()))], reliefs);
        f.macroReceivers.sources = sent;
        const uint32_t kind = random(10);
        f.macroTemporal.surfaceGraphMembers = kind == 0, f.macroTemporal.count = f.macroTemporal.depthMembers = kind < 5, f.macroTemporal.uncertain = kind == 1;
        f.macroRigidMotion.identity = f.macroTemporal, f.macroRigidMotion.certified = chance(80);
        f.macroRigidMotion.world = mat4::translate({float(random(3)) * 1e-4f, 0, 0});
        p.resolve(dev, out, f);
        dev.endPass();
        const auto& s = p.stats();
        add(uint64_t(s.passes)), add(p.lastError().c_str()), receiver_stats(s), stats(p);
        add(p.macroReceiverHistoryForDiagnostics(1).id), add(p.macroReceiverColorForDiagnostics(1).id);
        seen[0] += s.macroReceiverHistoryStored, seen[1] += s.macroReceiverHistoryUsed, seen[7] += s.macroSurfaceRayJitterHistoryMappedSources > 0;
        if (s.macroSurfaceRayReintersectionMappedSources)
            ++seen[s.macroSurfaceRayReintersectionMulti ? 3 : !s.macroSurfaceRayReintersectionTriangleFaces ? 2 : s.macroSurfaceRayReintersectionTriangleFaces < 3 ? 4
                   : s.macroSurfaceRayReintersectionVirtualPageBytes ? 6 : 5];
    }
    p.shutdown();
    add(dev.gone), add(dev.pictures.size());
}

} // namespace

int run_surfaces(int count, bool each, uint32_t want) {
    state = 0x7654321, relief::state = 77, digest = 2166136261u, now = 100;
    for (int k = 0; k < count; ++k) {
        surfaces();
        if (each) std::printf("%d %08x\n", k, digest);
    }
    std::printf("prisma calls, surfaces %08x; stored %d, used %d, rays %d %d %d %d %d, shifted %d\n", digest, seen[0], seen[1], seen[2], seen[3], seen[4], seen[5], seen[6], seen[7]);
#ifdef __GLIBCXX__
    if (!each && digest != want) return std::puts("FAILED: other calls than before"), 1;
#endif
    return 0;
}

// The end of a frame: graphs of the author with pictures, dirt on the lens, water, larger scenes, programs that a device does not take.
int ended[6]; // graphs drawn, graphs that gave way, pictures of graphs, exposure, scenes made smaller, larger at the end

std::string sum_of_pictures(uint32_t count) {
    std::string nodes = "{\"id\": \"input\", \"op\": \"input\"}, {\"id\": \"at\", \"op\": \"uv\"}", last = "input";
    for (uint32_t i = 0; i < count; ++i) {
        const std::string n = std::to_string(i), path = chance(6) ? "missing" : "picture" + n;
        nodes += ", {\"id\": \"t" + n + "\", \"op\": \"sampleTexture\", \"inputs\": [\"at\"], \"texture\": \"" + path + "\"}";
        nodes += ", {\"id\": \"s" + n + "\", \"op\": \"add\", \"inputs\": [\"" + last + "\", \"t" + n + "\"]}";
        last = "s" + n;
    }
    return "{\"version\": 1, \"domain\": \"postfx\", \"nodes\": [" + nodes + "], \"outputs\": {\"color\": \"" + last + "\"}}";
}

PrismaSettings end_chain(bool larger) {
    std::string text = "{\"hdr\": \"" + std::string(chance(85) ? "on" : "off") + "\", \"effects\": [";
    bool first = true;
    for (const auto& d : prismaCatalog()) {
        const bool plain = d.type == PrismaType::ColorGrade || d.type == PrismaType::Lut || d.type == PrismaType::Posterize || d.type == PrismaType::Vignette ||
                           d.type == PrismaType::Fade || d.type == PrismaType::Letterbox || d.type == PrismaType::Grain;
        const bool often = d.type == PrismaType::ShaderGraph || d.type == PrismaType::LensFlare || d.type == PrismaType::AutoExposure || d.type == PrismaType::LensWater ||
                           d.type == PrismaType::Fsr || d.type == PrismaType::Fxaa;
        if (larger && !plain) continue;
        if (!chance(often ? 60 : 25)) continue;
        std::string one = effect(d);
        if (d.type == PrismaType::ShaderGraph) one = "{\"type\": \"" + std::string(d.id) + "\", \"graph\": " + sum_of_pictures(random(6)) + "}";
        for (const auto& p : d.params)
            if (d.type == PrismaType::LensFlare && p.kind == PrismaParamKind::Text && chance(60)) one.insert(one.size() - 1, ", \"" + std::string(p.name) + "\": \"dirt\"");
        text += (first ? "" : ", ") + one, first = false;
    }
    return parsePrisma(Json::parse(text + "]}"), {});
}

void ends() {
    Screen dev;
    dev.about.clipDepthZeroToOne = random(2), dev.about.renderTargetFlipY = random(2);
    dev.about.backend = chance(70) ? gfx::Backend::Vulkan : gfx::Backend::Metal;
    const bool larger = chance(30);
    flag("NEMI_PRISMA_AUTO_EXPOSURE", 80), flag("NEMI_PRISMA_JITTER", 40), flag("NEMI_PRISMA_UPSCALE", 40), flag("NEMI_PRISMA_ADAPTIVE", 0);
    flag("NEMI_PRISMA_TEMPORAL", 60, "0"), flag("NEMI_PRISMA_DOF", 50, "0"), flag("NEMI_PRISMA_MOTION_BLUR", 50, "0"), flag("NEMI_PRISMA_MACRO_FOCUS", 0);
    Prisma p;
    if (!p.init(dev)) add("no start");
    p.setImageLoader([](const std::string& path, int& w, int& h, std::vector<uint8_t>& out) {
        w = 256, h = 16, out.assign(256 * 16 * 4, 7);
        return path != "missing";
    });
    p.setSettings(end_chain(larger));
    p.setQuality(larger ? PrismaQuality::High : PrismaQuality(1 + random(3)));
    if (larger) p.setMacroRasterSampling(2 + 2 * random(2), 1u << 24);
    if (chance(50)) p.enableLiveTuning(1);
    if (chance(60)) dev.refuses = 4 + random(100);
    const bool wet = !larger && chance(50);
    for (int frame = 0, last = 4 + int(random(6)); frame < last; ++frame) {
        dev.next_frame(), now += 0.004 + 0.03 * part();
        if (chance(5)) p.setSettings(end_chain(larger));
        p.setViewId(random(4) ? 1 : 2);
        if (wet) {
            PrismaUnderwater w;
            w.submerged = random(3), w.tintR = part(), w.tintG = part(), w.tintB = part(), w.absorption = part(), w.depthMetres = 9 * part();
            w.distortion = part(), w.scattering = part(), w.surfaceBlend = chance(50) ? part() : -1, w.surfaceOffset = around(1);
            p.setUnderwater(w, 0.1f + part());
        }
        const auto drawn = p.renderSizeForOutput(320, 180);
        add(uint64_t(drawn.first)), add(uint64_t(drawn.second));
        Camera camera;
        camera = p.jitteredCamera(camera, drawn.first, drawn.second);
        if (!p.active()) { add("off"); continue; }
        gfx::PassDesc out;
        if (chance(20)) out.depthTarget = {random(2) ? 9u : 103u};
        dev.beginPass(p.scenePass(out, drawn.first, drawn.second)), dev.endPass();
        PostFrame f;
        f.viewProj = camera.proj(16.0f / 9, dev.about.clipDepthZeroToOne) * camera.view(), f.cameraPos = camera.eye();
        f.width = drawn.first, f.height = drawn.second, f.lighting.sunDir = {0.3f, 0.5f, 0.8f}, f.depthNear = 0.5f, f.depthFar = 500;
        p.resolve(dev, out, f);
        dev.endPass();
        const auto& s = p.stats();
        for (const uint64_t v : {uint64_t(s.passes), uint64_t(s.effects), uint64_t(s.macroRasterSamplesPerAxis), uint64_t(s.macroRasterResolved), uint64_t(s.spatialUpscaled)}) add(v);
        add(p.lastError().c_str());
        ended[4] += s.macroRasterResolved, ended[5] += s.spatialUpscaled;
        if (const auto* r = p.effectReport(p.viewId())) {
            for (const int v : {r->autoExposureTextureSlot, int(r->compositeEncoded), r->shaderGraphTextures, int(r->shaderGraphFallback), int(r->manualExposureEncoded),
                                int(r->autoExposureFrozen), int(r->autoExposureRegionMetered), int(r->autoExposureBoxMetered), int(r->toneMappingEncoded)}) add(uint64_t(int64_t(v)));
            for (const auto& e : r->effects) {
                add(uint64_t(e.type)), add(e.requested), add(e.pipelinePrepared), add(e.encoded), add(e.degraded), add(e.reason.c_str());
                if (e.type == PrismaType::ShaderGraph) ended[0] += e.encoded, ended[1] += r->shaderGraphFallback, ended[2] += r->shaderGraphTextures;
            }
            ended[3] += r->autoExposureTextureSlot >= 0;
        }
        stats(p);
    }
    p.shutdown();
    add(dev.gone), add(dev.pictures.size());
}

int run_ends(int count, bool each, uint32_t want) {
    state = 0x7654321, digest = 2166136261u, now = 100;
    for (int k = 0; k < count; ++k) {
        ends();
        if (each) std::printf("%d %08x\n", k, digest);
    }
    std::printf("prisma calls, ends %08x; graphs %d, without %d, their pictures %d, exposure %d, made smaller %d, larger %d\n", digest, ended[0], ended[1], ended[2],
                ended[3], ended[4], ended[5]);
#ifdef __GLIBCXX__
    if (!each && digest != want) return std::puts("FAILED: other calls than before"), 1;
#endif
    return 0;
}

int run(bool wide, int count, bool each, uint32_t want) {
    state = 0x1234567 + wide, digest = 2166136261u, now = 100;
    for (int k = 0; k < count; ++k) {
        scene(k, wide);
        if (each) std::printf("%d %08x\n", k, digest);
    }
    std::printf("prisma calls%s %08x\n", wide ? ", wide" : "", digest);
#ifdef __GLIBCXX__
    if (!each && digest != want) return std::puts("FAILED: other calls than before"), 1;
#endif
    return 0;
}

int nemiMain(int argc, char** argv) { // the platform layer of nemi_runtime has main()
    if (argc > 2 && *argv[2] == 's') return run_surfaces(std::atoi(argv[1]), true, 0);
    if (argc > 2 && *argv[2] == 'e') return run_ends(std::atoi(argv[1]), true, 0);
    if (argc > 1) return run(argc > 2, std::atoi(argv[1]), true, 0);
    const int plain = run(false, 400, false, 0x8a7e0673u);
    return run(true, 400, false, 0x24bfaafcu) + run_surfaces(1000, false, 0x1f536b84u) + run_ends(600, false, 0x25ae3b1du) + plain;
}

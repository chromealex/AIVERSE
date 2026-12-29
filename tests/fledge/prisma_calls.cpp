// Every call that PRISMA makes to a graphics device in many frames of any chains of effects, sizes, views and refusals, as one sum. The
// sum was recorded with the C++ that engine/fledge/post_*.fdg replaced.
#include "recorder.h"
#include "engine/platform/Platform.h"
#include "engine/render/Prisma.h"
#include "engine/render/PrismaData.h"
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
    bool hdr = true;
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

PrismaSettings chain() {
    std::string text = "{\"hdr\": \"" + std::string(chance(80) ? "on" : "off") + "\", \"effects\": [";
    bool first = true;
    const uint32_t many = 5 + random(70);
    for (const auto& d : prismaCatalog()) if (chance(many)) {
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

void scene(int k) {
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
    Prisma p;
    if (!p.init(dev)) add("no start");
    p.setImageLoader([](const std::string&, int& w, int& h, std::vector<uint8_t>& out) {
        w = 256, h = 16, out.assign(256 * 16 * 4, 7);
        return true;
    });
    p.setSettings(chain());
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
        if (chance(6)) p.setSettings(chain());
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
        p.resolve(dev, out, f);
        dev.endPass();
        add(uint64_t(p.stats().passes)), add(uint64_t(p.stats().effects)), add(p.lastError().c_str());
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

} // namespace

int nemiMain(int argc, char** argv) { // the platform layer of nemi_runtime has main()
    const int count = argc > 1 ? std::atoi(argv[1]) : 400;
    for (int k = 0; k < count; ++k) {
        scene(k);
        if (argc > 1) std::printf("%d %08x\n", k, digest);
    }
    std::printf("prisma calls %08x\n", digest);
#ifdef __GLIBCXX__
    if (count == 400 && digest != 0x8a7e0673u) return std::puts("FAILED: other calls than before"), 1;
#endif
    return 0;
}

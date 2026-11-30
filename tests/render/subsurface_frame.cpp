// Subsurface / translucency through the production Renderer3D on real Linux GLES3 (EGL llvmpipe) and Vulkan
// (lavapipe): `aiverse_subsurface_frame gles3|vulkan`.
//
//   * a leaf (double-sided quad) with the sun BEHIND it glows from the back in the transmissionTint colour;
//   * the same leaf lit only by a point lamp behind it glows too (local lights);
//   * thick wax transmits less sun than thin wax (path length from the sun shadow map);
//   * mode none and the pre-block fields (thinTransmission, sss*) give the same frame as before the block.
//
// Former-frame check: AIVERSE_SSS_WRITE_DIR=<dir> writes every capture as PPM; AIVERSE_SSS_BASELINE_DIR=<dir>
// compares the captures of the "legacy-*" and "none-*" cases against PPMs written by a build of the previous
// main (the cases only use fields that existed there, so this file also compiles on it) and fails on any
// changed byte. AIVERSE_SSS_EVIDENCE_DIR=<dir> writes the preset comparison captures as PNG-free PPMs.
#include "engine/gfx/Gfx.h"
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/data/Json.h"
#include "engine/render/Lights.h"
#include "engine/render/Prisma.h"
#include "engine/render/PrismaData.h"
#include "engine/render/Renderer3D.h"
#if __has_include("engine/render/Subsurface.h")
#include "engine/render/Subsurface.h"
#define AIVERSE_HAS_SUBSURFACE_BLOCK 1
#endif
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace {
namespace gfx = aiverse::gfx;
using namespace aiverse::render;
constexpr int kSide = 96;
int g_checks = 0, g_failures = 0;
void check(bool ok, const std::string& what) {
    ++g_checks;
    if (!ok) { ++g_failures; std::fprintf(stderr, "FAIL [subsurface] %s\n", what.c_str()); }
}

struct EglOwner {
    EGLDisplay display = EGL_NO_DISPLAY;
    EGLContext context = EGL_NO_CONTEXT;
    EGLSurface surface = EGL_NO_SURFACE;
    bool init() {
        // Surfaceless Mesa first (headless CI / containers), then the default display.
        auto getPlatformDisplay = reinterpret_cast<PFNEGLGETPLATFORMDISPLAYEXTPROC>(eglGetProcAddress("eglGetPlatformDisplayEXT"));
        if (getPlatformDisplay) display = getPlatformDisplay(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, nullptr);
        if (display == EGL_NO_DISPLAY) display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
        if (display == EGL_NO_DISPLAY || !eglInitialize(display, nullptr, nullptr)) return false;
        if (!eglBindAPI(EGL_OPENGL_ES_API)) return false;
        const EGLint attrs[] = {EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
                                EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_DEPTH_SIZE, 24, EGL_NONE};
        EGLConfig config{};
        EGLint count = 0;
        if (!eglChooseConfig(display, attrs, &config, 1, &count) || count != 1) return false;
        const EGLint contextAttrs[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
        context = eglCreateContext(display, config, EGL_NO_CONTEXT, contextAttrs);
        const EGLint surfaceAttrs[] = {EGL_WIDTH, kSide, EGL_HEIGHT, kSide, EGL_NONE};
        surface = eglCreatePbufferSurface(display, config, surfaceAttrs);
        return context != EGL_NO_CONTEXT && surface != EGL_NO_SURFACE &&
               eglMakeCurrent(display, surface, surface, context) == EGL_TRUE;
    }
    ~EglOwner() {
        if (display == EGL_NO_DISPLAY) return;
        eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (surface != EGL_NO_SURFACE) eglDestroySurface(display, surface);
        if (context != EGL_NO_CONTEXT) eglDestroyContext(display, context);
        eglTerminate(display);
    }
};

struct Frame { int width = 0, height = 0; std::vector<uint8_t> rgba; };
bool valid(const Frame& f) { return f.width == kSide && f.height == kSide && f.rgba.size() == size_t(kSide * kSide * 4); }

bool writePpm(const Frame& f, const std::string& path) {
    std::ofstream out(path, std::ios::binary);
    if (!out) return false;
    out << "P6\n" << f.width << " " << f.height << "\n255\n";
    for (size_t i = 0; i < f.rgba.size(); i += 4) out.write(reinterpret_cast<const char*>(f.rgba.data() + i), 3);
    return bool(out);
}
bool readPpm(const std::string& path, Frame& f) {
    std::ifstream in(path, std::ios::binary);
    std::string magic;
    int w = 0, h = 0, max = 0;
    if (!(in >> magic >> w >> h >> max) || magic != "P6" || max != 255) return false;
    in.get();
    f.width = w; f.height = h; f.rgba.assign(size_t(w) * size_t(h) * 4, 255);
    for (size_t i = 0; i < f.rgba.size(); i += 4) in.read(reinterpret_cast<char*>(f.rgba.data() + i), 3);
    return bool(in);
}

// Mean linear-ish RGB of a small window around (x, y) (rows: top first).
struct Rgb { double r = 0, g = 0, b = 0; double luma() const { return 0.2126 * r + 0.7152 * g + 0.0722 * b; } };
Rgb mean(const Frame& f, int cx, int cy, int radius = 3) {
    Rgb s; int n = 0;
    for (int y = cy - radius; y <= cy + radius; ++y)
        for (int x = cx - radius; x <= cx + radius; ++x, ++n) {
            const uint8_t* p = f.rgba.data() + (size_t(std::clamp(y, 0, kSide - 1)) * kSide + size_t(std::clamp(x, 0, kSide - 1))) * 4;
            s.r += p[0] / 255.0; s.g += p[1] / 255.0; s.b += p[2] / 255.0;
        }
    s.r /= n; s.g /= n; s.b /= n;
    return s;
}
int maxDelta(const Frame& a, const Frame& b, int* changed = nullptr) {
    if (!valid(a) || !valid(b)) return 999;
    int worst = 0, count = 0;
    for (size_t i = 0; i < a.rgba.size(); i += 4) {
        int d = 0;
        for (int c = 0; c < 3; ++c) d = std::max(d, std::abs(int(a.rgba[i + c]) - int(b.rgba[i + c])));
        worst = std::max(worst, d);
        count += d > 0;
    }
    if (changed) *changed = count;
    return worst;
}

std::unique_ptr<Model> meshModel(std::vector<ModelVertex> verts, std::vector<uint32_t> idx, const Material& mat, const char* name) {
    auto m = std::make_unique<Model>();
    m->path = std::string("subsurface-test/") + name;
    m->batching.autoLod = false;
    float3 lo{1e9f, 1e9f, 1e9f}, hi{-1e9f, -1e9f, -1e9f};
    for (const auto& v : verts) { lo = min3(lo, v.pos); hi = max3(hi, v.pos); }
    m->vertices = std::move(verts);
    m->indices = std::move(idx);
    Primitive prim;
    prim.indexCount = uint32_t(m->indices.size()); prim.vertexCount = uint32_t(m->vertices.size()); prim.material = 0;
    prim.boundsMin = lo; prim.boundsMax = hi;
    MeshDef mesh; mesh.name = name; mesh.primitives.push_back(prim);
    mesh.boundsMin = lo; mesh.boundsMax = hi;
    m->meshes.push_back(std::move(mesh));
    Node node; node.name = name; node.mesh = 0;
    m->nodes.push_back(node);
    m->materials.push_back(mat);
    m->finalize();
    return m;
}
ModelVertex vtx(float3 p, float3 n, float u, float v, float3 t) {
    ModelVertex x; x.pos = p; x.nrm = n; x.uv = {u, v}; x.tangent = {t.x, t.y, t.z, 1}; return x;
}
// Leaf: unit quad in the XY plane facing +Z (towards the camera), double-sided.
std::unique_ptr<Model> leaf(const Material& mat) {
    std::vector<ModelVertex> v = {vtx({-1, -1, 0}, {0, 0, 1}, 0, 1, {1, 0, 0}), vtx({1, -1, 0}, {0, 0, 1}, 1, 1, {1, 0, 0}),
                                  vtx({1, 1, 0}, {0, 0, 1}, 1, 0, {1, 0, 0}), vtx({-1, 1, 0}, {0, 0, 1}, 0, 0, {1, 0, 0})};
    return meshModel(std::move(v), {0, 1, 2, 0, 2, 3}, mat, "leaf");
}
// Box centred at the origin with half extents h (outward normals).
std::unique_ptr<Model> box(float3 h, const Material& mat) {
    std::vector<ModelVertex> v; std::vector<uint32_t> idx;
    const float3 axes[3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    for (int a = 0; a < 3; ++a)
        for (float s : {1.0f, -1.0f}) {
            const float3 n = axes[a] * s, t = axes[(a + 1) % 3], b = cross(n, t);
            const float ht = dot(t, h) < 0 ? -dot(t, h) : dot(t, h), hb = std::fabs(dot(b, h)), hn = std::fabs(dot(n, h));
            const uint32_t base = uint32_t(v.size());
            const float c[4][2] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
            for (auto& q : c) v.push_back(vtx(n * hn + t * (q[0] * ht) + b * (q[1] * hb), n, (q[0] + 1) * .5f, (q[1] + 1) * .5f, t));
            idx.insert(idx.end(), {base, base + 1, base + 2, base, base + 2, base + 3});
        }
    return meshModel(std::move(v), std::move(idx), mat, "box");
}
std::unique_ptr<Model> sphere(float radius, const Material& mat) {
    std::vector<ModelVertex> v; std::vector<uint32_t> idx;
    const int rings = 16, segs = 24;
    for (int r = 0; r <= rings; ++r)
        for (int s = 0; s <= segs; ++s) {
            const float th = 3.14159265f * float(r) / rings, ph = 6.2831853f * float(s) / segs;
            const float3 n{std::sin(th) * std::cos(ph), std::cos(th), std::sin(th) * std::sin(ph)};
            v.push_back(vtx(n * radius, n, float(s) / segs, float(r) / rings, normalize(float3{-std::sin(ph), 0, std::cos(ph)})));
        }
    for (int r = 0; r < rings; ++r)
        for (int s = 0; s < segs; ++s) {
            const uint32_t a = uint32_t(r * (segs + 1) + s), b = a + uint32_t(segs + 1);
            idx.insert(idx.end(), {a, a + 1, b, a + 1, b + 1, b});
        }
    return meshModel(std::move(v), std::move(idx), mat, "sphere");
}

struct Scene {
    float3 sunDir{0, 0.35f, -1};        // towards the sun; default: behind the object, seen from +Z
    float sunIntensity = 1.6f;
    bool lamp = false;                  // a point lamp behind the object
    bool lampOnly = false;
    bool gridLamp = false;
    float lampZ = -1.4f;                // lamp position along the view axis (negative: behind the object)              // the lamp through the static light grid (baked cube shadows), as the museum
    ShadowQuality shadows = ShadowQuality::Off;
};

struct Host {
    gfx::Device* dev = nullptr;
    Frame render(Model& model, const Scene& scene, const mat4& world = mat4{}) {
        Renderer3D r;
        if (!r.init(*dev)) { check(false, "Renderer3D init: " + dev->lastError()); return {}; }
        r.setShadowQuality(scene.shadows);
        r.setTraceEnabled(false);
        r.setModelReflectionsEnabled(false);
        r.setMaterialQuality(MaterialQuality::High);
        r.lights.setQuality(scene.lamp ? LightQuality::High : LightQuality::Off);
        const auto lampLight = [&scene] { PointLight l; l.pos = {0, 0.2f, scene.lampZ}; l.radius = 5; l.color = {1, 1, 1}; l.intensity = 2.2f; return l; };
        if (scene.lamp && scene.gridLamp && !r.lights.setStaticPointLights({lampLight()}, 1.0f)) check(false, "static light grid");
        r.lighting.fogDensity = 0;
        r.lighting.sunDir = normalize(scene.sunDir);
        r.lighting.sunIntensity = scene.lampOnly ? 0.0f : scene.sunIntensity;
        r.lighting.sunColor = {1, 1, 1};
        r.lighting.skyColor = {0.05f, 0.05f, 0.06f};
        r.lighting.groundColor = {0.03f, 0.03f, 0.03f};
        Camera cam;
        cam.target = {0, 0, 0}; cam.distance = 4.2f; cam.yaw = 0; cam.pitch = 0.0f;
        cam.minDistance = 0.1f; cam.zNear = 0.05f; cam.zFar = 60; cam.fovY = 0.8f;
        // The static light grid is a linear-scene (HDR) feature: render it through PRISMA like the museum.
        Prisma post;
        const bool hdr = scene.gridLamp;
        if (hdr) {
            if (!post.init(*dev)) { check(false, "PRISMA init"); return {}; }
            post.setQuality(PrismaQuality::High);
            PrismaSettings ps = parsePrisma(aiverse::Json::parse(R"({"effects":[{"type":"bloom","threshold":64,"intensity":0.01}]})"), aiverse::Json());
            ps.hdr = HdrMode::On;
            post.setSettings(ps);
        }
        Frame out;
        for (int f = 0; f < 3; ++f) {
            const bool last = f == 2;
            if (last) dev->captureNextFrame([&out](int w, int h, std::vector<uint8_t> px) { out.width = w; out.height = h; out.rgba = std::move(px); });
            dev->beginFrame(kSide, kSide);
            r.beginScene(cam, kSide, kSide);
            if (scene.lamp && !scene.gridLamp) r.lights.add(lampLight());
            ModelDraw d; d.model = &model; d.world = world; d.persistentId = 7;
            r.drawModel(d);
            gfx::PassDesc pass{};
            pass.clearColor[0] = pass.clearColor[1] = pass.clearColor[2] = 0.0f; pass.clearColor[3] = 1.0f;
            if (hdr) { r.render(pass, &post); r.resolvePrisma(); }
            else r.render(pass);
            dev->endPass();
            dev->endFrame();
        }
        for (int k = 0; k < 4 && out.rgba.empty(); ++k) { dev->beginFrame(kSide, kSide); dev->endFrame(); }
        dev->waitForResourceIdle();
        if (hdr) post.shutdown();
        r.shutdown();
        return out;
    }
    Frame shot(const Material& mat, const Scene& scene, const std::string& shape = "leaf") {
        auto m = shape == "box" ? box({0.6f, 0.6f, 0.6f}, mat) : shape == "slab" ? box({0.8f, 0.8f, 0.05f}, mat) :
                 shape == "thickslab" ? box({0.8f, 0.8f, 0.4f}, mat) : shape == "sphere" ? sphere(0.9f, mat) : leaf(mat);
        if (!uploadModel(*dev, *m)) { check(false, "upload " + shape); return {}; }
        Frame f = render(*m, scene);
        releaseModel(*dev, *m);
        return f;
    }
};

std::string g_writeDir, g_baselineDir, g_evidenceDir, g_backend;
void record(const std::string& name, const Frame& f) {
    check(valid(f), name + ": no capture");
    if (!g_writeDir.empty()) writePpm(f, g_writeDir + "/" + g_backend + "-" + name + ".ppm");
    if (!g_baselineDir.empty() && (name.rfind("legacy-", 0) == 0 || name.rfind("none-", 0) == 0)) {
        Frame before;
        if (!readPpm(g_baselineDir + "/" + g_backend + "-" + name + ".ppm", before)) { check(false, name + ": baseline missing"); return; }
        int changed = 0;
        const int d = maxDelta(before, f, &changed);
        std::printf("[subsurface] %s vs former main: max delta %d, changed pixels %d\n", name.c_str(), d, changed);
        check(d == 0, name + ": frame differs from the former main");
    }
}
void evidence(const std::string& name, const Frame& f) {
    if (!g_evidenceDir.empty() && valid(f)) writePpm(f, g_evidenceDir + "/" + g_backend + "-" + name + ".ppm");
}
#if defined(AIVERSE_HAS_SUBSURFACE_BLOCK)
// Ray-traced reflections (Vulkan ray query): a mirror floor reflecting a leaf that has the sun behind it. The hit
// shading (RtHitShading.h / RtReflectionShaders.h) evaluates the same subsurface core as the raster shader.
// Returns the mean luminance of the floor rows (bottom third) or -1 when RT is unavailable.
double rtFloorLuma(gfx::Device& dev, const Material& leafMat, bool rt) {
    Material mirror; mirror.baseColor = {1, 1, 1, 1}; mirror.metallic = 1; mirror.roughness = 0.05f; mirror.doubleSided = true;
    std::vector<ModelVertex> fv = {vtx({-3, 0, -3}, {0, 1, 0}, 0, 0, {1, 0, 0}), vtx({3, 0, -3}, {0, 1, 0}, 1, 0, {1, 0, 0}),
                                   vtx({3, 0, 3}, {0, 1, 0}, 1, 1, {1, 0, 0}), vtx({-3, 0, 3}, {0, 1, 0}, 0, 1, {1, 0, 0})};
    auto floor = meshModel(std::move(fv), {0, 2, 1, 0, 3, 2}, mirror, "mirror-floor");
    auto leafModel = leaf(leafMat);
    if (!uploadModel(dev, *floor) || !uploadModel(dev, *leafModel)) return -1;
    Renderer3D r;
    if (!r.init(dev)) return -1;
    r.setShadowQuality(ShadowQuality::Off);
    r.setMaterialQuality(MaterialQuality::High);
    r.lighting.fogDensity = 0;
    r.lighting.sunDir = normalize(float3{0, 0.25f, -1});
    r.lighting.sunIntensity = 1.2f;
    r.lighting.sunColor = {1, 1, 1};
    r.lighting.skyColor = {0.03f, 0.03f, 0.035f};
    r.lighting.groundColor = {0.02f, 0.02f, 0.02f};
    Prisma post;
    if (!post.init(dev)) return -1;
    post.setQuality(PrismaQuality::High);
    std::string fx = R"([{"type":"bloom","threshold":64,"intensity":0.01})";
    if (rt) fx += R"(,{"type":"rayTracedReflections","mode":"full","resolutionScale":1,"temporal":false,"denoise":false})";
    fx += "]";
    PrismaSettings ps = parsePrisma(aiverse::Json::parse("{\"effects\":" + fx + "}"), aiverse::Json());
    ps.hdr = HdrMode::On;
    post.setSettings(ps);
    Camera cam; cam.target = {0, 0.3f, -0.6f}; cam.distance = 4.0f; cam.pitch = 0.42f; cam.yaw = 0;
    cam.minDistance = 0.1f; cam.zNear = 0.05f; cam.zFar = 60; cam.fovY = 0.9f;
    Frame out;
    for (int f = 0; f < 6; ++f) {
        if (f == 5) dev.captureNextFrame([&out](int w, int h, std::vector<uint8_t> px) { out.width = w; out.height = h; out.rgba = std::move(px); });
        dev.beginFrame(kSide, kSide);
        r.beginScene(cam, kSide, kSide);
        ModelDraw d; d.flags = kDrawStatic;
        d.model = floor.get(); d.persistentId = 1; r.drawModel(d);
        d.model = leafModel.get(); d.world = mat4::translate({0, 0.75f, -1.2f}) * mat4::scale({0.6f, 0.6f, 0.6f}); d.persistentId = 2; r.drawModel(d);
        r.render(gfx::PassDesc{}, &post);
        r.resolvePrisma();
        dev.endPass();
        dev.endFrame();
    }
    for (int k = 0; k < 4 && out.rgba.empty(); ++k) { dev.beginFrame(kSide, kSide); dev.endFrame(); }
    const bool rtOn = post.stats().rtReflections;
    dev.waitForResourceIdle();
    post.shutdown();
    r.shutdown();
    releaseModel(dev, *floor); releaseModel(dev, *leafModel);
    if (!valid(out) || (rt && !rtOn)) return -1;
    if (!g_evidenceDir.empty()) writePpm(out, g_evidenceDir + "/" + g_backend + "-rt-" + (leafMat.subsurface.mode == SubsurfaceMode::None ? "opaque" : "foliage") + (rt ? "-rt" : "-raster") + ".ppm");
    double sum = 0; int n = 0;
    for (int y = kSide * 2 / 3; y < kSide; ++y)
        for (int x = 0; x < kSide; ++x, ++n) {
            const uint8_t* p = out.rgba.data() + (size_t(y) * kSide + size_t(x)) * 4;
            sum += (0.2126 * p[0] + 0.7152 * p[1] + 0.0722 * p[2]) / 255.0;
        }
    return sum / n;
}
#endif
} // namespace

int aiverseMain(int argc, char** argv) {
    if (argc < 2 || (std::string(argv[1]) != "gles3" && std::string(argv[1]) != "vulkan")) {
        std::fputs("Usage: aiverse_subsurface_frame {gles3|vulkan}\n", stderr);
        return 2;
    }
    g_backend = argv[1];
    const bool vulkan = g_backend == "vulkan";
    if (const char* d = std::getenv("AIVERSE_SSS_WRITE_DIR")) g_writeDir = d;
    if (const char* d = std::getenv("AIVERSE_SSS_BASELINE_DIR")) g_baselineDir = d;
    if (const char* d = std::getenv("AIVERSE_SSS_EVIDENCE_DIR")) g_evidenceDir = d;
    EglOwner egl;
    std::unique_ptr<gfx::Device> dev;
    if (vulkan) {
        std::string error;
        dev = gfx::createVulkanDevice(gfx::VulkanWindow{}, &error);
        if (!dev) { std::printf("[subsurface] SKIP: no Vulkan (%s)\n", error.c_str()); return 77; }
    } else {
        if (!egl.init() || !glGetString(GL_VERSION)) { std::printf("[subsurface] SKIP: no EGL GLES3\n"); return 77; }
        dev = gfx::createGLDevice(gfx::Backend::GLES3);
        if (!dev) { std::fputs("FAIL [subsurface] GLES3 device\n", stderr); return 1; }
    }
    std::printf("[subsurface] backend=%s device=%s\n", g_backend.c_str(), dev->info().name.c_str());
    Host host; host.dev = dev.get();

    Material plain; plain.baseColor = {0.8f, 0.8f, 0.8f, 1}; plain.roughness = 0.8f; plain.doubleSided = true;
    const Scene backSun;                                  // sun behind the leaf
    Scene frontSun; frontSun.sunDir = {0.3f, 0.5f, 1};   // sun on the camera side
    Scene lamp; lamp.lamp = true; lamp.lampOnly = true;   // only a point lamp behind the leaf
    Scene shadowed; shadowed.shadows = ShadowQuality::Medium; shadowed.sunDir = {0, 0.15f, -1};

    // ---- former-frame cases (fields that existed before the block)
    const Frame noneBack = host.shot(plain, backSun);      record("none-leaf-backsun", noneBack);
    const Frame noneFront = host.shot(plain, frontSun);    record("none-leaf-frontsun", noneFront);
    const Frame noneLamp = host.shot(plain, lamp);         record("none-leaf-lamp", noneLamp);
    record("none-sphere-frontsun", host.shot(plain, frontSun, "sphere"));
    Material thin = plain; thin.thinTransmission = 0.35f;
    const Frame legacyThin = host.shot(thin, backSun);     record("legacy-thin-backsun", legacyThin);
    record("legacy-thin-lamp", host.shot(thin, lamp));
    Material wrap = plain; wrap.sssStrength = 0.6f; wrap.sssScale = 0.8f; wrap.sssColor = {1.0f, 0.35f, 0.22f};
    record("legacy-wrap-sphere-frontsun", host.shot(wrap, frontSun, "sphere"));
    record("legacy-wrap-sphere-backsun", host.shot(wrap, backSun, "sphere"));
    Material volume = wrap; volume.sssThickness = 0.3f;
    record("legacy-volume-slab-shadowed", host.shot(volume, shadowed, "slab"));
    Material combined = wrap; combined.thinTransmission = 0.35f; combined.sssThickness = 0.06f;
    record("legacy-combined-sphere-backsun", host.shot(combined, backSun, "sphere"));
    Material skin = plain; skin.shading = ShadingModel::Skin; skin.humanProfile = {0.2f, 0.4f};
    skin.baseColor = {0.75f, 0.55f, 0.45f, 1}; skin.doubleSided = false;
    const Frame skinFront = host.shot(skin, frontSun, "sphere");
    if (!g_writeDir.empty()) writePpm(skinFront, g_writeDir + "/" + g_backend + "-skin-sphere-frontsun.ppm");
    const Frame skinBack = host.shot(skin, backSun, "sphere");
    if (!g_writeDir.empty()) writePpm(skinBack, g_writeDir + "/" + g_backend + "-skin-sphere-backsun.ppm");

    // VIVID skin moved onto the block: report how far the frame moved (not a byte gate; tests/vivid own the look).
    if (!g_baselineDir.empty())
        for (const auto& [name, frame] : {std::pair<std::string, const Frame*>{"skin-sphere-frontsun", &skinFront},
                                          std::pair<std::string, const Frame*>{"skin-sphere-backsun", &skinBack}}) {
            Frame before;
            if (!readPpm(g_baselineDir + "/" + g_backend + "-" + name + ".ppm", before)) continue;
            int changed = 0;
            const int d = maxDelta(before, *frame, &changed);
            std::printf("[subsurface] %s (VIVID skin via the block) vs former main: max delta %d, changed pixels %d\n",
                        name.c_str(), d, changed);
            check(d <= 8, name + ": skin through the block stays within 8/255 of the former skin lobe");
        }
    const int c = kSide / 2;
    // Pre-block physics that must hold on any build: a back-lit thin sheet is brighter than an opaque one.
    check(mean(legacyThin, c, c).luma() > mean(noneBack, c, c).luma() + 0.02, "legacy thin sheet glows from the back");

#if defined(AIVERSE_HAS_SUBSURFACE_BLOCK)
    // ---- the block: explicit legacy-equivalent rows give the same frame as the old fields
    {
        Material explicitThin = plain;
        explicitThin.subsurface = legacySubsurface(0.35f, 0, {1, 1, 1}, 0.5f, 0);
        const int d = maxDelta(legacyThin, host.shot(explicitThin, backSun));
        std::printf("[subsurface] explicit legacy-equivalent thin block vs thinTransmission: max delta %d\n", d);
        check(d == 0, "explicit legacy-equivalent block = old field frame");
    }
    // ---- leaf against the sun glows in the transmission tint
    {
        Material white = plain; white.baseColor = {0.9f, 0.9f, 0.9f, 1};
        Material tinted = white;
        tinted.subsurface.mode = SubsurfaceMode::Thin;
        tinted.subsurface.thinTransmission = 0.3f;
        tinted.subsurface.transmissionTint = {1.0f, 0.55f, 0.15f};
        tinted.subsurface.ambientTransmission = false;
        Scene softSun = backSun; softSun.sunIntensity = 0.5f;   // below the tone curve shoulder: colour ratios survive
        const Frame opaque = host.shot(white, softSun), lit = host.shot(tinted, softSun);
        record("block-tinted-leaf-backsun", lit);
        const Rgb a = mean(opaque, c, c), b = mean(lit, c, c);
        const Rgb d{b.r - a.r, b.g - a.g, b.b - a.b};
        std::printf("[subsurface] back-lit leaf: opaque (%.3f %.3f %.3f) tinted (%.3f %.3f %.3f)\n", a.r, a.g, a.b, b.r, b.g, b.b);
        check(d.r > 0.08, "sun behind the leaf lights its front (red)");
        check(d.r > d.g * 1.2 && d.g > d.b * 1.5, "transmitted light has the transmissionTint colour (r > g > b)");
        // Same leaf with the sun in front: the block does not brighten the lit side beyond the energy split.
        const Frame frontLit = host.shot(tinted, frontSun);
        check(mean(frontLit, c, c).luma() <= mean(host.shot(white, frontSun), c, c).luma() + 0.01,
              "front-lit thin sheet keeps (1 - thin) of the front diffuse");
        evidence("leaf-tinted-backsun", lit);
    }
    // ---- the same leaf lit by a point lamp behind it
    {
        Material leafMat = plain;
        leafMat.subsurface = subsurfacePreset("foliage");
        leafMat.baseColor = {0.35f, 0.7f, 0.25f, 1};
        Material opaque = plain; opaque.baseColor = leafMat.baseColor;
        const Frame dark = host.shot(opaque, lamp), lit = host.shot(leafMat, lamp);
        record("block-foliage-leaf-lamp", lit);
        const double before = mean(dark, c, c).luma(), after = mean(lit, c, c).luma();
        std::printf("[subsurface] leaf + lamp behind: opaque %.4f, foliage preset %.4f\n", before, after);
        check(after > before + 0.03, "a point lamp behind the leaf shines through it");
        Scene grid = lamp; grid.gridLamp = true;
        Scene gridFront = grid; gridFront.lampZ = 1.4f;
        const double frontLit = mean(host.shot(opaque, gridFront), c, c).luma();
        std::printf("[subsurface] grid lamp in front of the opaque leaf: %.4f\n", frontLit);
        const double gridDark = mean(host.shot(opaque, grid), c, c).luma();
        const Frame gridLit = host.shot(leafMat, grid);
        const double gridAfter = mean(gridLit, c, c).luma();
        std::printf("[subsurface] leaf + lamp behind (static light grid): opaque %.4f, foliage preset %.4f\n", gridDark, gridAfter);
        check(gridAfter > gridDark + 0.03, "a grid lamp behind the leaf shines through it");
        evidence("leaf-foliage-gridlamp", gridLit);
        Material noLocal = leafMat; noLocal.subsurface.localLights = false;
        check(mean(host.shot(noLocal, lamp), c, c).luma() < after - 0.02, "localLights=false ignores the lamp");
        evidence("leaf-foliage-lamp", lit);
    }
    // ---- thick wax transmits less than thin wax (sun shadow-map path)
    {
        Material wax = plain;
        wax.subsurface = subsurfacePreset("wax");
        wax.subsurface.thickness = 1.0f;
        wax.subsurface.mfp = {0.25f, 0.18f, 0.12f};
        wax.subsurface.localLights = false;
        wax.doubleSided = false;
        const Frame thinSlab = host.shot(wax, shadowed, "slab"), thickSlab = host.shot(wax, shadowed, "thickslab");
        Material waxOpaque = wax; waxOpaque.subsurface = Subsurface{};
        const Frame thinRef = host.shot(waxOpaque, shadowed, "slab"), thickRef = host.shot(waxOpaque, shadowed, "thickslab");
        const double tThin = mean(thinSlab, c, c).luma() - mean(thinRef, c, c).luma();
        const double tThick = mean(thickSlab, c, c).luma() - mean(thickRef, c, c).luma();
        std::printf("[subsurface] wax transmission: 0.1 m slab %+.4f, 0.8 m slab %+.4f\n", tThin, tThick);
        check(tThin > 0.02, "light passes a thin wax slab");
        check(tThin > tThick * 1.5 + 0.005, "transmission falls with thickness");
        record("block-wax-thin-slab", thinSlab); record("block-wax-thick-slab", thickSlab);
        evidence("wax-thin-slab", thinSlab); evidence("wax-thick-slab", thickSlab);
    }
    // ---- ray-traced reflection of a back-lit leaf (Vulkan ray query only)
    if (vulkan && dev->info().rayTracing && dev->textureTableCaps().supported) {
        Material opaqueLeaf = plain; opaqueLeaf.baseColor = {0.35f, 0.7f, 0.25f, 1};
        Material sssLeaf = opaqueLeaf; sssLeaf.subsurface = subsurfacePreset("foliage");
        const double rtOpaque = rtFloorLuma(*dev, opaqueLeaf, true), rtSss = rtFloorLuma(*dev, sssLeaf, true);
        const double rasterOpaque = rtFloorLuma(*dev, opaqueLeaf, false), rasterSss = rtFloorLuma(*dev, sssLeaf, false);
        std::printf("[subsurface] RT reflection floor: opaque %.4f, foliage %.4f; raster floor: opaque %.4f, foliage %.4f\n",
                    rtOpaque, rtSss, rasterOpaque, rasterSss);
        check(rtOpaque >= 0 && rtSss >= 0, "RT reflections ran");
        check((rtSss - rtOpaque) > (rasterSss - rasterOpaque) + 0.004, "the back-lit leaf glows in its ray-traced reflection");
    } else if (vulkan) std::printf("[subsurface] RT reflection case skipped: no ray query / texture table\n");
    // ---- preset comparison captures: sphere / leaf against the sun and against the lamp
    if (!g_evidenceDir.empty())
        for (const auto& name : subsurfacePresetNames()) {
            Material m = plain; m.baseColor = {0.8f, 0.8f, 0.8f, 1};
            m.subsurface = subsurfacePreset(name);
            // Volume presets are authored for small objects (centimetres); the test objects are about a metre,
            // so thickness and mean free path are scaled together (same thickness / mfp look) to the object.
            Material scaled = m;
            if (scaled.subsurface.mode == SubsurfaceMode::Volume && scaled.subsurface.thickness > 0) {
                const float k = 2.4f / scaled.subsurface.thickness;
                scaled.subsurface.thickness *= k;
                scaled.subsurface.mfp = scaled.subsurface.mfp * k;
            }
            evidence("preset-" + name + "-sphere-shadowed", host.shot(scaled, shadowed, "sphere"));
            evidence("preset-" + name + "-leaf-lamp", host.shot(m, lamp));
            evidence("preset-" + name + "-box-shadowed", host.shot(scaled, shadowed, "box"));
        }
#endif
    // ---- relative cost on this device: 64 leaves, none vs foliage (AIVERSE_SSS_PERF=1, software GPU here)
    if (std::getenv("AIVERSE_SSS_PERF")) {
        Material leafMat = plain; leafMat.baseColor = {0.35f, 0.7f, 0.25f, 1};
        Material sss = leafMat;
#if defined(AIVERSE_HAS_SUBSURFACE_BLOCK)
        sss.subsurface = subsurfacePreset("foliage");
#endif
        Material legacy = leafMat; legacy.thinTransmission = 0.35f;   // former field, same permutation path now
        for (const Material* m : {&leafMat, &sss, &legacy, &leafMat, &sss, &legacy}) {
            auto model = leaf(*m);
            uploadModel(*dev, *model);
            Renderer3D r;
            r.init(*dev);
            r.setShadowQuality(ShadowQuality::Medium);
            r.setMaterialQuality(MaterialQuality::High);
            r.lights.setQuality(LightQuality::High);
            r.lighting.sunDir = normalize(float3{0.2f, 0.4f, -1});
            Camera cam; cam.target = {0, 0, 0}; cam.distance = 14; cam.fovY = 0.9f; cam.zNear = 0.1f; cam.zFar = 100;
            constexpr int frames = 24, side = 256;
            double total = 0;
            for (int f = 0; f < frames + 4; ++f) {
                const auto t0 = std::chrono::steady_clock::now();
                dev->beginFrame(side, side);
                r.beginScene(cam, side, side);
                for (int k = 0; k < (std::getenv("AIVERSE_SSS_PERF_NOLAMPS") ? 0 : 4); ++k) {
                    PointLight l; l.pos = {float(k % 2) * 6 - 3, 0.5f, -2}; l.radius = 6; l.intensity = 1.5f;
                    r.lights.add(l);
                }
                for (int i = 0; i < 64; ++i) {
                    ModelDraw d; d.model = model.get(); d.persistentId = uint64_t(100 + i);
                    d.world = mat4::translate({float(i % 8) * 1.4f - 4.9f, float(i / 8) * 1.4f - 4.9f, float(i % 3) * 0.3f});
                    r.drawModel(d);
                }
                gfx::PassDesc pass{};
                r.render(pass);
                dev->endPass();
                dev->endFrame();
                dev->waitForResourceIdle();
                const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
                if (std::getenv("AIVERSE_SSS_PERF_TRACE")) std::printf("  frame %d: %.2f ms\n", f, ms);
                if (f >= 4) total += ms;
            }
            std::printf("[subsurface] perf %s: %.2f ms/frame (64 leaves, 256x256, 4 lamps, %s)\n",
                        m == &sss ? "foliage" : m == &legacy ? "thin(old field)" : "none   ", total / frames, dev->info().name.c_str());
            r.shutdown();
            releaseModel(*dev, *model);
        }
    }
    dev->waitForResourceIdle();
    dev.reset();
    std::printf("[subsurface] %s: %d checks, %d failures\n", g_backend.c_str(), g_checks, g_failures);
    if (g_failures) return 1;
    std::printf("PASS [subsurface] %s\n", g_backend.c_str());
    return 0;
}

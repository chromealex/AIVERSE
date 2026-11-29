// RT reflections, rt/shading-complete (Vulkan ray query on lavapipe; exit 77 = SKIP):
//   A) glass: a mirror floor reflects a red glass cube (alpha-blended, two layers per ray) standing in front of a
//      green wall. With `glass` the reflected cube is a mix of the glass colour and the wall behind it, like the
//      raster cube seen directly; without `glass` the rays pass through it (wall only, the earlier behaviour).
//   B) alpha test: an alpha-tested quad (2x2 texture, left column alpha 0) in front of the wall: in the mirror the
//      hole shows the wall, the solid half shows the quad's yellow.
//   C) AO at hits: a closed room lit by one lamp (static light grid) with PRISMA SSAO; the wall band just above
//      the floor seen directly (raster, SSAO-darkened) vs its mirror image (ray hits): with `hitAo` the ratio is
//      within +-10 %, and closer to 1 than without.
//   D) LumaWeave lights at hits: the same room lit only by a LumaWeave point light (packet of LumaWeaveRegistry +
//      LumaWeaveClusters, handed to PRISMA through RtFrameResources::luma as LumaWeavePostProcess does): the
//      reflected wall is lit (lumaPbrReflected) and dark again with lumaLights false. The LumaWeave screen pass
//      itself is not run here (raster side not compared).
//   F) tree from the RT scene publication (rt/dynamic-geometry: one model, opaque trunk primitive + alpha-tested
//      leaf primitive -> leaf instance mask bit2, non-opaque BLAS) with a hole in the leaf texture: in the mirror the
//      hole shows the wall and the leaf its colour, with the plain trace and with the glass candidate loop.
//   E) quality tiers: the PRISMA report names the device ceiling / applied tier; fed GPU timings over the budget
//      (Prisma::acceptViewGpuTiming, as the editor does with GpuTimingRouter) step the governor down, and at
//      level 7 the effect is off with SSR in its place.
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/data/Json.h"
#include "engine/render/Lights.h"
#include "engine/render/LumaWeaveClusters.h"
#include "engine/render/LumaWeaveGpuPacket.h"
#include "engine/render/Prisma.h"
#include "engine/render/PrismaData.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/RtReflections.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <functional>
#include <memory>
#include <string>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;

namespace {
int g_errors = 0, g_checks = 0;
#define CHECK(c) do { ++g_checks; if (!(c)) { ++g_errors; std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
constexpr int W = 128, H = 96;

void finish(Model& m, const Material& mat, const char* name, float3 lo, float3 hi) {
    Primitive prim;
    prim.indexCount = uint32_t(m.indices.size()); prim.vertexCount = uint32_t(m.vertices.size()); prim.material = 0;
    prim.boundsMin = lo; prim.boundsMax = hi;
    MeshDef mesh; mesh.name = name; mesh.primitives.push_back(prim);
    mesh.boundsMin = lo; mesh.boundsMax = hi;
    m.meshes.push_back(std::move(mesh));
    Node node; node.name = name; node.mesh = 0;
    m.nodes.push_back(node);
    m.materials.push_back(mat);
    m.finalize();
}
// Quads (counter-clockwise seen from n) appended to m.
void addQuad(Model& m, float3 c, float3 a, float3 b, float3 n, float ha, float hb) {
    const float p[4][2] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
    const uint32_t base = uint32_t(m.vertices.size());
    for (auto& xy : p) {
        ModelVertex v;
        v.pos = c + a * (xy[0] * ha) + b * (xy[1] * hb);
        v.nrm = n;
        v.uv = {(xy[0] + 1) * 0.5f, (1 - xy[1]) * 0.5f};   // row 0 of the image at the top
        v.tangent = {a.x, a.y, a.z, 1};
        m.vertices.push_back(v);
    }
    if (dot(cross(a, b), n) >= 0) for (uint32_t i : {0u, 1u, 2u, 0u, 2u, 3u}) m.indices.push_back(base + i);
    else for (uint32_t i : {0u, 2u, 1u, 0u, 3u, 2u}) m.indices.push_back(base + i);
}
std::unique_ptr<Model> quad(float3 a, float3 b, float3 n, float ha, float hb, const Material& mat, const char* name) {
    auto m = std::make_unique<Model>();
    m->path = name; m->batching.autoLod = false;
    addQuad(*m, {0, 0, 0}, a, b, n, ha, hb);
    const float3 e = a * ha + b * hb;
    const float3 lo{-std::fabs(e.x) - 0.01f, -std::fabs(e.y) - 0.01f, -std::fabs(e.z) - 0.01f};
    finish(*m, mat, name, lo, lo * -1.0f);
    return m;
}
std::unique_ptr<Model> box(float h, const Material& mat, const char* name) {
    auto m = std::make_unique<Model>();
    m->path = name; m->batching.autoLod = false;
    const float3 X{1, 0, 0}, Y{0, 1, 0}, Z{0, 0, 1};
    addQuad(*m, Z * h, X, Y, Z, h, h);   addQuad(*m, Z * -h, X, Y, Z * -1.0f, h, h);
    addQuad(*m, X * h, Z, Y, X, h, h);   addQuad(*m, X * -h, Z, Y, X * -1.0f, h, h);
    addQuad(*m, Y * h, X, Z, Y, h, h);   addQuad(*m, Y * -h, X, Z, Y * -1.0f, h, h);
    finish(*m, mat, name, {-h, -h, -h}, {h, h, h});
    return m;
}

// Forwards everything to PRISMA and adds a LumaWeave packet to the RT frame (what LumaWeavePostProcess does).
struct LumaInject final : PostProcess {
    Prisma& p;
    std::shared_ptr<const LumaGpuInputPacket> packet;
    explicit LumaInject(Prisma& post) : p(post) {}
    bool active() const override { return p.active(); }
    bool linearScene() const override { return p.linearScene(); }
    bool screenReflectionRay(float& a, float& b, int& c) const override { return p.screenReflectionRay(a, b, c); }
    bool wantsSurfaceGBuffer() const override { return p.wantsSurfaceGBuffer(); }
    void acceptSurfaceGBuffer(gfx::TextureHandle t, int w, int h) override { p.acceptSurfaceGBuffer(t, w, h); }
    bool wantsRayTracedReflections() const override { return p.wantsRayTracedReflections(); }
    void acceptRayTracing(const RtFrameResources& f) override { RtFrameResources g = f; g.luma = packet; p.acceptRayTracing(g); }
    void acceptSpecularGBuffer(gfx::TextureHandle a, gfx::TextureHandle b, int w, int h) override { p.acceptSpecularGBuffer(a, b, w, h); }
    gfx::PassDesc scenePass(const gfx::PassDesc& out, int w, int h) override { return p.scenePass(out, w, h); }
    void resolve(gfx::Device& dev, const gfx::PassDesc& out, const PostFrame& frame) override { p.resolve(dev, out, frame); }
    bool wantsObjectMotionVectors() const override { return p.wantsObjectMotionVectors(); }
    gfx::TextureHandle objectMotionSceneDepth() const override { return p.objectMotionSceneDepth(); }
    uint64_t objectMotionEpoch(uint64_t v) const override { return p.objectMotionEpoch(v); }
    bool objectMotionContext(uint64_t& v, mat4& m) const override { return p.objectMotionContext(v, m); }
    void acceptObjectMotionVectors(gfx::TextureHandle t) override { p.acceptObjectMotionVectors(t); }
    void acceptObjectMotionVectors(MotionTextureInput i) override { p.acceptObjectMotionVectors(i); }
    void acceptMotionReactiveMask(gfx::TextureHandle t) override { p.acceptMotionReactiveMask(t); }
    void acceptMotionReactiveMask(MotionTextureInput i) override { p.acceptMotionReactiveMask(i); }
};

float lin(uint8_t v) { return rtSrgbDecode(float(v) / 255.0f); }
struct Rgb { double r = 0, g = 0, b = 0; double lum() const { return 0.2126 * r + 0.7152 * g + 0.0722 * b; }
             double redShare() const { const double s = r + g + b; return s > 0 ? r / s : 0; } };

struct Scene {
    explicit Scene(gfx::Device& dev) : d(dev) {}
    gfx::Device& d;
    Camera cam;
    std::vector<std::pair<const Model*, mat4>> opaque, transparent;
    std::shared_ptr<const LumaGpuInputPacket> luma;   // non-null: frames carry these LumaWeave lights
    Rgb at(const std::vector<uint8_t>& img, float3 p) const {
        const mat4 vp = cam.proj(float(W) / float(H), d.info().clipDepthZeroToOne) * cam.view();
        const float4 c = vp * float4{p.x, p.y, p.z, 1};
        const int cx = int((c.x / c.w * 0.5f + 0.5f) * float(W)), cy = int((0.5f - c.y / c.w * 0.5f) * float(H));
        Rgb s; int n = 0;
        if (img.size() != size_t(W * H * 4)) return s;
        for (int y = cy - 1; y <= cy + 1; ++y)
            for (int x = cx - 3; x <= cx + 3; ++x, ++n) {
                const uint8_t* q = img.data() + (size_t(std::clamp(y, 0, H - 1)) * W + size_t(std::clamp(x, 0, W - 1))) * 4;
                s.r += lin(q[0]); s.g += lin(q[1]); s.b += lin(q[2]);
            }
        s.r /= n; s.g /= n; s.b /= n;
        return s;
    }
    // Renders 6 frames with the given PRISMA effect list (JSON array body) and returns the last frame.
    std::vector<uint8_t> render(const std::string& fx, PrismaStats& st, const std::function<void(Renderer3D&)>& setup = {},
                                int frames = 6, const std::function<void(Prisma&, int)>& perFrame = {}) {
        Renderer3D r;
        CHECK(r.init(d));
        r.setShadowQuality(ShadowQuality::Off);
        r.setMaterialQuality(MaterialQuality::High);
        r.lights.setQuality(LightQuality::High);
        r.lighting.fogDensity = 0;
        if (setup) setup(r);
        Prisma post;
        CHECK(post.init(d));
        post.setQuality(PrismaQuality::High);
        PrismaSettings s = parsePrisma(Json::parse("{\"effects\":[" + fx + "]}"), Json());
        s.hdr = HdrMode::On;
        post.setSettings(s);
        LumaInject inject(post);
        inject.packet = luma;
        PostProcess* chain = luma ? static_cast<PostProcess*>(&inject) : &post;
        std::vector<uint8_t> image;
        for (int f = 0; f < frames; ++f) {
            if (perFrame) perFrame(post, f);
            auto color = std::make_shared<std::vector<uint8_t>>();
            if (f == frames - 1) d.captureNextFrame([color](int, int, std::vector<uint8_t> px) { *color = std::move(px); });
            d.beginFrame(W, H);
            r.beginScene(cam, W, H);
            uint64_t id = 1;
            for (auto& [m, world] : opaque) { ModelDraw md; md.flags = kDrawStatic; md.model = m; md.world = world; md.persistentId = id++; r.drawModel(md); }
            for (auto& [m, world] : transparent) {
                ModelDraw md; md.flags = kDrawStatic | kDrawTransparent; md.model = m; md.world = world; md.persistentId = id++;
                r.drawModel(md);
            }
            r.render(gfx::PassDesc{}, chain);
            r.resolvePrisma();
            d.endPass();
            d.endFrame();
            if (f == frames - 1) { for (int k = 0; k < 4 && color->empty(); ++k) { d.beginFrame(W, H); d.endFrame(); } image = *color; }
        }
        st = post.stats();
        d.waitIdle();
        post.shutdown();
        r.shutdown();
        return image;
    }
};
const char* kBloom = R"({"type":"bloom","threshold":64,"intensity":0.01})";
std::string rtFx(const std::string& extra) {
    return std::string(kBloom) + R"(,{"type":"rayTracedReflections","mode":"full","resolutionScale":1,"temporal":false,"denoise":false)" +
           extra + "}";
}
} // namespace

int aiverseMain(int, char**) {
    std::string err;
    auto dev = gfx::createVulkanDevice(gfx::VulkanWindow{}, &err);
    if (!dev) { std::printf("rt_shading_complete_vulkan: SKIPPED (no Vulkan: %s)\n", err.c_str()); return 77; }
    gfx::Device& d = *dev;
    if (!d.info().rayTracing || !d.textureTableCaps().supported) { std::printf("rt_shading_complete_vulkan: SKIPPED\n"); return 77; }
    std::printf("%s\n", d.info().name.c_str());
    Material mirror; mirror.baseColor = {1, 1, 1, 1}; mirror.metallic = 1; mirror.roughness = 0.045f; mirror.doubleSided = true;
    Material green; green.baseColor = {0.1f, 0.6f, 0.1f, 1}; green.metallic = 0; green.roughness = 0.9f; green.doubleSided = true;
    Material glass; glass.baseColor = {1.0f, 0.12f, 0.12f, 0.45f}; glass.metallic = 0; glass.roughness = 0.05f;
    glass.alpha = AlphaMode::Blend; glass.transparent = true; glass.doubleSided = true;
    Material cutout; cutout.baseColor = {1, 1, 1, 1}; cutout.metallic = 0; cutout.roughness = 0.8f; cutout.doubleSided = true;
    cutout.alpha = AlphaMode::Mask; cutout.alphaCutoff = 0.5f; cutout.baseTex = 0;
    auto floor = quad({1, 0, 0}, {0, 0, -1}, {0, 1, 0}, 4, 4, mirror, "floor");
    auto wall = quad({1, 0, 0}, {0, 1, 0}, {0, 0, 1}, 4, 2, green, "wall");
    auto cube = box(0.4f, glass, "glass-cube");
    auto leaf = quad({1, 0, 0}, {0, 1, 0}, {0, 0, 1}, 0.8f, 0.4f, cutout, "cutout");
    {
        Image img;
        img.name = "cutout-2x2"; img.width = 2; img.height = 2; img.nearest = true; img.repeat = false;
        img.rgba = {255, 220, 0, 0,   255, 220, 0, 255,
                    255, 220, 0, 0,   255, 220, 0, 255};   // left column transparent (hole), right column yellow
        leaf->images.push_back(img);
    }
    CHECK(uploadModel(d, *floor) && uploadModel(d, *wall) && uploadModel(d, *cube) && uploadModel(d, *leaf));
    Scene sc(d);
    sc.cam.target = {0, 0.2f, -1.5f}; sc.cam.distance = 5.0f; sc.cam.pitch = 0.32f; sc.cam.yaw = 0;
    sc.cam.minDistance = 0.1f; sc.cam.zNear = 0.05f; sc.cam.zFar = 60; sc.cam.fovY = 1.0f;
    sc.opaque = {{floor.get(), mat4{}}, {wall.get(), mat4::translate({0, 2, -3})}};
    // Tree: trunk (opaque bark) + leaf quad (alpha-tested, cutoff 0.5, 2x2 texture: left column alpha 0).
    auto tree = std::make_unique<Model>();
    {
        tree->path = "rt-tree"; tree->batching.autoLod = false;
        addQuad(*tree, {0, 0.25f, 0.05f}, {1, 0, 0}, {0, 1, 0}, {0, 0, 1}, 0.08f, 0.25f);   // trunk, y 0..0.5
        addQuad(*tree, {0, 0.9f, 0}, {1, 0, 0}, {0, 1, 0}, {0, 0, 1}, 0.8f, 0.4f);           // leaves, y 0.5..1.3
        Primitive trunk; trunk.firstIndex = 0; trunk.indexCount = 6; trunk.firstVertex = 0; trunk.vertexCount = 4; trunk.material = 0;
        trunk.boundsMin = {-0.08f, 0, 0}; trunk.boundsMax = {0.08f, 0.5f, 0.06f};
        Primitive leaves; leaves.firstIndex = 6; leaves.indexCount = 6; leaves.firstVertex = 4; leaves.vertexCount = 4; leaves.material = 1;
        leaves.boundsMin = {-0.8f, 0.5f, -0.01f}; leaves.boundsMax = {0.8f, 1.3f, 0.01f};
        MeshDef mesh; mesh.name = "tree"; mesh.primitives = {trunk, leaves};
        mesh.boundsMin = {-0.8f, 0, -0.01f}; mesh.boundsMax = {0.8f, 1.3f, 0.06f};
        tree->meshes.push_back(std::move(mesh));
        Node node; node.name = "tree"; node.mesh = 0;
        tree->nodes.push_back(node);
        Material bark; bark.baseColor = {0.35f, 0.2f, 0.1f, 1}; bark.roughness = 0.9f; bark.doubleSided = true;
        Material leafM; leafM.baseColor = {1, 1, 1, 1}; leafM.roughness = 0.8f; leafM.doubleSided = true;
        leafM.alpha = AlphaMode::Mask; leafM.alphaCutoff = 0.5f; leafM.baseTex = 0;
        tree->materials = {bark, leafM};
        Image img;
        img.name = "leaf-2x2"; img.width = 2; img.height = 2; img.nearest = true; img.repeat = false;
        img.rgba = {40, 200, 60, 0,   255, 220, 0, 255,
                    40, 200, 60, 0,   255, 220, 0, 255};   // left column: hole; right column: yellow leaf
        tree->images.push_back(img);
        tree->finalize();
    }
    CHECK(uploadModel(d, *tree));

    // ---------------------------------------------------------------- A) glass cube in the mirror
    {
        const float3 centre{0, 0.9f, -1.5f}, image{0, -0.9f, -1.5f}, wallRefl{1.6f, -0.9f, -3.0f};
        sc.transparent = {{cube.get(), mat4::translate(centre)}};
        PrismaStats stOn, stOff, stRaster;
        const auto on = sc.render(rtFx(R"(,"glass":true)"), stOn);
        const auto off = sc.render(rtFx(""), stOff);
        const auto raster = sc.render(kBloom, stRaster);
        const Rgb reflOn = sc.at(on, image), reflOff = sc.at(off, image), direct = sc.at(raster, centre);
        const Rgb wallOn = sc.at(on, wallRefl), wallOff = sc.at(off, wallRefl);
        std::printf("  A glass: rt %d '%s'\n", int(stOn.rtReflections), stOn.rtReason.c_str());
        std::printf("  A reflected cube, glass on : %.4f %.4f %.4f (red share %.3f)\n", reflOn.r, reflOn.g, reflOn.b, reflOn.redShare());
        std::printf("  A reflected cube, glass off: %.4f %.4f %.4f (red share %.3f)\n", reflOff.r, reflOff.g, reflOff.b, reflOff.redShare());
        std::printf("  A raster cube (direct)     : %.4f %.4f %.4f (red share %.3f)\n", direct.r, direct.g, direct.b, direct.redShare());
        std::printf("  A reflected wall beside it : on %.4f off %.4f\n", wallOn.lum(), wallOff.lum());
        CHECK(stOn.rtReflections && stOff.rtReflections);
        CHECK(reflOff.redShare() < 0.3);                     // without glass the rays see the green wall only
        CHECK(reflOn.redShare() > reflOff.redShare() + 0.2); // the glass is in the reflection ...
        CHECK(reflOn.g > 0.15 * reflOff.g);                  // ... and the wall shows through it (a mix, not opaque)
        CHECK(reflOn.g < 0.9 * reflOff.g);
        CHECK(std::fabs(reflOn.redShare() - direct.redShare()) < 0.2);   // close to the raster blend of the cube
        CHECK(std::fabs(wallOn.lum() - wallOff.lum()) <= 0.02 * std::max(wallOff.lum(), 1e-3) + 1e-3);   // no glass: same path
    }
    // ---------------------------------------------------------------- B) alpha-tested quad with a hole
    {
        const float3 centre{0, 0.9f, -1.5f};
        sc.transparent.clear();
        sc.opaque.push_back({leaf.get(), mat4::translate(centre)});
        PrismaStats st;
        const auto img = sc.render(rtFx(""), st);
        const Rgb hole = sc.at(img, {-0.4f, -0.9f, -1.5f}), solid = sc.at(img, {0.4f, -0.9f, -1.5f});
        const Rgb holeDirect = sc.at(img, {-0.4f, 0.9f, -1.5f});
        std::printf("  B alpha test: rt %d, reflected hole %.4f %.4f %.4f, reflected solid half %.4f %.4f %.4f\n",
                    int(st.rtReflections), hole.r, hole.g, hole.b, solid.r, solid.g, solid.b);
        std::printf("  B raster hole (direct) %.4f %.4f %.4f\n", holeDirect.r, holeDirect.g, holeDirect.b);
        CHECK(st.rtReflections);
        CHECK(hole.g > 1.5 * hole.r);            // the wall (green) through the hole
        CHECK(solid.r > 2.0 * hole.r);           // the quad's yellow where alpha passes
        CHECK(solid.g > 0.5 * solid.r && solid.b < 0.5 * solid.r);
        sc.opaque.pop_back();
    }
    // ---------------------------------------------------------------- F) tree leaf with a hole (RtScene publication)
    {
        sc.transparent.clear();
        sc.opaque.push_back({tree.get(), mat4::translate({0, 0, -1.5f})});
        for (bool glassLoop : {false, true}) {
            PrismaStats st;
            const auto img = sc.render(rtFx(glassLoop ? R"(,"glass":true)" : ""), st);
            const Rgb hole = sc.at(img, {-0.4f, -0.9f, -1.5f}), leafPx = sc.at(img, {0.4f, -0.9f, -1.5f});
            std::printf("  F tree leaf (%s): rt %d, reflected hole %.4f %.4f %.4f, reflected leaf %.4f %.4f %.4f\n",
                        glassLoop ? "glass candidate loop" : "plain trace", int(st.rtReflections), hole.r, hole.g, hole.b,
                        leafPx.r, leafPx.g, leafPx.b);
            CHECK(st.rtReflections);
            CHECK(hole.g > 1.5 * hole.r);                 // the green wall through the hole
            CHECK(leafPx.r > 2.0 * hole.r && leafPx.b < 0.5 * leafPx.r);   // yellow leaf where alpha passes
        }
        sc.opaque.pop_back();
    }
    // ---------------------------------------------------------------- C/D) closed room: AO and LumaWeave at hits
    Material grey; grey.baseColor = {0.7f, 0.7f, 0.7f, 1}; grey.metallic = 0; grey.roughness = 0.9f; grey.doubleSided = true;
    auto rfloor = quad({1, 0, 0}, {0, 0, -1}, {0, 1, 0}, 3, 3, mirror, "room-floor");
    auto back = quad({1, 0, 0}, {0, 1, 0}, {0, 0, 1}, 3, 1.5f, grey, "room-back-wall");
    auto side = quad({0, 0, 1}, {0, 1, 0}, {1, 0, 0}, 3, 1.5f, grey, "room-side-wall");
    auto ceiling = quad({1, 0, 0}, {0, 0, 1}, {0, -1, 0}, 3, 3, grey, "room-ceiling");
    auto crate = box(0.35f, grey, "room-crate");
    CHECK(uploadModel(d, *rfloor) && uploadModel(d, *back) && uploadModel(d, *side) && uploadModel(d, *ceiling) && uploadModel(d, *crate));
    Scene room(d);
    room.cam.target = {0, 0.4f, -3}; room.cam.distance = 5.2f; room.cam.pitch = 0.12f; room.cam.yaw = 0;
    room.cam.minDistance = 0.1f; room.cam.zNear = 0.05f; room.cam.zFar = 50; room.cam.fovY = 1.0f;
    room.opaque = {{rfloor.get(), mat4{}}, {back.get(), mat4::translate({0, 1.5f, -3})}, {side.get(), mat4::translate({-3, 1.5f, 0})},
                   {side.get(), mat4::translate({3, 1.5f, 0})}, {ceiling.get(), mat4::translate({0, 3, 0})},
                   {crate.get(), mat4::translate({0.9f, 0.35f, -2.64f})}};
    const auto darkRoom = [](Renderer3D& r) {
        r.lighting.sunIntensity = 0;
        r.lighting.skyColor = {0.02f, 0.02f, 0.02f};
        r.lighting.groundColor = {0.02f, 0.02f, 0.02f};
    };
    {
        const auto lamp = [&](Renderer3D& r) {
            darkRoom(r);
            PointLight l; l.pos = {0, 2.6f, -0.5f}; l.radius = 8; l.color = {1, 0.9f, 0.8f}; l.intensity = 2.5f;
            CHECK(r.lights.setStaticPointLights({l}, 1.0f));
        };
        const std::string ssao = R"(,{"type":"ambientOcclusion","intensity":1,"radius":1})";
        const std::string rtAo = std::string(kBloom) + ssao + R"(,{"type":"rayTracedReflections","mode":"full","resolutionScale":1,)"
                                 R"("temporal":false,"denoise":false,"samplesPerPixel":4)";
        PrismaStats stOn, stOff;
        const auto on = room.render(rtAo + R"(,"hitAo":true,"hitAoRays":2})", stOn, lamp);
        const auto off = room.render(rtAo + "}", stOff, lamp);
        // Band above the floor next to the crate (corner + contact occlusion) and its mirror image.
        double ratioOn = 0, ratioOff = 0;
        for (float x : {0.35f, 0.55f}) {
            const float3 wallP{x, 0.18f, -2.99f}, mirP{x, -0.18f, -2.99f};
            ratioOn += room.at(on, mirP).lum() / std::max(room.at(on, wallP).lum(), 1e-4);
            ratioOff += room.at(off, mirP).lum() / std::max(room.at(off, wallP).lum(), 1e-4);
        }
        ratioOn *= 0.5; ratioOff *= 0.5;
        std::printf("  C AO: rt %d hitAo %d, reflected/raster wall near the floor: hitAo %.3f, without %.3f\n",
                    int(stOn.rtReflections), int(stOn.rtHitAo), ratioOn, ratioOff);
        CHECK(stOn.rtReflections && stOn.rtHitAo && !stOff.rtHitAo);
        CHECK(std::fabs(ratioOn - 1.0) <= 0.10);
        CHECK(std::fabs(ratioOn - 1.0) < std::fabs(ratioOff - 1.0));
    }
    {
        LumaWeaveRegistry registry;
        LumaLight l;
        l.key = 7; l.kind = LumaLightKind::Point; l.position = {0, 2.6f, -0.5f}; l.radius = 8; l.color = {1, 0.9f, 0.8f};
        l.intensity = 6.0f; l.castsShadows = true;
        registry.publish({l});
        LumaWeaveClusters clusters;
        LumaClusterConfig cfg;
        cfg.origin = {-4, -1, -4}; cfg.cellSize = {2, 2, 2}; cfg.nx = 4; cfg.ny = 3; cfg.nz = 4;
        clusters.rebuild(registry, cfg);
        room.luma = std::make_shared<LumaGpuInputPacket>(packLumaSources(registry, clusters));
        const std::string fx = std::string(kBloom) + R"(,{"type":"rayTracedReflections","mode":"full","resolutionScale":1,)"
                               R"("temporal":false,"denoise":false,"shadowRays":true)";
        PrismaStats stOn, stOff;
        const auto on = room.render(fx + "}", stOn, darkRoom);
        const auto off = room.render(fx + R"(,"lumaLights":false})", stOff, darkRoom);
        room.luma.reset();
        const float3 mirP{-0.8f, -0.6f, -2.99f};
        const double lit = room.at(on, mirP).lum(), dark = room.at(off, mirP).lum();
        std::printf("  D LumaWeave: rt %d, lights at hits %u, reflected wall %.4f (lumaLights false: %.4f)\n",
                    int(stOn.rtReflections), stOn.rtLumaLights, lit, dark);
        CHECK(stOn.rtReflections && stOn.rtLumaLights == 1 && stOff.rtLumaLights == 0);
        CHECK(lit > 4.0 * dark && lit > 0.01);
    }
    // ---------------------------------------------------------------- E) quality tiers / governor report
    {
        PrismaStats st, stLoad;
        room.render(std::string(kBloom) + R"(,{"type":"rayTracedReflections","quality":"ultra","temporal":false,"denoise":false})", st);
        std::printf("  E tiers: ceiling '%s', tier '%s', level %d, quality '%s', scale %.2f\n", st.rtTierCeiling.c_str(),
                    st.rtTier.c_str(), st.rtGovernorLevel, st.rtQualityPreset.c_str(), st.rtAppliedScale);
        CHECK(st.rtReflections && st.rtTierCeiling == "full" && st.rtTier == "full" && st.rtGovernorLevel == 0);
        CHECK(st.rtQualityPreset == "ultra" && st.rtAppliedScale == 1.0f && st.rtGlass && st.rtHitAo);
        // 45 ms views against a 16.7 ms budget: 20 slow samples per step, 20 samples between steps.
        const auto load = [](Prisma& p, int) { p.acceptViewGpuTiming(p.viewId(), 45.0); };
        room.render(std::string(kBloom) + R"(,{"type":"screenSpaceReflections","intensity":1},{"type":"rayTracedReflections","quality":"ultra",)"
                    R"("temporal":false,"denoise":false})", stLoad, {}, 64, load);
        std::printf("  E under load: tier '%s', level %d, changes %d, smoothed %.1f ms, scale %.2f, rt %d '%s'\n", stLoad.rtTier.c_str(),
                    stLoad.rtGovernorLevel, stLoad.rtGovernorChanges, stLoad.rtGovernorGpuMs, stLoad.rtAppliedScale,
                    int(stLoad.rtReflections), stLoad.rtReason.c_str());
        CHECK(stLoad.rtGovernorLevel >= 2 && stLoad.rtGovernorChanges >= 2 && stLoad.rtGovernorGpuMs > 30.0);
        PrismaStats stOff;
        room.render(std::string(kBloom) + R"(,{"type":"screenSpaceReflections","intensity":1},{"type":"rayTracedReflections","quality":"ultra",)"
                    R"("temporal":false,"denoise":false})", stOff, {}, 200, load);
        std::printf("  E sustained load: tier '%s', level %d, rt %d '%s'\n", stOff.rtTier.c_str(), stOff.rtGovernorLevel,
                    int(stOff.rtReflections), stOff.rtReason.c_str());
        CHECK(stOff.rtTier == "off" && !stOff.rtReflections && stOff.rtReason.find("governor") != std::string::npos);
    }
    d.waitIdle();
    releaseModel(d, *rfloor); releaseModel(d, *back); releaseModel(d, *side); releaseModel(d, *ceiling); releaseModel(d, *crate);
    releaseModel(d, *floor); releaseModel(d, *wall); releaseModel(d, *cube); releaseModel(d, *leaf); releaseModel(d, *tree);
    std::printf("rt_shading_complete_vulkan: %d checks, %d failures\n", g_checks, g_errors);
    return g_errors ? 1 : 0;
}

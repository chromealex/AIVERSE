// Every call that the renderer of scenes (engine/render/Renderer3D.h) makes to a graphics device for random models, draws, cards and switches, as one
// sum. The sums were recorded with the C++ that engine/fledge/scene_*.fdg replaced. `rigid` scenes have solid models with levels of detail, `alive`
// scenes also have bones, shapes and materials in groups, `crowd` scenes have many copies on cards that draw several things at once.
#include "recorder.h"
#include "engine/platform/Platform.h"
#include "engine/render/Animation.h"
#include "engine/render/ModelMerge.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/graph/ShaderGraph.h"
#include <chrono>
#include <memory>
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
float3 spot(float size) {
    const float x = around(size), y = around(size), z = around(size);
    return {x, y, z};
}

struct Card : Recorder {
    int slots = 16;
    size_t uniforms = 4096;
    bool many = false, targets = false, hdr = true, together = false;
    uint64_t drawn = 0, sent = 0;
    int maxFragmentTextureSlots() const override { return slots; }
    size_t maxUniformBytes() const override { return uniforms; }
    bool supportsMultiDrawIndirect() const override { return many; }
    bool supportsRenderTargetPasses() const override { return targets; }
    bool canUpdateSharedBuffers() const override { return true; }
    bool supports(gfx::PixelFormat f) const override { return f != gfx::PixelFormat::RGBA16F || hdr; }
    bool supportsTextureDimension(gfx::TextureDimension d) const override { return together || d == gfx::TextureDimension::Texture2D; }
    bool waitIdle() override { return done = fence, true; }
    bool waitForSubmittedGpuWork() override { return waitIdle(); }
    bool waitForResourceIdle() override { return waitIdle(); }
    void word(const char* name, uint64_t a = 0, uint64_t b = 0) { add(name), add(a), add(b); }
    gfx::ShaderHandle createShader(const gfx::ShaderDesc& d) override {
        word("shader", uint64_t(d.textureSlots), uint64_t(d.uniformSlots)), word(d.label, d.linearTarget);
        for (const char* text : {d.glslVertex, d.glslFragment, d.msl}) add(text ? std::strlen(text) : 0);
        if (!accepts()) return {};
        return {++next};
    }
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc& d) override {
        word("pipeline", d.shader.id, uint64_t(d.colorFormat)), word(d.label, uint64_t(d.stride), uint64_t(d.attrCount));
        for (const uint64_t v : {uint64_t(d.cull), uint64_t(d.blend), uint64_t(d.depthTest), uint64_t(d.depthWrite), uint64_t(d.colorWrite),
                                 uint64_t(d.depthOnly), uint64_t(d.colorAttachmentCount), uint64_t(d.depthEqualOnly)}) add(v);
        add(&d.depthBiasConstant, 4), add(&d.depthBiasSlope, 4);
        if (!accepts()) return {};
        return {++next};
    }
    void updateBuffer(gfx::BufferHandle h, const void* data, size_t size, size_t at) override {
        add("grow"), add(h.id), add(size), add(at), add(data, size);
        auto& b = buffers.at(h.id).logicalBytes;
        b = std::max<uint64_t>(b, at + size);
    }
    void beginPass(const gfx::PassDesc& p) override {
        word("pass", p.colorTarget.id, p.depthTarget.id), word("", p.clearColorEnabled, p.clearDepthEnabled);
        if (p.clearColorEnabled) add(p.clearColor, sizeof p.clearColor);
    }
    bool beginRenderTargets(const gfx::RenderTargetPassDesc& p) override {
        if (!targets) return false;
        word("targets", uint64_t(p.colorCount), p.depth.texture.id), add(&p.clearDepth, 4);
        for (int i = 0; i < p.colorCount; ++i) word("color", p.colors[size_t(i)].texture.id, p.colors[size_t(i)].clear);
        return accepts();
    }
    bool setPipelineChecked(gfx::PipelineHandle h) override {
        if (!targets) return false;
        word("use checked", h.id);
        return accepts();
    }
    void endPass() override { word("end pass"); }
    void setViewport(const gfx::Rect& r) override { word("view"), add(&r, sizeof r); }
    void setScissor(const gfx::Rect& r) override { word("scissor"), add(&r, sizeof r); }
    void setPipeline(gfx::PipelineHandle h) override { word("use pipeline", h.id); }
    void setVertexBuffer(gfx::BufferHandle h, size_t at) override { word("vertices", h.id, at); }
    void setIndexBuffer(gfx::BufferHandle h, size_t at) override { word("indices", h.id, at); }
    void setTexture(int slot, gfx::TextureHandle h) override { word("texture", uint64_t(slot), h.id); }
    void setUniforms(int slot, const void* data, size_t size) override { word("numbers", uint64_t(slot), size), add(data, size); }
    void draw(uint32_t n, uint32_t first) override { word("draw", n, first); }
    void drawIndexed(uint32_t n, uint32_t first, int32_t base, uint32_t copies) override {
        word("draw indexed", n, first), word("", uint64_t(int64_t(base)), copies), ++drawn;
    }
    bool drawIndexedChecked(uint32_t n, uint32_t first, int32_t base, uint32_t copies, bool same) override {
        if (!targets) return false;
        word("draw checked", n, first), word("", uint64_t(int64_t(base)), copies), add(same), ++drawn;
        return accepts();
    }
    bool drawIndexedIndirect(gfx::BufferHandle h, size_t at, uint32_t n, uint32_t stride) override {
        word("draw several", h.id, at), word("", n, stride), ++sent;
        return many && accepts();
    }
    bool drawIndexedGpuIndirect(gfx::BufferHandle h, size_t at) override {
        word("draw what the card chose", h.id, at), ++sent;
        return draws && accepts();
    }
    // The order in which things go was never fixed.
    void destroyTexture(gfx::TextureHandle h) override { gone += 1000003ull * h.id, pictures.erase(h.id); }
    void destroyShader(gfx::ShaderHandle h) override { gone += 1000003ull * h.id; }
    void destroyPipeline(gfx::PipelineHandle h) override { gone += 1000003ull * h.id; }
    void destroyCompute(gfx::ComputeHandle h) override { gone += 1000003ull * h.id; }
};

// A shape around a point: a row of triangles.
Primitive piece(Model& m, float3 at, float size, uint32_t triangles, int material) {
    Primitive p;
    p.firstIndex = uint32_t(m.indices.size()), p.firstVertex = uint32_t(m.vertices.size());
    p.indexCount = triangles * 3, p.vertexCount = triangles * 3, p.material = material;
    p.boundsMin = at, p.boundsMax = at;
    for (uint32_t i = 0; i < triangles * 3; ++i) {
        ModelVertex v;
        v.pos = at + spot(size), v.nrm = {0, 1, 0}, v.uv = {part(), 0};
        v.weights[0] = 255;
        p.boundsMin = min3(p.boundsMin, v.pos), p.boundsMax = max3(p.boundsMax, v.pos);
        m.indices.push_back(uint32_t(m.vertices.size())), m.vertices.push_back(v);
    }
    return p;
}

void measure(MeshDef& mesh) {
    mesh.boundsMin = {1e30f, 1e30f, 1e30f}, mesh.boundsMax = {-1e30f, -1e30f, -1e30f};
    for (const auto& p : mesh.primitives) mesh.boundsMin = min3(mesh.boundsMin, p.boundsMin), mesh.boundsMax = max3(mesh.boundsMax, p.boundsMax);
}

std::shared_ptr<const graph::Program> drawn() {
    static const auto program = std::make_shared<const graph::Program>(graph::compile(graph::makeDefault("material")));
    return random(2) ? program : wind::windRigGraph();   // the second moves its points
}

std::vector<Material> looks(size_t n, bool alive, size_t images) {
    std::vector<Material> out(n);
    for (auto& m : out) {
        const float r = part(), g = part(), b = part();
        m.baseColor = {r, g, b, 1};
        if (chance(30)) m.metallic = part();
        if (chance(30)) m.roughness = part();
        if (chance(12)) m.alpha = AlphaMode::Mask;
        else if (chance(8)) m.alpha = AlphaMode::Blend;
        if (chance(5)) m.transparent = true;
        if (chance(12)) m.doubleSided = true;
        if (chance(8)) m.castShadow = false;
        if (chance(8)) m.receiveShadow = false;
        if (chance(10)) m.shading = ShadingModel::Unlit;
        else if (alive && chance(12)) m.shading = ShadingModel(2 + random(4)), m.humanProfile = {0.5f, 0.25f};
        if (chance(15)) m.team = TeamMode(1 + random(4));
        if (chance(8)) m.sssStrength = part(), m.sssThickness = part();
        if (chance(8)) m.emissive = {part(), 0, 0};
        for (int Material::* slot : {&Material::baseTex, &Material::normalTex, &Material::mrTex, &Material::emissiveTex})
            if (images && chance(15)) m.*slot = int(random(uint32_t(images)));
        if (alive && chance(6)) m.shaderGraph = drawn();
        if (alive && chance(8)) m.macroParticleMix.material = int(random(uint32_t(n))), m.macroParticleMix.fraction = 0.25f + 0.5f * part(), m.macroParticleMix.cellMetres = 0.1f;
    }
    return out;
}

std::unique_ptr<Model> shape(int id, bool alive) {
    auto m = std::make_unique<Model>();
    m->path = "model" + std::to_string(id);
    for (uint32_t i = random(3); i; --i) {
        Image image;
        image.name = "#" + std::to_string(i), image.width = image.height = 2, image.rgba.assign(16, uint8_t(40 * i));
        m->images.push_back(image);
    }
    m->materials = looks(1 + random(4), alive, m->images.size());
    const bool bones = alive && chance(35), shapes = alive && chance(35);
    const int meshes = 1 + int(random(3));
    for (int i = 0; i < meshes; ++i) {
        MeshDef mesh;
        mesh.name = "mesh" + std::to_string(i);
        const float size = 0.2f + 2 * part();
        const float3 at = spot(1);
        for (uint32_t k = 1 + (chance(45) ? random(4) : 0); k; --k) {
            const uint32_t triangles = 1 + random(12);
            const int look = int(random(uint32_t(m->materials.size())));
            mesh.primitives.push_back(piece(*m, at, size, triangles, look));
            if (chance(6)) mesh.primitives.back().variantMaterial = {-1, int(random(uint32_t(m->materials.size())))};
        }
        measure(mesh);
        mesh.deformable = chance(4);
        m->meshes.push_back(mesh);
    }
    for (int i = 0; i < meshes; ++i) if (chance(60)) {   // levels of detail
        float pixels = 20 + 300 * part();
        for (uint32_t k = 1 + random(3); k; --k) {
            MeshDef mesh;
            const auto& near = m->meshes[size_t(i)];
            const float3 centre = (near.boundsMin + near.boundsMax) * 0.5f, half = (near.boundsMax - near.boundsMin) * 0.25f;
            const float size = std::min(half.x, std::min(half.y, half.z));
            for (const auto& p : std::vector<Primitive>(near.primitives.begin(), near.primitives.begin() + (chance(70) ? long(near.primitives.size()) : 1)))
                mesh.primitives.push_back(piece(*m, centre, size, 1 + p.indexCount / 6, p.material));
            measure(mesh);
            ModelLod lod;
            lod.mesh = int(m->meshes.size()), lod.maxPixels = pixels, pixels *= 0.3f + 0.6f * part();
            m->meshes.push_back(mesh), m->meshes[size_t(i)].lods.push_back(lod);
        }
    }
    if (shapes) for (auto& mesh : m->meshes) if (chance(70)) for (auto& p : mesh.primitives) if (chance(80)) {
        p.morphTargets = 1 + int(random(4));
        for (uint32_t k = uint32_t(p.morphTargets) * p.vertexCount * 6; k; --k) p.morphDeltas.push_back(around(0.2f));
    }
    for (int i = 0; i < meshes; ++i) for (auto& lod : m->meshes[size_t(i)].lods) if (shapes && chance(85))
        for (int k = 0; k < 4; ++k) lod.morphSourceForTarget.push_back(k < 3 || chance(90) ? k : -1);
    const int nodes = meshes + int(random(4));
    for (int i = 0; i < nodes; ++i) {
        Node n;
        n.name = "node" + std::to_string(i), n.parent = i && chance(50) ? int(random(uint32_t(i))) : -1;
        n.t = spot(2), n.mesh = i < meshes ? i : chance(50) ? int(random(uint32_t(meshes))) : -1;
        if (chance(30)) n.s = {0.5f + part(), 1, 1};
        if (shapes) for (int k = 0; k < 4; ++k) n.weights[k] = chance(50) ? part() : chance(5) ? 1.5f : 0;
        m->nodes.push_back(n);
    }
    if (bones) {
        Skin skin;
        for (int i = 0; i < nodes; ++i) skin.joints.push_back(i), skin.inverseBind.push_back(mat4::translate(spot(1)));
        m->skins.push_back(skin);
        for (auto& n : m->nodes) if (n.mesh >= 0 && chance(75)) {
            n.skin = 0;
            for (auto& p : m->meshes[size_t(n.mesh)].primitives) if (p.jointPalette.empty())
                for (uint32_t k = 1 + random(uint32_t(nodes)); k; --k) p.jointPalette.push_back(uint16_t(random(uint32_t(nodes))));
        }
        for (auto& mesh : m->meshes) if (chance(50)) for (auto& p : mesh.primitives) if (p.jointPalette.empty() && !mesh.lods.size()) p.jointPalette = {0};
    }
    if (chance(20)) m->batching.independentShadowLod = true;
    if (chance(15)) m->batching.cullPixels = 30 * part();
    m->batching.autoLod = false, m->batching.allowGeometryPool = chance(80), m->batching.mergeRigid = false;
    if (chance(30)) m->batching.geometryPoolPolicy = Model::Batching::GeometryPoolPolicy::AllowRigidLods;
    if (chance(10)) {
        m->materialTechniques.bySource.resize(m->materials.size());
        for (auto& rules : m->materialTechniques.bySource) if (chance(70)) {
            MaterialTechnique t;
            t.material = int(random(uint32_t(m->materials.size()))), t.minDistance = 20 * part(), t.required = random(8);
            if (chance(20)) t.scheme = "far";
            rules.push_back(t);
        }
    }
    m->finalize();
    if (chance(60)) prepareShadowBatches(*m), prepareMaterialBatches(*m);
    return m;
}

mat4 place(float far) {
    const float3 at = spot(far);
    const float turn = around(3), size = 0.5f + 1.5f * part();
    return mat4::translate(at) * mat4::rotateY(turn) * mat4::scale({size, size, size});
}

// What is drawn again and again: the rows that a draw points to live here.
struct Thing {
    ModelDraw d;
    std::vector<mat4> bones;
    std::vector<Material> own;
    std::vector<int> per;
    std::vector<uint8_t> mask, parts;
    Pose pose;
    BakedSample sample;
};

void fill(Thing& t, const Model& m, uint64_t id, bool alive) {
    auto& d = t.d;
    d.model = &m, d.world = place(12);
    if (chance(60)) {
        d.persistentId = id;
        if (chance(80)) d.staticPacketRevision = 1;
        if (chance(80)) d.flags |= kDrawStatic;
        if (chance(30)) d.materialOwnerKey = 1 + random(3), d.materialOwnerRevision = 1;
    }
    if (chance(20)) d.tint = {part(), 1, 1, chance(30) ? part() : 1};
    if (chance(20)) d.team = {part(), part() * 0, 1};
    if (chance(5)) d.flash = part(), d.flashColor = random(2) ? 0x102031u : 0;
    if (chance(5)) d.dissolve = part();
    if (chance(6)) d.outline = {1, 0, 0, 0.05f};
    for (const uint32_t f : {kDrawNoCastShadow, kDrawNoReceiveShadow, kDrawFadeDepth, kDrawTransparent, kDrawKeepShadow, kDrawUnlit, kDrawNoSnowCoat, kDrawActorReveal})
        if (chance(4)) d.flags |= f;
    if (chance(15)) d.lodLevel = int(random(4));
    if (chance(5)) d.hostSelectedRigidLod = true, d.lodLevel = int(random(3));
    if (chance(6)) d.variant = int(random(2));
    if (chance(5)) d.layers = 2;
    if (chance(5)) d.debugLodLevel = 2 * part();
    if (chance(6)) d.primitiveMaterialFilter = int(random(uint32_t(m.materials.size())));
    if (chance(5)) {
        for (size_t i = 0; i < m.materials.size(); ++i) t.parts.push_back(uint8_t(random(2)));
        d.materialMask = &t.parts;
    }
    if (chance(5)) {
        for (size_t i = 0; i < m.nodes.size(); ++i) t.mask.push_back(uint8_t(random(3) != 0));
        d.nodeMask = &t.mask;
    }
    if (chance(12)) {
        t.own = m.materials;
        for (auto& x : t.own) if (chance(50)) x.baseColor.x = part();
        d.materials = &t.own;
        if (chance(30)) {
            for (size_t i = 0; i < m.nodes.size(); ++i) t.per.push_back(int(random(uint32_t(t.own.size() + 1))) - 1);
            d.nodeMaterial = &t.per;
        }
    }
    if (chance(6)) d.useVertexParameters = true, d.vertexParameters = {part(), 1, 2, 3};
    if (chance(10)) d.maxVertexOffsetMetres = 2 * part();
    if (!alive) return;
    if (chance(60)) {
        t.bones = m.bindWorld;
        for (auto& b : t.bones) if (chance(50)) b = b * mat4::rotateY(around(1));
        d.nodeWorld = &t.bones;
    }
    if (chance(60)) {
        bindPose(m, t.pose);
        for (auto& p : t.pose) for (int k = 0; k < 4; ++k) p.w[k] = chance(50) ? part() : chance(3) ? NAN : 0;
        d.pose = &t.pose;
    }
}


uint64_t seen[8] = {};
void stats(const Renderer3D& r) {
    const auto& s = r.modelStats();
    for (const uint64_t v : {s.rigidHeroTriangles, s.rigidHeroDenials, s.nodes, s.culledNodes, s.lodNodes[0], s.lodNodes[1], s.lodNodes[2], s.lodNodes[3],
                             s.cameraLodNodes[0], s.cameraLodNodes[1], s.cameraLodNodes[2], s.cameraLodNodes[3], s.cameraLodChains, s.cameraNoLodChains,
                             s.cameraLodBlocked, s.cameraShadowLimitedLod, s.triangles, s.instancedDraws, s.drawnInstances, s.multiDrawSubmissions,
                             s.indirectCommands, s.mdiLayoutZeroCopySubmissions, s.mdiLayoutCopyAvoidedBytes, s.mdiLayoutCacheBypassed, s.mdiIndirectCommandBytes,
                             s.mdiIndirectPrefixOverwrites}) add(v);
    const auto& p = r.profile();
    for (const auto& row : {p.draws, p.instances, p.triangles}) for (const uint32_t v : row) add(v);
    for (const uint64_t v : {p.cameraModelTriangles, p.cameraMeshTriangles, uint64_t(p.cachedModels), uint64_t(p.lodNodes), uint64_t(p.lodTransitionNodes)}) add(v);
    for (const auto& e : r.modelLodReport()) {
        for (const uint64_t v : {e.persistentId, uint64_t(e.visibleNodes), uint64_t(e.transitions), uint64_t(e.withChain), uint64_t(e.maxChainLevels), e.cameraTriangles}) add(v);
        for (const uint32_t v : e.levels) add(v);
    }
    const auto& l = r.lodDebugSample();
    for (const uint64_t v : {uint64_t(l.matched), l.visibleNodes, l.withChain, l.withoutChain, l.shadowLimited, l.levels[0], l.levels[1], l.levels[2]}) add(v);
    const auto packets = r.staticRenderPacketStats();
    for (const uint64_t v : {uint64_t(packets.hits), uint64_t(packets.rebuilds), uint64_t(packets.declined), uint64_t(packets.live)}) add(v);
    const auto caches = r.staticModelCacheStats();
    for (const uint64_t v : {uint64_t(caches.hits), uint64_t(caches.rebuilds), uint64_t(caches.declined), uint64_t(caches.live)}) add(v);
    add(r.modelError().c_str()), add(r.drawCalls());
    seen[0] += s.nodes, seen[1] += p.lodNodes, seen[2] += p.lodTransitionNodes, seen[3] += s.instancedDraws, seen[4] += s.multiDrawSubmissions;
    seen[5] += s.rigidHeroDenials, seen[6] += s.culledNodes;
}

void scene(int number, int group) {
    const bool alive = group == 1, crowd = group == 2;
    Card card;
    const auto backend = random(4);
    card.about.backend = backend == 0 ? gfx::Backend::Metal : backend == 1 ? gfx::Backend::Vulkan : backend == 2 ? gfx::Backend::GLES3 : gfx::Backend::WebGPU;
    card.about.clipDepthZeroToOne = backend != 2, card.about.renderTargetFlipY = backend == 0;
    card.slots = chance(70) ? 32 : 16, card.uniforms = chance(60) ? 65536 : 4096;
    card.many = chance(crowd ? 85 : 30), card.targets = chance(50), card.hdr = chance(85), card.together = chance(70);
    card.compute = chance(70), card.draws = chance(crowd ? 80 : 40);
    std::vector<std::unique_ptr<Model>> models;
    for (uint32_t i = 1 + random(crowd ? 3 : 5); i; --i) models.push_back(shape(int(models.size()), alive));
    Renderer3D r;
    if (!r.init(card)) { add("no renderer"), add(card.error.c_str()); return; }
    for (auto& m : models) if (!uploadModel(card, *m, chance(20))) add("no model");
    r.setProfiling(chance(70)), r.setShadowQuality(ShadowQuality(random(4))), r.setMaterialQuality(MaterialQuality(random(3)));
    r.setModelCullingEnabled(chance(90)), r.setModelInstancingEnabled(chance(90)), r.setModelMultiDrawEnabled(chance(90)), r.setModelLodEnabled(chance(90));
    r.setGpuAuthoredDrawEnabled(chance(70)), r.setGpuTwoPassOcclusionEnabled(chance(50));
    if (chance(30)) r.setModelLodFadeWidth(0.4f * part());
    if (chance(30)) r.setModelLodScale(0.1f + 2 * part());
    if (chance(30)) r.setShadowLodScale(0.1f + part());
    if (chance(30)) r.setRigidHeroTriangleBudget(random(40), chance(50) ? 10 * part() : 0);
    if (chance(20)) r.setModelLodReportEnabled(true);
    if (chance(20)) r.setLodDiagnosticsEnabled(true), r.setLodDebugTarget(1 + random(6));
    if (chance(20)) r.setFoliageDepthPrepass(true);
    if (chance(8)) r.setStudioDebugMode(int(random(11)));
    if (chance(20)) r.setInstanceLimit(random(20));
    if (chance(15)) r.setSunShadowCascade(200);
    if (chance(20)) r.setMaterialScheme("far");
    if (chance(30)) {
        wind::SceneWind w;
        w.x = around(8), w.z = around(8), w.seconds = part(), w.gust = part(), r.setSceneWind(w);
    }
    if (chance(5)) r.setWindRigDebugView(wind::WindDebugView(random(4)));
    using Mode = Renderer3D::CpuMdiPolicyMode;
    r.setMdiLayoutCacheMode(Mode(random(3))), r.setMdiGeometrySortMode(Mode(random(3)));
    r.setStaticCrossModelBatchMode(Renderer3D::StaticCrossModelBatchMode(random(3)));
    if (chance(20)) r.setPlanarMirrors({PlanarMirror{}});
    std::vector<std::unique_ptr<Thing>> things;
    for (uint32_t i = 1 + random(crowd ? 60 : 12); i; --i) {
        things.push_back(std::make_unique<Thing>());
        const auto& m = *models[random(uint32_t(models.size()))];
        if (crowd && things.size() > 1 && chance(80)) {   // a copy with a place of its own
            const auto& first = *things[random(uint32_t(things.size() - 1))];
            auto& t = *things.back();
            t.d.model = first.d.model, t.d.flags = first.d.flags & ~uint32_t(kDrawTransparent), t.d.world = place(12);
            if (first.d.persistentId) t.d.persistentId = things.size(), t.d.staticPacketRevision = 1;
        } else fill(*things.back(), m, things.size(), alive);
    }
    Mesh floor = MeshBuilder().box({0, -4, 0}, {30, 0.2f, 30}).upload(card);
    card.refuses = chance(12) ? 60 + random(400) : 0;
    Camera3D cam;
    cam.target = spot(2), cam.distance = 5 + 30 * part(), cam.pitch = 0.2f + part(), cam.yaw = around(3), cam.ortho = chance(15);
    for (uint32_t f = 2 + random(3); f; --f) {
        now += 0.016;
        if (chance(50)) cam.distance *= 0.6f + 0.8f * part(), cam.yaw += around(0.3f);
        r.beginScene(cam, 640, 360);
        if (chance(10)) r.setVisibilityMask(1 + random(3));
        if (chance(70)) r.drawMesh(floor, {}, {0.5f, 0.5f, 0.5f, 1});
        for (auto& t : things) {
            if (chance(10)) t->d.world = place(12);
            if (chance(5)) ++t->d.staticPacketRevision;
            if (chance(92)) r.drawModel(t->d);
        }
        if (chance(3)) models[0]->materials[0].baseColor.x = part(), models[0]->markMaterialChanged();
        if (chance(3)) r.invalidateStaticModelCaches();
        gfx::PassDesc pass;
        r.render(pass);
        card.endPass();
        stats(r), card.next_frame();
    }
    seen[7] += card.sent;
    card.refuses = 0;
    for (auto& m : models) releaseModel(card, *m);
    r.shutdown(), add(card.gone);
    (void)number;
}

}  // namespace

int nemiMain(int argc, char** argv) {
    struct { const char* name; uint32_t want; } groups[] = {{"rigid", 0}, {"alive", 0}, {"crowd", 0}};
    const int many = argc > 1 ? std::atoi(argv[1]) : 300;
    bool good = true;
    unsetenv("NEMI_RENDER_SLOW_MS");
    setenv("NEMI_CPU_MDI_ADAPTIVE", "0", 1);
    int g = 0;
    for (auto& [name, want] : groups) {
        const int group = g++;
        if (argc > 2 && argv[2][0] != name[0]) continue;
        state = 0x1234567 + uint64_t(group) * 977, digest = 2166136261u, now = 100;
        std::fill(std::begin(seen), std::end(seen), 0);
        for (int i = 0; i < many; ++i) {
            scene(i, group);
            if (std::getenv("NEMI_SUMS")) std::printf("%s %d %08x\n", name, i, digest);
        }
        std::printf("%s: %08x, %llu nodes (%llu out of sight), %llu coarser, %llu between levels, %llu too costly, %llu groups, %llu sent as several, %llu by the card\n",
                    name, digest, (unsigned long long)seen[0], (unsigned long long)seen[6], (unsigned long long)seen[1], (unsigned long long)seen[2],
                    (unsigned long long)seen[5], (unsigned long long)seen[3], (unsigned long long)seen[4], (unsigned long long)seen[7]);
        if (many == 300 && digest != want) good = false, std::printf("FAIL %s, want %08x\n", name, want);
    }
    return good ? 0 : 1;
}

// Renderer3D <-> RtScene (hardware ray tracing scene, stage 1). Opt-in: setRayTracingScene(true).
// Collects what this renderer draws this frame (rigid model primitives + meshes + sources added
// by custom renderers), encodes BLAS/TLAS builds before the first render pass, and optionally a
// ray-query debug view drawn over the final image. No genre/module checks (NO GENRE SPLIT).
#include "Renderer3D.h"
#include "RtScene.h"
#include "RtMaterials.h"
#include "RtReflections.h"
#include "Lights.h"
#include "../gfx/RayTracing.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unordered_map>
#include <unordered_set>

namespace aiverse::render {

bool Renderer3D::setRayTracingScene(bool enabled) {
    if (!enabled) {
        rtScene_.reset();   // structures are retired through the backend's deferred destruction
        return true;
    }
    if (rtScene_) return true;
    if (!dev_ || !dev_->info().rayTracing) return false;
    rtScene_ = std::make_shared<RtScene>(makeDeviceRtBackend(*dev_));
    return true;
}

// Engine-wide switches for any host (client, editor, renderbench, tools), read once at init:
//   AIVERSE_RT_SCENE=1            build the ray tracing scene (no visible change)
//   AIVERSE_RT_DEBUG=<view>       instance|distance|mask|primitive: scene + full-screen debug view
// On a device without ray tracing both only log once; rendering is unchanged.
void Renderer3D::applyRayTracingEnvironment() {
    const char* scene = std::getenv("AIVERSE_RT_SCENE");
    const char* debug = std::getenv("AIVERSE_RT_DEBUG");
    RtDebugView view = RtDebugView::Off;
    if (debug && *debug && !parseRtDebugView(debug, view))
        std::fprintf(stderr, "[rt] AIVERSE_RT_DEBUG=%s: expected off|instance|distance|mask|primitive\n", debug);
    const bool wantScene = (scene && scene[0] == '1') || view != RtDebugView::Off;
    if (!wantScene) return;
    if (!setRayTracingScene(true)) {
        std::fprintf(stderr, "[rt] ray tracing scene requested but %s has no ray tracing\n",
                     dev_ ? dev_->info().name.c_str() : "the device");
        return;
    }
    setRayTracingDebugView(view);
    if (const char* distance = std::getenv("AIVERSE_RT_DISTANCE")) {   // metres, default 64
        const float metres = std::strtof(distance, nullptr);
        if (std::isfinite(metres) && metres > 0) rtDistance_ = metres;
    }
    if (const char* whole = std::getenv("AIVERSE_RT_WHOLE_SCENE")) rtWholeScene_ = whole[0] == '1';
    std::fprintf(stderr, "[rt] ray tracing scene on (%s), debug view %s, ray distance %.1f m%s\n",
                 dev_->info().rayTracingHardware ? "hardware" : "software", rtDebugViewName(view), double(rtDistance_),
                 rtWholeScene_ ? ", whole scene when it fits" : "");
}

void Renderer3D::addRayTracingSource(const RtSourceItem& item) {
    if (rtScene_) rtScene_->add(item);   // frame-scoped (cleared at the next beginScene)
}

void Renderer3D::registerRayTracingModel(uint64_t objectId, const Model* model, const mat4& world) {
    if (!objectId || !model) return;
    RtRegisteredObject o; o.model = model; o.world = world;
    rtRegistered_[objectId] = o;
}

void Renderer3D::registerRayTracingMesh(uint64_t objectId, const Mesh* mesh, const mat4& world) {
    if (!objectId || !mesh) return;
    RtRegisteredObject o; o.mesh = mesh; o.world = world;
    rtRegistered_[objectId] = o;
}

namespace {
uint64_t rtMix(uint64_t h, uint64_t v) {
    h ^= v + 0x9e3779b97f4a7c15ull + (h << 6) + (h >> 2);
    return h * 0xff51afd7ed558ccdull;
}
} // namespace

// Every rigid primitive of a submitted model, BEFORE frustum / shadow / BSP / size culling:
// reflections need what the camera does not rasterize. Base mesh (LOD 0) of every node.
void Renderer3D::collectRayTracingModel(const ModelDraw& d, bool deformableStream, bool transient) {
    if (!rtScene_ || !dev_ || !d.model) return;
    const Model& m = *d.model;
    if (!m.vb.valid() || !m.ib.valid() || m.nodes.empty()) return;
    uint64_t count = 0;
    gfx::BufferInfo info;
    const uint64_t base = uint64_t(m.gpuBaseVertex) * sizeof(ModelVertex);
    if (m.geometryPoolPage && m.gpuPoolVertexBytes) count = m.gpuPoolVertexBytes / sizeof(ModelVertex);
    else if (dev_->bufferInfo(m.vb, info) && info.logicalBytes > base) count = (info.logicalBytes - base) / sizeof(ModelVertex);
    else for (const auto& mesh : m.meshes)
        for (const auto& p : mesh.primitives) count = std::max<uint64_t>(count, uint64_t(p.firstVertex) + p.vertexCount);
    const uint32_t vertexCount = uint32_t(std::min<uint64_t>(count, 0xFFFFFFFFull));
    if (!vertexCount) return;
    const std::vector<Material>& mats = d.materials && !d.materials->empty() ? *d.materials : m.materials;
    if (mats.empty()) return;
    const std::vector<mat4>& nodeWorld = d.nodeWorld && d.nodeWorld->size() == m.nodes.size() ? *d.nodeWorld : m.bindWorld;
    if (nodeWorld.size() != m.nodes.size()) return;
    const bool transparentDraw = d.tint.w < 0.99f || (d.flags & kDrawTransparent);
    for (size_t n = 0; n < m.nodes.size(); ++n) {
        const Node& node = m.nodes[n];
        if (node.mesh < 0 || size_t(node.mesh) >= m.meshes.size()) continue;
        if (d.nodeMask && n < d.nodeMask->size() && !(*d.nodeMask)[n]) continue;
        const MeshDef& mesh = m.meshes[size_t(node.mesh)];
        const mat4 world = d.world * nodeWorld[n];
        for (size_t pi = 0; pi < mesh.primitives.size(); ++pi) {
            const Primitive& p = mesh.primitives[pi];
            if (p.indexCount < 3) continue;
            int mi = p.material;
            if (d.variant >= 0 && size_t(d.variant) < p.variantMaterial.size() && p.variantMaterial[size_t(d.variant)] >= 0)
                mi = p.variantMaterial[size_t(d.variant)];
            if (d.nodeMaterial && n < d.nodeMaterial->size() && (*d.nodeMaterial)[n] >= 0) mi = (*d.nodeMaterial)[n];
            if (d.primitiveMaterialFilter >= 0 && p.material != d.primitiveMaterialFilter) continue;
            if (d.materialMask && p.material >= 0 && size_t(p.material) < d.materialMask->size() &&
                !(*d.materialMask)[size_t(p.material)]) continue;
            mi = std::clamp(mi, 0, int(mats.size()) - 1);
            const Material& mat = mats[size_t(mi)];
            RtSourceItem s;
            s.owner = &m;
            s.ownerRevision = m.geometryRevision;
            s.objectId = d.persistentId ? rtMix(d.persistentId, n) : 0;
            s.primitive = uint64_t(reinterpret_cast<uintptr_t>(&p));
            s.materialIndex = mi;
            s.deformable = deformableStream || (node.skin >= 0 && !p.jointPalette.empty()) || p.morphTargets > 0;
            auto& g = s.geometry;
            g.vertexBuffer = m.vb;
            g.vertexStride = uint32_t(sizeof(ModelVertex));
            g.vertexOffset = base;
            g.vertexCount = vertexCount;
            g.indexBuffer = m.ib;
            g.indexType = gfx::IndexType::UInt32;
            g.indexOffset = uint64_t(p.firstIndex + m.gpuFirstIndex) * sizeof(uint32_t);
            g.indexCount = p.indexCount - p.indexCount % 3;
            const bool alphaTested = mat.alpha == AlphaMode::Mask;
            const bool transparent = transparentDraw || alphaBlended(mat.alpha) || mat.transparent;
            g.opaque = !alphaTested;
            s.mask = uint8_t(transparent ? gfx::kAccelMaskTransparent : alphaTested ? gfx::kAccelMaskAlphaTested
                                                                                     : gfx::kAccelMaskOpaque);
            s.doubleSided = mat.doubleSided;
            s.material = &mat;   // hit shading: RtSceneTables keys (model, index) or this override
            s.tint[0] = d.tint.x; s.tint[1] = d.tint.y; s.tint[2] = d.tint.z; s.tint[3] = d.tint.w;
            s.vertexLayout = uint8_t(RtVertexLayout::Model);
            s.hasBounds = true;
            s.boundsMin[0] = p.boundsMin.x; s.boundsMin[1] = p.boundsMin.y; s.boundsMin[2] = p.boundsMin.z;
            s.boundsMax[0] = p.boundsMax.x; s.boundsMax[1] = p.boundsMax.y; s.boundsMax[2] = p.boundsMax.z;
            std::memcpy(s.world, world.m, sizeof s.world);
            if (transient) rtScene_->addExternal(s); else rtScene_->add(s);
        }
    }
}

// Renderer3D meshes (MeshBuilder geometry: 28-byte MeshVertex, UInt32 indices).
void Renderer3D::collectRayTracingMesh(const Mesh& mesh, const mat4& world, uint64_t objectId, bool transparent, float4 tint) {
    if (!rtScene_ || !dev_ || !mesh.indexCount) return;
    gfx::BufferInfo info;
    if (!dev_->bufferInfo(mesh.vb, info) || info.logicalBytes < sizeof(MeshVertex)) return;
    RtSourceItem s;
    s.owner = &mesh;
    s.objectId = objectId;
    s.primitive = (uint64_t(mesh.vb.id) << 32) | mesh.ib.id;
    s.ownerRevision = mesh.indexCount;
    auto& g = s.geometry;
    g.vertexBuffer = mesh.vb;
    g.vertexStride = uint32_t(sizeof(MeshVertex));
    g.vertexCount = uint32_t(info.logicalBytes / sizeof(MeshVertex));
    g.indexBuffer = mesh.ib;
    g.indexType = gfx::IndexType::UInt32;
    g.indexCount = mesh.indexCount - mesh.indexCount % 3;
    s.mask = transparent ? uint8_t(gfx::kAccelMaskTransparent) : uint8_t(gfx::kAccelMaskOpaque);
    s.tint[0] = tint.x; s.tint[1] = tint.y; s.tint[2] = tint.z; s.tint[3] = tint.w;
    s.vertexLayout = uint8_t(RtVertexLayout::Mesh);   // vertex colour x tint, lit mesh material
    s.hasBounds = true;
    s.boundsMin[0] = mesh.boundsMin.x; s.boundsMin[1] = mesh.boundsMin.y; s.boundsMin[2] = mesh.boundsMin.z;
    s.boundsMax[0] = mesh.boundsMax.x; s.boundsMax[1] = mesh.boundsMax.y; s.boundsMax[2] = mesh.boundsMax.z;
    std::memcpy(s.world, world.m, sizeof s.world);
    rtScene_->addExternal(s);   // consumed by the next build (render() may be called again)
}

void Renderer3D::updateRayTracingScene() {
    if (!rtScene_ || !dev_) return;
    RtScene& scene = *rtScene_;
    RtSceneSettings settings = scene.settings();
    settings.rayDistance = rtDistance_;
    settings.wholeScene = rtWholeScene_;
    scene.setSettings(settings);
    const float eye[3] = {camPos_.x, camPos_.y, camPos_.z};
    scene.setViewer(eye);
    // Models arrived through drawModel (before culling). Meshes: every drawMesh of this scene
    // (NEREID water is animated in the vertex shader: not traced yet).
    for (const DrawItem& it : items_) {
        if (!it.mesh || (it.flags & kDrawWaterSurface)) continue;
        collectRayTracingMesh(*it.mesh, it.model, 0, it.color.w < 0.99f, it.color);
    }
    // Registered objects: traced without being drawn this frame.
    for (const auto& [id, o] : rtRegistered_) {
        if (o.model) {
            ModelDraw md;
            md.model = o.model;
            md.world = o.world;
            md.persistentId = id;   // same objectId mix as a drawn copy: duplicates are traced once
            collectRayTracingModel(md, false, true);
        } else if (o.mesh) {
            collectRayTracingMesh(*o.mesh, o.world, id, false, float4{1, 1, 1, 1});
        }
    }
    const uint64_t failedBefore = scene.stats().blasFailed;
    const bool built = scene.build();
    if (scene.stats().blasFailed > failedBefore) {   // diagnostics: first failures, then rarely
        static uint64_t logged = 0;
        if (logged < 8 || logged % 1000 == 0)
            std::fprintf(stderr, "[rt] BLAS build refused (%llu total): %s\n",
                         static_cast<unsigned long long>(scene.stats().blasFailed), dev_->lastError().c_str());
        ++logged;
    }
    if (!built) {
        static uint64_t reported = 0;
        if (scene.stats().frames - reported >= 300 || !reported) {
            reported = scene.stats().frames;
            std::fprintf(stderr, "[rt] scene build failed: %s\n", dev_->lastError().c_str());
        }
    }
    if (rtDebugView_ != RtDebugView::Off) {
        RtDebugPass& debug = scene.debugPass();
        if (debug.init(*dev_)) {
            const int w = sceneW_ > 0 ? sceneW_ : dev_->framebufferWidth();
            const int h = sceneH_ > 0 ? sceneH_ : dev_->framebufferHeight();
            const mat4 inv = viewProj_.inverse();
            const float eye[3] = {camPos_.x, camPos_.y, camPos_.z};
            const float range = cam_.ortho ? 1000.0f : std::max(cam_.zFar, 1.0f);
            debug.dispatch(scene.topLevel(), rtDebugView_, inv.m, eye, w, h, range);
        }
    }
}

void Renderer3D::drawRayTracingDebug(gfx::Device& dev, int width, int height) {
    if (!rtScene_ || rtDebugView_ == RtDebugView::Off) return;
    dev.setViewport({0, 0, width, height});
    dev.setScissor({0, 0, 0, 0});
    rtScene_->debugPass().draw();
}


// ---- RT reflections (RtReflections.h): the post chain asks, the renderer traces its own scene.
bool Renderer3D::prepareRayTracedReflections(PostProcess* post) {
    const bool wanted = post && post->active() && post->wantsRayTracedReflections() && dev_;
    if (!wanted) {
        if (rtSceneForReflections_) {
            // Switched on only for the reflections: off again (the debug view / env keep their own).
            if (rtDebugView_ == RtDebugView::Off) rtScene_.reset();
            rtSceneForReflections_ = false;
        }
        releaseRayTracedReflections();
        return false;
    }
    if (!rtScene_ && setRayTracingScene(true)) rtSceneForReflections_ = true;
    return true;
}

void Renderer3D::releaseRayTracedReflections() {
    if (rtTables_ && dev_) rtTables_->releaseGpu(*dev_);   // buffers/table destroyed through deferred destruction
    rtTables_.reset();
    rtFrame_.reset();
}

void Renderer3D::rayTracingDrawObjects(std::vector<rt::RtDrawObject>& out) const {
    out.clear();
    if (rtScene_) rtDrawObjectsFromScene(*rtScene_, out);
}

bool Renderer3D::publishRayTracedReflections(PostProcess* post) {
    if (!rtFrame_) rtFrame_ = std::make_shared<RtFrameResources>();
    RtFrameResources& f = *rtFrame_;
    f = RtFrameResources{};
    f.environment = modelEnvironment_;
    f.environmentRotation = modelEnvironmentRotation_;
    f.environmentIntensity = modelEnvironmentIntensity_;
    f.sceneRayDistance = rtDistance_;
    const auto publish = [&](const char* reason) {
        if (reason) { f.available = false; f.reason = reason; }
        post->acceptRayTracing(f);
        return f.available;
    };
    if (!dev_->info().rayTracing) return publish("device has no ray tracing");
    const gfx::TextureTableCaps caps = dev_->textureTableCaps();
    if (!caps.supported) return publish(caps.reason ? caps.reason : "bindless texture tables unavailable");
    if (!rtScene_) return publish("ray tracing scene unavailable");
    const RtScene& scene = *rtScene_;
    f.instanceCount = scene.stats().instances;
    f.tableRows = scene.stats().tableSize;
    f.tableRevision = scene.tableRevision();
    if (!scene.topLevel().valid()) return publish(scene.stats().instances ? "TLAS build failed" : "no traced geometry yet");
    if (!rtTables_) rtTables_ = std::make_shared<rt::RtSceneTables>();
    std::vector<rt::RtDrawObject> objects;
    rtDrawObjectsFromScene(scene, objects);
    gfx::Device& dev = *dev_;
    const rt::RtGeometryResolver resolve = [&dev](const rt::RtDrawObject& o) {
        return rt::RtGeometryAddress{dev.bufferDeviceAddress(o.vertexBuffer), dev.bufferDeviceAddress(o.indexBuffer)};
    };
    rtTables_->update(objects, {dev.gpuSubmissionFence(), dev.gpuCompletedFence()}, resolve, rtDrawObjectMaterial);
    if (!rtTables_->upload(dev)) {
        f.reason = "RT tables: " + rtTables_->reason();
        return publish(nullptr);
    }
    // Every geometry buffer read through a device address (Metal residency, useComputeBuffers).
    std::unordered_set<uint32_t> seen;
    for (const auto& o : objects)
        for (gfx::BufferHandle b : {o.vertexBuffer, o.indexBuffer})
            if (b.valid() && seen.insert(b.id).second) f.geometry.push_back(b);
    f.tlas = scene.topLevel();
    f.materials = rtTables_->materialBuffer();
    f.instances = rtTables_->instanceBuffer();
    f.textures = rtTables_->textureTable();
    f.textureCapacity = rtTables_->textureTableCapacity();
    f.available = f.materials.valid() && f.instances.valid() && f.textures.valid();
    if (!f.available) f.reason = "RT tables empty";
    return publish(nullptr);
}

// Hit lighting (RtReflections.h): the same light block / texture the lit draws bind, and the dynamic GI
// overlay of the model shaders, copied into the frame resources the post chain traces with.
void Renderer3D::refreshRayTracedReflectionLights(PostProcess* post) {
    if (!rtFrame_ || !rtFrame_->available || !post) return;
    RtFrameResources& f = *rtFrame_;
    LightUniforms lu{};
    f.lights = lights.rayTracingSnapshot(lu, f.lightTexture);
    std::memcpy(f.lightBlock.data(), &lu, sizeof lu);
    f.dynamicGi = dynamicGiAtlas_.valid();
    f.dynamicGiAtlas = dynamicGiAtlas_;
    std::copy(dynamicGiUniforms_.begin(), dynamicGiUniforms_.end(), f.dynamicGiBlock.begin());
    f.reflectionProbes = reflectionProbesBound();
    f.probeAtlas = f.reflectionProbes ? probeAtlas_ : gfx::TextureHandle{};
    static_assert(sizeof(probeUniforms_) == sizeof(f.probeBlock), "probe block = reflection_probe::packUniforms");
    std::copy(probeUniforms_.begin(), probeUniforms_.end(), f.probeBlock.begin());
    post->acceptRayTracing(f);
}

} // namespace aiverse::render

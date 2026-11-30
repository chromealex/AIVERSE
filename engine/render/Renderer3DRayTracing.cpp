// Renderer3D <-> RtScene (hardware ray tracing scene, stage 1). Opt-in: setRayTracingScene(true).
// Collects what this renderer draws this frame (rigid model primitives + meshes + sources added
// by custom renderers), encodes BLAS/TLAS builds before the first render pass, and optionally a
// ray-query debug view drawn over the final image. No genre/module checks (NO GENRE SPLIT).
#include "Renderer3D.h"
#include "RtScene.h"
#include "RtDeform.h"
#include "Animation.h"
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
        releaseRayTracingDeform();
        return true;
    }
    if (rtScene_) return true;
    if (!dev_ || !dev_->info().rayTracing) return false;
    rtScene_ = std::make_shared<RtScene>(makeDeviceRtBackend(*dev_));
    // Deforming geometry: pose buffers written by compute, only for objects RtScene builds / refits.
    if (dev_->supportsCompute()) {
        rtDeform_ = std::make_shared<RtDeform>();
        rtScene_->setPoseUpdater([this](RtSourceItem& item) { return updateRayTracingPose(item); });
    }
    return true;
}

void Renderer3D::beginRayTracingFrame() {
    rtScene_->beginFrame();
    if (rtDeform_) rtDeform_->beginFrame();
    rtPoseOrdinals_.clear();
    rtProvidersCalled_ = false;
}

void Renderer3D::releaseRayTracingDeform() {
    if (rtDeform_ && dev_) rtDeform_->releaseAll(*dev_);
    rtDeform_.reset();
}

// RtScene pose updater: the object's pose buffer (created on first use) receives this frame's pose;
// RtScene encodes the BLAS build / refit from it right after.
bool Renderer3D::updateRayTracingPose(RtSourceItem& item) {
    if (!rtDeform_ || !dev_) return false;
    const RtDeformJob* job = rtDeform_->job(item.poseJob);
    if (!job) return false;
    const gfx::BufferHandle pose = rtDeform_->poseBuffer(*dev_, job->poseKey, job->bufferVertices);
    if (!pose.valid()) return false;
    item.geometry.vertexBuffer = pose;
    item.geometry.vertexOffset = 0;
    item.geometry.vertexCount = job->bufferVertices;
    return rtDeform_->dispatch(*dev_, item.poseJob);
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

// Opacity at or below which a blended draw / material is invisible in the raster (one 8-bit step).
constexpr float kRtInvisibleAlpha = 1.0f / 255.0f;

// Every rigid primitive of a submitted model, BEFORE frustum / shadow / BSP / size culling:
// reflections need what the camera does not rasterize. Base mesh (LOD 0) of every node.
void Renderer3D::collectRayTracingModel(const ModelDraw& drawn, bool deformableStream, bool transient) {
    if (!rtScene_ || !dev_ || !drawn.model) return;
    // ModelDraw::rayTracingModel: trace the stable source of a per-frame index stream instead.
    ModelDraw traced;
    const bool substitute = drawn.rayTracingModel && drawn.rayTracingModel != drawn.model && !deformableStream;
    if (substitute) { traced = drawn; traced.model = drawn.rayTracingModel; traced.rayTracingModel = nullptr; }
    const ModelDraw& d = substitute ? traced : drawn;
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
    // TLAS = exactly what the raster would draw with an unbounded frustum (rt/fixes-m3, phantom geometry in the
    // museum mirrors). Same material list rule as the raster (Renderer3DModels.cpp): an override replaces the
    // model's list only when it covers it; a draw faded to zero opacity shows nothing.
    const std::vector<Material>& mats = d.materials && d.materials->size() >= m.materials.size() ? *d.materials : m.materials;
    if (mats.empty()) return;
    if (d.tint.w <= kRtInvisibleAlpha) return;
    const std::vector<mat4>& nodeWorld = d.nodeWorld && d.nodeWorld->size() == m.nodes.size() ? *d.nodeWorld : m.bindWorld;
    if (nodeWorld.size() != m.nodes.size()) return;
    const bool transparentDraw = d.tint.w < 0.99f || (d.flags & kDrawTransparent);
    // Deforming draws get pose jobs (RtDeform) when compute ray tracing is available.
    const bool canPose = rtDeform_ && rtDeform_->supported(*dev_);
    const bool canBake = d.baked && m.baked.tex.valid();
    const bool usePose = d.pose && d.pose->size() == m.nodes.size();
    uint64_t poseKey = 0;
    if (canPose) {
        const uint64_t ordinal = d.persistentId ? d.persistentId : 0x8000000000000000ull | rtPoseOrdinals_[&m]++;
        poseKey = rtMix(rtMix(uint64_t(reinterpret_cast<uintptr_t>(&m)), ordinal), m.geometryRevision);
    }
    // Pose stream source: the compute vertex stream (VIVID morphs; skinning still applies) or the model.
    const gfx::BufferHandle poseSource = deformableStream ? d.vertexOverride : m.vb;
    const uint64_t poseSourceOffset = deformableStream ? 0 : base;
    const uint32_t poseVertices = deformableStream ? std::min(d.vertexOverrideCount, vertexCount) : vertexCount;
    std::vector<mat4> palette;
    // Fills the pose job of one deforming primitive (same inputs as the raster vertex shader:
    // morphs, then joint palette or baked clips). On success the source is `deforming`.
    const auto preparePose = [&](RtSourceItem& s, size_t n, const Primitive& p, bool skinned, gfx::BufferHandle source,
                                 uint64_t sourceOffset, uint32_t bufferVertices, uint64_t key) {
        const Node& node = m.nodes[n];
        RtDeformJob job;
        job.poseKey = key;
        job.model = &m;
        job.source = source;
        job.sourceOffset = sourceOffset;
        job.bufferVertices = bufferVertices;
        job.firstVertex = p.vertexCount ? p.firstVertex : 0;
        job.vertexCount = p.vertexCount ? p.vertexCount : bufferVertices;
        if (uint64_t(job.firstVertex) + job.vertexCount > bufferVertices) return;
        uint64_t revision = 0x3c6ef372fe94f82bull;
        const auto hashFloats = [&](const float* f, size_t count) {
            for (size_t i = 0; i < count; ++i) { uint32_t b; std::memcpy(&b, &f[i], 4); revision = rtMix(revision, b); }
        };
        float3 lo = p.boundsMin, hi = p.boundsMax;
        bool worldIsModel = false;   // skinned vertices are in model space (glTF): instance = d.world
        if (skinned && canBake && node.skin == m.baked.skin) {
            job.mode |= kRtDeformBaked;
            job.bakedTex = m.baked.tex;
            const BakedSample& b = *d.baked;
            job.bakedRowA = float(bakedRow(m, b.clipA, b.timeA, b.loopA));
            job.bakedRowB = float(bakedRow(m, b.clipB, b.timeB, b.loopB));
            job.bakedMix = std::clamp(b.mix, 0.0f, 1.0f);
            float pal[80] = {};
            for (size_t j = 0; j < p.jointPalette.size() && j < 80; ++j) pal[j] = float(p.jointPalette[j]);
            job.params = rtDeform_->addParams(pal, 20);
            const float rows[3] = {job.bakedRowA, job.bakedRowB, job.bakedMix};
            hashFloats(rows, 3);
            // Baked joint matrices live on the GPU: conservative bounds (bind pose, doubled).
            const float3 c = (lo + hi) * 0.5f, e = (hi - lo) * 1.0f;
            lo = c - e; hi = c + e;
            worldIsModel = true;
        } else if (skinned) {
            job.mode |= kRtDeformSkin;
            const std::vector<mat4>& world = d.nodeWorld && d.nodeWorld->size() == m.nodes.size() ? *d.nodeWorld : m.bindWorld;
            paletteMatrices(m, m.skins[size_t(node.skin)], p, world, palette);
            const size_t joints = std::min<size_t>(palette.size(), size_t(kMaxPaletteJoints));
            std::vector<float> rows(joints * 12, 0.0f);
            for (size_t j = 0; j < joints; ++j)
                for (int r = 0; r < 3; ++r)
                    for (int col = 0; col < 4; ++col) rows[j * 12 + size_t(r) * 4 + size_t(col)] = palette[j].at(r, col);
            job.params = rtDeform_->addParams(rows.data(), uint32_t(joints * 3));
            hashFloats(rows.data(), rows.size());
            // Bounds of the posed primitive: bind bounds through every palette matrix.
            float3 a{1e30f, 1e30f, 1e30f}, z{-1e30f, -1e30f, -1e30f};
            for (size_t j = 0; j < joints; ++j)
                for (int corner = 0; corner < 8; ++corner) {
                    const float3 v = palette[j].transformPoint({corner & 1 ? hi.x : lo.x, corner & 2 ? hi.y : lo.y, corner & 4 ? hi.z : lo.z});
                    a = {std::min(a.x, v.x), std::min(a.y, v.y), std::min(a.z, v.z)};
                    z = {std::max(z.x, v.x), std::max(z.y, v.y), std::max(z.z, v.z)};
                }
            if (joints) { lo = a; hi = z; }
            worldIsModel = true;
        }
        if (!deformableStream && p.morphTargets > 0 && p.morphTargets <= kMaxMorphTargets && m.morphTex.valid()) {
            const float* weights = usePose ? (*d.pose)[n].w : node.weights;
            float block[32 * 4] = {};   // 16 vec4 weights, 16 vec4 channel ids (ModelShaders.h U4)
            uint32_t active = 0;
            for (int channel = 0; channel < p.morphTargets; ++channel) {
                const float w = weights[channel];
                if (!std::isfinite(w) || w == 0.0f) continue;
                block[active] = w;
                block[64 + active] = float(channel);
                ++active;
            }
            if (active) {
                job.mode |= kRtDeformMorph;
                job.morphParams = rtDeform_->addParams(block, 32);
                job.morphTex = m.morphTex;
                job.morphActive = active;
                job.morphTexel = p.morphTexel;
                job.morphFirstVertex = p.firstVertex;
                job.morphVertexCount = p.vertexCount;
                job.morphTargets = uint32_t(p.morphTargets);
                job.morphTexWidth = uint32_t(std::max(m.morphTexWidth, 1));
                hashFloats(block, 128);
                // Morph deltas are unbounded on the CPU: widen the bind bounds by half their size.
                const float3 e = (hi - lo) * 0.5f;
                lo = lo - e; hi = hi + e;
            }
        }
        if (deformableStream) revision = 0;   // the stream changes on the GPU: treat as changed every frame
        else revision = rtMix(revision, job.mode);
        s.poseJob = rtDeform_->addJob(job);
        s.deforming = true;
        s.deformable = false;
        s.poseRevision = revision;
        s.objectId = rtMix(key, n);   // the BLAS belongs to this object: never shared between copies
        if (worldIsModel) std::memcpy(s.world, d.world.m, sizeof s.world);
        s.boundsMin[0] = lo.x; s.boundsMin[1] = lo.y; s.boundsMin[2] = lo.z;
        s.boundsMax[0] = hi.x; s.boundsMax[1] = hi.y; s.boundsMax[2] = hi.z;
        // Placeholder geometry until the updater binds the pose buffer: an existing pose buffer keeps
        // the record on the pose the BLAS was built from.
        auto& g = s.geometry;
        const gfx::BufferHandle pose = rtDeform_->existingPose(key, bufferVertices);
        g.vertexBuffer = pose.valid() ? pose : source;
        g.vertexOffset = pose.valid() ? 0 : sourceOffset;
        g.vertexCount = bufferVertices;
    };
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
            if (d.nodeMaterial && n < d.nodeMaterial->size() && (*d.nodeMaterial)[n] >= 0 && &mats == d.materials)
                mi = (*d.nodeMaterial)[n];
            if (d.primitiveMaterialFilter >= 0 && p.material != d.primitiveMaterialFilter) continue;
            if (d.materialMask && (p.material < 0 || size_t(p.material) >= d.materialMask->size() ||
                                   !(*d.materialMask)[size_t(p.material)])) continue;
            mi = std::clamp(mi, 0, int(mats.size()) - 1);
            const Material& mat = mats[size_t(mi)];
            // Hidden materials (alpha blended at zero opacity: VIVID / MetaHuman eye shells, saliva, cartilage):
            // the raster shows nothing there, so no glass layer either.
            if ((alphaBlended(mat.alpha) || mat.transparent) && mat.baseColor.w * d.tint.w <= kRtInvisibleAlpha) continue;
            RtSourceItem s;
            s.owner = &m;
            s.ownerRevision = m.geometryRevision;
            s.objectId = d.persistentId ? rtMix(d.persistentId, n) : 0;
            s.primitive = uint64_t(reinterpret_cast<uintptr_t>(&p));
            s.node = int32_t(n);
            s.origin = transient ? RtSourceOrigin::Registered : RtSourceOrigin::DrawModel;
            s.materialIndex = mi;
            const bool skinned = node.skin >= 0 && size_t(node.skin) < m.skins.size() && !p.jointPalette.empty();
            s.deformable = deformableStream || skinned || p.morphTargets > 0;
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
            if (d.flags & kDrawRtFoliage) s.sourceClass = uint8_t(RtSourceClass::Foliage);
            if (s.deformable && canPose && poseVertices && poseSource.valid())
                preparePose(s, n, p, skinned, poseSource, poseSourceOffset, poseVertices, poseKey);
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
    s.origin = RtSourceOrigin::DrawMesh;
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
    settings.foliage = rtFoliage_;
    settings.maxBlasRefitsPerFrame = rtMaxRefits_;
    settings.refitFullRateDistance = rtRefitDistance_;
    settings.refitMaxInterval = rtRefitInterval_;
    settings.rebuildAfterRefits = rtRebuildAfter_;
    scene.setSettings(settings);
    // Custom renderers (terrain chunks, ...): their sources for this build.
    if (!rtProvidersCalled_) {
        rtProvidersCalled_ = true;   // sources_ are scene-scoped: once per beginScene
        for (auto& [id, provider] : rtProviders_) { (void)id; provider(*this); }
    }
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
    if (rtDeform_) {
        // Pose buffers unused for longer than the BLAS eviction are retired.
        rtDeform_->collect(*dev_, scene.stats().frames, settings.evictAfterFrames + 60);
        if (rtDeform_->stats().failed) {
            static uint64_t logged = 0;
            if (logged++ < 8) std::fprintf(stderr, "[rt] pose update failed: %s\n", rtDeform_->lastError().c_str());
        }
    }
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

std::vector<Renderer3D::RtInstanceInfo> Renderer3D::rayTracingInstanceInfo() const {
    std::vector<RtInstanceInfo> out;
    if (!rtScene_) return out;
    for (const RtInstanceRecord& r : rtScene_->instances()) {
        RtInstanceInfo i;
        i.row = r.userId;
        i.objectId = r.objectId;
        i.origin = rtSourceOriginName(r.origin);
        i.mask = r.mask;
        i.deforming = r.deforming;
        i.transparent = (r.mask & gfx::kAccelMaskTransparent) != 0;
        i.triangles = r.geometry.indexCount / 3;
        if (r.vertexLayout == uint8_t(RtVertexLayout::Model) && r.owner &&
            (r.origin == RtSourceOrigin::DrawModel || r.origin == RtSourceOrigin::Registered)) {
            const Model& m = *static_cast<const Model*>(r.owner);   // drawn this frame: alive while the caller's models are
            i.model = m.path;
            if (r.node >= 0 && size_t(r.node) < m.nodes.size()) {
                const Node& n = m.nodes[size_t(r.node)];
                i.node = n.name;
                if (n.mesh >= 0 && size_t(n.mesh) < m.meshes.size()) i.mesh = m.meshes[size_t(n.mesh)].name;
            }
            if (r.material) i.material = static_cast<const Material*>(r.material)->name;
        } else {
            i.model = r.vertexLayout == uint8_t(RtVertexLayout::Mesh) ? "(mesh)" : "";
        }
        // World bounds: the 8 corners of the object-space box through the row-major 3x4 transform.
        if (r.hasBounds) {
            float lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f};
            for (int c = 0; c < 8; ++c) {
                const float p[3] = {c & 1 ? r.boundsMax[0] : r.boundsMin[0], c & 2 ? r.boundsMax[1] : r.boundsMin[1],
                                    c & 4 ? r.boundsMax[2] : r.boundsMin[2]};
                for (int k = 0; k < 3; ++k) {
                    const float w = r.transform[k * 4] * p[0] + r.transform[k * 4 + 1] * p[1] + r.transform[k * 4 + 2] * p[2] +
                                    r.transform[k * 4 + 3];
                    lo[k] = std::min(lo[k], w); hi[k] = std::max(hi[k], w);
                }
            }
            std::memcpy(i.boundsMin, lo, sizeof lo);
            std::memcpy(i.boundsMax, hi, sizeof hi);
        }
        out.push_back(std::move(i));
    }
    return out;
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
    rtTables_->instances().reserveRows(f.tableRows);   // every TLAS row has a record (empty when skipped)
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
    f.instanceRecords = uint32_t(rtTables_->instances().records().size());
    f.materialRecords = uint32_t(rtTables_->materials().records().size());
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

// Renderer3D <-> RtScene (hardware ray tracing scene, stage 1). Opt-in: setRayTracingScene(true).
// Collects what this renderer draws this frame (rigid model primitives + meshes + sources added
// by custom renderers), encodes BLAS/TLAS builds before the first render pass, and optionally a
// ray-query debug view drawn over the final image. No genre/module checks (NO GENRE SPLIT).
#include "Renderer3D.h"
#include "RtScene.h"
#include "../gfx/RayTracing.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unordered_map>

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
    std::fprintf(stderr, "[rt] ray tracing scene on (%s), debug view %s\n",
                 dev_->info().rayTracingHardware ? "hardware" : "software", rtDebugViewName(view));
}

void Renderer3D::addRayTracingSource(const RtSourceItem& item) {
    if (rtScene_) rtScene_->addExternal(item);
}

void Renderer3D::updateRayTracingScene() {
    if (!rtScene_ || !dev_) return;
    RtScene& scene = *rtScene_;
    scene.beginFrame();
    // Vertex count of a model's vertex buffer range (BLAS maxVertex bound).
    std::unordered_map<const Model*, uint32_t> vertexCounts;
    const auto modelVertices = [&](const Model& m) -> uint32_t {
        auto it = vertexCounts.find(&m);
        if (it != vertexCounts.end()) return it->second;
        uint64_t count = 0;
        gfx::BufferInfo info;
        const uint64_t base = uint64_t(m.gpuBaseVertex) * sizeof(ModelVertex);
        if (m.geometryPoolPage && m.gpuPoolVertexBytes) count = m.gpuPoolVertexBytes / sizeof(ModelVertex);
        else if (dev_->bufferInfo(m.vb, info) && info.logicalBytes > base) count = (info.logicalBytes - base) / sizeof(ModelVertex);
        else for (const auto& mesh : m.meshes)
            for (const auto& p : mesh.primitives) count = std::max<uint64_t>(count, uint64_t(p.firstVertex) + p.vertexCount);
        const uint32_t n = uint32_t(std::min<uint64_t>(count, 0xFFFFFFFFull));
        vertexCounts.emplace(&m, n);
        return n;
    };
    for (const ModelItem& it : modelItems_) {
        if (!it.model || !it.prim || !it.mat || !it.indexCount) continue;
        // Shadow-only batch and colour parts replaced by a palette batch are not separate surfaces.
        if (it.shadowRole == 2 || it.materialRole == 1) continue;
        RtSourceItem s;
        s.owner = it.model;
        s.ownerRevision = it.model->geometryRevision;
        s.objectId = it.motionPersistentId ? (it.motionPersistentId << 16) ^ uint64_t(uint32_t(it.motionNodeIndex)) : 0;
        s.primitive = uint64_t(reinterpret_cast<uintptr_t>(it.prim)) ^ (uint64_t(it.firstIndex) << 40);
        s.materialIndex = it.materialIndex;
        s.paletteBatch = it.materialRole == 2;
        s.deformable = !it.rigid || it.joints >= 0 || it.morph >= 0 || it.baked || it.vertexOverride.valid() ||
                       it.displacedVertexSource;
        auto& g = s.geometry;
        g.vertexBuffer = it.model->vb;
        g.vertexStride = uint32_t(sizeof(ModelVertex));
        g.vertexOffset = uint64_t(it.model->gpuBaseVertex) * sizeof(ModelVertex);
        g.vertexCount = modelVertices(*it.model);
        g.indexBuffer = it.model->ib;
        g.indexType = gfx::IndexType::UInt32;
        g.indexOffset = uint64_t(it.firstIndex + it.model->gpuFirstIndex) * sizeof(uint32_t);
        g.indexCount = it.indexCount - it.indexCount % 3;
        const bool alphaTested = it.mat->alpha == AlphaMode::Mask;
        const bool transparent = alphaBlended(it.mat->alpha) || it.mat->transparent || (it.flags & kDrawTransparent) ||
                                 it.tint.w < 0.99f;
        g.opaque = !alphaTested;
        s.mask = uint8_t((transparent ? gfx::kAccelMaskTransparent : alphaTested ? gfx::kAccelMaskAlphaTested
                                                                                  : gfx::kAccelMaskOpaque));
        s.doubleSided = it.mat->doubleSided;
        std::memcpy(s.world, it.world.m, sizeof s.world);
        scene.add(s);
    }
    // Renderer3D meshes (MeshBuilder geometry: 28-byte MeshVertex, UInt32 indices). NEREID water
    // surfaces are animated in the vertex shader and are not traced in stage 1.
    for (const DrawItem& it : items_) {
        if (!it.mesh || !it.mesh->indexCount || (it.flags & kDrawWaterSurface)) continue;
        gfx::BufferInfo info;
        if (!dev_->bufferInfo(it.mesh->vb, info) || info.logicalBytes < sizeof(MeshVertex)) continue;
        RtSourceItem s;
        s.owner = it.mesh;
        s.primitive = (uint64_t(it.mesh->vb.id) << 32) | it.mesh->ib.id;
        s.ownerRevision = it.mesh->indexCount;
        auto& g = s.geometry;
        g.vertexBuffer = it.mesh->vb;
        g.vertexStride = uint32_t(sizeof(MeshVertex));
        g.vertexCount = uint32_t(info.logicalBytes / sizeof(MeshVertex));
        g.indexBuffer = it.mesh->ib;
        g.indexType = gfx::IndexType::UInt32;
        g.indexCount = it.mesh->indexCount - it.mesh->indexCount % 3;
        s.mask = it.color.w < 0.99f ? uint8_t(gfx::kAccelMaskTransparent) : uint8_t(gfx::kAccelMaskOpaque);
        std::memcpy(s.world, it.model.m, sizeof s.world);
        scene.add(s);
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

} // namespace aiverse::render

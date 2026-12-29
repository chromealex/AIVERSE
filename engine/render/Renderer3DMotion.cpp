#include "Renderer3D.h"
#include "SunShadowReceiverFeedback.h"
#include "VirtualShadowLocalFeedback.h"
#include "shaders/generated/object_motion.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>
#include <set>
#include <tuple>
#include <utility>
#include <vector>

namespace nemi::render {

Renderer3D::MotionRetirementStats ObjectMotionPass::retirementStats(const Renderer3D& r) const {
    MotionRetirementStats stats;
    stats.liveViews = objectMotionViews_.size();
    stats.fencedTextures = motionRetired_.pendingCount();
    stats.unfencedTextures = motionUnfenced_.size();
    stats.lastGpuCompletedFence = r.dev_ ? r.dev_->gpuCompletedFence() : 0;
    auto bytesOf = [&r](gfx::TextureHandle handle) -> uint64_t {
        if (!r.dev_ || !handle.valid()) return 0;
        gfx::TextureInfo t{};
        if (!r.dev_->textureInfo(handle,t) || t.width <= 0 || t.height <= 0)
            return 0;
        const uint64_t bpp =
            t.format == gfx::PixelFormat::RGBA16F ? 8 :
            t.format == gfx::PixelFormat::RGBA32F ? 16 :
            t.format == gfx::PixelFormat::R8 ? 1 : 4;
        return uint64_t(t.width) * uint64_t(t.height) * bpp;
    };
    for (const auto& p : motionRetired_.pending())
        stats.knownPendingBytes += bytesOf(p.handle);
    for (const auto& h : motionUnfenced_)
        stats.knownPendingBytes += bytesOf(h);
    return stats; // lower bound when RHI cannot describe an allocation
}

void ObjectMotionPass::queueTexture(Renderer3D& r,
    gfx::TextureHandle& texture, uint64_t lastSubmittedFence) {
    if (!texture.valid()) return;
    // Prefer a token from the live backend's own CURRENT GPU submission.
    // This frame's fence covers all previous submissions on its graphics
    // queue, including work referencing the stale texture.
    const uint64_t currentGpuFence = r.dev_ ? r.dev_->gpuSubmissionFence() : 0;
    if (currentGpuFence) lastSubmittedFence = currentGpuFence;
    if (lastSubmittedFence)
        motionRetired_.retire(texture,lastSubmittedFence);
    else
        motionUnfenced_.push_back(texture); // not safe to release yet
    texture = {};
}

void ObjectMotionPass::retireView(Renderer3D& r,
    uint64_t viewId, uint64_t lastSubmittedFence) {
    auto it = objectMotionViews_.find(viewId);
    if (it == objectMotionViews_.end()) return;
    // The caller must provide a backend-submitted fence token that covers
    // ALL work referencing this view. A zero token quarantines until GPU idle.
    queueTexture(r, it->second.target,lastSubmittedFence);
    queueTexture(r, it->second.depth,lastSubmittedFence);
    queueTexture(r, it->second.reactive,lastSubmittedFence);
    objectMotionViews_.erase(it);
    if (objectMotionStats_.viewId == viewId) objectMotionStats_ = {};
}

size_t ObjectMotionPass::retireUnregisteredViews(Renderer3D& r,
    const std::vector<uint64_t>& liveViewIds) {
    // Explicit per-host roster; do not infer view liveness from dimensions
    // or a CPU frame timestamp. Copy IDs before erasing map entries.
    const std::set<uint64_t> live(liveViewIds.begin(), liveViewIds.end());
    std::vector<uint64_t> orphanIds;
    orphanIds.reserve(objectMotionViews_.size());
    for (const auto& [id, history] : objectMotionViews_) {
        (void)history;
        if (!live.contains(id)) orphanIds.push_back(id);
    }
    const uint64_t submission = r.dev_ ? r.dev_->gpuSubmissionFence() : 0;
    for (const uint64_t id : orphanIds)
        retireView(r, id, submission);
    return orphanIds.size();
}

size_t ObjectMotionPass::collectCompleted(Renderer3D& r,
    uint64_t completedGpuFence) {
    if (!r.dev_ || !completedGpuFence) return 0;
    // completedGpuFence MUST come from an actual signaled backend fence.
    return motionRetired_.collect(completedGpuFence,
        [&r](gfx::TextureHandle h) { r.dev_->destroyTexture(h); });
}

size_t ObjectMotionPass::drainAfterGpuIdle(Renderer3D& r) {
    if (!r.dev_) return 0;
    size_t removed = motionRetired_.drainAfterGpuIdle(
        [&r](gfx::TextureHandle h) { r.dev_->destroyTexture(h); });
    for (auto h : motionUnfenced_)
        if (h.valid()) { r.dev_->destroyTexture(h); ++removed; }
    motionUnfenced_.clear();
    return removed;
}

void ObjectMotionPass::resetHistory(uint64_t viewId) {
    auto it = objectMotionViews_.find(viewId);
    if (it == objectMotionViews_.end()) return;
    it->second.previous.clear();
    it->second.previousDeformed.clear();
    it->second.valid = false;
}
void ObjectMotionPass::resetAllHistory() {
    for (auto& [id, view] : objectMotionViews_) {
        view.previous.clear();
        view.previousDeformed.clear();
        view.valid = false;
    }
}

void ObjectMotionPass::releaseViewAfterGpuIdle(Renderer3D& r, uint64_t viewId) {
    // The caller must have waited for all submissions referencing the view.
    // We cannot infer this from CPU frameSerial() or viewport close events.
    auto it = objectMotionViews_.find(viewId);
    if (it == objectMotionViews_.end()) return;
    if (r.dev_) {
        if (it->second.target.valid()) r.dev_->destroyTexture(it->second.target);
        if (it->second.depth.valid()) r.dev_->destroyTexture(it->second.depth);
        if (it->second.reactive.valid()) r.dev_->destroyTexture(it->second.reactive);
    }
    objectMotionViews_.erase(it);
    if (objectMotionStats_.viewId == viewId) objectMotionStats_ = {};
}

void ObjectMotionPass::renderVectors(Renderer3D& r, PostProcess& post) {
    objectMotionStats_ = {};
    if (!post.wantsObjectMotionVectors() || !r.dev_) {
        objectMotionStats_.reactiveCallbacksDropped =
            static_cast<uint32_t>(motionReactiveDraws_.size());
        return;
    }
    uint64_t viewId = 0;
    mat4 previousCamera;
    const bool previousCameraValid =
        post.objectMotionContext(viewId, previousCamera);
    auto& history = objectMotionViews_[viewId];
    objectMotionStats_.viewId = viewId;
    const uint64_t epoch = post.objectMotionEpoch(viewId);
    if (history.epoch != epoch) {
        history.previous.clear();
        history.previousDeformed.clear();
        history.valid = false;
        history.epoch = epoch;
    }

    // Collect current rigid-node transforms once, before any optional GPU pass.
    // Stable (entity,node) pairs are the identity: repeated primitives and
    // instancing batches cannot accidentally advance history multiple times.
    using Key = std::pair<uint64_t, int>;
    decltype(history.previous) current;
    auto eligible = [](const Renderer3D::ModelItem& it) {
        return it.motionPersistentId != 0 && it.motionNodeIndex >= 0 &&
            it.rigid && it.inView && it.tint.w >= 0.99f &&
            it.dissolve <= 0.0f && it.joints < 0 && !it.baked &&
            it.morph < 0 && (!it.prim || it.prim->morphTargets == 0 ||
            !it.model || !it.model->morphTex.valid()) &&
            it.materialRole != 1 && it.shadowRole != 2 &&
            it.lodThreshold >= 1.0f && !it.lodInvert &&
            it.mat && (it.mat->alpha == AlphaMode::Opaque ||
             it.mat->alpha == AlphaMode::Mask) && !it.mat->shaderGraph &&
            it.mat->team == TeamMode::None && !it.mat->transparent && !(it.flags & kDrawTransparent) &&
            it.model && !it.model->geometry && it.model->vb.valid() &&
            it.model->ib.valid() && it.indexCount > 0;
    };
    for (const auto& it : r.modelItems_)
        if (eligible(it))
            current.insert(Key{it.motionPersistentId,it.motionNodeIndex},
                                MotionRigidPose{it.model,it.world});

    using DeformKey = std::tuple<uint64_t,int,size_t>;
    decltype(history.previousDeformed) currentDeformed;
    auto deformEligible = [&](const Renderer3D::ModelItem& it) {
        if (!it.motionPersistentId || it.motionNodeIndex < 0 ||
            !it.inView || !it.model || !it.prim || !it.mat ||
            !it.model->vb.valid() || !it.model->ib.valid() ||
            it.model->geometry || it.indexCount == 0 ||
            it.mat->shaderGraph)
            return false;
        const bool hasMorph = it.prim->morphTargets > 0 &&
                              it.model->morphTex.valid();
        const bool hasSkin = it.joints >= 0;
        // Mixed baked-clip + morph uses the dedicated Stage 29 shader:
        // morph deltas are applied before texture-atlas skinning.
        const bool bakedEligible = it.baked && it.model->baked.tex.valid() &&
            it.prim->jointPalette.size() <= 80 &&
            (!hasMorph || it.prim->morphTargets <= kMaxMorphTargets);
        return (hasSkin || hasMorph || bakedEligible) &&
            !(it.baked && !bakedEligible) && it.tint.w >= 0.99f &&
            it.dissolve <= 0.0f && it.materialRole != 1 &&
            it.shadowRole != 2 && it.lodThreshold >= 1.0f &&
            !it.lodInvert && it.mat->alpha == AlphaMode::Opaque &&
            !it.mat->transparent && !(it.flags & kDrawTransparent);
    };
    for (const auto& it : r.modelItems_) {
        if (!deformEligible(it)) continue;
        MotionDeformPose pose;
        pose.world = it.world;
        pose.sourceModel = it.model;
        pose.hasSkin = it.joints >= 0;
        pose.baked = it.baked;
        pose.animation = it.anim;
        if (pose.hasSkin &&
            size_t(it.joints) + pose.joints.size() <= r.jointData_.size())
            std::memcpy(pose.joints.data(), r.jointData_.data() + it.joints,
                        pose.joints.size()*sizeof(float));
        else if (pose.hasSkin) continue;
        if (it.morph >= 0 &&
            size_t(it.morph) + pose.weights.size() <= r.morphData_.size())
            std::memcpy(pose.weights.data(),r.morphData_.data()+it.morph,
                        pose.weights.size()*sizeof(float));
        currentDeformed.replace({it.motionPersistentId,it.motionNodeIndex,
                                 it.geometryPrimitive}, std::move(pose));
    }

    // Velocity requires a previously admitted camera and transform epoch;
    // current-frame reactive coverage does not. Never submit a fake zero
    // velocity buffer on an initial frame/cut/resize.
    const int w = std::max(r.sceneW_,1), h = std::max(r.sceneH_,1);
    const bool resize = (history.width != 0 && history.height != 0) &&
                        (history.width != w || history.height != h);
    const bool velocityHistoryReady =
        previousCameraValid && history.valid && !resize;
    objectMotionStats_.velocitySeedOnly = !velocityHistoryReady;
    if (resize) {
        queueTexture(r, history.target,motionLastSubmittedFence_);
        queueTexture(r, history.depth,motionLastSubmittedFence_);
        queueTexture(r, history.reactive,motionLastSubmittedFence_);
    }
    history.width = w; history.height = h;
    history.valid = true;
    const auto sceneDepth = post.objectMotionSceneDepth();
    if (!sceneDepth.valid()) {
        objectMotionStats_.reactiveCallbacksDropped =
            static_cast<uint32_t>(motionReactiveDraws_.size());
        history.previous = std::move(current);
        history.previousDeformed = std::move(currentDeformed);
        return; // neither velocity nor the reactive mask can sample depth
    }

    // Only the velocity producer needs signed RGBA16F and previous poses.
    // The RGBA8 reactive producer below remains available without either.
    if (velocityHistoryReady && r.dev_->supports(gfx::PixelFormat::RGBA16F)) {
    if (!history.target.valid()) {
        gfx::TextureDesc desc;
        desc.width = w; desc.height = h;
        desc.renderTarget = true;
        desc.format = gfx::PixelFormat::RGBA16F;
        desc.filter = gfx::Filter::Nearest;
        desc.label = "prisma rigid motion velocity";
        history.target = r.dev_->createTexture(desc);
    }
    if (!history.depth.valid()) {
        gfx::TextureDesc desc;
        desc.width = w; desc.height = h;
        desc.renderTarget = true;
        desc.format = gfx::PixelFormat::Depth;
        desc.filter = gfx::Filter::Nearest;
        desc.label = "prisma rigid motion scratch depth";
        history.depth = r.dev_->createTexture(desc);
    }
    if (!objectMotionPipeline_.valid() && !objectMotionShader_.valid()) {
        gfx::ShaderDesc shader;
        shader.glslVertex = object_motion::rigid::kVertex;
        shader.glslFragment = object_motion::rigid::kFragment;
        shader.msl = object_motion::rigid::kMetal;
        shader.textureSlots = 1; shader.uniformSlots = 1;
        shader.label = "prisma rigid motion overlay";
        objectMotionShader_ = r.dev_->createShader(shader);
        if (objectMotionShader_.valid()) {
            gfx::PipelineDesc pipeline;
            pipeline.shader = objectMotionShader_;
            pipeline.attrs[0] = {0, gfx::VertexFormat::Float3, 0};
            pipeline.attrCount = 1;
            pipeline.stride = sizeof(ModelVertex);
            pipeline.indexType = gfx::IndexType::UInt32;
            pipeline.cull = gfx::CullMode::Back;
            pipeline.depthTest = false;
            pipeline.depthWrite = false;
            pipeline.colorFormat = gfx::PixelFormat::RGBA16F;
            pipeline.label = "prisma rigid motion overlay";
            objectMotionPipeline_ = r.dev_->createPipeline(pipeline);
        }
    }
    if (!objectMotionInstancedShader_.valid()) {
        gfx::ShaderDesc shader;
        shader.glslVertex = object_motion::group::kVertex;
        shader.glslFragment = object_motion::group::kFragment;
        shader.msl = object_motion::group::kMetal;
        shader.textureSlots = 1;
        shader.uniformSlots = 1;
        shader.label = "prisma batched rigid velocity";
        objectMotionInstancedShader_ = r.dev_->createShader(shader);
        if (objectMotionInstancedShader_.valid()) {
            gfx::PipelineDesc pipeline;
            pipeline.shader = objectMotionInstancedShader_;
            pipeline.attrs[0] = {0, gfx::VertexFormat::Float3, 0};
            pipeline.attrCount = 1;
            pipeline.stride = sizeof(ModelVertex);
            pipeline.indexType = gfx::IndexType::UInt32;
            pipeline.cull = gfx::CullMode::Back;
            pipeline.depthTest = false;
            pipeline.depthWrite = false;
            pipeline.colorFormat = gfx::PixelFormat::RGBA16F;
            pipeline.label = "prisma batched rigid velocity";
            objectMotionInstancedPipeline_ = r.dev_->createPipeline(pipeline);
        }
    }
    if (!objectMotionDeformedShader_.valid()) {
        gfx::ShaderDesc shader;
        shader.glslVertex = object_motion::posed::kVertex;
        shader.glslFragment = object_motion::posed::kFragment;
        shader.msl = object_motion::posed::kMetal;
        shader.textureSlots = 9; // original morph delta texture at slot 8
        shader.uniformSlots = 6; // U0 plus current/previous palette U3/U4 and morph U5
        shader.label = "prisma skinned morph velocity";
        objectMotionDeformedShader_ = r.dev_->createShader(shader);
        if (objectMotionDeformedShader_.valid()) {
            gfx::PipelineDesc pipeline;
            pipeline.shader = objectMotionDeformedShader_;
            pipeline.attrs[0] = {0, gfx::VertexFormat::Float3, 0};
            pipeline.attrs[1] = {5, gfx::VertexFormat::UByte4,
                                 uint32_t(offsetof(ModelVertex,joints))};
            pipeline.attrs[2] = {6, gfx::VertexFormat::UByte4N,
                                 uint32_t(offsetof(ModelVertex,weights))};
            pipeline.attrCount = 3;
            pipeline.stride = sizeof(ModelVertex);
            pipeline.indexType = gfx::IndexType::UInt32;
            pipeline.cull = gfx::CullMode::Back;
            pipeline.depthTest = false;
            pipeline.depthWrite = false;
            pipeline.colorFormat = gfx::PixelFormat::RGBA16F;
            pipeline.label = "prisma skinned morph velocity";
            objectMotionDeformedPipeline_ = r.dev_->createPipeline(pipeline);
        }
    }
    if (!objectMotionBakedShader_.valid()) {
        gfx::ShaderDesc shader;
        shader.glslVertex = object_motion::clip::kVertex;
        shader.glslFragment = object_motion::clip::kFragment;
        shader.msl = object_motion::clip::kMetal;
        shader.textureSlots = 9; // texture 0 scene depth, 7 baked atlas, 8 morph deltas
        shader.uniformSlots = 6; // U0, U3 palette, U4 animation, U5 prior/current morph
        shader.label = "prisma baked animation velocity";
        objectMotionBakedShader_ = r.dev_->createShader(shader);
        if (objectMotionBakedShader_.valid()) {
            gfx::PipelineDesc pipeline;
            pipeline.shader = objectMotionBakedShader_;
            pipeline.attrs[0] = {0, gfx::VertexFormat::Float3, 0};
            pipeline.attrs[1] = {5, gfx::VertexFormat::UByte4,
                                 uint32_t(offsetof(ModelVertex,joints))};
            pipeline.attrs[2] = {6, gfx::VertexFormat::UByte4N,
                                 uint32_t(offsetof(ModelVertex,weights))};
            pipeline.attrCount = 3;
            pipeline.stride = sizeof(ModelVertex);
            pipeline.indexType = gfx::IndexType::UInt32;
            pipeline.cull = gfx::CullMode::Back;
            pipeline.depthTest = false;
            pipeline.depthWrite = false;
            pipeline.colorFormat = gfx::PixelFormat::RGBA16F;
            pipeline.label = "prisma baked animation velocity";
            objectMotionBakedPipeline_ = r.dev_->createPipeline(pipeline);
        }
    }
    if (!objectMotionMaskedShader_.valid()) {
        gfx::ShaderDesc shader;
        shader.glslVertex = object_motion::masked::kVertex;
        shader.glslFragment = object_motion::masked::kFragment;
        shader.msl = object_motion::masked::kMetal;
        shader.textureSlots = 2; // sampled scene depth + alpha base texture
        shader.uniformSlots = 1;
        shader.label = "prisma alpha-cutout velocity";
        objectMotionMaskedShader_ = r.dev_->createShader(shader);
        if (objectMotionMaskedShader_.valid()) {
            gfx::PipelineDesc pipeline;
            pipeline.shader = objectMotionMaskedShader_;
            pipeline.attrs[0] = {0, gfx::VertexFormat::Float3, 0};
            pipeline.attrs[1] = {2, gfx::VertexFormat::Float2,
                                 uint32_t(offsetof(ModelVertex,uv))};
            pipeline.attrs[2] = {4, gfx::VertexFormat::UByte4N,
                                 uint32_t(offsetof(ModelVertex,color))};
            pipeline.attrCount = 3;
            pipeline.stride = sizeof(ModelVertex);
            pipeline.indexType = gfx::IndexType::UInt32;
            pipeline.cull = gfx::CullMode::Back;
            pipeline.depthTest = false;
            pipeline.depthWrite = false;
            pipeline.colorFormat = gfx::PixelFormat::RGBA16F;
            pipeline.label = "prisma alpha-cutout velocity";
            objectMotionMaskedPipeline_ = r.dev_->createPipeline(pipeline);
        }
    }
    if (history.target.valid() && history.depth.valid()) {
        struct MotionU {
            float current[16], previous[16], params[4];
        };
        // object_motion.fdg: below 0 where the first row of a picture is the upper one.
        const float rows = r.dev_->info().renderTargetFlipY ? -float(h) : float(h);
        // The reactive pass is independent from object-velocity shaders:
        // transparent water/particles providers must still run if a rigid
        // motion pipeline is unavailable on a particular backend.
        if (objectMotionPipeline_.valid()) {
        gfx::PassDesc pass;
        pass.colorTarget = history.target;
        pass.depthTarget = history.depth; // NEVER sample and attach scene depth
        pass.clearColor[0] = pass.clearColor[1] = 0.0f;
        pass.clearColor[2] = pass.clearColor[3] = 0.0f; // B=0: no object
        pass.clearColorEnabled = true;
        pass.clearDepthEnabled = true;
        r.dev_->beginPass(pass);
        r.dev_->setViewport({0,0,w,h});
        r.dev_->setPipeline(objectMotionPipeline_);
        r.dev_->setTexture(0, sceneDepth);
        // Geometry-equivalent rigid draws can share one instanced velocity
        // submission even when their ordinary material states differ.
        // The source Model pointer is part of the key: model buffer IDs,
        // index offsets and base vertex must be identical in one batch.
        using BatchKey = std::tuple<const Model*, uint32_t, uint32_t>;
        std::map<BatchKey, std::vector<const Renderer3D::ModelItem*>> batches;
        for (const auto& it : r.modelItems_) {
            if (!eligible(it) || it.mat->alpha == AlphaMode::Mask ||
                it.macroTemporalDepthEncoded) continue;
            batches[{it.model,it.firstIndex,it.indexCount}].push_back(&it);
        }
        struct BatchU {
            float current[16][16];
            float previous[16][16];
            float params[4];
        };
        static_assert(sizeof(BatchU) <= 4096);
        const auto lastModel = [&](const Renderer3D::ModelItem& it) {
            const Key key{it.motionPersistentId,it.motionNodeIndex};
            const auto previous = history.previous.find(key);
            return !previous ||
                   previous->sourceModel != it.model
                ? it.world : previous->world;
        };
        for (const auto& [key, items] : batches) {
            for (size_t first = 0; first < items.size();) {
                const size_t n = objectMotionInstancedPipeline_.valid()
                    ? std::min<size_t>(16,items.size()-first) : 1;
                const Renderer3D::ModelItem& sample = *items[first];
                if (n > 1) {
                    BatchU uniforms{};
                    uniforms.params[0] = float(w);
                    uniforms.params[1] = rows;
                    for (size_t i=0; i<n; ++i) {
                        const Renderer3D::ModelItem& it = *items[first+i];
                        const mat4 currentMvp = r.viewProj_ * it.world;
                        const mat4 previousMvp = previousCamera * lastModel(it);
                        std::memcpy(uniforms.current[i], currentMvp.m, sizeof currentMvp.m);
                        std::memcpy(uniforms.previous[i], previousMvp.m, sizeof previousMvp.m);
                    }
                    r.dev_->setPipeline(objectMotionInstancedPipeline_);
                    r.dev_->setUniforms(0,&uniforms,sizeof uniforms);
                } else {
                    const mat4 currentMvp = r.viewProj_ * sample.world;
                    const mat4 previousMvp = previousCamera * lastModel(sample);
                    MotionU uniforms{};
                    std::memcpy(uniforms.current,currentMvp.m,sizeof uniforms.current);
                    std::memcpy(uniforms.previous,previousMvp.m,sizeof uniforms.previous);
                    uniforms.params[0] = float(w);
                    uniforms.params[1] = rows;
                    r.dev_->setPipeline(objectMotionPipeline_);
                    r.dev_->setUniforms(0,&uniforms,sizeof uniforms);
                }
                r.dev_->setVertexBuffer(sample.model->vb);
                r.dev_->setIndexBuffer(sample.model->ib);
                r.dev_->drawIndexed(sample.indexCount,
                    sample.firstIndex + sample.model->gpuFirstIndex,
                    int32_t(sample.model->gpuBaseVertex),
                    static_cast<uint32_t>(n));
                objectMotionStats_.rigidDraws++;
                objectMotionStats_.rigidInstances += static_cast<uint32_t>(n);
                first += n;
            }
        }
        // Alpha-mask replay must happen after rigid batches, before the
        // deformable pass, so cut-out fragments never mark empty pixels
        // with a bogus object velocity.
        if (objectMotionMaskedPipeline_.valid()) {
            struct MaskU {
                float current[16], previous[16], params[4];
                float uvTransform0[4], uvTransform1[4];
            };
            r.dev_->setPipeline(objectMotionMaskedPipeline_);
            for (const auto& it : r.modelItems_) {
                if (!eligible(it) || it.mat->alpha != AlphaMode::Mask ||
                    it.macroTemporalDepthEncoded)
                    continue;
                const Key key{it.motionPersistentId,it.motionNodeIndex};
                const auto previous = history.previous.find(key);
                if (!previous ||
                    previous->sourceModel != it.model) continue;
                const mat4 currentMvp = r.viewProj_ * it.world;
                const mat4 previousMvp = previousCamera * previous->world;
                MaskU u{};
                std::memcpy(u.current,currentMvp.m,sizeof u.current);
                std::memcpy(u.previous,previousMvp.m,sizeof u.previous);
                u.params[0]=float(w); u.params[1]=rows;
                u.uvTransform0[0]=it.mat->uvOffset.x;
                u.uvTransform0[1]=it.mat->uvOffset.y;
                u.uvTransform0[2]=it.mat->uvScale.x;
                u.uvTransform0[3]=it.mat->uvScale.y;
                u.uvTransform1[0]=it.mat->uvRotation;
                u.uvTransform1[1]=it.mat->alphaCutoff;
                u.uvTransform1[2]=it.mat->baseColor.w;
                u.uvTransform1[3]=it.mat->vertexColors ? 1.0f : 0.0f;
                r.dev_->setUniforms(0,&u,sizeof u);
                gfx::TextureHandle base=r.white_;
                if (it.mat->baseTex >= 0 &&
                    size_t(it.mat->baseTex) < it.model->images.size()) {
                    auto tex=resolvedMaterialTexture(*it.model,*it.mat,&Material::baseTex);
                    if (tex.valid()) base=tex;
                }
                r.dev_->setTexture(1,base);
                r.dev_->setVertexBuffer(it.model->vb);
                r.dev_->setIndexBuffer(it.model->ib);
                r.dev_->drawIndexed(it.indexCount,
                    it.firstIndex + it.model->gpuFirstIndex,
                    int32_t(it.model->gpuBaseVertex));
                objectMotionStats_.cutoutDraws++;
            }
        }
        // Re-evaluate vertex deformation for BOTH poses. Current and prior
        // palette buffers are independent U3/U4 blocks (each <= 4KB).
        // Morph deltas are read from the same immutable model texture, with
        // current and previous weights in U5. No CPU mesh readback.
        if (objectMotionDeformedPipeline_.valid()) {
            struct MorphU {
                float currentW[8] = {};
                float previousW[8] = {};
                float info[4] = {};
                float info2[4] = {};
            };
            static_assert(sizeof(MorphU) <= 4096);
            r.dev_->setPipeline(objectMotionDeformedPipeline_);
            for (const auto& it : r.modelItems_) {
                if (!deformEligible(it)) continue;
                const DeformKey key{it.motionPersistentId,it.motionNodeIndex,
                                    it.geometryPrimitive};
                const auto prior = history.previousDeformed.find(key);
                const auto now = currentDeformed.find(key);
                if (!prior ||
                    !now ||
                    prior->hasSkin != now->hasSkin ||
                    prior->baked != now->baked ||
                    prior->sourceModel != now->sourceModel ||
                    it.baked) { ++objectMotionStats_.rejected; continue; }
                const auto& cur = *now;
                const auto& prev = *prior;
                const mat4 currentMvp = r.viewProj_ * cur.world;
                const mat4 previousMvp = previousCamera * prev.world;
                MotionU u{};
                std::memcpy(u.current,currentMvp.m,sizeof u.current);
                std::memcpy(u.previous,previousMvp.m,sizeof u.previous);
                u.params[0] = float(w);
                u.params[1] = rows;
                u.params[2] = cur.hasSkin ? 1.0f : 0.0f;
                const bool morph = it.prim->morphTargets > 0 &&
                                   it.model->morphTex.valid();
                u.params[3] = morph ? 1.0f : 0.0f;
                MorphU mo{};
                std::memcpy(mo.currentW,cur.weights.data(),sizeof mo.currentW);
                std::memcpy(mo.previousW,prev.weights.data(),sizeof mo.previousW);
                if (morph) {
                    mo.info[0] = float(it.prim->morphTexel);
                    mo.info[1] = float(it.prim->firstVertex);
                    mo.info[2] = float(it.prim->vertexCount);
                    mo.info[3] = float(it.prim->morphTargets);
                    mo.info2[0] = float(it.model->morphTexWidth);
                }
                r.dev_->setUniforms(0,&u,sizeof u);
                r.dev_->setUniforms(3,cur.joints.data(),
                                  cur.joints.size()*sizeof(float));
                r.dev_->setUniforms(4,prev.joints.data(),
                                  prev.joints.size()*sizeof(float));
                r.dev_->setUniforms(5,&mo,sizeof mo);
                if (morph) r.dev_->setTexture(8,it.model->morphTex);
                r.dev_->setVertexBuffer(it.model->vb);
                r.dev_->setIndexBuffer(it.model->ib);
                r.dev_->drawIndexed(it.indexCount,
                    it.firstIndex + it.model->gpuFirstIndex,
                    int32_t(it.model->gpuBaseVertex));
                objectMotionStats_.skinnedDraws++;
            }
        }
        // Texture-baked animation: rows A/B and blend are independently
        // sampled for current and previous pose. Keep this separate from
        // CPU-palette skinning; no animation state is written back to ECS.
        if (objectMotionBakedPipeline_.valid()) {
            struct BakedMotionU {
                float current[16], previous[16], params[4];
            };
            struct BakedAnimU {
                float current[4], previous[4];
            };
            struct BakedMorphU {
                float current[8] = {};
                float previous[8] = {};
                float info[4] = {};
                float info2[4] = {};
            };
            static_assert(sizeof(BakedMorphU) <= 4096);
            r.dev_->setPipeline(objectMotionBakedPipeline_);
            for (const auto& it : r.modelItems_) {
                if (!it.baked || !deformEligible(it)) continue;
                const DeformKey key{it.motionPersistentId,it.motionNodeIndex,
                                     it.geometryPrimitive};
                const auto before = history.previousDeformed.find(key);
                const auto now = currentDeformed.find(key);
                if (!before ||
                    !now ||
                    before->sourceModel != now->sourceModel ||
                    !before->baked) continue;
                const mat4 currentMvp = r.viewProj_ * now->world;
                const mat4 previousMvp = previousCamera * before->world;
                BakedMotionU u{};
                std::memcpy(u.current,currentMvp.m,sizeof u.current);
                std::memcpy(u.previous,previousMvp.m,sizeof u.previous);
                u.params[0] = float(w); u.params[1] = rows;
                const bool hasMorph = it.prim->morphTargets > 0 &&
                                      it.model->morphTex.valid();
                u.params[2] = hasMorph ? 1.0f : 0.0f;
                float palette[80] = {};
                for (size_t i=0;i<it.prim->jointPalette.size() && i<80;++i)
                    palette[i] = float(it.prim->jointPalette[i]);
                BakedAnimU anim{};
                const auto& a = now->animation, b = before->animation;
                anim.current[0]=a.x; anim.current[1]=a.y;
                anim.current[2]=a.z; anim.current[3]=a.w;
                anim.previous[0]=b.x; anim.previous[1]=b.y;
                anim.previous[2]=b.z; anim.previous[3]=b.w;
                BakedMorphU morph{};
                if (hasMorph) {
                    std::memcpy(morph.current,now->weights.data(),
                                sizeof morph.current);
                    std::memcpy(morph.previous,before->weights.data(),
                                sizeof morph.previous);
                    morph.info[0] = float(it.prim->morphTexel);
                    morph.info[1] = float(it.prim->firstVertex);
                    morph.info[2] = float(it.prim->vertexCount);
                    morph.info[3] = float(it.prim->morphTargets);
                    morph.info2[0] = float(it.model->morphTexWidth);
                }
                r.dev_->setUniforms(0,&u,sizeof u);
                r.dev_->setUniforms(3,palette,sizeof palette);
                r.dev_->setUniforms(4,&anim,sizeof anim);
                r.dev_->setUniforms(5,&morph,sizeof morph);
                r.dev_->setTexture(7,it.model->baked.tex);
                r.dev_->setTexture(8,hasMorph ? it.model->morphTex : r.white_);
                r.dev_->setVertexBuffer(it.model->vb);
                r.dev_->setIndexBuffer(it.model->ib);
                r.dev_->drawIndexed(it.indexCount,
                    it.firstIndex + it.model->gpuFirstIndex,
                    int32_t(it.model->gpuBaseVertex));
                objectMotionStats_.bakedDraws++;
            }
        }
        r.dev_->endPass();
        objectMotionStats_.submitted = true;
        post.acceptObjectMotionVectors(MotionTextureInput::declared(
            history.target,w,h,gfx::PixelFormat::RGBA16F));
        } // optional object-velocity rendering

    } // existing velocity target/depth gate
    } // previous camera velocity eligibility
    // ALWAYS produce current-frame coverage after the velocity phase,
    // including its history-seeding and RGBA16F-unavailable cases.
    renderReactiveMask(r, post,history,sceneDepth,w,h);
    history.previous = std::move(current);
    history.previousDeformed = std::move(currentDeformed);
}

void Renderer3D::resolvePrisma() {
    closeSunVsmColour();
    if(dev_)checkGpuDevice(*dev_);
    if (!post_) {
#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
        markupReactiveRequest_={};
#endif
        sceneDepthConsumer_={};resolvedDepthSource_={};
        virtualShadows_.sunVsmSecondaryFeedback_.reset();virtualShadows_.sunVsmSecondaryFeedbackPrepared_=false;
        motion_.objectMotionStats_ = {};
        motion_.objectMotionStats_.reactiveCallbacksDropped =
            static_cast<uint32_t>(motion_.motionReactiveDraws_.size());
        motion_.motionReactiveDraws_.clear();
        customDraws_.displayDraws_.clear();
        closeSections();
        customDraws_.staticSurfaceFrame_.clear();customDraws_.staticSurfacePost_=nullptr;
        customDraws_.checkedReceiverFrame_.clear();customDraws_.checkedReceiverPost_=nullptr;cancelCheckedModelMacroReceivers();
        return;
    }
    PostProcess* post = post_;
    section("post.motion");
    auto displayDraws=std::move(customDraws_.displayDraws_);customDraws_.displayDraws_.clear();
    const auto displayDepth=resolvedDepthSource_;
    post_ = nullptr;
    dev_->endPass();
    if(virtualShadows_.sunVsmFeedbackPrepared_&&virtualShadows_.sunVsmReceiverFeedback_&&resolvedDepthSource_.valid()){
        section("shadow.vsmReceiverFeedback");
        virtualShadows_.sunVsmReceiverFeedback_->capture(resolvedDepthSource_,viewProj_,camPos_);
        section("post.motion");
    }
    if(virtualShadows_.sunVsmSecondaryFeedbackPrepared_&&virtualShadows_.sunVsmSecondaryFeedback_&&resolvedDepthSource_.valid()&&
       virtualShadows_.sunVsmSecondaryFeedbackAudience_.layers==visibilityMask_){
        section("shadow.vsmSecondaryFeedback");
        virtualShadows_.sunVsmSecondaryFeedback_->capture(resolvedDepthSource_,viewProj_,camPos_);
        section("post.motion");
    }
    virtualShadows_.sunVsmSecondaryFeedback_.reset();virtualShadows_.sunVsmSecondaryFeedbackPrepared_=false;
    if(virtualShadows_.localVsmFeedbackPrepared_&&virtualShadows_.localVsmFeedback_&&resolvedDepthSource_.valid()){
        section("shadow.localVsmReceiverFeedback");
        virtualShadows_.localVsmFeedback_->capture(resolvedDepthSource_,viewProj_);
        section("post.motion");
    }
    virtualShadows_.localVsmFeedbackPrepared_=false;virtualShadows_.localVsmGroundPrepared_=false;virtualShadows_.localVsmFeedbackEpoch_=0;
    virtualShadows_.sunVsmFeedbackPrepared_=false;virtualShadows_.sunVsmFeedbackEpoch_=0;
    auto depthConsumer=std::move(sceneDepthConsumer_);
    sceneDepthConsumer_={};
    if(depthConsumer&&resolvedDepthSource_.valid())depthConsumer(*dev_,resolvedDepthSource_,viewProj_,camPos_);
    resolvedDepthSource_={};
    // The actual main callbacks have encoded by now. Always report an
    // empty set as well, so switching back to fallback invalidates history.
    post->acceptStaticSurfaceHistory(customDraws_.staticSurfaceFrame_.keys(),
        customDraws_.staticSurfaceFrame_.complete()&&(!customDraws_.staticSurfacePost_||customDraws_.staticSurfacePost_==post));
    customDraws_.staticSurfaceFrame_.clear();customDraws_.staticSurfacePost_=nullptr;
    const auto checkedPlan=customDraws_.checkedReceiverFrame_.plan();
    post->acceptCheckedSurfaceReceiverFrame(checkedPlan,
        !checkedPlan.valid()||(customDraws_.checkedReceiverFrame_.complete()&&customDraws_.checkedReceiverPost_==post&&macro_.checkedReceiversComplete(*this)));
    customDraws_.checkedReceiverFrame_.clear();customDraws_.checkedReceiverPost_=nullptr;cancelCheckedModelMacroReceivers();
    motion_.renderVectors(*this, *post);
#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
    markupReactiveRequest_={};
#endif
    PostFrame f{viewProj_, camPos_, lighting,
                sceneW_ > 0 ? sceneW_ : dev_->framebufferWidth(),
                sceneH_ > 0 ? sceneH_ : dev_->framebufferHeight(),
                sunShadow_.quality_ != ShadowQuality::Off ? sunShadow_.shadowMap_ : gfx::TextureHandle{},
                sunShadow_.lightViewProj_,
                cam_.ortho ? -200.0f : cam_.zNear,
                cam_.ortho ? 1000.0f : cam_.zFar, cam_.ortho};
    auto skyView=cam_.view();
    for(int row=0;row<3;++row)skyView.at(row,3)=0.f;
    f.relativeViewProj=cam_.proj(f.height>0?float(f.width)/float(f.height):1.f,
                                dev_->info().clipDepthZeroToOne)*skyView;
    f.hasRelativeViewProj=true;
    f.forwardModelReflections = sceneCapture_.ssrThisFrame_ && modelReflections() && hdrFrame_ && traceActive();
    f.macroTemporal=macro_.macroTemporalStamp_;
    f.macroRigidMotion=macro_.macroRigidMotion_;
    f.macroReceivers=macro_.macroReceiverFrame_;
    // Use the actually submitted logical tier, not authored cap or a
    // requested quality. This does not claim per-pixel GPU visibility.
    uint8_t focusTier=0;
    for(uint8_t tier=1;tier<=3;++tier)if(macro_.macroDetailDraws_[tier])focusTier=tier;
    if(focusTier&&!cam_.obliqueClip&&f.width>0&&f.height>0){
        const auto projection=cam_.proj(float(f.width)/float(f.height),dev_->info().clipDepthZeroToOne);
        const auto targetView=cam_.view()*float4{cam_.target.x,cam_.target.y,cam_.target.z,1.f};
        f.macroFocus={-targetView.z,std::abs(projection.at(1,1)),focusTier,cam_.ortho,true};
    }
    section("post");
    post->resolve(*dev_, postOut_, f);
    macro_.macroReceiverFrame_={};macro_.macroReceiverSources_.clear();
    section("display");
    gfx::TextureInfo outputInfo{};
    int outputW=f.width,outputH=f.height;
    if(postOut_.colorTarget.valid() && dev_->textureInfo(postOut_.colorTarget,outputInfo)) {
        outputW=outputInfo.width;outputH=outputInfo.height;
    } else if(!postOut_.colorTarget.valid()) {
        outputW=dev_->framebufferWidth();outputH=dev_->framebufferHeight();
    }
    for(auto& draw:displayDraws)draw(*dev_,displayDepth,outputW,outputH);
    motion_.motionReactiveDraws_.clear();
    customDraws_.displayDraws_.clear();
    hdrFrame_ = false;
    closeSections();
}

void ObjectMotionPass::shutdown(Renderer3D& r) {
    for (auto& [id, history] : objectMotionViews_) {
        if (history.target.valid()) r.dev_->destroyTexture(history.target);
        if (history.depth.valid()) r.dev_->destroyTexture(history.depth);
        if (history.reactive.valid()) r.dev_->destroyTexture(history.reactive);
    }
    objectMotionViews_.clear();
    // Renderer shutdown must occur at the existing host's confirmed
    // GPU-idle teardown point. Quarantined textures are not discarded.
    drainAfterGpuIdle(r);
    motionLastSubmittedFence_ = 0;
    if (objectMotionPipeline_.valid()) r.dev_->destroyPipeline(objectMotionPipeline_);
    if (objectMotionShader_.valid()) r.dev_->destroyShader(objectMotionShader_);
    if (objectMotionInstancedPipeline_.valid()) r.dev_->destroyPipeline(objectMotionInstancedPipeline_);
    if (objectMotionInstancedShader_.valid()) r.dev_->destroyShader(objectMotionInstancedShader_);
    if (objectMotionDeformedPipeline_.valid()) r.dev_->destroyPipeline(objectMotionDeformedPipeline_);
    if (objectMotionDeformedShader_.valid()) r.dev_->destroyShader(objectMotionDeformedShader_);
    if (objectMotionBakedPipeline_.valid()) r.dev_->destroyPipeline(objectMotionBakedPipeline_);
    if (objectMotionBakedShader_.valid()) r.dev_->destroyShader(objectMotionBakedShader_);
    if (objectMotionMaskedPipeline_.valid()) r.dev_->destroyPipeline(objectMotionMaskedPipeline_);
    if (objectMotionMaskedShader_.valid()) r.dev_->destroyShader(objectMotionMaskedShader_);
    if (objectMotionReactivePipeline_.valid()) r.dev_->destroyPipeline(objectMotionReactivePipeline_);
    if (objectMotionReactiveMeshPipeline_.valid()) r.dev_->destroyPipeline(objectMotionReactiveMeshPipeline_);
    if (objectMotionReactiveCutoutPipeline_.valid()) r.dev_->destroyPipeline(objectMotionReactiveCutoutPipeline_);
    if (objectMotionReactiveCutoutShader_.valid()) r.dev_->destroyShader(objectMotionReactiveCutoutShader_);
    if (objectMotionReactiveShader_.valid()) r.dev_->destroyShader(objectMotionReactiveShader_);
    objectMotionPipeline_ = {}; objectMotionShader_ = {};
    objectMotionInstancedPipeline_ = {}; objectMotionInstancedShader_ = {};
    objectMotionDeformedPipeline_ = {}; objectMotionDeformedShader_ = {};
    objectMotionBakedPipeline_ = {}; objectMotionBakedShader_ = {};
    objectMotionMaskedPipeline_ = {}; objectMotionMaskedShader_ = {};
    objectMotionReactivePipeline_ = {}; objectMotionReactiveShader_ = {};
    objectMotionReactiveCutoutPipeline_ = {}; objectMotionReactiveCutoutShader_ = {};
    objectMotionReactiveMeshPipeline_ = {};
    if (objectMotionReactiveSkinPipeline_.valid()) r.dev_->destroyPipeline(objectMotionReactiveSkinPipeline_);
    if (objectMotionReactiveSkinShader_.valid()) r.dev_->destroyShader(objectMotionReactiveSkinShader_);
    if (objectMotionReactiveBakedPipeline_.valid()) r.dev_->destroyPipeline(objectMotionReactiveBakedPipeline_);
    if (objectMotionReactiveBakedShader_.valid()) r.dev_->destroyShader(objectMotionReactiveBakedShader_);
    objectMotionReactiveSkinPipeline_ = {}; objectMotionReactiveSkinShader_ = {};
    objectMotionReactiveBakedPipeline_ = {}; objectMotionReactiveBakedShader_ = {};
}

} // namespace nemi::render

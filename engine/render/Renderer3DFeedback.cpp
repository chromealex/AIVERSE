#include "Renderer3D.h"

namespace aiverse::render {

bool VirtualTextureFeedback::collectMeshDraws(const Renderer3D& r, std::vector<gfx::VirtualTextureFeedbackDraw>& out, gfx::PipelineHandle pipeline, const Renderer3D::FeedbackMeshBinder& bind) const {
    // Mesh VT feedback is optional: model and procedural producers can
    // submit feedback even when no immediate-mesh pipeline is installed.
    if (!pipeline.valid() || !bind) return true;
    for (const auto& item : r.items_) {
        if (!item.mesh || !item.mesh->vb.valid() ||
            !item.mesh->ib.valid() || !item.mesh->indexCount ||
            item.color.w < 0.99f) continue;
        const Mesh* mesh = item.mesh;
        const mat4 transform = item.model;
        gfx::VirtualTextureFeedbackDraw draw;
        draw.pipeline = pipeline;
        draw.vertexBuffer = mesh->vb;
        draw.indexBuffer = mesh->ib;
        draw.count = mesh->indexCount;
        draw.prepare = [bind,mesh,transform](gfx::Device& dev) {
            return bind(dev,*mesh,transform);
        };
        out.push_back(std::move(draw));
    }
    return true;
}

void VirtualTextureFeedback::setModel(gfx::PipelineHandle pipeline, Renderer3D::FeedbackModelBinder binder) {
    feedbackModelPipeline_ = pipeline;
    feedbackModelBinder_ = std::move(binder);
}

void VirtualTextureFeedback::clearModel() {
    feedbackModelPipeline_ = {};
    feedbackModelBinder_ = {};
    clearMaskedModel();
    clearLodModel();
    clearMaskedLodModel();
    clearDeformedModel();
}

void VirtualTextureFeedback::setMaskedModel(gfx::PipelineHandle pipeline, Renderer3D::FeedbackModelBinder binder) {
    feedbackMaskedModelPipeline_ = pipeline;
    feedbackMaskedModelBinder_ = std::move(binder);
}

void VirtualTextureFeedback::clearMaskedModel() {
    feedbackMaskedModelPipeline_ = {};
    feedbackMaskedModelBinder_ = {};
}

Renderer3D::FeedbackPixelGrid VirtualTextureFeedback::pixelGrid(const Renderer3D& r, const gfx::VirtualTextureFeedbackPass& pass) const {
    const float sx = pass.width() > 0 && r.sceneW_ > 0 ?
        float(r.sceneW_) / float(pass.width()) : 1.0f;
    const float sy = pass.height() > 0 && r.sceneH_ > 0 ?
        float(r.sceneH_) / float(pass.height()) : 1.0f;
    return {sx, sy, 0.5f * (1.0f - sx), 0.5f * (1.0f - sy)};
}

void VirtualTextureFeedback::setLodModel(gfx::PipelineHandle pipeline, Renderer3D::FeedbackLodBinder binder) {
    feedbackLodModelPipeline_ = pipeline;
    feedbackLodModelBinder_ = std::move(binder);
}

void VirtualTextureFeedback::clearLodModel() {
    feedbackLodModelPipeline_ = {};
    feedbackLodModelBinder_ = {};
}

void VirtualTextureFeedback::setMaskedLodModel(gfx::PipelineHandle pipeline, Renderer3D::FeedbackLodBinder binder) {
    feedbackMaskedLodModelPipeline_ = pipeline;
    feedbackMaskedLodModelBinder_ = std::move(binder);
}

void VirtualTextureFeedback::clearMaskedLodModel() {
    feedbackMaskedLodModelPipeline_ = {};
    feedbackMaskedLodModelBinder_ = {};
}

void VirtualTextureFeedback::setDeformedModel(Renderer3D::FeedbackDeformedModelDraw draw) {
    feedbackDeformedModelDraw_ = std::move(draw);
}

void VirtualTextureFeedback::clearDeformedModel() {
    feedbackDeformedModelDraw_ = {};
}

bool VirtualTextureFeedback::render(Renderer3D& r, gfx::VirtualTextureFeedbackPass& pass, gfx::PipelineHandle meshPipeline, const Renderer3D::FeedbackMeshBinder& bind) {
    std::vector<gfx::VirtualTextureFeedbackDraw> meshes;
    if (!collectMeshDraws(r, meshes,meshPipeline,bind)) return false;
    const auto grid = pixelGrid(r, pass);
    return pass.renderAndCapture([&](gfx::Device& device) {
        for (const auto& draw : meshes) {
            device.setPipeline(draw.pipeline);
            device.setVertexBuffer(draw.vertexBuffer,draw.vertexOffset);
            device.setIndexBuffer(draw.indexBuffer,draw.indexOffset);
            if (draw.prepare && !draw.prepare(device)) return false;
            device.drawIndexed(draw.count,draw.first,draw.baseVertex,draw.instances);
        }
        if ((feedbackModelPipeline_.valid() && feedbackModelBinder_) ||
            (feedbackMaskedModelPipeline_.valid() && feedbackMaskedModelBinder_) ||
            (feedbackLodModelPipeline_.valid() && feedbackLodModelBinder_) ||
            (feedbackMaskedLodModelPipeline_.valid() && feedbackMaskedLodModelBinder_) ||
            feedbackDeformedModelDraw_) {
            for (const auto& item : r.modelItems_) {
                if (!item.inView || !item.model ||
                    !item.prim || !item.mat || !item.indexCount ||
                    !item.model->vb.valid() || !item.model->ib.valid() ||
                    item.tint.w < 0.99f || item.dissolve > 0.0f ||
                    alphaBlended(item.mat->alpha) ||
                    item.mat->transparent ||
                    item.materialRole == 1 || item.shadowRole == 2)
                    continue;
                if (!item.rigid || item.joints >= 0 ||
                    item.baked || item.morph >= 0) {
                    if (!feedbackDeformedModelDraw_) continue;
                    const FeedbackDeformedModel info{
                        *item.model,*item.prim,*item.mat,item.world,
                        item.joints,item.morph,item.baked,item.anim,
                        item.lodThreshold,item.lodInvert,
                        item.firstIndex,item.indexCount,
                        item.model->gpuFirstIndex,
                        int32_t(item.model->gpuBaseVertex),
                        grid,r.jointData_,r.morphData_};
                    if (!feedbackDeformedModelDraw_(device,info))
                        return false;
                    continue;
                }
                const bool masked = item.mat->alpha == AlphaMode::Mask;
                const bool fading = item.lodThreshold < 1.0f;
                const auto pipeline = masked && fading ?
                    feedbackMaskedLodModelPipeline_ :
                    fading ? feedbackLodModelPipeline_ :
                    masked ? feedbackMaskedModelPipeline_ : feedbackModelPipeline_;
                if (!pipeline.valid()) continue;
                device.setPipeline(pipeline);
                device.setVertexBuffer(item.model->vb);
                device.setIndexBuffer(item.model->ib);
                if (fading) {
                    const auto& lodBinder = masked ?
                        feedbackMaskedLodModelBinder_ : feedbackLodModelBinder_;
                    if (!lodBinder ||
                        !lodBinder(device,*item.model,
                            *item.prim,*item.mat,item.world,
                            item.lodThreshold,item.lodInvert,grid))
                        return false;
                } else {
                    const auto& binder = masked ? feedbackMaskedModelBinder_
                                                : feedbackModelBinder_;
                    if (!binder ||
                        !binder(device,*item.model,*item.prim,
                                *item.mat,item.world))
                        return false;
                }
                device.drawIndexed(item.indexCount,
                    item.firstIndex + item.model->gpuFirstIndex,
                    int32_t(item.model->gpuBaseVertex));
            }
        }
        for (const auto& custom : customFeedback_)
            if (!custom(device)) return false;
        return true;
    });
}

void VirtualTextureFeedback::set(gfx::VirtualTextureFeedbackPass* pass, gfx::PipelineHandle meshPipeline, Renderer3D::FeedbackMeshBinder binder) {
    feedbackPass_ = pass;
    feedbackMeshPipeline_ = meshPipeline;
    feedbackMeshBinder_ = std::move(binder);
}

} // namespace aiverse::render

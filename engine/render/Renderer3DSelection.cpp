// The renderer owns the targets and schedules this pass after scene geometry.
#include "Renderer3D.h"
#include "Renderer3DDrawUniforms.h"
#include "shaders/generated/selection_outline.h"
#include <cstring>

namespace nemi::render {
using renderer3d_detail::DrawUniforms;

void Renderer3D::drawSelectionMesh(const Mesh& mesh, const mat4& model,
                                   float4 tint, float4 selection) {
    // The plain Mesh tap lacks the mask/outline state; capture only the
    // complete specialized selection command, not a duplicate base mesh.
    const bool previous=suppressGeometryTap_;
    suppressGeometryTap_=true;
    try {drawMesh(mesh,model,tint);}catch(...){
        suppressGeometryTap_=previous;throw;
    }
    suppressGeometryTap_=previous;
    if (!items_.empty()) items_.back().selection = selection;
    if(geometryPacketTap_ && !suppressGeometryTap_) {
        CameraGeometryCommand packet;
        packet.kind=CameraGeometryCommand::Kind::Selection;
        packet.mesh=&mesh;packet.world=model;packet.tint=tint;
        packet.selection=selection;
        geometryPacketTap_(packet);
    }
}

bool SelectionOutlinePass::init(Renderer3D& r) {
    if (!r.dev_) return false;
    gfx::ShaderDesc shader;
    shader.glslVertex = selection_outline::kVertex;
    shader.glslFragment = selection_outline::kFragment;
    shader.msl = selection_outline::kMetal;
    shader.textureSlots = 1;
    shader.uniformSlots = 1;
    shader.label = "scene selection edge";
    sceneSelectionEdgeShader_ = r.dev_->createShader(shader);
    if (!sceneSelectionEdgeShader_.valid()) return false;
    gfx::PipelineDesc pd;
    pd.shader = sceneSelectionEdgeShader_;
    pd.attrs[0] = {0, gfx::VertexFormat::Float2, 0};
    pd.attrCount = 1;
    pd.stride = 2 * sizeof(float);
    pd.indexType = gfx::IndexType::None;
    pd.cull = gfx::CullMode::None;
    pd.blend = gfx::BlendMode::Alpha;
    pd.depthTest = false;
    pd.depthWrite = false;
    pd.colorFormat = gfx::PixelFormat::RGBA8;
    pd.label = "scene selection edge RGBA8";
    sceneSelectionEdgePipe8_ = r.dev_->createPipeline(pd);
    pd.colorFormat = gfx::PixelFormat::RGBA16F;
    pd.label = "scene selection edge HDR";
    sceneSelectionEdgePipeHdr_ = r.dev_->createPipeline(pd);
    // Mask primitives with their REAL geometry, but never modify the scene
    // depth. The same depth buffer is reused to hide occluded silhouettes.
    gfx::PipelineDesc primitiveMask;
    primitiveMask.shader = r.litShader_;
    primitiveMask.attrs[0] = {0, gfx::VertexFormat::Float3, 0};
    primitiveMask.attrs[1] = {1, gfx::VertexFormat::Float3, 12};
    primitiveMask.attrs[2] = {2, gfx::VertexFormat::UByte4N, 24};
    primitiveMask.attrCount = 3;
    primitiveMask.stride = sizeof(MeshVertex);
    primitiveMask.indexType = gfx::IndexType::UInt32;
    primitiveMask.depthTest = true;
    primitiveMask.depthWrite = false;
    primitiveMask.colorFormat = gfx::PixelFormat::RGBA8;
    primitiveMask.label = "selection primitive mask depth read-only";
    sceneSelectionPrimitiveMaskPipe_ = r.dev_->createPipeline(primitiveMask);
    const float triangle[6] = {-1, -1, 3, -1, -1, 3};
    gfx::BufferDesc bd;
    bd.data = triangle;
    bd.size = sizeof triangle;
    bd.label = "scene selection edge fullscreen triangle";
    sceneSelectionTriangle_ = r.dev_->createBuffer(bd);
    return sceneSelectionEdgePipe8_.valid() && sceneSelectionTriangle_.valid();
}

void SelectionOutlinePass::render(Renderer3D& r, const gfx::PassDesc& mainPass,
                                        int width, int height) {
    if (!r.dev_ || !mainPass.colorTarget.valid() || !mainPass.depthTarget.valid() ||
        !sceneSelectionTriangle_.valid() || width <= 0 || height <= 0)
        return;
    const gfx::PipelineHandle edgePipeline = r.hdrFrame_
        ? sceneSelectionEdgePipeHdr_ : sceneSelectionEdgePipe8_;
    if (!edgePipeline.valid()) return;
    bool any = false;
    for (const auto& item : r.modelItems_) if (item.outline.w > 0 && item.inView) {
        any = true;
        break;
    }
    if (!any) for (const auto& item : r.items_) if (item.selection.w > 0) {
        any = true;
        break;
    }
    if (!any) return;

    if(!sceneSelectionMask_.valid() ||
       sceneSelectionWidth_!=width || sceneSelectionHeight_!=height) {
        gfx::TextureDesc td;
        td.width=width;td.height=height;
        td.format=gfx::PixelFormat::RGBA8;
        td.renderTarget=true;
        td.filter=gfx::Filter::Nearest;
        td.label="Scene selected-object depth-tested mask";
        const auto replacement=r.dev_->createTexture(td);
        if(!replacement.valid())return; // keep old mask for its in-flight work
        r.retireRenderTargets(sceneSelectionMask_);
        sceneSelectionMask_=replacement;
        sceneSelectionWidth_=width;
        sceneSelectionHeight_=height;
    }
    if (!sceneSelectionMask_.valid()) return;

    // Renderer3D::render normally leaves the main pass open. Temporarily
    // suspend it, draw visible selected geometry using the same scene depth,
    // then resume the colour pass WITHOUT clearing its contents or depth.
    r.dev_->endPass();
    gfx::PassDesc mask;
    mask.colorTarget = sceneSelectionMask_;
    mask.depthTarget = mainPass.depthTarget;
    mask.clearColor[0] = mask.clearColor[1] = mask.clearColor[2] =
        mask.clearColor[3] = 0.0f;
    mask.clearDepthEnabled = false;
    r.dev_->beginPass(mask);
    r.dev_->setViewport({0, 0, width, height});

    // Existing model skin/morph/LOD pipelines draw a second pass with zero
    // normal displacement. Cull backfaces and do not write the scene depth.
    selectionMaskPass_ = true;
    r.uploadFrameUniforms(false);
    r.renderModels(3);
    selectionMaskPass_ = false;

    // Primitive previews use their original geometry, not bounding-box lines.
    bool bound = false;
    for (const auto& item : r.items_) {
        if (item.selection.w <= 0 || !item.mesh || !item.mesh->vb.valid())
            continue;
        if (!bound) {
            if (!sceneSelectionPrimitiveMaskPipe_.valid()) break;
            r.dev_->setPipeline(sceneSelectionPrimitiveMaskPipe_);
            r.uploadFrameUniforms(false);
            bound = true;
        }
        DrawUniforms u{};
        std::memcpy(u.model, item.model.m, sizeof u.model);
        u.color[0] = item.selection.x;
        u.color[1] = item.selection.y;
        u.color[2] = item.selection.z;
        u.color[3] = 1.0f;
        u.params[0] = 2.0f;  // existing solid unlit/diagnostic branch
        r.dev_->setUniforms(0, &u, sizeof u);
        r.dev_->setVertexBuffer(item.mesh->vb);
        r.dev_->setIndexBuffer(item.mesh->ib);
        r.dev_->drawIndexed(item.mesh->indexCount);
        ++r.drawCalls_;
    }
    r.dev_->endPass();

    gfx::PassDesc resume = mainPass;
    resume.clearColorEnabled = false;
    resume.clearDepthEnabled = false;
    r.dev_->beginPass(resume);
    r.dev_->setViewport({0, 0, width, height});

    r.dev_->setPipeline(edgePipeline);
    r.dev_->setVertexBuffer(sceneSelectionTriangle_);
    const float params[4] = {
        1.0f / float(width), 1.0f / float(height),
        r.dev_->info().renderTargetFlipY ? 1.0f : 0.0f, 0.0f
    };
    r.dev_->setUniforms(0, params, sizeof params);
    r.dev_->setTexture(0, sceneSelectionMask_);
    r.dev_->draw(3);
    ++r.drawCalls_;
}

void SelectionOutlinePass::shutdown(Renderer3D& r) {
    r.retireRenderTargets(sceneSelectionMask_);
    sceneSelectionMask_={};
    if (sceneSelectionTriangle_.valid()) r.dev_->destroyBuffer(sceneSelectionTriangle_);
    sceneSelectionTriangle_={};
    if (sceneSelectionPrimitiveMaskPipe_.valid())
        r.dev_->destroyPipeline(sceneSelectionPrimitiveMaskPipe_);
    sceneSelectionPrimitiveMaskPipe_={};
    for (auto p : {sceneSelectionEdgePipe8_, sceneSelectionEdgePipeHdr_})
        if (p.valid()) r.dev_->destroyPipeline(p);
    sceneSelectionEdgePipe8_=sceneSelectionEdgePipeHdr_={};
    if (sceneSelectionEdgeShader_.valid())
        r.dev_->destroyShader(sceneSelectionEdgeShader_);
    sceneSelectionEdgeShader_={};
}

} // namespace nemi::render

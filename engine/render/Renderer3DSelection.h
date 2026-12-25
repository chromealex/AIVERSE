// Editor selection outline: depth-tested mask of the selected geometry and its screen-space silhouette.
#pragma once
#include "../gfx/Gfx.h"

namespace aiverse::render {
class Renderer3D;

class SelectionOutlinePass {
public:
    bool init(Renderer3D& r);
    void render(Renderer3D& r, const gfx::PassDesc& scenePass, int width, int height);
    bool sceneSelectionOutline() const { return sceneSelectionOutline_; }
    bool selectionMaskPass() const { return selectionMaskPass_; }
    void shutdown(Renderer3D& r);

private:
    friend class Renderer3D;   // the frame schedule and the public API
    gfx::TextureHandle sceneSelectionMask_;
    gfx::ShaderHandle sceneSelectionEdgeShader_;
    gfx::PipelineHandle sceneSelectionEdgePipe8_, sceneSelectionEdgePipeHdr_;
    gfx::PipelineHandle sceneSelectionPrimitiveMaskPipe_; // scene-depth-tested, ZWrite off
    gfx::BufferHandle sceneSelectionTriangle_;
    int sceneSelectionWidth_ = 0, sceneSelectionHeight_ = 0;
    bool sceneSelectionOutline_ = false, selectionMaskPass_ = false;
};

} // namespace aiverse::render

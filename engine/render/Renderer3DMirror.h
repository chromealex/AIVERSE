// Planar mirrors of the forward renderer (PlanarMirror.h holds the GPU-free math): the scene list, the reflection
// targets and the two passes, scheduled by Renderer3D::render().
#pragma once
#include "PlanarMirror.h"
#include "../gfx/Gfx.h"
#include <vector>

namespace aiverse::render {
class Renderer3D;

class PlanarMirrorPass {
public:
    // planar mirrors (Renderer3DMirror.cpp): reflection pass before the main pass, surface after the opaque scene
    bool init(Renderer3D& r);
    void render(Renderer3D& r);
    void drawSurface(Renderer3D& r);
    void shutdown(Renderer3D& r);

private:
    friend class Renderer3D;   // the frame schedule and the public API
    // planar mirrors
    std::vector<PlanarMirror> planarMirrors_;
    PlanarMirrorStats mirrorStats_;
    gfx::TextureHandle mirrorColor_{}, mirrorDepth_{}, mirrorSky_{}, mirrorSkyDepth_{};   // sky: post chain sky over the reflection
    bool mirrorSkyDrawn_ = false;
    int mirrorSkyW_ = 0, mirrorSkyH_ = 0;
    int mirrorW_ = 0, mirrorH_ = 0;
    bool mirrorLinear_ = false;
    bool mirrorReady_ = false;
    bool mirrorInitTried_ = false;
    gfx::ShaderHandle mirrorShader_{};
    gfx::PipelineHandle mirrorPipe_{};
    gfx::BufferHandle mirrorVB_{};
};

} // namespace aiverse::render

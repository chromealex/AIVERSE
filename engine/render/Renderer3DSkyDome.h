// Gradient sky dome (Lighting::skyDome), drawn first in the main pass.
#pragma once
#include "../gfx/Gfx.h"

namespace aiverse::render {
class Renderer3D;

class SkyDomePass {
public:
    bool init(Renderer3D& r);
    void draw(Renderer3D& r, int width, int height);
    void shutdown(Renderer3D& r);

private:
    friend class Renderer3D;   // the frame schedule and the public API
    gfx::ShaderHandle skyDomeShader_;
    gfx::PipelineHandle skyDomePipe_;
    gfx::BufferHandle skyDomeTriangle_;
};

} // namespace aiverse::render

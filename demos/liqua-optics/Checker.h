#pragma once
#include "engine/gfx/Gfx.h"
#include "engine/render/Math3D.h"
#include "engine/render/shaders/generated/checker_floor.h"

namespace nemi::fluid::demo {
struct Background {
    gfx::ShaderHandle shader; gfx::PipelineHandle pipe, occluderPipe; gfx::BufferHandle vb, ib;
    bool init(gfx::Device& d) {
        gfx::ShaderDesc s; s.glslVertex = render::checker_floor::kVertex; s.glslFragment = render::checker_floor::kFragment;
        s.msl = *render::checker_floor::kMetal ? render::checker_floor::kMetal : nullptr; s.label = "liqua test floor";
        shader = d.createShader(s);
        // floor y=0 (x -1..2.5, z 0..2), back wall z=0 (x -1..2.5, y 0..1.5) and an occluder post in front of the
        // liquid (plane z=0.9, x 0.15..0.35, y 0..0.6) that writes depth
        const float v[] = {-1, 0, 0.002f, 2.5f, 0, 0.002f, -1, 0, 2, 2.5f, 0, 2,
                           -1, 0, 0, 2.5f, 0, 0, -1, 1.5f, 0, 2.5f, 1.5f, 0,
                           0.15f, 0, 0.9f, 0.35f, 0, 0.9f, 0.15f, 0.6f, 0.9f, 0.35f, 0.6f, 0.9f};
        const uint16_t i[] = {0, 2, 1, 1, 2, 3, 4, 5, 6, 5, 7, 6, 8, 9, 10, 9, 11, 10};
        vb = d.createBuffer({gfx::BufferType::Vertex, gfx::Usage::Immutable, sizeof v, v, "floor"});
        ib = d.createBuffer({gfx::BufferType::Index, gfx::Usage::Immutable, sizeof i, i, "floor idx"});
        gfx::PipelineDesc p; p.shader = shader; p.attrs[0] = {0, gfx::VertexFormat::Float3, 0}; p.attrCount = 1;
        p.stride = 12; p.indexType = gfx::IndexType::UInt16; p.cull = gfx::CullMode::None; p.depthTest = p.depthWrite = false;
        pipe = d.createPipeline(p);
        p.depthTest = p.depthWrite = true; occluderPipe = d.createPipeline(p);
        return shader.valid() && pipe.valid() && occluderPipe.valid() && vb.valid() && ib.valid();
    }
    void draw(gfx::Device& d, const render::mat4& vp, bool occluder = false) {
        d.setPipeline(pipe); d.setVertexBuffer(vb); d.setIndexBuffer(ib); d.setUniforms(0, &vp, sizeof vp); d.drawIndexed(12);
        if (occluder) { d.setPipeline(occluderPipe); d.setVertexBuffer(vb); d.setIndexBuffer(ib); d.setUniforms(0, &vp, sizeof vp); d.drawIndexed(6, 12); }
    }
};

} // namespace nemi::fluid::demo

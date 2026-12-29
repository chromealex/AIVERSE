// Drawing: gives the corners that Particles.h makes of the particles to the graphics card.
#include <algorithm>
#include <cmath>
#include <cstring>
#include "FxInternal.h"
#include "engine/render/shaders/generated/particle_display.h"
#include "engine/render/shaders/generated/sprite_reactive.h"
#include "engine/render/Renderer3D.h"

namespace nemi::fx {

void ParticleSystem::renderScene(render::Renderer3D& renderer,const FxFog& fog) {
    const bool hasDisplay=std::any_of(impl_->batches.begin(),impl_->batches.end(),[](const auto& batch) {
        return batch.blendSpace==FxBlendSpace::Display;
    });
    const bool defer=hasDisplay && renderer.addDisplayDraw([this](gfx::Device& device,gfx::TextureHandle depth,int w,int h) {
        renderDisplay(device,depth,w,h);
    });
    render(fog,defer);
}

void ParticleSystem::render(const FxFog& fog,bool deferDisplay) {
    auto& I = *impl_;
    I.displayRuns.clear(); I.displayFog=fog;
    I.reactiveRuns.clear(); // stale frames must never leak reactive coverage
    if(I.dev && !deviceLeaseValid(*I.dev))return; // expired GPU epoch, no draw
    stats_.drawn = stats_.batches = stats_.drawCalls = 0;
    stats_.fill = 0;
    stats_.trailQuads = stats_.meshVerts = 0;
    if (!I.dev || !I.haveView || (I.particles.size() == 0 && I.particles.trails() == 0) || quality_ == FxQuality::Off) return;

    fledge::ParticleView view{I.viewProj, I.eye, I.right, I.up, I.camVel, I.lightDir, I.p11, I.aspect, I.limits.maxScreenSize * 2.0f / I.p11};
    I.live.resize(I.effects.size());
    for (size_t i = 0; i < I.effects.size(); ++i) I.live[i] = {I.effects[i].liveAppearance.size, I.effects[i].liveAppearance.tint};
    auto& drawing = I.drawing;
    I.particles.draw(view, I.limits.sortAlpha, I.live, I.shapes, drawing);
    stats_.trailQuads = drawing.trailParts;
    stats_.meshVerts = drawing.meshCorners;
    stats_.fill = drawing.filled;
    if (drawing.used == 0) return;
    I.dev->updateBuffer(I.vb, drawing.corners.data(), drawing.used * sizeof(Vertex));   // one upload per frame

    // one draw per run (quads split at 16k)
    struct U { float viewProj[16]; float fog[4]; float cam[4]; float params[4]; } u;
    std::memcpy(u.viewProj, I.viewProj.m, sizeof u.viewProj);
    u.fog[0] = aces(fog.color.x * fog.color.x); u.fog[1] = aces(fog.color.y * fog.color.y); u.fog[2] = aces(fog.color.z * fog.color.z);
    u.fog[3] = fog.density;
    u.cam[0] = I.eye.x; u.cam[1] = I.eye.y; u.cam[2] = I.eye.z; u.cam[3] = 1;
    I.dev->setVertexBuffer(I.vb);
    I.dev->setIndexBuffer(I.ib);
    gfx::PipelineHandle lastPipe;
    for (const auto& run : drawing.runs) {
        const auto first = uint32_t(run.first), count = uint32_t(run.count);
        if (count == 0) continue;
        const auto b = uint16_t(run.batch);
        const bool meshRun = run.mesh != 0;
        const auto& batch = I.batches[b];
        // Display contributions keep the exact already-uploaded geometry.
        // They are replayed once after tone mapping, never into the HDR buffer.
        if(deferDisplay && batch.blendSpace==FxBlendSpace::Display) {
            I.displayRuns.push_back({b,first,count,meshRun});
            continue;
        }
        const int pi = int(batch.blend);
        const gfx::PipelineHandle pipe = batch.graphPipe[meshRun ? 1 : 0].valid() ? batch.graphPipe[meshRun ? 1 : 0] : (meshRun ? I.meshPipe[pi] : I.pipe[pi]);
        if (!(pipe == lastPipe)) { I.dev->setPipeline(pipe); lastPipe = pipe; }
        u.params[0] = batch.blend == FxBlend::Additive || batch.blend == FxBlend::Subtract ? 1.0f : 0.0f;
        u.params[1] = batch.blend == FxBlend::Premultiplied ? 1.0f : 0.0f;
        u.params[2] = batch.blend == FxBlend::Multiply ? 1.0f : 0.0f;
        u.params[3] = I.particles.clock;
        I.dev->setUniforms(0, &u, sizeof u);
        I.dev->setTexture(0, batch.tex.valid() ? batch.tex : I.atlas);
        if(!batch.graphKey.empty())I.bindGraphTextures(*I.dev,batch);
        if (batch.blend != FxBlend::Opaque) I.reactiveRuns.push_back({batch.tex.valid() ? batch.tex : I.atlas, first, count, meshRun});
        if (meshRun) {
            I.dev->draw(count, first);
            ++stats_.drawCalls;
        } else {
            const uint32_t quads = count / 4;
            for (uint32_t q = 0; q < quads; q += kQuadsPerDraw) {
                const uint32_t n = std::min(kQuadsPerDraw, quads - q);
                I.dev->drawIndexed(n * 6, 0, int32_t(first + q * 4));
                ++stats_.drawCalls;
            }
        }
        ++stats_.batches;
    }
    stats_.drawn = drawing.records;
}

bool ParticleSystem::hasReactiveGeometry() const {
    return impl_ && impl_->dev && quality_ != FxQuality::Off &&
           !impl_->reactiveRuns.empty();
}

// Called strictly inside the caller's already-open RGBA8 reactive pass.
// Replays only the existing current-frame vertex-buffer ranges, not the
// particle simulation, sorting, quad expansion or vertex uploads.
uint32_t ParticleSystem::renderReactive(gfx::Device& device,
                                        gfx::TextureHandle sceneDepth,
                                        int width, int height) {
    if (!hasReactiveGeometry() || &device != impl_->dev ||
        !sceneDepth.valid() || width != impl_->fbW ||
        height != impl_->fbH || width <= 0 || height <= 0 ||
        !impl_->vb.valid() || !impl_->ib.valid())
        return 0;
    auto& I = *impl_;
    if (!I.reactiveShader.valid()) {
        gfx::ShaderDesc shader;
        shader.glslVertex = render::sprite_reactive::kVertex;
        shader.glslFragment = render::sprite_reactive::kFragment;
        shader.msl = render::sprite_reactive::kMetal;
        shader.textureSlots = 2;
        shader.uniformSlots = 1;
        shader.label = "prisma particle reactive coverage";
        I.reactiveShader = device.createShader(shader);
    }
    if (!I.reactiveShader.valid()) return 0;
    auto prepare = [&](bool mesh) -> gfx::PipelineHandle {
        auto& pipeline = mesh ? I.reactiveMeshPipe : I.reactiveQuadPipe;
        if (pipeline.valid()) return pipeline;
        gfx::PipelineDesc desc;
        desc.shader = I.reactiveShader;
        desc.attrs[0] = {0,gfx::VertexFormat::Float3,0};
        desc.attrs[1] = {1,gfx::VertexFormat::Float2,12};
        desc.attrs[2] = {2,gfx::VertexFormat::UByte4N,20};
        desc.attrCount = 3;
        desc.stride = sizeof(Vertex);
        desc.indexType = mesh ? gfx::IndexType::None :
                                 gfx::IndexType::UInt16;
        desc.cull = gfx::CullMode::None;
        desc.depthTest = false;
        desc.depthWrite = false;
        desc.blend = gfx::BlendMode::Screen; // union coverage over prior mask
        desc.colorFormat = gfx::PixelFormat::RGBA8;
        desc.label = mesh ? "prisma particle reactive mesh" :
                            "prisma particle reactive quad";
        pipeline = device.createPipeline(desc);
        return pipeline;
    };
    struct Uniforms { float viewProj[16]; float params[4]; };
    Uniforms uniforms{};
    std::memcpy(uniforms.viewProj,I.viewProj.m,sizeof uniforms.viewProj);
    uniforms.params[0] = float(width);
    uniforms.params[1] = float(height);
    device.setViewport({0,0,width,height});
    device.setUniforms(0,&uniforms,sizeof uniforms);
    device.setVertexBuffer(I.vb);
    device.setIndexBuffer(I.ib);
    uint32_t draws = 0;
    for (const auto& run : I.reactiveRuns) {
        if (!run.texture.valid() || !run.count) continue;
        const auto pipeline = prepare(run.mesh);
        if (!pipeline.valid()) continue;
        device.setPipeline(pipeline);
        device.setUniforms(0,&uniforms,sizeof uniforms);
        device.setTexture(0,run.texture);
        device.setTexture(1,sceneDepth);
        if (run.mesh) {
            device.draw(run.count,run.first);
            ++draws;
        } else {
            const uint32_t quads = run.count / 4;
            for (uint32_t q = 0; q < quads; q += kQuadsPerDraw) {
                const uint32_t n = std::min(kQuadsPerDraw,quads-q);
                device.drawIndexed(n*6,0,int32_t(run.first+q*4));
                ++draws;
            }
        }
    }
    return draws;
}

uint32_t ParticleSystem::renderDisplay(gfx::Device& device,gfx::TextureHandle depth,int width,int height) {
    auto& I=*impl_;
    if(!deviceLeaseValid(device) || &device!=I.dev || !depth.valid() || width<=0 || height<=0 ||
       I.displayRuns.empty() || !I.vb.valid() || !I.ib.valid())return 0;
    if(!I.displayShader.valid()) {
        gfx::ShaderDesc shader;
        shader.glslVertex=render::particle_display::kVertex;shader.glslFragment=render::particle_display::kFragment;
        shader.msl=render::particle_display::kMetal;shader.textureSlots=2;shader.uniformSlots=1;
        shader.label="display additive particles";
        I.displayShader=device.createShader(shader);
    }
    if(!I.displayShader.valid())return 0;
    auto prepare=[&](bool mesh) {
        auto& pipe=mesh?I.displayMeshPipe:I.displayQuadPipe;
        if(!pipe.valid()) {
            gfx::PipelineDesc desc;desc.shader=I.displayShader;
            desc.attrs[0]={0,gfx::VertexFormat::Float3,0};
            desc.attrs[1]={1,gfx::VertexFormat::Float2,12};
            desc.attrs[2]={2,gfx::VertexFormat::UByte4N,20};
            desc.attrCount=3;desc.stride=sizeof(Vertex);
            desc.indexType=mesh?gfx::IndexType::None:gfx::IndexType::UInt16;
            desc.cull=gfx::CullMode::None;desc.depthTest=false;desc.depthWrite=false;
            desc.blend=gfx::BlendMode::Additive;desc.colorFormat=gfx::PixelFormat::RGBA8;
            desc.label="display additive particle geometry";
            pipe=device.createPipeline(desc);
        }
        return pipe;
    };
    struct Uniforms {float viewProj[16];float cameraFog[4];float outputSize[4];} u{};
    std::memcpy(u.viewProj,I.viewProj.m,sizeof u.viewProj);
    u.cameraFog[0]=I.eye.x;u.cameraFog[1]=I.eye.y;u.cameraFog[2]=I.eye.z;u.cameraFog[3]=I.displayFog.density;
    u.outputSize[0]=float(width);u.outputSize[1]=float(height);u.outputSize[2]=I.particles.clock;
    device.setViewport({0,0,width,height});device.setVertexBuffer(I.vb);device.setIndexBuffer(I.ib);
    uint32_t draws=0;
    for(const auto& run:I.displayRuns) {
        const auto& batch=I.batches[run.batch];
        const auto pipe=batch.graphKey.empty()?prepare(run.mesh):batch.displayPipe[run.mesh?1:0];
        if(!pipe.valid())continue;
        device.setPipeline(pipe);device.setUniforms(0,&u,sizeof u);
        device.setTexture(0,batch.tex.valid()?batch.tex:I.atlas);
        if(!batch.graphKey.empty())I.bindGraphTextures(device,batch);
        device.setTexture(batch.graphKey.empty()?1:5,depth);
        if(run.mesh){device.draw(run.count,run.first);++draws;}
        else for(uint32_t q=0;q<run.count/4;q+=kQuadsPerDraw) {
            const auto n=std::min(kQuadsPerDraw,run.count/4-q);
            device.drawIndexed(n*6,0,int32_t(run.first+q*4));++draws;
        }
    }
    I.displayRuns.clear(); // one replay per prepared view
    return draws;
}

void ParticleSystem::collectLights(std::vector<FxPointLight>& out, int maxLights) const {
    if (quality_ == FxQuality::Off) return;
    if (quality_ == FxQuality::Low) maxLights = std::min(maxLights, 8);
    for (const auto& l : impl_->particles.lights(maxLights)) out.push_back({l.pos, l.radius, l.color, l.intensity, l.uid});
}

} // namespace nemi::fx

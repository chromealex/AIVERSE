// Nemi LENS: explicitly resolve linear HDR RGBA16F to display-ready
// RGBA8 UNORM via GPU. The caller provides the source/output formats.
// No implicit reinterpretation of half-float readback bytes.
#pragma once
#include "engine/render/shaders/generated/camera_draw.h"
#include "../gfx/Gfx.h"
#include <algorithm>
#include <cmath>

namespace nemi::render {

struct CameraHdrResolveSettings {
    float exposureEV=0.f; // exposure multiplier = 2^EV
};

inline bool validCameraHdrResolveSettings(const CameraHdrResolveSettings& s) {
    return std::isfinite(s.exposureEV) && s.exposureEV>=-16.f &&
           s.exposureEV<=16.f;
}

// CPU reference for validating GPU shader values (linear-channel input).
inline float cameraHdrToSrgb(float linear,float exposureEV) {
    const float x=std::max(0.f,linear*std::exp2(exposureEV));
    const float mapped=x/(1.f+x);
    return std::clamp(mapped<=.0031308f?12.92f*mapped:
                      1.055f*std::pow(mapped,1.f/2.4f)-.055f,0.f,1.f);
}

// Linear HDR -> photographic Reinhard -> sRGB transfer -> RGBA8 UNORM.
// No automatic exposure or calibrated display HDR metadata is implied.
class CameraHdrResolve {
    gfx::Device* device_=nullptr;
    gfx::BufferHandle vertex_{};
    gfx::ShaderHandle shader_{};
    gfx::PipelineHandle pipeline_{};
public:
    bool init(gfx::Device& device) {
        if(device_ && device_!=&device) return false;
        if(pipeline_.valid()) return true;
        device_=&device;
        const float triangle[]={-1.f,-1.f,3.f,-1.f,-1.f,3.f};
        gfx::BufferDesc vb;vb.data=triangle;vb.size=sizeof(triangle);
        vb.label="lens hdr resolve triangle";
        vertex_=device.createBuffer(vb);
        if(!vertex_.valid()){shutdownAfterGpuIdle();return false;}
        gfx::ShaderDesc shader;
        shader.label="lens hdr resolve";shader.textureSlots=1;shader.uniformSlots=1;
        shader.glslVertex=camera_draw::photo::kVertex;
        shader.glslFragment=camera_draw::photo::kFragment;
        shader.msl=camera_draw::photo::kMetal;
        shader_=device.createShader(shader);
        if(!shader_.valid()){shutdownAfterGpuIdle();return false;}
        gfx::PipelineDesc pd;
        pd.shader=shader_;
        pd.attrs[0]={0,gfx::VertexFormat::Float2,0};
        pd.attrCount=1;pd.stride=sizeof(float)*2;
        pd.indexType=gfx::IndexType::None;
        pd.cull=gfx::CullMode::None;
        pd.depthTest=false;pd.depthWrite=false;
        pd.label="lens hdr resolve";
        pipeline_=device.createPipeline(pd);
        if(!pipeline_.valid()){shutdownAfterGpuIdle();return false;}
        return true;
    }
    bool render(gfx::TextureHandle hdrSource,gfx::TextureHandle sdrTarget,
                int width,int height,const CameraHdrResolveSettings& settings={}) {
        if(!device_||!pipeline_.valid()||!hdrSource.valid()||!sdrTarget.valid()||
           hdrSource==sdrTarget||width<=0||height<=0||
           !validCameraHdrResolveSettings(settings)) return false;
        gfx::PassDesc pass;
        pass.colorTarget=sdrTarget;
        pass.clearDepthEnabled=false;
        device_->beginPass(pass);
        device_->setViewport({0,0,width,height});
        device_->setScissor({});
        device_->setPipeline(pipeline_);
        device_->setVertexBuffer(vertex_);
        const float uniforms[4]={std::exp2(settings.exposureEV),
            device_->info().renderTargetFlipY?1.f:0.f,0.f,0.f};
        device_->setUniforms(0,uniforms,sizeof uniforms);
        device_->setTexture(0,hdrSource);
        device_->draw(3);
        device_->endPass();
        return device_->gpuHealthy();
    }
    void shutdownAfterGpuIdle() {
        if(!device_)return;
        if(pipeline_.valid())device_->destroyPipeline(pipeline_);
        if(shader_.valid())device_->destroyShader(shader_);
        if(vertex_.valid())device_->destroyBuffer(vertex_);
        pipeline_={};shader_={};vertex_={};device_=nullptr;
    }
};
} // namespace nemi::render

// Nemi LENS: six 2D cubemap face textures -> equirectangular GPU RT.
// Expects face order +X,-X,+Y,-Y,+Z,-Z, each authored with a 90-degree FOV.
// No CPU readback or compression; use completed capture + optional exporter.
#pragma once
#include "engine/render/shaders/generated/camera_draw.h"
#include "../gfx/Gfx.h"
#include <array>
#include <cstdint>
namespace nemi::render {
class CameraPanorama {
    gfx::Device* device_=nullptr;
    gfx::BufferHandle vertex_{};
    gfx::ShaderHandle shader_{};
    gfx::PipelineHandle pipeline_{};
public:
    bool init(gfx::Device& device) {
        if(device_&&device_!=&device)return false;
        if(pipeline_.valid())return true;
        device_=&device;
        const float v[]={-1,-1,3,-1,-1,3};
        gfx::BufferDesc bd;bd.data=v;bd.size=sizeof v;bd.label="lens panorama quad";
        vertex_=device.createBuffer(bd);
        gfx::ShaderDesc shader;shader.textureSlots=6;shader.uniformSlots=1;
        shader.label="lens panorama";
        shader.glslVertex=camera_draw::panorama::kVertex;
        shader.glslFragment=camera_draw::panorama::kFragment;
        shader.msl=camera_draw::panorama::kMetal;
        shader_=device.createShader(shader);
        if(!shader_.valid()){shutdownAfterGpuIdle();return false;}
        gfx::PipelineDesc pd;pd.shader=shader_;
        pd.attrs[0]={0,gfx::VertexFormat::Float2,0};pd.attrCount=1;pd.stride=8;
        pd.indexType=gfx::IndexType::None;pd.cull=gfx::CullMode::None;
        pd.depthTest=pd.depthWrite=false;pd.label="lens panorama";
        pipeline_=device.createPipeline(pd);
        if(!pipeline_.valid()){shutdownAfterGpuIdle();return false;}
        return vertex_.valid();
    }
    bool render(const std::array<gfx::TextureHandle,6>& faces,
                gfx::TextureHandle destination,int width,int height) {
        if(!device_||!destination.valid()||!pipeline_.valid()||width<=0||height<=0)
            return false;
        for(const auto f:faces)if(!f.valid()||f==destination)return false;
        gfx::PassDesc pass;pass.colorTarget=destination;
        pass.clearDepthEnabled=false;
        device_->beginPass(pass);device_->setViewport({0,0,width,height});
        device_->setScissor({});device_->setPipeline(pipeline_);
        const float uniform[4]={device_->info().renderTargetFlipY?1.f:0.f,0,0,0};
        device_->setUniforms(0,uniform,sizeof uniform);
        for(int i=0;i<6;++i)device_->setTexture(i,faces[size_t(i)]);
        device_->setVertexBuffer(vertex_);device_->draw(3);
        device_->endPass();return device_->gpuHealthy();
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

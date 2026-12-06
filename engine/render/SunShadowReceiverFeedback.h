// Actual screen receiver demand from resolved native depth, using the
// existing virtual texture feedback pass/decoder. Diagnostic admission only:
// no VSM shading or caster completeness is inferred from visible receivers.
#pragma once
#include "SunShadowFeedbackShaders.h"
#include "engine/gfx/VirtualTextureFeedbackPass.h"
#include <algorithm>
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace aiverse::render {
struct SunVsmReceiverFeedbackStats {
    uint64_t capturedFence=0,consumedFence=0;
    size_t receiverRequests=0,expandedRequests=0,staleRequests=0;
    size_t targetBytesEstimate=0;
    int sourceWidth=0,sourceHeight=0,feedbackWidth=0,feedbackHeight=0;
    bool pending=false,validFrame=false,downsampled=false;
    gfx::VirtualTextureFeedbackStats decoder;
};

// Bound filter-neighbour expansion to the declared clip window. Requests
// from other sun/depth/world epochs cannot alias. A one-page halo suffices
// only for filters bounded to at most one page; future wider kernels must
// request additional support or take the conventional fallback.
inline void sunVsmExpandReceiverRequests(std::span<const gfx::VirtualTextureVisibleRegion> regions,
        const SunVsmFrame& captured,const SunVsmFrame& current,
        std::vector<SunVsmRequest>& out,SunVsmReceiverFeedbackStats& stats) {
    out.clear();stats.receiverRequests=stats.expandedRequests=stats.staleRequests=0;
    // Keep direct requests first, then their lower-priority neighbours.
    // The existing page scheduler will deduplicate/rank this bounded list.
    for(const auto& region:regions){
        const auto r=sunVsmFeedbackRequest(region,captured,current);
        if(!r.page.valid()){++stats.staleRequests;continue;}
        if(out.size()==kSunVsmMaxRequests)break;
        out.push_back(r);
    }
    stats.receiverRequests=out.size();
    for(size_t i=0;i<stats.receiverRequests&&out.size()<kSunVsmMaxRequests;++i){
        const auto r=out[i];
        for(int y=-1;y<=1&&out.size()<kSunVsmMaxRequests;++y)
            for(int x=-1;x<=1&&out.size()<kSunVsmMaxRequests;++x){
                if(!x&&!y)continue;
                const SunVsmPage n{r.page.level,r.page.x+x,r.page.y+y};
                if(current.contains(n))out.push_back({n,std::max(1,r.priority/8)});
            }
    }
    stats.expandedRequests=out.size();
}

class SunShadowReceiverFeedback {
public:
    // Full 1080p diagnostic reference. One RGBA8 feedback + depth attachment
    // (the native pipeline ABI), fixed lifetime; no zoom-driven reallocation.
    static constexpr int maxWidth=1920,maxHeight=1080;
    static constexpr size_t targetBytes=size_t(maxWidth)*maxHeight*8;
    bool initialize(gfx::Device& d) {
        if(attempted_)return ready_;
        attempted_=true;
        if(!d.supportsPersistentDepthAtlas()||!d.gpuHealthy())return false;
        auto budget=d.acquireGpuAllocationBudget();
        constexpr size_t bytes=targetBytes+6*sizeof(float)+3*sizeof(uint16_t);
        if(!budget||!budget->reserve(bytes))return false;
        gpu_=&d;budget_=std::move(budget);charged_=bytes;
        stats_.targetBytesEstimate=targetBytes;
        auto cfg=sunVsmFeedbackConfig();
        cfg.maxReadbackPixels=size_t(maxWidth)*maxHeight;
        gfx::VirtualTexturePrefetchConfig prefetch;
        prefetch.tilesX=prefetch.tilesY=kSunVsmPagesPerLevel;
        prefetch.mipLevels=1;prefetch.virtualLayers=kSunVsmLevels;
        if(!pass_.initialize(d,maxWidth,maxHeight,cfg,prefetch,8,true))return false;
        const auto glsl=sun_vsm_feedback_shader::glsl(),msl=sun_vsm_feedback_shader::metal();
        gfx::ShaderDesc s;s.glslVertex=sun_vsm_feedback_shader::vs;
        s.glslFragment=glsl.c_str();s.msl=msl.c_str();s.textureSlots=1;s.uniformSlots=1;
        s.requireLinkedProgram=true;s.label="sun VSM receiver feedback";
        shader_=d.createShader(s);
        if(!shader_.valid())return false;
        auto p=gfx::virtualTextureFeedbackPipelineDesc(shader_,true);
        p.depthTest=p.depthWrite=false;p.cull=gfx::CullMode::None;
        p.attrs[0]={0,gfx::VertexFormat::Float2,0};p.attrCount=1;p.stride=2*sizeof(float);
        pipe_=d.createPipeline(p);
        if(!pipe_.valid())return false;
        constexpr float vertices[]={-1,-1,3,-1,-1,3};
        constexpr uint16_t indices[]={0,1,2};
        vb_=d.createBuffer({gfx::BufferType::Vertex,gfx::Usage::Immutable,sizeof(vertices),vertices});
        ib_=d.createBuffer({gfx::BufferType::Index,gfx::Usage::Immutable,sizeof(indices),indices});
        regions_.reserve(kSunVsmMaxRequests);requests_.reserve(kSunVsmMaxRequests);
        ready_=vb_.valid()&&ib_.valid();return ready_;
    }
    // At the start of the selected primary render. Keep previous visibility
    // only while its captured coordinate epoch remains valid; always decode
    // toroidal addresses against the original frame, not the current window.
    bool prepare(float3 sun,const SunVsmWorldBounds& bounds,float3 focus,uint64_t epoch) {
        frame_={};requests_.clear();stats_.validFrame=false;
        if(!ready_||!gpu_||!gpu_->gpuHealthy())return false;
        if(tracker_.update(sun,bounds,epoch))frame_=tracker_.projection().frameAt(focus);
        if(pass_.takeVisibleRegions(regions_,&stats_.decoder)){
            consumedFrame_=capturedFrame_;
            stats_.consumedFence=stats_.capturedFence;
        }
        sunVsmExpandReceiverRequests(regions_,consumedFrame_,frame_,requests_,stats_);
        stats_.pending=pass_.pending();stats_.validFrame=frame_.valid();
        return frame_.valid();
    }
    // After the resolved scene pass closes, before PRISMA consumes depth.
    // Native source must be a stored single-sample depth texture. A
    // sample at 1080p corresponds to one source pixel (larger views are
    // explicitly downsampled). Never read or interrupt the active main pass.
    bool capture(gfx::TextureHandle depth,const mat4& viewProj,float3 eye) {
        if(!ready_||!gpu_||!frame_.valid()||!depth.valid()||
           pass_.pending()||pass_.readyToSubmit())return false;
        auto& d=*gpu_;
        const auto fence=d.gpuSubmissionFence();
        if(!fence||fence<=stats_.capturedFence)return false;
        gfx::TextureInfo info{};
        if(!d.textureInfo(depth,info)||info.format!=gfx::PixelFormat::Depth||
           info.sampleCount!=1||!info.depthReplay||info.width<1||info.height<1)return false;
        SunVsmFeedbackUniforms uniforms;
        if(!sunVsmMakeFeedbackUniforms(tracker_.projection(),frame_,viewProj,eye,info.width,info.height,
                                       d.info().clipDepthZeroToOne,uniforms))return false;
        const int w=std::min(info.width,maxWidth),h=std::min(info.height,maxHeight);
        if(!pass_.renderAndCapture([&](gfx::Device& gpu){
            gpu.setViewport({0,0,w,h});gpu.setScissor({0,0,w,h});
            if(!gpu.setPipelineChecked(pipe_))return false;
            gpu.setVertexBuffer(vb_);gpu.setIndexBuffer(ib_);
            gpu.setTexture(0,depth);gpu.setUniforms(0,&uniforms,sizeof(uniforms));
            return gpu.drawIndexedChecked(3,0,0,1,true)&&gpu.gpuHealthy();
        }))return false;
        capturedFrame_=frame_;stats_.capturedFence=fence;stats_.pending=true;
        stats_.sourceWidth=info.width;stats_.sourceHeight=info.height;
        stats_.feedbackWidth=w;stats_.feedbackHeight=h;stats_.downsampled=w<info.width||h<info.height;
        return true;
    }
    const SunVsmProjection& projection()const{return tracker_.projection();}
    const SunVsmFrame& frame()const{return frame_;}
    std::span<const SunVsmRequest> requests()const{return requests_;}
    const SunVsmReceiverFeedbackStats& stats()const{return stats_;}
    bool ready()const{return ready_;}
    // Existing renderer shutdown must have proven device idle.
    void releaseAfterIdle(){
        if(gpu_){
            pass_.shutdown();
            if(pipe_.valid())gpu_->destroyPipeline(pipe_);
            if(shader_.valid())gpu_->destroyShader(shader_);
            if(vb_.valid())gpu_->destroyBuffer(vb_);
            if(ib_.valid())gpu_->destroyBuffer(ib_);
            if(budget_&&charged_)budget_->retire(charged_,0);
        }
        gpu_=nullptr;budget_.reset();charged_=0;pipe_={};shader_={};vb_={};ib_={};
        tracker_.invalidate();frame_={};capturedFrame_={};consumedFrame_={};
        regions_.clear();requests_.clear();stats_={};ready_=attempted_=false;
    }
private:
    gfx::Device* gpu_=nullptr;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
    size_t charged_=0;
    gfx::VirtualTextureFeedbackPass pass_;
    gfx::ShaderHandle shader_;
    gfx::PipelineHandle pipe_;
    gfx::BufferHandle vb_,ib_;
    SunVsmProjectionTracker tracker_;
    SunVsmFrame frame_,capturedFrame_,consumedFrame_;
    std::vector<gfx::VirtualTextureVisibleRegion> regions_;
    std::vector<SunVsmRequest> requests_;
    SunVsmReceiverFeedbackStats stats_;
    bool attempted_=false,ready_=false;
};
} // namespace aiverse::render

#pragma once
#include "engine/compute/shaders/generated/depth_pyramid.h"
#include "HzbOcclusion.h"
#include "GpuQuery.h"

namespace nemi::spatial {

// Portable storage-buffer HZB (Vulkan, GLES 3.1, Metal): build a farthest-
// depth pyramid from a float depth buffer, then classify world-space boxes
// against it. Same algorithm and conventions as HzbOcclusion.h; the renderer
// uses the texture variant through the same shader generators.
struct alignas(16) GpuHzbParams {
    std::array<float,16> viewProjection{};     // column-major clip-from-world
    std::array<uint32_t,4> info{};             // count, levels, sourceWidth, sourceHeight
    std::array<uint32_t,4> pass{};             // the level to build, base shift, level shift, 0
    std::array<std::array<uint32_t,4>,4> offset{},width{},height{};
    std::array<uint32_t,4> spans{};            // refine span, max span, 1 for clip depth from 0 to 1, 0
};
static_assert(sizeof(GpuHzbParams)==304);
struct GpuHzbLayout {
    uint32_t levels=0,words=0;
    std::array<uint32_t,kHzbMaxLevels> offset{},width{},height{};
    bool valid()const{return levels!=0;}
};
inline GpuHzbLayout planGpuHzb(uint32_t w,uint32_t h,HzbConvention c,uint32_t maxLevels){
    GpuHzbLayout l;
    if(!c.valid()||!w||!h||!maxLevels||maxLevels>kHzbMaxLevels||w>65535u*64u||h>65535u)return GpuHzbLayout{};
    uint64_t words=0;
    for(uint32_t i=0;i<maxLevels;++i){
        const uint32_t s=i?c.levelShift:c.baseShift;
        w=(w+(1u<<s)-1)>>s;h=(h+(1u<<s)-1)>>s;
        l.offset[i]=uint32_t(words);l.width[i]=w;l.height[i]=h;++l.levels;
        words+=uint64_t(w)*h;
        if(words>0xffffffffull)return GpuHzbLayout{};
        if(w==1&&h==1)break;
    }
    l.words=uint32_t(words);
    return l;
}
inline void fillGpuHzbParams(GpuHzbParams& p,const GpuHzbLayout& l,uint32_t w,uint32_t h){
    p.info[1]=l.levels;p.info[2]=w;p.info[3]=h;
    for(uint32_t i=0;i<l.levels;++i){p.offset[i/4][i%4]=l.offset[i];p.width[i/4][i%4]=l.width[i];p.height[i/4][i%4]=l.height[i];}
}

class GpuHzbOcclusion {
    gfx::ComputeHandle build_{},query_{};
    gfx::Device* owner_=nullptr;
    HzbConvention convention_{};
    GpuHzbParams params(const GpuHzbLayout& layout,uint32_t w,uint32_t h)const{
        GpuHzbParams p{};fillGpuHzbParams(p,layout,w,h);
        p.pass={0,convention_.baseShift,convention_.levelShift,0};
        p.spans={convention_.refineSpan,convention_.maxSpan,convention_.zeroToOneClip,0};
        return p;
    }
    bool run(gfx::Device& d,gfx::ComputeHandle k,std::initializer_list<gfx::BufferHandle> buffers,
             const GpuHzbParams& p,uint32_t x,uint32_t y){
        if(!d.beginCompute(k))return false;
        uint32_t slot=0;for(auto h:buffers)d.setComputeBuffer(slot++,h);
        d.setComputeUniforms(&p,sizeof p);
        const bool ok=d.dispatchChecked(x,y);d.endCompute();return ok;
    }
public:
    GpuHzbOcclusion()=default;
    GpuHzbOcclusion(const GpuHzbOcclusion&)=delete;
    GpuHzbOcclusion& operator=(const GpuHzbOcclusion&)=delete;
    static bool supported(const gfx::Device& d){return GpuFlatQuery::supported(d);}
    HzbConvention convention()const{return convention_;}
    bool initialize(gfx::Device& d,HzbConvention c=HzbConvention::halving()){
        if((owner_&&owner_!=&d)||!supported(d)||!c.valid())return false;
        if(owner_==&d&&query_.valid())return convention_.baseShift==c.baseShift&&convention_.levelShift==c.levelShift&&
            convention_.refineSpan==c.refineSpan&&convention_.maxSpan==c.maxSpan&&convention_.zeroToOneClip==c.zeroToOneClip;
        owner_=&d;convention_=c;
        build_=gpu_query_detail::createKernel(d,compute::depth_pyramid::build(),"SPATIUM HZB build");
        query_=gpu_query_detail::createKernel(d,compute::depth_pyramid::query(),"SPATIUM HZB query");
        if(!build_.valid()||!query_.valid()){shutdown(d);return false;}
        return true;
    }
    // depth: w*h floats in [0,1] (1 = far); pyramid: layout.words floats.
    bool build(gfx::Device& d,gfx::BufferHandle depth,gfx::BufferHandle pyramid,
               uint32_t w,uint32_t h,const GpuHzbLayout& layout){
        if(owner_!=&d||!layout.valid()||!d.frameSerial()||depth==pyramid||
           !gpu_query_detail::bufferFits(d,depth,size_t(w)*h*4)||
           !gpu_query_detail::bufferFits(d,pyramid,size_t(layout.words)*4))return false;
        GpuHzbParams p=params(layout,w,h);
        for(uint32_t l=0;l<layout.levels;++l){
            p.pass[0]=l;
            if(!run(d,build_,{depth,pyramid},p,layout.width[l],layout.height[l]))return false;
        }
        return true;
    }
    // boxes: GpuBounds per box (world space); hidden: one uint per box (1 =
    // occluded). viewProjection in the convention's clip space.
    bool query(gfx::Device& d,gfx::BufferHandle boxes,gfx::BufferHandle pyramid,gfx::BufferHandle hidden,
               uint32_t count,const std::array<float,16>& viewProjection,uint32_t w,uint32_t h,const GpuHzbLayout& layout){
        if(owner_!=&d||!layout.valid()||!count||count>kMaxGpuQueryEntries||!d.frameSerial()||
           boxes==pyramid||boxes==hidden||pyramid==hidden||
           !gpu_query_detail::bufferFits(d,boxes,size_t(count)*sizeof(GpuBounds))||
           !gpu_query_detail::bufferFits(d,pyramid,size_t(layout.words)*4)||
           !gpu_query_detail::bufferFits(d,hidden,size_t(count)*4))return false;
        GpuHzbParams p=params(layout,w,h);
        p.viewProjection=viewProjection;p.info[0]=count;
        return run(d,query_,{boxes,pyramid,hidden},p,count,1);
    }
    void shutdown(gfx::Device& d){
        if(owner_!=&d)return;
        for(auto* k:{&build_,&query_}){if(k->valid())d.destroyCompute(*k);*k={};}
        owner_=nullptr;
    }
};

} // namespace nemi::spatial

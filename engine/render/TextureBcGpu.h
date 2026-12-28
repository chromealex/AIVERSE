// GPU BC block encoder, consumes tightly packed RGBA8 from the graph pack pass.
// One invocation per 4x4 block; writes 2 or 4 uints in DDS block order.
#pragma once
#include "TextureBcEncode.h"
#include "engine/compute/shaders/generated/block_textures.h"
#include "engine/spatial/GpuComputeKernel.h"
namespace nemi::render::bc_encode {
inline size_t gpuBlockCount(int n){return size_t((n+3)/4)*((n+3)/4);}
inline size_t gpuBcBytes(int n,Format f,bool mips){
    size_t bytesTotal=0;for(;;){bytesTotal+=gpuBlockCount(n)*bytes(f);if(!mips||n==1)return bytesTotal;n=std::max(1,n/2);}
}
inline size_t gpuBcScratchBytes(int n,bool mips){size_t total=0;while(mips&&n>1){n=std::max(1,n/2);total+=size_t(n)*n*4u;}return total;}
// Compare decoded error against the same CPU encoder. One-unit upstream GPU
// quantization differences can legitimately select different BC endpoints.
inline bool validateGpuBc(std::span<const uint8_t> rgba,int side,Format f,std::span<const uint8_t> blocks){
    if(rgba.size()!=size_t(side)*side*4||blocks.size()!=gpuBlockCount(side)*bytes(f))return false;
    const auto baseline=encodeLevel(rgba,side,side,f);
    const auto format=f==Format::BC1?BlockFormat::BC1:f==Format::BC3?BlockFormat::BC3:f==Format::BC4?BlockFormat::BC4:BlockFormat::BC5;
    const int bw=(side+3)/4,channels=f==Format::BC4?1:f==Format::BC5?2:f==Format::BC1?3:4;
    for(int by=0;by<bw;++by)for(int bx=0;bx<bw;++bx){
        const size_t at=(size_t(by)*bw+bx)*bytes(f);uint8_t gpu[64]{},cpu[64]{};
        if(!decodeBlock(format,blocks.data()+at,gpu)||!decodeBlock(format,baseline.data()+at,cpu))return false;
        int ge=0,ce=0;
        for(int y=0;y<4;++y)for(int x=0;x<4;++x)for(int c=0;c<channels;++c){
            const int v=rgba[(size_t(std::min(side-1,by*4+y))*side+std::min(side-1,bx*4+x))*4+c];
            int g=int(gpu[(y*4+x)*4+c])-v,k=int(cpu[(y*4+x)*4+c])-v;ge+=g*g;ce+=k*k;
        }
        if(ge>ce+16*channels*64+ce/5)return false;
    }
    return true;
}
inline bool validateGpuBcChain(std::span<const uint8_t> rgba,int side,Format f,bool color,bool normal,bool mips,std::span<const uint8_t> blocks){
    if(blocks.size()!=gpuBcBytes(side,f,mips))return false;
    std::vector<uint8_t> pixels(rgba.begin(),rgba.end());size_t offset=0;int n=side;
    for(;;){
        const size_t bytesHere=gpuBlockCount(n)*bytes(f);
        if(!validateGpuBc(pixels,n,f,blocks.subspan(offset,bytesHere)))return false;
        offset+=bytesHere;
        if(!mips||n==1)return offset==blocks.size();
        pixels=nextMip(pixels,n,n,color,normal);n=std::max(1,n/2);
    }
}
inline Encoded wrapGpuBcChain(int side,Format f,bool color,bool mips,std::span<const uint8_t> blocks){
    if(blocks.size()!=gpuBcBytes(side,f,mips))throw std::invalid_argument("Invalid GPU BC chain extent");
    std::vector<std::vector<uint8_t>> levels;size_t offset=0;int n=side;
    for(;;){
        const size_t bytesHere=gpuBlockCount(n)*bytes(f);
        levels.emplace_back(blocks.begin()+offset,blocks.begin()+offset+bytesHere);offset+=bytesHere;
        if(!mips||n==1)break;n=std::max(1,n/2);
    }
    return wrapDds(side,side,f,color,levels);
}

// GPU twin of encodeLevel and nextMip on every compute backend (Vulkan, GLES 3.1,
// Metal) through the shared SPATIUM kernel scaffolding, for any w x h up to
// 1024. encodeLevel is integer, so its blocks are bit-identical to the CPU
// (engine/compute/shaders/block_textures.fdg). nextMip filters in float with pow():
// GPU-TWIN: exempt — baked texture output, not sim state; tolerance-verified
// (each channel within a stated number of units of the CPU nextMip).
struct alignas(16) GpuBcParams {
    std::array<uint32_t,4> info{};   // width, height, format (0 BC1, 1 BC3, 2 BC4, 3 BC5) | mip: next width, next height
    std::array<uint32_t,4> extra{};  // first word of the result | mip: kind (0 plain, 1 color, 2 normal)
};
inline uint32_t gpuBcFormatIndex(Format f){return f==Format::BC1?0u:f==Format::BC3?1u:f==Format::BC4?2u:3u;}
// Packs RGBA8 bytes into one uint per pixel (the kernels' input layout).
inline std::vector<uint32_t> gpuBcPackPixels(std::span<const uint8_t> rgba){
    std::vector<uint32_t> out(rgba.size()/4);
    for(size_t i=0;i<out.size();++i)out[i]=uint32_t(rgba[i*4])|uint32_t(rgba[i*4+1])<<8|uint32_t(rgba[i*4+2])<<16|uint32_t(rgba[i*4+3])<<24;
    return out;
}
class GpuBcEncoder {
    spatial::GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return spatial::gpuKernelSupported(d,2);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d, {compute::block_textures::packBlocks(), compute::block_textures::halve()}, "GPU BC encoder");
    }
    // pixels: packed RGBA8 (gpuBcPackPixels), w*h uints; blocks: encodeLevel bytes from word `firstWord` on.
    bool encode(gfx::Device& d,int w,int h,Format f,gfx::BufferHandle pixels,gfx::BufferHandle blocks,size_t firstWord=0){
        if(w<1||h<1||w>1024||h>1024||!spatial::gpuBuffersDistinct({pixels,blocks}))return false;
        using spatial::gpu_query_detail::bufferFits;
        const uint32_t n=uint32_t(((w+3)/4)*((h+3)/4));
        if(!bufferFits(d,pixels,size_t(w)*h*4)||!bufferFits(d,blocks,firstWord*4+size_t(n)*bytes(f)))return false;
        GpuBcParams p{};p.info={uint32_t(w),uint32_t(h),gpuBcFormatIndex(f),0};p.extra={uint32_t(firstWord),0,0,0};
        return set_.encode(d,0,{pixels,blocks},&p,sizeof p,n);
    }
    // nextMip of packed pixels into `next` (max(1,w/2) x max(1,h/2) uints).
    bool downsample(gfx::Device& d,int w,int h,bool color,bool normal,gfx::BufferHandle pixels,gfx::BufferHandle next){
        if(w<1||h<1||w>1024||h>1024||!spatial::gpuBuffersDistinct({pixels,next}))return false;
        const uint32_t nw=uint32_t(std::max(1,w/2)),nh=uint32_t(std::max(1,h/2));
        GpuBcParams p{};p.info={uint32_t(w),uint32_t(h),nw,nh};p.extra={color?1u:(normal?2u:0u),0,0,0};
        return set_.encode(d,1,{pixels,next},&p,sizeof p,nw*nh);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};
} // namespace nemi::render::bc_encode

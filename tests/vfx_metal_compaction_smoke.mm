// Standalone Apple Metal smoke for SpectraFX atomic compaction and GPU-authored
// indirect arguments. Executes the REAL MSL shader; no game window required.
// No GPU device on a CI runner => CTest SKIP (code 77), never a false PASS.
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>

#include "engine/compute/shaders/generated/emitter.h"
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>

using namespace nemi;

namespace {
struct alignas(16) Vec4 { float x,y,z,w; };
struct Particle {
    Vec4 positionAge, velocityLife, tint, size;
};
struct Vertex {
    float x,y,z,u,v;
    uint32_t rgba;
    float g0,g1,g2,g3;
};
struct Uniforms {
    Vec4 gravityDt,rightSize,up;
    uint32_t meta[4];
    float cullViewProj[16]{};
    Vec4 cullControl{},lodEye{},ball{},answer{};
    float depthViewProj[16]{},depthInverse[16]{};
    Vec4 depth{},eye{};
    uint32_t flags[4]{0,0,0,10}; // 10 words for a vertex
};
struct DrawArgs {
    uint32_t indexCount,instanceCount,firstIndex;
    int32_t baseVertex;
    uint32_t firstInstance;
};
static_assert(sizeof(Particle)==64);
static_assert(sizeof(Vertex)==40);
static_assert(sizeof(Uniforms)==368);
static_assert(sizeof(DrawArgs)==20);

struct Kernels {
    id<MTLComputePipelineState> command,birth,step,draw;
};
id<MTLComputePipelineState> compile(id<MTLDevice> device,const compute::Kernel& kernel) {
    NSError* error=nil;
    id<MTLLibrary> lib=[device newLibraryWithSource:[NSString stringWithUTF8String:kernel.metal.c_str()] options:nil error:&error];
    id<MTLFunction> function=lib?[lib newFunctionWithName:@"cs_main"]:nil;
    id<MTLComputePipelineState> pipeline=function?[device newComputePipelineStateWithFunction:function error:&error]:nil;
    if(!pipeline||pipeline.maxTotalThreadsPerThreadgroup<kernel.groupX) {
        fprintf(stderr,"SpectraFX Metal kernel failed: %s\n",
                error ? error.localizedDescription.UTF8String : "no cs_main or too small a group");
        return nil;
    }
    return pipeline;
}

bool submit(id<MTLCommandQueue> queue,const Kernels& kernels,
            const std::array<id<MTLBuffer>,15>& buffers,
            uint32_t births,float dt) {
    id<MTLCommandBuffer> cb=[queue commandBuffer];
    if(!cb)return false;
    id<MTLComputeCommandEncoder> enc=[cb computeCommandEncoder];
    if(!enc)return false;
    Uniforms u{};
    u.gravityDt={-9.81f,dt,0,0};
    u.rightSize={1,0,0,0.4f};
    u.up={0,1,0,0};
    u.meta[1]=4;
    u.meta[2]=births;
    auto pass=[&](id<MTLComputePipelineState> pipeline,std::initializer_list<int> used,uint32_t mode,uint32_t count,uint32_t group=64) {
        if(count==0)return;
        [enc setComputePipelineState:pipeline];
        NSUInteger slot=0;
        for(int i:used)[enc setBuffer:buffers[size_t(i)] offset:0 atIndex:slot++];
        u.meta[0]=mode;
        [enc setBytes:&u length:sizeof(u) atIndex:8];
        [enc dispatchThreadgroups:MTLSizeMake((count+group-1)/group,1,1)
             threadsPerThreadgroup:MTLSizeMake(group,1,1)];
        // The RHI explicitly inserts this barrier after every dispatch.
        [enc memoryBarrierWithScope:MTLBarrierScopeBuffers];
    };
    pass(kernels.command,{5,6},0,1,1);               // atomic counter reset
    pass(kernels.birth,{0,1,2,7,9,11,10,12},1,births); // upload new particles into physical state
    pass(kernels.step,{0,9,11,10,12,13,4,5},0,4);    // integrate all physical state slots
    pass(kernels.draw,{0,9,11,13,4,2,5,3},1,4);      // atomic compact surviving particles into quads
    pass(kernels.command,{5,6},1,1,1);               // write 20-byte GPU indexed indirect arguments
    [enc endEncoding];
    [cb commit];
    [cb waitUntilCompleted];
    if(cb.status!=MTLCommandBufferStatusCompleted) {
        fprintf(stderr,"Metal command failed: %s\n",
                cb.error ? cb.error.localizedDescription.UTF8String : "unknown");
        return false;
    }
    return true;
}
bool verify(const std::array<id<MTLBuffer>,15>& buffers,uint32_t expected) {
    uint32_t count=UINT32_MAX;
    DrawArgs args{};
    std::memcpy(&count,buffers[5].contents,sizeof(count));
    std::memcpy(&args,buffers[6].contents,sizeof(args));
    if(count!=expected || args.indexCount!=expected*6 ||
       args.instanceCount!=1 || args.firstIndex!=0 ||
       args.baseVertex!=0 || args.firstInstance!=0) {
        fprintf(stderr,"Metal compact mismatch: count=%u args=(%u,%u), expected %u\n",
                count,args.indexCount,args.instanceCount,expected);
        return false;
    }
    return true;
}
} // namespace

int main() {
    @autoreleasepool {
        id<MTLDevice> device=MTLCreateSystemDefaultDevice();
        if(!device) {
            fprintf(stderr,"SKIP SpectraFX Metal compute: no GPU device on runner\n");
            return 77;
        }
        namespace emitter=compute::emitter;
        const Kernels kernels{compile(device,emitter::command()),compile(device,emitter::birth()),
                              compile(device,emitter::stepSparks()),compile(device,emitter::draw())};
        if(!kernels.command||!kernels.birth||!kernels.step||!kernels.draw)return 1;
        id<MTLCommandQueue> queue=[device newCommandQueue];
        if(!queue)return 1;

        std::array<Particle,4> initial{};
        for(auto& p:initial) {p.positionAge.w=-1;p.velocityLife.w=1;}
        std::array<Particle,4> births{};
        births[0].positionAge={0,2,0,0};
        births[0].velocityLife={1,0,0,1};
        births[0].tint={1,0.7f,0.3f,1};
        births[0].size={0.4f,0,0,0};
        births[1]=births[0];
        births[1].positionAge.x=1;
        std::array<uint32_t,4> slots{0,1,0,0};
        std::array<uint32_t,4> zeroSlots{};
        uint32_t zero=0;
        DrawArgs args{0,1,0,0,0};

        std::array<id<MTLBuffer>,15> buffers{
            [device newBufferWithBytes:initial.data() length:sizeof(initial) options:MTLResourceStorageModeShared],
            [device newBufferWithBytes:births.data() length:sizeof(births) options:MTLResourceStorageModeShared],
            [device newBufferWithBytes:slots.data() length:sizeof(slots) options:MTLResourceStorageModeShared],
            [device newBufferWithLength:sizeof(Vertex)*4*4 options:MTLResourceStorageModeShared],
            [device newBufferWithBytes:zeroSlots.data() length:sizeof(zeroSlots) options:MTLResourceStorageModeShared],
            [device newBufferWithBytes:&zero length:sizeof(zero) options:MTLResourceStorageModeShared],
            [device newBufferWithBytes:&args length:sizeof(args) options:MTLResourceStorageModeShared]
        };
        std::array<uint32_t,2564> vm{};vm[0]=1; // ABI 1, no instructions
        std::array<uint32_t,4> sources{0,1,2,3};
        for(unsigned i:{7u,9u,11u})buffers[i]=[device newBufferWithLength:4*32 options:MTLResourceStorageModeShared];
        buffers[10]=[device newBufferWithBytes:vm.data() length:sizeof(vm) options:MTLResourceStorageModeShared];
        buffers[12]=[device newBufferWithBytes:&zero length:sizeof(zero) options:MTLResourceStorageModeShared];
        buffers[13]=[device newBufferWithBytes:sources.data() length:sizeof(sources) options:MTLResourceStorageModeShared];
        buffers[14]=[device newBufferWithBytes:zeroSlots.data() length:sizeof(zeroSlots) options:MTLResourceStorageModeShared];
        for(unsigned i=0;i<buffers.size();++i)if(i!=8&&!buffers[i]){fprintf(stderr,"Metal buffer allocation failed\n");return 1;}

        if(!submit(queue,kernels,buffers,2,0.1f)||!verify(buffers,2))return 1;
        const Vertex* vertices=static_cast<const Vertex*>(buffers[3].contents);
        if(vertices[0].rgba==0 || vertices[4].rgba==0) {
            fprintf(stderr,"Metal compacted quads have no visible colour\n");
            return 1;
        }
        if(!submit(queue,kernels,buffers,0,1.1f)||!verify(buffers,0))return 1;

        // Reuse a freed physical slot and verify that GPU counter/draw args
        // are regenerated rather than carrying counts from the last frame.
        slots[0]=3;
        std::memcpy(buffers[2].contents,slots.data(),sizeof(slots));
        if(!submit(queue,kernels,buffers,1,0.05f)||!verify(buffers,1))return 1;

        printf("PASS SpectraFX real Metal MSL compile, compute compact and GPU indirect args\n");
        return 0;
    }
}

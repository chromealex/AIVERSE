// Native GPU test. The production compute kernel emits two indirect draws.
// The production vertex shader decodes iid and the production dither block
// masks a diagnostic colour per LOD. Only the test reads GPU results.
#import <Metal/Metal.h>
#include "engine/gfx/ColorSpace.h"
#include "engine/render/GpuSceneDrawCommands.h"
#include "engine/render/ModelShaders.h"
#include <cstdio>
#include <cmath>
using namespace aiverse::render;
using Args=aiverse::gfx::DrawIndexedIndirectCommand;
#define REQUIRE(x) do { if (!(x)) { std::fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x); return 1; } } while(0)

static int probe(bool grouped) { @autoreleasepool {
    auto dev=MTLCreateSystemDefaultDevice();
    REQUIRE(dev);
    auto queue=[dev newCommandQueue];
    NSError* error=nil;
    auto compile=[&](const std::string& src) {
        auto lib=[dev newLibraryWithSource:[NSString stringWithUTF8String:src.c_str()] options:nil error:&error];
        if (!lib) NSLog(@"%@",error);
        return lib;
    };
    auto compute=compile(GpuSceneDrawCommands::metalSource());
    REQUIRE(compute);
    auto pipeline=[dev newComputePipelineStateWithFunction:[compute newFunctionWithName:@"cs_main"] error:&error];
    REQUIRE(pipeline);
    std::string src=aiverse::gfx::colorShaderPrefix(true,false)+
        (grouped ? "#define AIVERSE_INST 4\n" : "")+"#define LODFADE 1\n#define AIVERSE_Q 2\n"+shaders::kModelMSL;
    const auto start=src.find("uint2 lp=uint2(in.pos.xy)");
    const auto end=src.find("#endif",start);
    REQUIRE(start!=std::string::npos && end!=std::string::npos);
    src+="\nfragment float4 probe(VOut in [[stage_in]]) {\n"+src.substr(start,end-start)+
         "return float4(in.lod.y,1-in.lod.y,0,1); }\n";
    auto lib=compile(src);
    REQUIRE(lib);
    auto desc=[MTLRenderPipelineDescriptor new];
    desc.vertexFunction=[lib newFunctionWithName:@"vs_main"];
    desc.fragmentFunction=[lib newFunctionWithName:@"probe"];
    auto vd=[MTLVertexDescriptor new];
    const MTLVertexFormat formats[]={MTLVertexFormatFloat3,MTLVertexFormatFloat3,MTLVertexFormatFloat2,
                                     MTLVertexFormatFloat4,MTLVertexFormatUChar4Normalized};
    const int offsets[]={0,12,24,32,48};
    for (int n=0;n<5;n++) {
        vd.attributes[n].format=formats[n];
        vd.attributes[n].offset=offsets[n];
        vd.attributes[n].bufferIndex=0;
    }
    vd.layouts[0].stride=60;
    desc.vertexDescriptor=vd;
    auto ca=desc.colorAttachments[0];
    ca.pixelFormat=MTLPixelFormatRGBA8Unorm;
    ca.blendingEnabled=YES;
    ca.sourceRGBBlendFactor=ca.destinationRGBBlendFactor=MTLBlendFactorOne;
    auto raster=[dev newRenderPipelineStateWithDescriptor:desc error:&error];
    if (!raster) NSLog(@"%@",error);
    REQUIRE(raster);
    auto buffer=[&](size_t n) {return [dev newBufferWithLength:n options:MTLResourceStorageModeShared];};
    auto input=buffer(2*sizeof(GpuPrimitiveDrawRecord)), output=buffer(2*sizeof(Args));
    auto dense=buffer(2*sizeof(GpuCompactedDrawRecord)), visible=buffer(4+4*sizeof(GpuLodLevel));
    const GpuLodLevel levels[]={{0,6,200},{6,6,100},{12,6,90},{18,6,50}};
    std::memcpy(static_cast<char*>(visible.contents)+4,levels,sizeof levels);
    auto vertices=buffer(4*60), indices=buffer(24*4), uniforms=buffer(4096);
    const uint32_t faces[]={0,1,2,1,3,2, 0,1,2,1,3,2,0,1,2,1,3,2,0,1,2,1,3,2};
    std::memcpy(indices.contents,faces,sizeof faces);
    for (int i=0;i<4;i++) {
        auto* v=static_cast<float*>(vertices.contents)+15*i;
        v[0]=(i&1)?1:-1; v[1]=(i&2)?1:-1; v[2]=.5f;
    }
    const auto identity=mat4::identity();
    std::memcpy(uniforms.contents,identity.m,64);
    // Only row 2 has a usable transform in the grouped U0 array.
    if (grouped) std::memcpy(static_cast<char*>(uniforms.contents)+1024+2*144,identity.m,64);
    auto td=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:ca.pixelFormat width:4 height:4 mipmapped:NO];
    td.storageMode=MTLStorageModeShared;
    td.usage=MTLTextureUsageRenderTarget;
    auto tex=[dev newTextureWithDescriptor:td];
    REQUIRE(tex);
    struct Params { mat4 clip; uint32_t count=2, compact=1, pad[2]={}, width=200,height=200,unused[2]={}; } params{identity};
    static_assert(sizeof(Params)==96);
    struct Case { float error,scale,shadow,z; int farPixels; int edge=-1; };
    // Reversal, both exact endpoints, a shadow floor, scale and near-plane fallback.
    const Case cases[]={{.9f,1,0,.5f,16},{1,1,0,.5f,8},{1.1f,1,0,.5f,0},
                        {1,1,0,.5f,8},{.95f,1,0,.5f,12},{.9f,1,120,.5f,0},
                        {.5f,2,0,.5f,8},{.5f,1,0,-.1f,0},
                        // Four levels, upper/lower bands clipped at 95 pixels.
                        {1,1,0,.5f,11,0},{.95f,1,0,.5f,16,0},{.9f,1,0,.5f,6,1},
                        {.5f,1,0,.5f,8,2},{.3f,1,0,.5f,16,2},{.3f,1,90,.5f,6,1},
                        {.6f,2,0,.5f,0,0}};
    for (auto c:cases) {
        GpuPrimitiveDrawRecord r{};
        std::memcpy(r.world,identity.m,64);
        r.boundsMin[2]=c.z; r.boundsMax[2]=.6f;
        r.enabled=r.lodEnabled=1;
        r.command={6,1,0,0,0}; r.lodAlternate={6,1,6,0,0};
        const uint32_t rowTag=grouped ? 256u+(2u<<6u) : 0u;
        r.command.firstInstance=rowTag;
        r.lodFadeWidth=.1f; r.lodMaxPixels=100; r.lodError=c.error;
        r.lodScale=c.scale; r.lodShadowPixels=c.shadow;
        if (c.edge>=0) { r.lodFirst=1; r.lodCount=3; }
        const uint32_t offset=c.edge>0 ? 6u*c.edge : 0u;
        for (int i=0;i<2;i++) {
            r.lodPart=i+1;
            std::memcpy(static_cast<char*>(input.contents)+i*sizeof(r),&r,sizeof(r));
        }
        std::memset(visible.contents,0,4);
        auto cb=[queue commandBuffer];
        auto e=[cb computeCommandEncoder];
        [e setComputePipelineState:pipeline];
        [e setBuffer:input offset:0 atIndex:0]; [e setBuffer:output offset:0 atIndex:1];
        [e setBuffer:dense offset:0 atIndex:2]; [e setBuffer:visible offset:0 atIndex:3];
        [e setBytes:&params length:sizeof(params) atIndex:8];
        [e dispatchThreadgroups:MTLSizeMake(1,1,1) threadsPerThreadgroup:MTLSizeMake(32,1,1)];
        [e endEncoding];
        auto pass=[MTLRenderPassDescriptor new];
        pass.colorAttachments[0].texture=tex;
        pass.colorAttachments[0].loadAction=MTLLoadActionClear;
        pass.colorAttachments[0].storeAction=MTLStoreActionStore;
        auto draw=[cb renderCommandEncoderWithDescriptor:pass];
        [draw setRenderPipelineState:raster];
        [draw setVertexBuffer:vertices offset:0 atIndex:0];
        for (int i=1;i<=3;i++) [draw setVertexBuffer:uniforms offset:(grouped && i==1 ? 1024 : 0) atIndex:i];
        for (int i=0;i<2;i++) [draw drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexType:MTLIndexTypeUInt32
            indexBuffer:indices indexBufferOffset:0 indirectBuffer:output indirectBufferOffset:i*sizeof(Args)];
        [draw endEncoding];
        [cb commit]; [cb waitUntilCompleted];
        if (cb.error) NSLog(@"%@",cb.error);
        REQUIRE(cb.status==MTLCommandBufferStatusCompleted);
        auto* args=static_cast<Args*>(output.contents);
        REQUIRE(args[0].firstIndex==offset && args[1].firstIndex==offset+6);
        REQUIRE(args[0].firstInstance==rowTag+1u+c.farPixels);
        REQUIRE(args[1].firstInstance==rowTag+18u+c.farPixels);
        REQUIRE(args[0].instanceCount==(c.farPixels<16) && args[1].instanceCount==(c.farPixels>0));
        REQUIRE(*static_cast<uint32_t*>(visible.contents)==args[0].instanceCount+args[1].instanceCount);
        uint8_t pixels[16][4]{};
        [tex getBytes:pixels bytesPerRow:16 fromRegion:MTLRegionMake2D(0,0,4,4) mipmapLevel:0];
        int far=0;
        for (const auto& p:pixels) {
            REQUIRE(p[0]+p[1]==255); // neither uncovered nor both fragments
            far+=p[1]==255;
        }
        REQUIRE(far==c.farPixels);
    }
    std::printf("PASS %s grouped=%d: compute, compact, indirect raster, 15 x 16 complementary pixels\n",dev.name.UTF8String,int(grouped));
    return 0;
} }

int main() {
    if (int status=probe(false)) return status;
    return probe(true);
}

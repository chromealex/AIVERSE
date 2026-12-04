// Production GPU command generator, vertex transform and fragment dither.
// The fragment probe encodes the two halves as additive red and green to
// distinguish both overlap and holes. Only the test reads command buffers.
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#include "engine/render/GpuSceneDrawCommands.h"
#include "engine/render/ModelShaders.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace aiverse::render;
using namespace aiverse::gfx;

#define REQUIRE(test) do { if (!(test)) { std::fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#test); return 1; } } while (false)
static int probe(bool grouped) {
    std::string error;
    std::vector<uint32_t> spv;
    if (!aiverse::gfx::vk::compileComputeProgram(kGpuSceneDrawVulkan,spv,&error)) {
        std::fprintf(stderr,"GLSL: %s\n",error.c_str());
        return 1;
    }
    const std::string defs="#define LODFADE 1\n#define AIVERSE_INST "+std::to_string(grouped?4:1)+"\n#define AIVERSE_Q 2\n";
    const std::string vs=defs+shaders::kModelVS;
    const std::string production=shaders::kModelFS;
    const size_t begin=production.find("ivec2 lp=ivec2(floor(gl_FragCoord.xy))");
    const size_t end=production.find("#endif",begin);
    REQUIRE(begin!=std::string::npos && end!=std::string::npos);
    const std::string fs="flat in vec4 v_lod; out vec4 color; void main(){\n"+
        production.substr(begin,end-begin)+"color=vec4(v_lod.y,1.0-v_lod.y,0,1); }";
    aiverse::gfx::vk::SpirvProgram pair;
    REQUIRE(aiverse::gfx::vk::compileProgram(vs,fs,false,pair));
    REQUIRE(aiverse::gfx::vk::compileProgram(vs,defs+shaders::kModelFS,false,pair));
    std::puts("PASS Vulkan LOD compute, model shader and dither probe compilation");
    auto dev=createVulkanDevice(VulkanWindow{},&error);
    if (!dev || !dev->supportsGpuAuthoredIndirectDraw()) {
        std::printf("SKIP Vulkan GPU LOD: %s\n",dev?"drawIndirectFirstInstance or compute unavailable":error.c_str());
        return std::getenv("AIVERSE_REQUIRE_GPU_LOD") ? 1 : 77;
    }
    auto& d=*dev;
    REQUIRE(GpuDrawPolicy{}.available(d));
    ShaderDesc sd;
    sd.glslVertex=vs.c_str(); sd.glslFragment=fs.c_str(); sd.uniformSlots=3;
    PipelineDesc pd;
    pd.shader=d.createShader(sd);
    pd.attrs[0]={0,VertexFormat::Float3,0}; pd.attrs[1]={1,VertexFormat::Float3,12};
    pd.attrs[2]={2,VertexFormat::Float2,24}; pd.attrs[3]={3,VertexFormat::Float4,32};
    pd.attrs[4]={4,VertexFormat::UByte4N,48};
    pd.attrCount=5; pd.stride=60; pd.indexType=IndexType::UInt32;
    pd.cull=CullMode::None; pd.depthTest=pd.depthWrite=false;
    pd.blend=BlendMode::AdditiveUnweighted;
    auto pipeline=d.createPipeline(pd);
    REQUIRE(pipeline.valid());
    // Deliberate non-zero pooled base and first index.
    float vertices[5][15]{};
    for (int i=0;i<4;i++) {
        vertices[1+i][0]=(i&1)?1:-1;
        vertices[1+i][1]=(i&2)?1:-1;
        vertices[1+i][2]=0.5f;
    }
    uint32_t indices[]={0,0,1,2,1,3,2,0,1,2,1,3,2,0,1,2,1,3,2,0,1,2,1,3,2};
    auto vb=d.createBuffer({BufferType::Vertex,Usage::Immutable,sizeof(vertices),vertices});
    auto ib=d.createBuffer({BufferType::Index,Usage::Immutable,sizeof(indices),indices});
    REQUIRE(vb.valid() && ib.valid());
    const auto identity=mat4::identity();
    float uniforms[256]{};
    std::memcpy(uniforms,identity.m,64);
    float rows[256]{};
    std::memcpy(rows+2*36,identity.m,64);
    GpuSceneDrawCommands generator;
    const GpuLodLevel levels[]={{1,6,200},{7,6,100},{13,6,90},{19,6,50}};
    struct Case {float error,scale,shadow,z; int farPixels; int edge=-1;};
    // GL clip convention on Vulkan: -0.5 is visible, crossing -1 keeps near.
    const Case cases[]={{.9f,1,0,.5f,16},{1,1,0,.5f,8},{1.1f,1,0,.5f,0},
                        {1,1,0,.5f,8},{.95f,1,0,.5f,12},{.9f,1,120,.5f,0},
                        {.5f,2,0,.5f,8},{.5f,1,0,-1.1f,0},{.5f,1,0,-.5f,16},
                        // Four levels, upper/lower bands clipped at 95 pixels.
                        {1,1,0,.5f,11,0},{.95f,1,0,.5f,16,0},{.9f,1,0,.5f,6,1},
                        {.5f,1,0,.5f,8,2},{.3f,1,0,.5f,16,2},{.3f,1,90,.5f,6,1},
                        {.6f,2,0,.5f,0,0}};
    for (const auto c:cases) {
        GpuPrimitiveDrawRecord r{};
        std::memcpy(r.world,identity.m,64);
        r.boundsMin[2]=c.z; r.boundsMax[2]=.6f;
        r.enabled=r.lodEnabled=1;
        r.command={6,1,1,1,0}; r.lodAlternate={6,1,7,1,0};
        const uint32_t rowTag=grouped ? 256u+(2u<<6u) : 0u;
        r.command.firstInstance=rowTag;
        r.lodFadeWidth=.1f; r.lodMaxPixels=100; r.lodError=c.error;
        r.lodScale=c.scale; r.lodShadowPixels=c.shadow;
        if (c.edge>=0) { r.lodFirst=1; r.lodCount=3; }
        const uint32_t offset=c.edge>0 ? 6u*c.edge : 0u;
        std::vector<GpuPrimitiveDrawRecord> records(4,r);
        records[0].lodPart=1; records[1].lodPart=2;
        records[2].enabled=0;
        records[3].boundsMin[0]=2; records[3].boundsMax[0]=3;
        std::vector<uint8_t> pixels;
        d.captureNextFrame([&](int,int,std::vector<uint8_t> data){pixels=std::move(data);});
        d.beginFrame(4,4);
        const auto serial=d.frameSerial();
        size_t submission=0;
        if (!generator.prepare(d,records,identity,serial,&submission,200,200,levels)) {
            std::fprintf(stderr,"prepare failed: %s\n",d.lastError().c_str());
            return 1;
        }
        auto args=generator.output(serial,submission);
        REQUIRE(args.valid());
        PassDesc clear; clear.clearColor[0]=clear.clearColor[1]=clear.clearColor[2]=0;
        d.beginPass(clear);
        d.setPipeline(pipeline); d.setVertexBuffer(vb); d.setIndexBuffer(ib);
        for (int slot=0;slot<3;++slot) d.setUniforms(slot,grouped && slot==0 ? rows : uniforms,sizeof(uniforms));
        for (int i=0;i<2;++i) REQUIRE(d.drawIndexedGpuIndirect(args,i*sizeof(DrawIndexedIndirectCommand)));
        d.endPass(); d.endFrame();
        REQUIRE(d.gpuHealthy() && pixels.size()==64);
        DrawIndexedIndirectCommand commands[4]{};
        REQUIRE(d.readBuffer(args,commands,sizeof(commands)));
        REQUIRE(commands[0].firstIndex==offset+1 && commands[1].firstIndex==offset+7);
        REQUIRE(commands[0].firstInstance==rowTag+uint32_t(1+c.farPixels));
        REQUIRE(commands[1].firstInstance==rowTag+uint32_t(18+c.farPixels));
        REQUIRE(commands[0].instanceCount==(c.farPixels<16) && commands[1].instanceCount==(c.farPixels>0));
        REQUIRE(!commands[2].instanceCount && !commands[3].instanceCount);
        if (generator.compactedReady(serial,submission)) {
            uint32_t visible=0;
            REQUIRE(d.readBuffer(generator.visibleCount(serial,submission),&visible,sizeof(visible)));
            REQUIRE(visible==commands[0].instanceCount+commands[1].instanceCount);
        }
        int far=0;
        for (size_t i=0;i<64;i+=4) {
            REQUIRE(pixels[i]+pixels[i+1]==255);
            far+=pixels[i+1]==255;
        }
        REQUIRE(far==c.farPixels);
    }
    generator.release(d);
    d.destroyPipeline(pipeline); d.destroyShader(pd.shader);
    d.destroyBuffer(ib); d.destroyBuffer(vb);
    std::printf("PASS %s grouped=%d: 16 x 16 complementary pixels, pair tags, frustum rejection, pooled input\n",
                d.info().name.c_str(),int(grouped));
    return 0;
}

int main() {
    if (int status=probe(false)) return status;
    return probe(true);
}

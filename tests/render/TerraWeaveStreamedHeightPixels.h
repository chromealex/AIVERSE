#pragma once
#include "engine/render/GeometryClipmapVirtualShaders.h"
#include "engine/render/TerrainControlStreamedHeight.h"
#include "tests/AlwaysCheck.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <thread>

namespace aiverse::test {
inline std::string heightMipFunction(std::string_view code,std::string_view name){
    const auto start=code.find(name);
    AIVERSE_TEST_CHECK(start!=code.npos);
    const auto end=code.find("\n}",start);
    AIVERSE_TEST_CHECK(end!=code.npos);
    return std::string(code.substr(start,end+2-start));
}

inline void streamedTerrainHeightPixels(gfx::Device& dev){
    using namespace render;
    using namespace gfx;
    const auto dir=std::filesystem::temp_directory_path()/("terrain-verified-"+
        std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    std::filesystem::create_directories(dir);
    struct Cleanup{std::filesystem::path dir;~Cleanup(){std::error_code e;std::filesystem::remove_all(dir,e);}} cleanup{dir};
    dev.beginFrame(32,32);
    TextureDesc td{};td.width=td.height=8;td.arrayLayers=1;td.dimension=TextureDimension::Texture2DArray;
    td.mipLevels=4;td.format=PixelFormat::R8;td.repeat=true;
    const auto direct=dev.createTexture(td);AIVERSE_TEST_CHECK(direct.valid());
    TerrainControlStreamedHeight::Layer layer;
    for(int m=0;m<4;++m){
        const int size=8>>m;
        auto red=std::make_shared<std::vector<uint8_t>>(size_t(size)*size);
        for(int y=0;y<size;++y)for(int x=0;x<size;++x)(*red)[size_t(y)*size+x]=uint8_t(20+19*x+9*y+13*m);
        layer.mips.push_back({uint32_t(size),uint32_t(size),red});
        TextureUploadDesc upload{};upload.mipLevel=m;upload.width=upload.height=size;
        upload.rowPitchBytes=size;upload.slicePitchBytes=size*size;upload.data=red->data();
        AIVERSE_TEST_CHECK(dev.updateTextureRegion(direct,upload));
    }
    const auto proof=TerrainControlStreamedHeight::create(std::make_shared<int>(7),direct,6,1,{layer});
    AIVERSE_TEST_CHECK(proof);
    VirtualTextureFileStreamer stream(dev);
    VirtualTextureStreamConfig config{};config.tilesX=config.tilesY=2;config.mipLevels=2;config.virtualLayers=1;
    config.physicalPageSize=6;config.physicalPages=5;config.indexedMipTable=true;
    VirtualDiskPageConfig disk{};disk.assetRoot=dir;disk.tilesX=disk.tilesY=2;disk.mipLevels=2;disk.virtualLayers=1;disk.pageSize=6;
    AIVERSE_TEST_CHECK(stream.initialize(config,disk,8,proof));
    const auto shader=std::string("#include <metal_stdlib>\nusing namespace metal;\n")+kVirtualTextureMSL+
        "struct TerrainVirtualTap {float2 uv,dx,dy;};struct U3{int4 pageLayout[3];float4 virtualParams[3];};\n"+
        heightMipFunction(shaders::kTerrainVirtualColorMSL,"static float terrainVerifiedHeightMip")+
        R"MSL(
constant U3 heightTestView={{{0},{0},{2,2,2,1}},{{0},{0},{8,8,1,0}}};
kernel void cs_main(device float4* dst [[buffer(0)]],texture2d_array<float> atlas [[texture(0)]],
    texture2d_array<float,access::read> table [[texture(1)]],texture2d_array<float> direct [[texture(2)]],
    uint i [[thread_position_in_grid]]){
    if(i>=64)return;
    constexpr sampler repeatSampler(coord::normalized,address::repeat,filter::linear,mip_filter::linear);
    constexpr sampler pageSampler(coord::normalized,address::clamp_to_edge,filter::linear,mip_filter::linear);
    float2 uv=float2((float(i%8)-3.5f)/32.f+.5f,(float(i/8)-1.5f)/8.f);
    TerrainVirtualTap t={uv,float2(.125f,0),float2(0,.125f)};
    int mip=int((i/2)%2);
    AiverseVirtualPage page=aiverse_lookup_virtual(atlas,table,uv,uint(mip),1.f,1u,1u);
    float low=terrainVerifiedHeightMip(atlas,table,direct,pageSampler,repeatSampler,t,0,mip,0u,heightTestView);
    float high=terrainVerifiedHeightMip(atlas,table,direct,pageSampler,repeatSampler,t,0,mip+1,0u,heightTestView);
    dst[i]=float4(direct.sample(repeatSampler,uv,0u,level(float(mip)+.375f)).r,mix(low,high,.375f),
        page.valid&&page.residentMip==uint(mip)?1.f:0.f,float(mip));
})MSL";
    const auto gl=std::string("#version 450\n")+kVirtualTextureGLSL+R"GLSL(
layout(local_size_x=64)in;
layout(set=0,binding=4)uniform sampler2DArray tex11;
layout(set=0,binding=5)uniform sampler2DArray tex12;
layout(set=0,binding=6)uniform sampler2DArray tex5;
layout(std430,set=0,binding=12)buffer Output{vec4 dst[];};
struct TerrainVirtualTap {vec2 uv;vec2 dx;vec2 dy;};
const ivec4 u_virtualLayout[3]=ivec4[](ivec4(0),ivec4(0),ivec4(2,2,2,1));
const vec4 u_virtualParams[3]=vec4[](vec4(0),vec4(0),vec4(8,8,1,0));
)GLSL"+heightMipFunction(shaders::kTerrainVirtualColorGLSL,"float terrainVerifiedHeightMip")+R"GLSL(
void main(){
    uint i=gl_GlobalInvocationID.x;if(i>=64u)return;
    vec2 uv=vec2((float(i%8u)-3.5)/32.+.5,(float(i/8u)-1.5)/8.);
    TerrainVirtualTap t=TerrainVirtualTap(uv,vec2(.125,0),vec2(0,.125));
    int mip=int((i/2u)%2u);AiverseVirtualPage page=aiverseLookupVirtual(tex11,tex12,uv,mip,1.,1,1);
    float low=terrainVerifiedHeightMip(t,0,mip,0),high=terrainVerifiedHeightMip(t,0,mip+1,0);
    dst[i]=vec4(textureLod(tex5,vec3(uv,0.),float(mip)+.375).r,mix(low,high,.375),
        page.valid&&page.residentMip==mip?1.:0.,float(mip));
})GLSL";
    ComputeDesc cd{};cd.msl=shader.c_str();cd.glsl=gl.c_str();cd.label="terrain exact physical height pages";
    const auto kernel=dev.createCompute(cd);
    if(!kernel.valid())std::fprintf(stderr,"terrain height kernel: %s\n",dev.lastError().c_str());
    AIVERSE_TEST_CHECK(kernel.valid());
    BufferDesc bd{};bd.type=BufferType::Storage;bd.usage=Usage::Dynamic;bd.size=64*4*sizeof(float);
    const auto buffer=dev.createBuffer(bd);AIVERSE_TEST_CHECK(buffer.valid());
    auto finish=[&](){dev.endFrame();AIVERSE_TEST_CHECK(dev.waitForResourceIdle());dev.beginFrame(32,32);};
    auto sample=[&](size_t expectFine,size_t expectCoarse){
        AIVERSE_TEST_CHECK(dev.beginCompute(kernel));
        dev.setComputeBuffer(0,buffer);dev.setComputeTexture(0,stream.physicalAtlas());
        dev.setComputeTexture(1,stream.indexedMipPageTableTexture());dev.setComputeTexture(2,direct);
        AIVERSE_TEST_CHECK(dev.dispatchChecked(64));dev.endCompute();
        std::vector<uint8_t> bytes;bool completed=false;
        AIVERSE_TEST_CHECK(dev.readBufferAsync(buffer,bd.size,[&](auto v){bytes=std::move(v);completed=true;}));
        for(unsigned i=0;i<8&&!completed;++i)finish();
        AIVERSE_TEST_CHECK(completed&&bytes.size()==bd.size);
        std::array<size_t,2> counts{};float error=0;
        for(size_t i=0;i<64;++i){
            std::array<float,4> sample{};std::memcpy(sample.data(),bytes.data()+i*sizeof(sample),sizeof(sample));
            AIVERSE_TEST_CHECK(std::isfinite(sample[0])&&std::isfinite(sample[1])&&sample[0]>.04f);
            error=std::max(error,std::abs(sample[0]-sample[1]));
            if(sample[2]>.5f)++counts[sample[3]>.5f];
        }
        std::fprintf(stderr,"streamed terrain height fine=%zu coarse=%zu maxError=%g\n",counts[0],counts[1],error);
        AIVERSE_TEST_CHECK(counts[0]==expectFine&&counts[1]==expectCoarse&&error<.004f);
    };
    auto publish=[&](VirtualPageKey key,bool corrupt){
        const auto& mip=layer.mips[key.mip];std::array<uint8_t,6*6*4> page{};
        for(int y=0;y<6;++y)for(int x=0;x<6;++x){
            const auto u=(4*key.x+x-1+int(mip.width))%int(mip.width),v=(4*key.y+y-1+int(mip.height))%int(mip.height);
            page[size_t(y*6+x)*4]=(*mip.red)[size_t(v)*mip.width+u];
        }
        if(corrupt)page[0]^=255;
        const auto path=dir/VirtualTextureDiskQueue::relativePath(key);
        std::filesystem::create_directories(path.parent_path());
        {std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(page.data()),page.size());AIVERSE_TEST_CHECK(f.good());}
        const auto ticket=stream.requestPage(key);AIVERSE_TEST_CHECK(ticket.valid());
        bool done=false;
        for(unsigned i=0;i<500&&!done;++i){
            stream.pump(4,[&](auto t,auto k,bool ok,const auto&){AIVERSE_TEST_CHECK(t==ticket&&k==key&&ok!=corrupt);done=true;});
            finish();if(!done)std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        AIVERSE_TEST_CHECK(done&&stream.exactResidentPage(key)!=corrupt);
    };
    sample(0,0);
    publish({1,0,0,0},false);sample(0,32);
    publish({0,0,0,0},true);sample(0,32);
    publish({0,0,0,0},false);sample(8,32);
    for(auto key:{VirtualPageKey{0,1,0,0},VirtualPageKey{0,0,1,0},VirtualPageKey{0,1,1,0}})publish(key,false);
    sample(32,32);
    dev.endFrame();AIVERSE_TEST_CHECK(dev.waitForResourceIdle());
    stream.shutdown();dev.destroyCompute(kernel);dev.destroyBuffer(buffer);dev.destroyTexture(direct);
}
}

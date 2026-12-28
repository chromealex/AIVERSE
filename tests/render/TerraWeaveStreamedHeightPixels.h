#pragma once
#include "engine/render/shaders/generated/ground_probe.h"
#include "engine/render/TerrainControlStreamedHeight.h"
#include "tests/AlwaysCheck.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <thread>

namespace nemi::test {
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
    const auto direct=dev.createTexture(td);NEMI_TEST_CHECK(direct.valid());
    TerrainControlStreamedHeight::Layer layer;
    for(int m=0;m<4;++m){
        const int size=8>>m;
        auto red=std::make_shared<std::vector<uint8_t>>(size_t(size)*size);
        for(int y=0;y<size;++y)for(int x=0;x<size;++x)(*red)[size_t(y)*size+x]=uint8_t(20+19*x+9*y+13*m);
        layer.mips.push_back({uint32_t(size),uint32_t(size),red});
        TextureUploadDesc upload{};upload.mipLevel=m;upload.width=upload.height=size;
        upload.rowPitchBytes=size;upload.slicePitchBytes=size*size;upload.data=red->data();
        NEMI_TEST_CHECK(dev.updateTextureRegion(direct,upload));
    }
    const auto proof=TerrainControlStreamedHeight::create(std::make_shared<int>(7),direct,6,1,{layer});
    NEMI_TEST_CHECK(proof);
    VirtualTextureFileStreamer stream(dev);
    VirtualTextureStreamConfig config{};config.tilesX=config.tilesY=2;config.mipLevels=2;config.virtualLayers=1;
    config.physicalPageSize=6;config.physicalPages=5;config.indexedMipTable=true;
    VirtualDiskPageConfig disk{};disk.assetRoot=dir;disk.tilesX=disk.tilesY=2;disk.mipLevels=2;disk.virtualLayers=1;disk.pageSize=6;
    NEMI_TEST_CHECK(stream.initialize(config,disk,8,proof));
    // The shaders of the ground read the heights: land_layers.sure_level in ground_probe.fdg.
    namespace probe=ground_probe::heights;
    ShaderDesc sd{};sd.glslVertex=probe::kVertex;sd.glslFragment=probe::kFragment;sd.msl=probe::kMetal;
    sd.textureSlots=3;sd.label="terrain exact physical height pages";sd.requireLinkedProgram=true;
    const auto shader=dev.createShader(sd);
    if(!shader.valid())std::fprintf(stderr,"terrain height probe: %s\n",dev.lastError().c_str());
    NEMI_TEST_CHECK(shader.valid());
    PipelineDesc pd{};pd.shader=shader;pd.attrs[0]={0,VertexFormat::Float2,0};pd.attrCount=1;pd.stride=8;
    pd.indexType=IndexType::None;pd.cull=CullMode::None;pd.depthTest=pd.depthWrite=false;pd.label=sd.label;
    const auto pipeline=dev.createPipeline(pd);NEMI_TEST_CHECK(pipeline.valid());
    const float corners[6]={-1,-1,3,-1,-1,3};
    BufferDesc bd{};bd.size=sizeof corners;bd.data=corners;const auto vertices=dev.createBuffer(bd);NEMI_TEST_CHECK(vertices.valid());
    TextureDesc cd{};cd.width=cd.height=8;cd.format=PixelFormat::RGBA8;cd.renderTarget=true;const auto target=dev.createTexture(cd);
    TextureDesc zd=cd;zd.format=PixelFormat::Depth;zd.filter=Filter::Nearest;const auto depth=dev.createTexture(zd);
    NEMI_TEST_CHECK(target.valid()&&depth.valid());
    auto finish=[&](){dev.endFrame();NEMI_TEST_CHECK(dev.waitForResourceIdle());dev.beginFrame(32,32);};
    auto sample=[&](size_t expectFine,size_t expectCoarse){
        PassDesc pass;pass.colorTarget=target;pass.depthTarget=depth;pass.requireLinkedPrograms=true;
        dev.beginPass(pass);dev.setViewport({0,0,8,8});dev.setPipeline(pipeline);
        dev.setTexture(0,stream.physicalAtlas());dev.setTexture(1,stream.indexedMipPageTableTexture());dev.setTexture(2,direct);
        dev.setVertexBuffer(vertices);dev.draw(3);dev.endPass();
        std::vector<uint8_t> bytes;bool completed=false;
        NEMI_TEST_CHECK(dev.captureTexture(target,[&](int w,int h,std::vector<uint8_t> v){NEMI_TEST_CHECK(w==8&&h==8);bytes=std::move(v);completed=true;}));
        for(unsigned i=0;i<8&&!completed;++i)finish();
        NEMI_TEST_CHECK(completed&&bytes.size()==8*8*4);
        std::array<size_t,2> counts{};float error=0;
        for(size_t i=0;i<64;++i){
            const auto* pixel=&bytes[i*4];
            NEMI_TEST_CHECK(pixel[0]>10); // the height is there
            error=std::max(error,pixel[1]/25500.f);
            if(pixel[2]>127)++counts[pixel[3]>127];
        }
        std::fprintf(stderr,"streamed terrain height fine=%zu coarse=%zu maxError=%g\n",counts[0],counts[1],error);
        NEMI_TEST_CHECK(counts[0]==expectFine&&counts[1]==expectCoarse&&error<.004f);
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
        {std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(page.data()),page.size());NEMI_TEST_CHECK(f.good());}
        const auto ticket=stream.requestPage(key);NEMI_TEST_CHECK(ticket.valid());
        bool done=false;
        for(unsigned i=0;i<500&&!done;++i){
            stream.pump(4,[&](auto t,auto k,bool ok,const auto&){NEMI_TEST_CHECK(t==ticket&&k==key&&ok!=corrupt);done=true;});
            finish();if(!done)std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        NEMI_TEST_CHECK(done&&stream.exactResidentPage(key)!=corrupt);
    };
    sample(0,0);
    publish({1,0,0,0},false);sample(0,32);
    publish({0,0,0,0},true);sample(0,32);
    publish({0,0,0,0},false);sample(8,32);
    for(auto key:{VirtualPageKey{0,1,0,0},VirtualPageKey{0,0,1,0},VirtualPageKey{0,1,1,0}})publish(key,false);
    sample(32,32);
    dev.endFrame();NEMI_TEST_CHECK(dev.waitForResourceIdle());
    stream.shutdown();dev.destroyPipeline(pipeline);dev.destroyShader(shader);dev.destroyBuffer(vertices);
    dev.destroyTexture(target);dev.destroyTexture(depth);dev.destroyTexture(direct);
}
}

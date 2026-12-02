#pragma once
#include "engine/world/TerraWeaveCavernsLumaSceneOwner.h"
#include "tests/AlwaysCheck.h"
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <mutex>
#include <thread>

namespace aiverse::test {

// A sealed subsurface chunk. The owning thread excludes simulation, scene
// queries and draw submissions while committing the native physics/GPU group.
struct FlatCaveLumaFixture {
    using Frame=aiverse::terraweave::caverns::CaveGameplayRuntimeFrame;
    Frame frame{4,100};
    aiverse::world::SpatialWorld spatial;
    aiverse::physics::Scene physics;
    std::mutex readers;
    const aiverse::terraweave::caverns::CaveDirtyBounds bounds{1,-799,1,399,-401,399};
    std::shared_ptr<aiverse::terraweave::caverns::CaveVolumeSnapshot> snapshot;
    size_t checked=0,ordinary=0;
    uint32_t nextCollider=100;

    void open(aiverse::gfx::Device& dev,aiverse::terraweave::TerrainMutationCoordinator& terrain){
        using namespace aiverse::terraweave::caverns;
        AIVERSE_TEST_CHECK(!makeCaveLumaSceneOwner(frame,terrain));
        frame.configureLumaCasterGeometry(true);
        snapshot=std::make_shared<CaveVolumeSnapshot>();
        snapshot->sourceRevision=1;
        snapshot->settings.tunnelChance=0;snapshot->settings.chamberChance=0;
        snapshot->settings.minYcm=-1000;snapshot->settings.maxYcm=-100;
        snapshot->stamps.push_back({1,{200,-600,200},150,CaveStampMode::Carve});
        canonicalizeCaveSnapshot(*snapshot);
        frame.openWorld(bounds,snapshot);
        auto pending=makeCaveLumaSceneOwner(frame,terrain);
        AIVERSE_TEST_CHECK(pending&&!pending->current());
        publish(dev);
    }
    void publish(aiverse::gfx::Device& dev){
        using namespace aiverse::terraweave::caverns;
        CaveNavConfig nav;nav.width=nav.depth=4;nav.minYcm=-950;nav.maxYcm=-100;
        nav.verticalStepCm=25;nav.agentHeightCm=100;
        auto until=std::chrono::steady_clock::now()+std::chrono::seconds(15);
        for(;;){
            frame.frameOutsidePass(dev,spatial,nav,[](int64_t,int64_t){return int64_t(0);},
                [this](ChunkKey3,size_t triangles){
                    const uint32_t first=nextCollider;
                    nextCollider+=uint32_t(triangles)+1;
                    return first;
                },snapshot->sourceRevision);
            if(frame.stats().prepared)break;
            AIVERSE_TEST_CHECK(std::chrono::steady_clock::now()<until);
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        std::unique_lock paused(readers);
        AIVERSE_TEST_CHECK(frame.publishWithExclusiveWorld(physics,spatial,[&]{return paused.owns_lock();}));
        AIVERSE_TEST_CHECK(frame.lumaCasterSourcesCurrent());
        const auto memory=frame.gpuMemoryStats();
        AIVERSE_TEST_CHECK(memory.liveScenes && memory.activeSourceBytes);
        std::cout<<"flat-cave volume revision="<<frame.stats().committedRevision
                 <<" retained-source-bytes="<<memory.activeSourceBytes
                 <<" live-shard-scenes="<<memory.liveScenes<<"\n";
    }
    aiverse::render::LumaMixedSceneOwner owner(aiverse::terraweave::TerrainMutationCoordinator& terrain){
        auto borrowed=aiverse::terraweave::caverns::makeCaveLumaSceneOwner(frame,terrain);
        AIVERSE_TEST_CHECK(borrowed&&borrowed->current());
        auto direct=borrowed->submit;auto mixed=borrowed->submitChecked;
        borrowed->submit=[this,direct](auto& renderer,auto origin){++ordinary;direct(renderer,origin);};
        borrowed->submitChecked=[this,mixed](auto& renderer,auto origin,auto& roster){
            ++checked;return mixed(renderer,origin,roster);
        };
        return *borrowed;
    }
    void edit(){
        using namespace aiverse::terraweave::caverns;
        snapshot=std::make_shared<CaveVolumeSnapshot>(*snapshot);
        ++snapshot->sourceRevision;
        snapshot->stamps.push_back({2,{260,-610,200},90,CaveStampMode::Fill});
        canonicalizeCaveSnapshot(*snapshot);
        frame.onEditedVolume(bounds,snapshot);
    }
    std::vector<uint8_t> raster(gfx::Device& dev,render::Renderer3D& renderer,
                                const render::LumaMixedSceneOwner& source,bool visible) {
        constexpr int size=128;
        gfx::TextureDesc desc;desc.width=desc.height=size;desc.renderTarget=true;
        const auto color=dev.createTexture(desc);desc.format=gfx::PixelFormat::Depth;
        const auto depth=dev.createTexture(desc);AIVERSE_TEST_CHECK(color.valid()&&depth.valid());
        gfx::PassDesc pass;pass.colorTarget=color;pass.depthTarget=depth;
        pass.clearColor[0]=1;pass.clearColor[1]=0;pass.clearColor[2]=1;
        render::Camera camera;camera.target={2,-6,2};camera.distance=.1f;
        camera.yaw=1.5f;camera.pitch=.1f;camera.zNear=.01f;camera.zFar=10;
        dev.beginFrame(size,size);renderer.beginScene(camera,size,size);
        if(visible)source.submit(renderer,{});
        renderer.render(pass);renderer.resolvePrisma();dev.endPass();
        std::vector<uint8_t> result;
        AIVERSE_TEST_CHECK(dev.captureTexture(color,[&](int w,int h,std::vector<uint8_t> pixels){
            AIVERSE_TEST_CHECK(w==size&&h==size);result=std::move(pixels);
        }));
        dev.endFrame();AIVERSE_TEST_CHECK(dev.waitForResourceIdle());
        for(int i=0;i<12 && result.empty();++i){
            dev.beginFrame(size,size);dev.endFrame();AIVERSE_TEST_CHECK(dev.waitForResourceIdle());
        }
        AIVERSE_TEST_CHECK(result.size()==size*size*4);
        dev.destroyTexture(color);dev.destroyTexture(depth);
        return result;
    }
    static void saveCapture(const char* name,const std::vector<uint8_t>& pixels){
        const auto* directory=std::getenv("AIVERSE_CAVE_LUMA_CAPTURE_DIR");
        if(!directory)return;
        std::ofstream out(std::filesystem::path(directory)/(std::string(name)+".ppm"),std::ios::binary);
        out<<"P6\n128 128\n255\n";
        for(size_t i=0;i<pixels.size();i+=4)out.write(reinterpret_cast<const char*>(pixels.data()+i),3);
        AIVERSE_TEST_CHECK(bool(out));
    }
    void checkMissingRimGroup(){
        using namespace aiverse::terraweave;
        EarthworksLayer ground(100,[](int64_t,int64_t){return int32_t(0);});
        TerrainMutationCoordinator cut(ground,16,3);
        cut.setSurfaceTopology(1,[](TerrainPatch tile){return tile;});
        const auto missing=caverns::makeCaveLumaSceneOwner(frame,cut);
        AIVERSE_TEST_CHECK(missing && !missing->current() && missing->surfaceGroupCurrent);
        AIVERSE_TEST_CHECK(!missing->surfaceGroupCurrent(cut.surfaceEpoch(),cut.soilRevision()));
    }
    void close(aiverse::gfx::Device& dev){
        AIVERSE_TEST_CHECK(dev.waitForResourceIdle());
        std::unique_lock paused(readers);
        AIVERSE_TEST_CHECK(frame.closeWorldAfterGpuIdle(dev,physics,spatial,[&]{return paused.owns_lock();},[]{return true;}));
    }
};
} // namespace aiverse::test

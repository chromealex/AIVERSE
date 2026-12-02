#pragma once
#include "engine/world/TerraWeaveCavernsLumaSceneOwner.h"
#include <mutex>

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
        CHECK(!makeCaveLumaSceneOwner(frame,terrain));
        frame.configureLumaCasterGeometry(true);
        snapshot=std::make_shared<CaveVolumeSnapshot>();
        snapshot->sourceRevision=1;
        snapshot->settings.tunnelChance=0;snapshot->settings.chamberChance=0;
        snapshot->settings.minYcm=-1000;snapshot->settings.maxYcm=-100;
        snapshot->stamps.push_back({1,{200,-600,200},150,CaveStampMode::Carve});
        canonicalizeCaveSnapshot(*snapshot);
        frame.openWorld(bounds,snapshot);
        auto pending=makeCaveLumaSceneOwner(frame,terrain);
        CHECK(pending&&!pending->current());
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
            CHECK(std::chrono::steady_clock::now()<until);
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        std::unique_lock paused(readers);
        CHECK(frame.publishWithExclusiveWorld(physics,spatial,[&]{return paused.owns_lock();}));
        CHECK(frame.lumaCasterSourcesCurrent());
        const auto memory=frame.gpuMemoryStats();
        CHECK(memory.liveScenes && memory.activeSourceBytes);
        std::cout<<"flat-cave volume revision="<<frame.stats().committedRevision
                 <<" retained-source-bytes="<<memory.activeSourceBytes
                 <<" live-shard-scenes="<<memory.liveScenes<<"\n";
    }
    aiverse::render::LumaMixedSceneOwner owner(aiverse::terraweave::TerrainMutationCoordinator& terrain){
        auto borrowed=aiverse::terraweave::caverns::makeCaveLumaSceneOwner(frame,terrain);
        CHECK(borrowed&&borrowed->current());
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
    std::vector<uint8_t> raster(gfx::Device& dev,Renderer3D& renderer,
                                const LumaMixedSceneOwner& source,bool visible) {
        constexpr int size=128;
        gfx::TextureDesc desc;desc.width=desc.height=size;desc.renderTarget=true;
        const auto color=dev.createTexture(desc);desc.format=gfx::PixelFormat::Depth;
        const auto depth=dev.createTexture(desc);CHECK(color.valid()&&depth.valid());
        gfx::PassDesc pass;pass.colorTarget=color;pass.depthTarget=depth;
        pass.clearColor[0]=1;pass.clearColor[1]=0;pass.clearColor[2]=1;
        Camera camera;camera.target={2,-6,2};camera.distance=.1f;
        camera.yaw=1.5f;camera.pitch=.1f;camera.zNear=.01f;camera.zFar=10;
        dev.beginFrame(size,size);renderer.beginScene(camera,size,size);
        if(visible)source.submit(renderer,{});
        renderer.render(pass);renderer.resolvePrisma();dev.endPass();
        std::vector<uint8_t> result;
        CHECK(dev.captureTexture(color,[&](int w,int h,std::vector<uint8_t> pixels){
            CHECK(w==size&&h==size);result=std::move(pixels);
        }));
        dev.endFrame();CHECK(dev.waitForResourceIdle());
        for(int i=0;i<12 && result.empty();++i){
            dev.beginFrame(size,size);dev.endFrame();CHECK(dev.waitForResourceIdle());
        }
        CHECK(result.size()==size*size*4);
        dev.destroyTexture(color);dev.destroyTexture(depth);
        return result;
    }
    void checkMissingRimGroup(){
        using namespace aiverse::terraweave;
        EarthworksLayer ground(100,[](int64_t,int64_t){return int32_t(0);});
        TerrainMutationCoordinator cut(ground,16,3);
        cut.setSurfaceTopology(1,[](TerrainPatch tile){return tile;});
        const auto missing=caverns::makeCaveLumaSceneOwner(frame,cut);
        CHECK(missing && !missing->current() && missing->surfaceGroupCurrent);
        CHECK(!missing->surfaceGroupCurrent(cut.surfaceEpoch(),cut.soilRevision()));
    }
    void close(aiverse::gfx::Device& dev){
        CHECK(dev.waitForResourceIdle());
        std::unique_lock paused(readers);
        CHECK(frame.closeWorldAfterGpuIdle(dev,physics,spatial,[&]{return paused.owns_lock();},[]{return true;}));
    }
};

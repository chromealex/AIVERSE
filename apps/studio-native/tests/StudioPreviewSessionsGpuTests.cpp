// Real native offscreen preview fixture; no mocked Device or browser canvas.
#include "apps/studio-native/StudioPreviewRenderer.h"
#include "apps/studio-native/StudioScene.h"
#include "apps/editor/core/MapDoc.h"
#include "engine/render/CameraPng.h"
#if !defined(__APPLE__)
#include "engine/gfx/vulkan/Vulkan.h"
#endif
#include <array>
#include <chrono>
#include <utility>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <thread>

using namespace aiverse;
namespace fs=std::filesystem;
using Preview=studio::StudioPreviewRenderer;
namespace {
void require(bool ok,const std::string& message){if(!ok)throw std::runtime_error(message);}
std::unique_ptr<gfx::Device> device(){
#if defined(__APPLE__)
    auto result=gfx::createMetalDevice(nullptr);
    require(result&&result->info().backend==gfx::Backend::Metal,"Metal offscreen device required");
#else
    std::string error;
    auto result=gfx::createVulkanDevice({},&error);
    require(result&&result->info().backend==gfx::Backend::Vulkan,"Vulkan offscreen device required: "+error);
#endif
    require(result->supportsOffscreenFrames()&&result->gpuHealthy(),"Native offscreen frames unavailable");
    return result;
}
void settle(Preview& renderer){
    const auto deadline=std::chrono::steady_clock::now()+std::chrono::seconds(60);
    while(renderer.needsService()&&std::chrono::steady_clock::now()<deadline){
        renderer.service();
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    require(!renderer.needsService()&&renderer.inFlightCount()==0,"Preview did not settle");
}
Preview::Output take(Preview& renderer,Preview::Id owner,Preview::Id ticket){
    auto frames=renderer.take(owner);
    require(frames.size()==1&&frames.front().frame.ticket==ticket,"Incorrect owner or frame ticket");
    return std::move(frames.front());
}
void verifyPixels(const Preview::Output& frame){
    require(frame.error.empty(),"Native capture error: "+frame.error);
    require(frame.pixels.width==160&&frame.pixels.height==160&&
            frame.pixels.rgba.size()==160u*160u*4u,"Invalid native frame extent");
    size_t nonflat=0;
    for(size_t i=0;i<frame.pixels.rgba.size();i+=4)
        if(frame.pixels.rgba[i]!=frame.pixels.rgba[0]||
           frame.pixels.rgba[i+1]!=frame.pixels.rgba[1]||
           frame.pixels.rgba[i+2]!=frame.pixels.rgba[2])++nonflat;
    require(nonflat>128,"Native capture has no visible variation");
}
size_t dominant(const std::vector<uint8_t>& pixels,int channel){
    size_t count=0;
    for(size_t i=0;i<pixels.size();i+=4)
        if(int(pixels[i+size_t(channel)])>int(pixels[i+size_t((channel+1)%3)])+40&&
           int(pixels[i+size_t(channel)])>int(pixels[i+size_t((channel+2)%3)])+40)++count;
    return count;
}
Preview::Snapshot snapshot(const fs::path& project,std::shared_ptr<const editor::MapDoc> map){
    const studio::StudioSceneDocument identity{project.string(),map->path,map->historyEpoch(),1,map->revision};
    return {identity,std::move(map),Json::object(),Json{},false,1.5f};
}
editor::DocEntity primitive(const char* id,float x,const char* json){
    editor::DocEntity entity;entity.id=id;entity.type="object";entity.x=x;entity.z=4;
    entity.extra=Json::parse(json);return entity;
}
void writeTexture(const fs::path& file,bool blue=false){
    // 2x2 uncompressed, 24-bit top-origin TGA, constant red or blue.
    std::array<unsigned char,30> bytes{};
    bytes[2]=2;bytes[12]=2;bytes[14]=2;bytes[16]=24;bytes[17]=32;
    for(size_t i=18;i<bytes.size();i+=3)bytes[i+(blue?0:2)]=255;
    std::ofstream out(file,std::ios::binary);
    out.write(reinterpret_cast<const char*>(bytes.data()),std::streamsize(bytes.size()));
    require(bool(out),"Failed to write texture fixture");
}
}
int aiverseMain(int argc,char** argv){
    try{
        const auto root=fs::temp_directory_path()/("aiverse-preview-gpu-"+std::to_string(
            std::chrono::steady_clock::now().time_since_epoch().count()));
        fs::create_directories(root/"content");fs::create_directories(root/"maps");
        struct Cleanup{fs::path path;~Cleanup(){std::error_code ec;fs::remove_all(path,ec);}} cleanup{root};
        writeTexture(root/"content"/"red.tga");

        // Link and execute the real detached MapDoc decoder, including sidecars.
        std::ofstream(root/"maps"/"detached.json")<<R"({"name":"Detached","size":[8,8],"terrain":{"cornersFile":"maps/corners.r16"}})";
        {std::ofstream sidecar(root/"maps"/"corners.r16",std::ios::binary);const std::string bytes(9*9*2,'\0');sidecar.write(bytes.data(),std::streamsize(bytes.size()));}
        std::string issue;
        auto detached=editor::MapDoc::loadPreview(root,"maps/detached.json",&issue);
        require(detached&&detached->data.corners.size()==81&&detached->undoDepth()==0,"Detached map sidecar decode: "+issue);
        fs::remove(root/"maps"/"corners.r16");issue.clear();
        require(!editor::MapDoc::loadPreview(root,"maps/detached.json",&issue),"Missing sidecar accepted");

        auto authored=std::make_shared<editor::MapDoc>();
        authored->reset(8,8);authored->path=(root/"maps"/"authored.json").string();
        authored->data.entities.push_back(primitive("red",2,R"({"components":{"StaticModel":{"asset":"builtin:cube","materials":{"*":{"color":[1,1,1,1],"texture":"content/red.tga","unlit":true}}}}})"));
        authored->data.entities.push_back(primitive("green",6,R"({"components":{"StaticModel":{"asset":"builtin:sphere","materials":{"*":{"color":[0,1,0,1],"unlit":true}}}}})"));
        const auto original=authored->toJsonText();
        const auto originalRevision=authored->revision;
        const auto source=snapshot(root,authored);

        // Independent authored viewport sentinel and two real preview contexts.
        studio::StudioScene mainScene(device());
        mainScene.setShotCamera(4,1,4,12,.5f,.3f);
        const auto originalCamera=mainScene.cameraState();
        const auto originalFrames=mainScene.framesDrawn();
        unsigned devices=0;
        Preview renderer([&]{++devices;return device();});
        Preview::Camera left;left.x=2;left.y=.6;left.z=4;left.distance=3.0;left.pitch=25;left.ortho=true;
        auto right=left;right.x=6;
        const auto a=renderer.open(11,source.document,left),b=renderer.open(22,source.document,right);
        auto ta=renderer.submit(11,a,160,160,source),tb=renderer.submit(22,b,160,160,source);
        require(ta&&tb,"Two concurrent frames not admitted");
        require(!renderer.submit(11,a,160,160,source),"Duplicate in-flight frame admitted");
        settle(renderer);
        require(devices==2,"Expected two independently created native GPU devices");
        require(renderer.take(999).empty(),"Cross-owner output disclosure");
        require(!renderer.submit(11,a,160,160,source),"Unread frame failed to apply backpressure");
        const auto first=take(renderer,11,*ta),second=take(renderer,22,*tb);
        verifyPixels(first);verifyPixels(second);
        require(dominant(first.pixels.rgba,0)>128,"Red textured cube absent from camera A");
        require(dominant(second.pixels.rgba,1)>128,"Green sphere absent from camera B");
        require(first.pixels.rgba!=second.pixels.rgba,"Camera outputs identical");
        const auto leftPick=renderer.pick(11,a,first.frame.ticket,first.frame.generation,.5,.5);
        const auto rightPick=renderer.pick(22,b,second.frame.ticket,second.frame.generation,.5,.5);
        require(leftPick.getBool("available")&&leftPick.getBool("hit")&&leftPick.getStr("entityId")=="red","Camera A picking mismatch: "+leftPick.dump(-1));
        require(rightPick.getBool("available")&&rightPick.getBool("hit")&&rightPick.getStr("entityId")=="green","Camera B picking mismatch: "+rightPick.dump(-1));
        bool denied=false;
        try{(void)renderer.pick(22,a,first.frame.ticket,first.frame.generation,.5,.5);}
        catch(const std::invalid_argument&){denied=true;}
        require(denied,"Cross-owner pick admitted");
        require(!renderer.pick(11,a,first.frame.ticket,first.frame.generation+1,.5,.5).getBool("available"),"Wrong pick generation admitted");

        // A successful queued frame must not leak pixels after an external
        // texture edit. The replacement is deliberately the same byte size.
        ta=renderer.submit(11,a,160,160,source);require(bool(ta),"Texture resubmit rejected");settle(renderer);
        const auto texturePath=root/"content"/"red.tga";
        const auto oldStamp=fs::last_write_time(texturePath);
        writeTexture(texturePath,true);
        fs::last_write_time(texturePath,oldStamp+std::chrono::seconds(5));
        const auto stale=take(renderer,11,*ta);
        require(!stale.error.empty()&&stale.pixels.rgba.empty(),"Stale texture pixels published");
        ta=renderer.submit(11,a,160,160,source);require(bool(ta),"Texture reload rejected");settle(renderer);
        const auto reloaded=take(renderer,11,*ta);verifyPixels(reloaded);
        require(dominant(reloaded.pixels.rgba,2)>128,"Blue replacement texture absent");
        require(reloaded.pixels.rgba!=first.pixels.rgba,"Texture reload did not change pixels");

        // A ready result becomes stale when the camera generation changes.
        ta=renderer.submit(11,a,160,160,source);require(bool(ta),"Resubmit rejected");settle(renderer);
        renderer.update(11,a,source.document,right);
        require(renderer.take(11).empty(),"Old camera pixels published");
        require(!renderer.pick(11,a,first.frame.ticket,first.frame.generation,.5,.5).getBool("available"),"Stale camera pick admitted");
        ta=renderer.submit(11,a,160,160,source);require(bool(ta),"Updated camera rejected");
        renderer.service();
        require(renderer.submittedCount()==1&&renderer.inFlightCount()==1,
                "Close fixture must reach post-submission, pre-retirement state");
        renderer.close(11,a);settle(renderer);
        require(renderer.take(11).empty(),"Closed session published a frame");
        require(renderer.submittedCount()==0,"Closed ticket retained after retirement");
        // The surviving owner must still be able to render its own camera.
        tb=renderer.submit(22,b,160,160,source);require(bool(tb),"Surviving owner rejected");
        settle(renderer);
        const auto surviving=take(renderer,22,*tb);verifyPixels(surviving);
        require(surviving.frame.camera==right&&dominant(surviving.pixels.rgba,1)>128,
                "Closing camera A disturbed camera B");
        renderer.closeOwner(22);settle(renderer);

        // Authored planet terrain uses the real shared surface preparation.
        auto planet=std::make_shared<editor::MapDoc>();planet->reset(4,4);
        planet->path=(root/"maps"/"planet.json").string();
        editor::DocBody body;body.id="world";body.faceSize=4;
        body.cells.assign(6*4*4,'.');body.levels.assign(6*4*4,0);body.corners.assign(6*5*5,0);
        body.meta=Json::parse(R"({"radius":16})");body.faceExtra.resize(6);
        planet->data.bodies.push_back(std::move(body));
        planet->data.worldExtra.set("start",Json::string("world"));
        const auto planetSource=snapshot(root,planet);
        Preview::Camera orbit;orbit.distance=55;orbit.pitch=30;
        const auto globe=renderer.open(33,planetSource.document,orbit);
        const auto tg=renderer.submit(33,globe,160,160,planetSource);require(bool(tg),"Planet frame rejected");
        settle(renderer);const auto globeFrame=take(renderer,33,*tg);verifyPixels(globeFrame);
        renderer.closeOwner(33);settle(renderer);

        // Game model roots: an authored models/ path (not under content/) must
        // render in an independent preview like the game and the main Scene;
        // paths escaping the project and symlinked roots must still fail closed.
        {
            fs::create_directories(root/"models");
            {
                std::ofstream obj(root/"models"/"box.obj");
                obj<<"v -.5 0 -.5\nv .5 0 -.5\nv .5 1 -.5\nv -.5 1 -.5\nv -.5 0 .5\nv .5 0 .5\nv .5 1 .5\nv -.5 1 .5\n"
                     "f 1 3 2\nf 1 4 3\nf 5 6 7\nf 5 7 8\nf 1 2 6\nf 1 6 5\nf 4 7 3\nf 4 8 7\nf 1 5 8\nf 1 8 4\nf 2 3 7\nf 2 7 6\n";
                require(bool(obj),"Failed to write models/ fixture");
            }
            const auto modelMap=[&](const char* asset){
                auto doc=std::make_shared<editor::MapDoc>();
                doc->reset(8,8);doc->path=(root/"maps"/"models-root.json").string();
                doc->data.entities.push_back(primitive("box",2,(std::string(R"({"components":{"StaticModel":{"asset":")")+asset+
                    R"(","materials":{"*":{"color":[1,0,0,1],"unlit":true}}}}})").c_str()));
                return snapshot(root,doc);
            };
            const auto renderMap=[&](Preview::Id owner,const Preview::Snapshot& snap){
                const auto session=renderer.open(owner,snap.document,left);
                const auto ticket=renderer.submit(owner,session,160,160,snap);
                require(bool(ticket),"models/ preview frame not admitted");
                settle(renderer);auto frame=take(renderer,owner,*ticket);
                renderer.closeOwner(owner);settle(renderer);
                return frame;
            };
            const auto models=renderMap(55,modelMap("models/box.obj"));
            require(models.error.empty(),"models/ model rejected by preview: "+models.error);
            verifyPixels(models);
            require(dominant(models.pixels.rgba,0)>128,"models/ model absent from preview");
            const auto escape=renderMap(56,modelMap("../box.obj"));
            require(!escape.error.empty()&&escape.pixels.rgba.empty(),"Model path escaping the project published pixels");
            std::error_code linkError;
            fs::create_directory_symlink(root/"models",root/"linked",linkError);
            if(!linkError){
                const auto linked=renderMap(57,modelMap("linked/box.obj"));
                require(!linked.error.empty()&&linked.pixels.rgba.empty(),"Symlinked model root published pixels");
            }
            if(argc==2){
                const fs::path output=argv[1];fs::create_directories(output);
                require(render::cameraWritePngRgba8((output/"preview-models-root.png").string(),160,160,models.pixels.rgba),"Evidence write failed");
            }
        }

        // Strict material failure: no successful pixels for a missing texture.
        fs::remove(root/"content"/"red.tga");
        const auto missing=renderer.open(44,source.document,left);
        const auto tm=renderer.submit(44,missing,160,160,source);require(bool(tm),"Missing asset frame not admitted");
        settle(renderer);const auto failure=take(renderer,44,*tm);
        require(!failure.error.empty()&&failure.pixels.rgba.empty(),"Missing texture published successful pixels");
        renderer.closeOwner(44);settle(renderer);
        require(renderer.shutdown(),"Native GPU retirement failed");
        require(mainScene.previewResourcesIdle(),"Authored viewport device not idle");
        const auto camera=mainScene.cameraState();
        require(camera.target.x==originalCamera.target.x&&camera.target.y==originalCamera.target.y&&
                camera.target.z==originalCamera.target.z&&camera.yaw==originalCamera.yaw&&
                camera.pitch==originalCamera.pitch&&camera.distance==originalCamera.distance&&
                mainScene.framesDrawn()==originalFrames,"Independent previews changed authored viewport");
        require(authored->revision==originalRevision&&authored->toJsonText()==original,"Independent previews mutated map");

        if(argc==2){
            const fs::path output=argv[1];fs::create_directories(output);
            require(render::cameraWritePngRgba8((output/"preview-a.png").string(),160,160,first.pixels.rgba)&&
                    render::cameraWritePngRgba8((output/"preview-b.png").string(),160,160,second.pixels.rgba)&&
                    render::cameraWritePngRgba8((output/"preview-reloaded.png").string(),160,160,reloaded.pixels.rgba)&&
                    render::cameraWritePngRgba8((output/"preview-surviving.png").string(),160,160,surviving.pixels.rgba)&&
                    render::cameraWritePngRgba8((output/"preview-planet.png").string(),160,160,globeFrame.pixels.rgba),"Evidence write failed");
        }
        std::cout<<"Studio independent native GPU preview PASS\n";return 0;
    }catch(const std::exception& e){std::cerr<<"Studio independent native GPU preview FAIL: "<<e.what()<<"\n";return 1;}
}

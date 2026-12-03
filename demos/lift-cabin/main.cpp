#include "engine/buildings/BuildingLiftPresentation.h"
#include "engine/render/Renderer3D.h"
#include "engine/platform/Platform.h"
#include <fstream>
#include <iostream>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

using namespace aiverse;
using namespace aiverse::building;
using namespace aiverse::lib::systems;
namespace {
BuildingCirculationHost host;
BuildingLiftVisualAssets assets;
render::Renderer3D renderer;
gfx::Device* device=nullptr;
uint32_t feature=0;
float width=0,depth=0;
#ifdef __EMSCRIPTEN__
bool paused=false;
double remainingMs=0;
#endif
void check(bool ok,const char* message){
    if(!ok){std::cerr<<message<<std::endl;std::exit(1);}
}
std::string read(const std::string& path){
    std::ifstream f(path,std::ios::binary);
    check(bool(f),"Cannot read lift assets");
    return {std::istreambuf_iterator<char>(f),{}};
}
void prepare(const std::string& root){
    RuntimeBuildingGenerator gen;
    std::string error;
    check(gen.registerStyleJson(read(root+"/building-styles/scifi.json"),&error),"Invalid style");
    const auto recipe=readFunctionalBuildingRecipe(Json::parse(read(root+"/building-recipes/vertical-circulation.json")));
    const auto generated=gen.generateRecipe("scifi",recipe);
    check(host.initialize(generated,{},0,&error)&&host.lifts().size()==1,"Invalid layout");
    feature=host.lifts().begin()->first;
    width=recipe.width;
    depth=recipe.depth;
    auto style=*gen.style("scifi");
    auto& plate=style.materials.at(style.structure.plate>=0?style.structure.plate:style.shell);
    plate.color={.94f,.53f,.19f};
    plate.metallic=.08f;
    plate.emissive={.12f,.04f,.01f};
    assets=makeBuildingLiftVisualAssets(host,style);
    auto& door=assets.leaves.at(feature).model->materials.front();
    door.baseColor={.24f,.59f,.94f,1};
    door.emissive={.02f,.06f,.12f};
}
}
#ifdef __EMSCRIPTEN__
extern "C" EMSCRIPTEN_KEEPALIVE void control(int action){
    if(action==2)paused=!paused;
    else if(action==0||action==1){host.callLift(feature,uint32_t(action));paused=false;}
}
#endif

int aiverseMain(int argc,char** argv){
    static std::string root;
#ifdef __EMSCRIPTEN__
    (void)argc;(void)argv;root="/content";
#else
    if(argc!=3)return 2;
    root=argv[1];
    static std::string prefix=argv[2];
    static int captures=0,tick=0;
#endif
    platform::AppConfig cfg;
    cfg.width=512;cfg.height=512;cfg.highDpi=false;cfg.title="AIVERSE · Lift";
    platform::AppCallbacks cb;
    cb.init=[](gfx::Device& dev){
        device=&dev;
        prepare(root);
        check(renderer.init(dev),"Renderer unavailable");
        check(render::uploadModel(dev,*assets.platforms.at(feature)),"Cabin upload failed");
        check(render::uploadModel(dev,*assets.leaves.at(feature).model),"Door upload failed");
    };
    cb.frame=[](gfx::Device& dev,double dt){
#ifdef __EMSCRIPTEN__
        if(!paused)remainingMs+=std::min(dt,0.1)*1000.;
        while(remainingMs>=10.){host.advance(10);remainingMs-=10.;}
#else
        (void)dt;
        if(captures==4){platform::requestQuit();return;}
        if(tick==1)check(host.callLift(feature,1),"Lift request failed");
        if(tick>0)host.advance(50);
        check(tick<180,"Capture timeout");
#endif
        auto frame=buildingLiftVisualFrame(host,buildingLiftVisualDoorLayout(host),width,depth,{},0);
        check(frame.valid&&frame.platforms.size()==1&&frame.doorLeaves.size()==4,"Missing lift poses");
        const auto& lift=host.lifts().at(feature);
        const auto& pose=lift.platformPose();
        const auto target=buildingLocalToWorld((pose.x0+pose.x1)*.5f,
            float(*lift.floorHeightMm(0)+*lift.floorHeightMm(1))/2000.f+1.15f,
            (pose.z0+pose.z1)*.5f,width,depth,{},0);
        auto point=[](Vec3 p){return render::float3{float(p.x.toDouble()),float(p.y.toDouble()),float(p.z.toDouble())};};
        render::Camera camera;
        camera.target=point(target);camera.distance=16;camera.yaw=2.42f;camera.pitch=.32f;
        camera.ortho=true;camera.orthoHalfHeightOverride=5.6f;
        renderer.beginScene(camera,platform::framebufferWidth(),platform::framebufferHeight());
        auto draw=[&](const render::Model& model,Vec3 position){
            render::ModelDraw cmd;
            cmd.model=&model;cmd.world=render::mat4::translate(point(position));
            renderer.drawModel(cmd);
        };
        draw(*assets.platforms.at(feature),frame.platforms.front().worldPosition);
        for(const auto& leaf:frame.doorLeaves)draw(*assets.leaves.at(feature).model,leaf.worldPosition);
        gfx::PassDesc pass;
        pass.clearColor[0]=.013f;pass.clearColor[1]=.016f;pass.clearColor[2]=.023f;
        renderer.render(pass);
#ifdef __EMSCRIPTEN__
        const auto& state=lift.snapshot();
        EM_ASM({window.liftStatus($0,$1,$2);},int(state.phase),state.currentFloor,int(paused));
#else
        if(tick==0||tick==7||tick==62||tick==135)
            dev.captureNextFrame([id=tick](int w,int h,std::vector<uint8_t> rgba){
                check(rgba.size()==size_t(w*h*4),"Bad readback");
                std::ofstream f(prefix+std::to_string(id)+".ppm",std::ios::binary);
                f<<"P6\n"<<w<<" "<<h<<"\n255\n";
                for(size_t i=0;i<rgba.size();i+=4)f.write(reinterpret_cast<const char*>(&rgba[i]),3);
                check(f.good(),"Cannot save frame");
                ++captures;
            });
        ++tick;
#endif
        dev.endPass();
    };
    cb.shutdown=[]{
        check(device->waitForResourceIdle(),"GPU busy");
        renderer.shutdown();
        render::releaseModel(*device,*assets.platforms.at(feature));
        render::releaseModel(*device,*assets.leaves.at(feature).model);
        assets={};
    };
    return platform::run(cfg,cb);
}

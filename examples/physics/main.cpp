#include "engine/physics/World.h"
#include "engine/platform/Platform.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/FlatWindow.h"
#include "engine/i18n/Localization.h"
#include <algorithm>
#include <cstdio>
using namespace nemi;
using namespace nemi::render;
namespace {
Json content(const std::string& path){std::string s;if(!platform::readContentFile(path,s))throw JsonError("Cannot read "+path);return Json::parse(s);}
struct Sandbox {
    Json scene;
    std::unique_ptr<physics::World> world;
    Renderer3D renderer;
    FlatWindow gui;
    Camera camera;
    i18n::Localization loc;
    std::vector<Mesh> meshes;
    gfx::Device* device=nullptr;
    bool paused=false;
    double accumulator=0;
    std::string snapshot,error,language;
    void init(gfx::Device& d){
        device=&d;scene=content(std::string(NEMI_SOURCE_DIR)+"/examples/physics/scene.json");
        world=std::make_unique<physics::World>(scene);
        for(auto lang:{"en","ru"})loc.addTable(lang,content(std::string(NEMI_SOURCE_DIR)+"/engine/assets/lang/"+lang+".json"));
        loc.setLanguage(language.empty()?i18n::negotiate(i18n::systemLanguages(),{"en","ru"},"en"):language);
        renderer.init(d);renderer.setShadowQuality(ShadowQuality::Medium);gui.init(d,NEMI_SOURCE_DIR "/engine/assets/fonts/ui.ttf",16);
        camera.target={0,2,0};camera.distance=25;camera.pitch=.55f;camera.yaw=.25f;
        for(auto& o:world->objects()){
            MeshBuilder m;m.color(rgbaf({o.color.x,o.color.y,o.color.z,1}));
            if(o.shape=="box")m.box({0,0,0},{o.size.x,o.size.y,o.size.z});
            else if(o.shape=="sphere")m.sphere({0,0,0},o.size.x,16,24);
            else {m.cylinder({0,-o.size.y,0},o.size.x,o.size.y*2,24);m.sphere({0,-o.size.y,0},o.size.x,12,24);m.sphere({0,o.size.y,0},o.size.x,12,24);}
            meshes.push_back(m.upload(d));
        }
    }
    bool button(const char* key){return gui.button(loc.tr(key));}
    void frame(gfx::Device& d,double dt){
        // Presentation accumulator is local to the sandbox, never RTS game logic.
        if(!paused){accumulator+=std::min(dt,.1);while(accumulator>=1.0/world->tickRate()){world->step();accumulator-=1.0/world->tickRate();}}
        d.beginFrame(platform::framebufferWidth(),platform::framebufferHeight());gui.newFrame();
        renderer.beginScene(camera,d.framebufferWidth(),d.framebufferHeight());
        for(size_t i=0;i<meshes.size();++i){auto t=b3Body_GetTransform(world->objects()[i].body);renderer.drawMesh(meshes[i],mat4::trs({t.p.x,t.p.y,t.p.z},{t.q.v.x,t.q.v.y,t.q.v.z,t.q.s},{1,1,1}),{1,1,1,1});}
        auto a=b3Body_GetPosition(world->find("anchor")->body),b=b3Body_GetPosition(world->find("pendulum")->body);
        renderer.line({a.x,a.y,a.z},{b.x,b.y,b.z},rgba(255,210,110));
        gfx::PassDesc pass;pass.clearColor[0]=.07f;pass.clearColor[1]=.09f;pass.clearColor[2]=.13f;renderer.render(pass);
        gui.nextPlace(16,16,true);
        if(gui.begin(loc.tr("physicsDemo.title"),gui.Fits)){
        gui.label(loc.tr("physicsDemo.description"));
        gui.label(loc.tr("physicsDemo.tick",i18n::Args().num("tick",world->tick())));
        if(button(paused?"physicsDemo.resume":"physicsDemo.pause"))paused=!paused;
        gui.sameLine();if(button("physicsDemo.reset")){world=std::make_unique<physics::World>(scene);accumulator=0;}
        if(button("physicsDemo.launch"))world->impulse("ball",{1500,5000,0});
        if(button("physicsDemo.save"))snapshot=world->save();
        const bool saved=!snapshot.empty();
        gui.sameLine();if(!saved)gui.off(true);if(button("physicsDemo.restore")){world->restore(snapshot,&error);accumulator=0;}if(!saved)gui.off(false);
        gui.slider(loc.tr("physicsDemo.orbit"),&camera.yaw,-3.14f,3.14f);
        gui.slider(loc.tr("physicsDemo.zoom"),&camera.distance,15,40);
        if(!error.empty())gui.label(error);
        }
        gui.end();gui.render();d.endPass();d.endFrame();
    }
    void shutdown(){for(auto& m:meshes){device->destroyBuffer(m.vb);device->destroyBuffer(m.ib);}gui.shutdown();renderer.shutdown();world.reset();}
};
Sandbox demo;
}
int nemiMain(int argc,char** argv){
    if(argc==3&&std::string(argv[1])=="--lang")demo.language=argv[2];
    platform::AppConfig cfg;cfg.title="Nemi — Box3D";cfg.width=1280;cfg.height=800;
    platform::AppCallbacks cb;cb.init=[](gfx::Device& d){demo.init(d);};cb.frame=[](gfx::Device& d,double dt){demo.frame(d,dt);};
    cb.event=[](const platform::Event& e){demo.gui.handleEvent(e);};cb.shutdown=[](){demo.shutdown();};
    return platform::run(cfg,cb);
}

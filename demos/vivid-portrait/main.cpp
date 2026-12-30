// Web host for the existing VIVID authoring API. The page forwards normalized
// controls. Renderer3D owns the canvas, meshes, camera and material graphs.
#include "engine/character/vivid/HumanFaceShape.h"
#include "engine/core/ECS.h"
#include "engine/character/vivid/FaceWeather.h"
#include "engine/character/vivid/FaceContact.h"
#include "engine/character/vivid/ActorMouth.h"
#include "engine/character/vivid/HumanPreviewAnimation.h"
#include "engine/physis/PhysisEnvironment.h"
#include "engine/fluid/LiquaMesh.h"
#include "engine/platform/input/InputFlowCore.h"
#include "engine/platform/Platform.h"
#include "engine/render/Renderer3D.h"
#include <emscripten.h>
#include <fstream>
#include <stdexcept>
using namespace nemi;
namespace flow=nemi::lib::gameplay::inputflow;
namespace {
flow::InputFlow inputs;
constexpr const char* actions[]={"Age","Cheek","Wetness","Light","Temperature","Expression",
                                "StartX","StartY","PointerX","PointerY","Hold"};
constexpr const char* expressions[]={"idle","smile","anger","surprise"};
struct Settings { float age=34,pressure=0,wetness=0,light=0,celsius=20; int expression=0;
    int side=0;
    vivid::CheekTouch grip{};
};
struct Contact {
    std::array<vivid::CheekMotion,2> cheeks;
    std::array<render::float3,2> uploaded{};
    std::array<bool,2> present{};
};
World scene;
Entity subject;
render::Renderer3D renderer;
gfx::Device* device=nullptr;
std::unique_ptr<render::Model> original,visible;
vivid::HumanAppearance profile;
vivid::ActorMouth overrides;
bool dirty=true;
bool readFile(const std::string& path,std::string& bytes){
    std::ifstream file("/"+path,std::ios::binary|std::ios::ate);
    if(!file)return false;
    bytes.resize(size_t(file.tellg()));
    file.seekg(0);
    return bool(file.read(bytes.data(),bytes.size()));
}
void refresh(){
    auto& settings=scene.get<Settings>(subject);
    static Settings applied;
    auto& contact=scene.get<Contact>(subject);
    bool moved=settings.side!=applied.side;
    for(int i=0;i<2;++i){
        const auto& stream=contact.cheeks[i];
        moved|=bool(stream.remaining)!=contact.present[i] ||
               length(stream.sample.offset-contact.uploaded[i])>.00001f;
    }
    if(visible && !moved && settings.age==applied.age && settings.pressure==applied.pressure &&
       settings.wetness==applied.wetness && settings.light==applied.light && settings.celsius==applied.celsius){
        dirty=false;
        return;
    }
    auto look=profile;
    look.values["portrait.age"]=settings.age;
    look.values["portrait.pressLeft"]=settings.pressure;
    // Preview the same three-second exposure from the original sample on every edit.
    physis::EnvironmentalResponse air;
    air.temperature=Real::fromInt(int(std::round(settings.celsius)));
    air.humidity=Real::fromRatio(1,2);
    vivid::FaceWeather surface;
    surface.film=settings.wetness;
    for(int tick=0;tick<360;++tick)surface=vivid::stepFaceWeather(surface,air,{},1);
    if(!visible || applied.wetness!=settings.wetness || applied.celsius!=settings.celsius)
        scene.get<vivid::FaceWeather>(subject)=surface;
    look.values["skin.wetness"]=0;
    look=vivid::weatherLook(look,surface);
    look.values["portrait.light"]=settings.light;
    if(!visible){
        auto images=std::move(original->images);
        visible=std::make_unique<render::Model>(*original);
        visible->images=std::move(images);
        vivid::applyHumanAppearance(*visible,look);
        overrides.bind(*visible);
        if(!render::uploadModel(*device,*visible) || !visible->vb.valid() || visible->geometryPoolPage)
            throw std::runtime_error("Dedicated portrait upload failed");
    }else{
        // Use the Studio preview contract. Keep the texture and index handles.
        if(moved || settings.age!=applied.age || settings.pressure!=applied.pressure){
            auto work=std::make_unique<render::Model>(*original);
            vivid::HumanFaceShape selection;
            selection.meshes={"VividHead"};
            auto geometry=look;
            if(contact.cheeks[0].remaining)geometry.values["portrait.pressLeft"]=0;
            auto shape=vivid::resolveHumanAge(selection,&geometry);
            for(int i=0;i<2;++i){
                const auto& stream=contact.cheeks[i];
                if(stream.remaining)vivid::appendCheekContact(shape,stream.sample,i==0);
                contact.present[i]=stream.remaining!=0;
                contact.uploaded[i]=stream.sample.offset;
            }
            vivid::applyHumanFaceShape(*work,shape);
            if(!device->waitForResourceIdle())device->waitIdle();
            device->updateBuffer(visible->vb,work->vertices.data(),
                                 work->vertices.size()*sizeof(render::ModelVertex));
            visible->boundsMin=work->boundsMin;
            visible->boundsMax=work->boundsMax;
            visible->markGeometryChanged();
        }
        if(settings.side!=applied.side || settings.age!=applied.age || settings.pressure!=applied.pressure ||
           settings.wetness!=applied.wetness || settings.light!=applied.light || settings.celsius!=applied.celsius){
            if(settings.side)look.values[settings.side>0?"portrait.pressLeft":"portrait.pressRight"]=1;
            visible->materials=original->materials;
            vivid::applyHumanAppearance(*visible,look);
            visible->markMaterialChanged();
        }
        renderer.invalidateModelCachesFor(visible.get());
    }
    applied=settings;
    dirty=false;
}
}
extern "C" EMSCRIPTEN_KEEPALIVE void portraitInput(int slot,float value){
    if(!device || slot<0 || slot>=int(std::size(actions)) || !std::isfinite(value))return;
    inputs.setControl({flow::Device::Touch,slot},std::clamp(value,0.f,1.f));
    dirty=true;
}
int nemiMain(int,char**){
    platform::AppConfig cfg;
    cfg.width=640;cfg.height=640;cfg.highDpi=false;cfg.title="VIVID";
    platform::AppCallbacks cb;
    cb.init=[](gfx::Device& dev){
        device=&dev;
        subject=scene.create();
        scene.add<Settings>(subject);
        scene.add<Contact>(subject);
        scene.add<vivid::FaceWeather>(subject);
        flow::InputContext panel{"Portrait"};
        for(int i=0;i<int(std::size(actions));++i){
            inputs.defineAction({actions[i],flow::ValueType::Axis1D});
            panel.bind(actions[i],{flow::Device::Touch,i});
        }
        if(!inputs.registerContext(panel)||!inputs.activateContext("Portrait"))
            throw std::runtime_error("InputFlow setup failed");
        portraitInput(0,26.f/82.f);
        portraitInput(3,.5f);
        portraitInput(4,40.f/60.f);
        std::string data;
        if(!readFile("iris.json",data))throw std::runtime_error("Missing portrait look");
        profile=vivid::HumanAppearance::fromJson(Json::parse(data));
        original=render::loadModel("iris-short.gltf",readFile);
        if(!original||!renderer.init(dev))throw std::runtime_error("Portrait initialization failed");
        vivid::HumanFaceShape identity;
        identity.meshes={"VividHead"};
        identity.identities["iris"]=1.f;
        vivid::applyHumanFaceShape(*original,identity);
        render::prepareModelUpload(*original);
        renderer.setShadowQuality(render::ShadowQuality::Off);
        renderer.lighting.fogDensity=0;
        renderer.lighting.sunDir={.25f,.4f,1};
        renderer.lighting.sunIntensity=1.35f;
    };
    cb.frame=[](gfx::Device& dev,double dt){
        const bool changed=dirty;
        if(changed){
            inputs.update(float(dt));
            auto axis=[](int i){return inputs.state(actions[i])->value.x;};
            scene.get<Settings>(subject)={8+82*axis(0),axis(1),axis(2),2*axis(3)-1,60*axis(4)-20,int(std::round(3*axis(5)))};
            auto& current=scene.get<Settings>(subject);
            if(axis(10)>.5f)current.side=vivid::portraitTouch({axis(6),axis(7)},{axis(8),axis(9)},current.grip);
        }
        const auto& current=scene.get<Settings>(subject);
        const auto frame=vivid::humanPreviewExpressionFrame(expressions[current.expression],0);
        auto& contact=scene.get<Contact>(subject);
        bool stepped=false;
        for(int i=0;i<2;++i){
            auto touch=vivid::CheekTouch{i==0?current.pressure:0.f};
            if(current.side==(i==0?1:-1))touch=current.grip;
            stepped|=vivid::advanceCheek(contact.cheeks[i],touch,frame,i==0,dt);
        }
        if(changed || stepped)refresh();
        render::Camera camera;
        camera.target={0,-.015f,0};camera.distance=.42f;camera.zNear=.01f;
        camera.pitch=0;camera.yaw=0;
        renderer.beginScene(camera,platform::framebufferWidth(),platform::framebufferHeight());
        render::ModelDraw draw;
        draw.model=visible.get();
        draw.world=render::mat4::identity();
        auto& weather=scene.get<vivid::FaceWeather>(subject);
        vivid::advanceFaceRunoff(weather.runoff,weather.film,weather.frost,weather.wind.x,std::clamp(dt,0.,.1));
        // Dry skin has two pressure lanes. Wet skin keeps its runoff coordinates.
        const int skin=visible->findMaterial("Skin");
        render::float2 originalPressure{};
        if(skin>=0){
            auto& m=visible->materials[skin];
            originalPressure={m.fixedLight.x,m.fixedLight.y};
            if(m.humanProfile.y<=.06f){
                if(contact.cheeks[0].remaining)m.fixedLight.x=contact.cheeks[0].sample.blanch;
                if(contact.cheeks[1].remaining)m.fixedLight.y=contact.cheeks[1].sample.blanch;
            }
        }
        draw.materials=overrides.overrideFor(*visible,{},profile,&frame,0,&weather);
        renderer.drawModel(draw);
        gfx::PassDesc pass;
        pass.clearColor[0]=.012f;pass.clearColor[1]=.018f;pass.clearColor[2]=.032f;
        renderer.render(pass);
        dev.endPass();
        if(skin>=0){
            auto& row=visible->materials[skin].fixedLight;
            row.x=originalPressure.x;row.y=originalPressure.y;
        }
        if(changed || stepped)EM_ASM({window.portraitReady($0,$1,$2);},
            current.age,current.side,contact.cheeks[0].remaining || contact.cheeks[1].remaining);
    };
    cb.shutdown=[]{
        renderer.shutdown();
        if(visible)render::releaseModel(*device,*visible);
        visible.reset();original.reset();device=nullptr;
    };
    return platform::run(cfg,cb);
}

// Web host for the existing VIVID authoring API. The page forwards normalized
// controls. Renderer3D owns the canvas, meshes, camera and material graphs.
#include "engine/character/vivid/HumanFaceShape.h"
#include "engine/core/ECS.h"
#include "engine/character/vivid/HumanPortraitGaze.h"
#include "engine/character/vivid/HumanPortraitHair.h"
#include "engine/character/vivid/HumanPortraitMotion.h"
#include "engine/character/vivid/HumanIdleFace.h"
#include "engine/character/vivid/FaceWeather.h"
#include "engine/character/vivid/FaceContact.h"
#include "engine/character/vivid/ActorMouth.h"
#include "engine/character/vivid/HumanPreviewAnimation.h"
#include "engine/physis/PhysisEnvironment.h"
#include "engine/fluid/LiquaMesh.h"
#include "engine/platform/input/InputFlowCore.h"
#include "engine/platform/Platform.h"
#include "engine/render/Renderer3D.h"
#include "PortraitCamera.h"
#include "engine/character/vivid/FaceDrips.h"
#include "engine/character/vivid/FaceDropEffect.h"
#include "engine/fx/SpectraBatchWorld.h"
#include "engine/character/vivid/HumanStudioLighting.h"
#include <emscripten.h>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <stdexcept>
using namespace nemi;
namespace flow=nemi::lib::gameplay::inputflow;
namespace {
#ifdef NEMI_PORTRAIT_MEASURED
constexpr bool studioPortrait=true;
#else
constexpr bool studioPortrait=false;
#endif
flow::InputFlow inputs;
constexpr const char* actions[]={"Age","Cheek","Wetness","Light","Temperature","Expression",
                                "StartX","StartY","PointerX","PointerY","Hold","Gaze","Blink","Idle","KeyAzimuth","FaceShape","Orbit","Zoom","Wind","JawOpen"};
constexpr const char* expressions[]={"idle","smile","anger","surprise"};
struct Settings { float age=34,pressure=0,wetness=0,light=0,celsius=20; int expression=0;
    float gaze=0,blink=0;
    bool idle=false;
    float keyDegrees=0;
    int sculpt=0;
    float orbit=16,zoom=1,wind=0,jawOpen=0;
    int side=0;
    vivid::CheekTouch grip{};
};
struct Contact {
    vivid::HumanPortraitBlink lids;
    vivid::HumanPortraitHair hair;
    vivid::HumanPortraitMotion motion;
    vivid::FaceDrips jaw;
    std::vector<vivid::FaceDeparture> releases;
    bool bust=false, fitted=studioPortrait;
    double elapsed=0;
    vivid::HumanFaceBrushPreview brushes;
    std::array<vivid::HumanFaceShape,3> sculpts;
    void capture(const render::Model& head,float age,const vivid::HumanFaceShape& shape,int sculpt){
        vivid::HumanFaceShape regions;
        regions.meshes={"VividHead"};
        regions.identities=shape.identities;
        regions.ageTargets=shape.ageTargets;
        regions.landmarks=sculpts.at(sculpt).landmarks;
        for(bool left:{false,true})vivid::appendCheekContact(regions,{},left,studioPortrait?age:0.f);
        brushes.capture(head,regions);
        const bool available=lids.bind(head,shape.ageTargets);
        EM_ASM({document.getElementById("lids").hidden=!$0;},available);
    }
    std::array<vivid::CheekMotion,2> cheeks;
    std::array<render::float3,2> uploaded{};
    std::array<bool,2> present{};
};
World scene;
Entity subject;
render::Renderer3D renderer;
spectra::BatchWorld spray;
int dropFx=-1;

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
void refresh(render::float3 viewer){
    auto& settings=scene.get<Settings>(subject);
    static Settings applied;
    auto& contact=scene.get<Contact>(subject);
    bool moved=false;
    for(int i=0;i<2;++i){
        const auto& stream=contact.cheeks[i];
        moved|=bool(stream.remaining)!=contact.present[i] ||
               length(stream.sample.offset-contact.uploaded[i])>.00001f;
    }
    if(visible && settings.sculpt==applied.sculpt && !moved && settings.orbit==applied.orbit && settings.idle==applied.idle && settings.gaze==applied.gaze && settings.age==applied.age && settings.pressure==applied.pressure &&
       settings.wind==applied.wind && settings.wetness==applied.wetness && settings.light==applied.light && settings.celsius==applied.celsius){
        dirty=false;
        return;
    }
    vivid::HumanFaceShape selection;
    selection.meshes={"VividHead"};
#ifdef NEMI_PORTRAIT_MEASURED
    selection=contact.sculpts.at(settings.sculpt);
#else
    selection.identities[NEMI_PORTRAIT_ID]=1.f;
#endif
    auto look=profile;
    look.values["portrait.age"]=settings.age;
    look.values["portrait.pressLeft"]=settings.pressure;
    // Preview the same three-second exposure from the original sample on every edit.
    physis::EnvironmentalResponse air;
    air.temperature=Real::fromInt(int(std::round(settings.celsius)));
    air.humidity=Real::fromRatio(1,2);
    air.wind.x=Real::fromInt(int(std::round(settings.wind)));
    vivid::FaceWeather surface;
    surface.film=settings.wetness;
    for(int tick=0;tick<360;++tick)surface=vivid::stepFaceWeather(surface,air,{},1,settings.age);
    if(!visible || applied.wind!=settings.wind || applied.wetness!=settings.wetness || applied.celsius!=settings.celsius || applied.age!=settings.age)
    {
        scene.get<vivid::FaceWeather>(subject)=surface;
        if(dropFx>=0)spray.clear();
    }
    look.values["skin.wetness"]=0;
    look=vivid::weatherLook(look,surface);
    look.values["portrait.light"]=settings.light;
    if(!visible){
        auto images=std::move(original->images);
        visible=std::make_unique<render::Model>(*original);
        visible->images=std::move(images);
        if(contact.fitted){
            auto initial=vivid::resolveHumanAge(selection,&look,original.get());
            contact.capture(*original,settings.age,initial,settings.sculpt);
            const auto bounds=contact.brushes.sample(initial.landmarks,visible->vertices);
            visible->boundsMin=bounds.first;
            visible->boundsMax=bounds.second;
        }else{
            vivid::applyHumanFaceShape(*visible,vivid::resolveHumanAge(selection,&look,original.get()));
        }
        if(!vivid::aimHumanPortraitEyes(*visible,contact.lids.fixation(viewer,settings.idle),settings.gaze))throw std::runtime_error("Missing portrait sockets");
        contact.lids.fitEyeMargins(*visible);
        vivid::applyHumanAppearance(*visible,look);
        if(contact.hair.bind(*visible,contact.lids))
            EM_ASM({document.getElementById("windControl").hidden=false;});
        if(contact.hair.available() && contact.motion.bind(*visible,contact.lids))
            EM_ASM({document.querySelector('label[for="expression"]').firstChild.textContent="Мимика ";});
        if(contact.motion.available() && visible->findMaterial("VIVID_OralCavity")>=0)
            EM_ASM({document.getElementById("jawControl").hidden=false;});
        overrides.bind(*visible,contact.motion.node());
        if(contact.fitted && !contact.jaw.bind(*visible))throw std::runtime_error("Portrait jaw strip missing");
        if(!render::uploadModel(*device,*visible) || !visible->vb.valid() || visible->geometryPoolPage)
            throw std::runtime_error("Dedicated portrait upload failed");
    }else{
        // Use the Studio preview contract. Keep the texture and index handles.
        if(settings.sculpt!=applied.sculpt || moved || settings.orbit!=applied.orbit || settings.idle!=applied.idle || settings.gaze!=applied.gaze || settings.age!=applied.age || settings.pressure!=applied.pressure){
            auto geometry=look;
            if(contact.cheeks[0].remaining)geometry.values["portrait.pressLeft"]=0;
            auto shape=vivid::resolveHumanAge(selection,&geometry,original.get());
            for(int i=0;i<2;++i){
                const auto& stream=contact.cheeks[i];
                if(stream.remaining)vivid::appendCheekContact(shape,stream.sample,i==0,studioPortrait?settings.age:0.f);
                contact.present[i]=stream.remaining!=0;
                contact.uploaded[i]=stream.sample.offset;
            }
            if(contact.fitted){
                if(settings.age!=applied.age || settings.sculpt!=applied.sculpt)
                    contact.capture(*original,settings.age,shape,settings.sculpt);
                const auto bounds=contact.brushes.sample(shape.landmarks,visible->vertices);
                visible->boundsMin=bounds.first;
                visible->boundsMax=bounds.second;
            }else{
                // Catalog proportion fields and pressure share one nonlinear pass.
                auto work=std::make_unique<render::Model>(*original);
                vivid::applyHumanFaceShape(*work,shape);
                visible->vertices.swap(work->vertices);
                visible->boundsMin=work->boundsMin;
                visible->boundsMax=work->boundsMax;
            }
            if(!vivid::aimHumanPortraitEyes(*visible,contact.lids.fixation(viewer,settings.idle),settings.gaze))throw std::runtime_error("Missing shaped sockets");
            contact.lids.fitEyeMargins(*visible);
            contact.jaw.pose(visible->vertices);
            if(!device->waitForResourceIdle())device->waitIdle();
            device->updateBuffer(visible->vb,visible->vertices.data(),
                                 visible->vertices.size()*sizeof(render::ModelVertex));
            visible->markGeometryChanged();
        }
        if(settings.age!=applied.age || settings.pressure!=applied.pressure ||
           settings.wind!=applied.wind || settings.wetness!=applied.wetness || settings.light!=applied.light || settings.celsius!=applied.celsius){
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
#ifdef NEMI_PORTRAIT_STUDIO_LIGHT
    // This portrait draws subpixel strand ribbons directly to the canvas.
    setenv("NEMI_WEB_CANVAS_MSAA","1",0);
    // Resolve fine strands at device density within the Web host budget.
    cfg.highDpi=true;
    setenv("NEMI_WEB_MAX_PIXELS","1638400",0);
#endif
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
        portraitInput(11,.5f);
        portraitInput(14,.5f);
        portraitInput(16,.7f);
        portraitInput(18,.5f);
        portraitInput(4,40.f/60.f);
        std::string data;
        if(!readFile("look.json",data))throw std::runtime_error("Missing portrait look");
        profile=vivid::HumanAppearance::fromJson(Json::parse(data));
#ifdef NEMI_PORTRAIT_MEASURED
        auto& sculpts=scene.get<Contact>(subject).sculpts;
        sculpts[0].meshes={"VividHead"};
        for(int i=1;i<=2;++i){
            if(!readFile(i==1?"roman.json":"miron.json",data))throw std::runtime_error("Missing face recipe");
            sculpts[i]=vivid::HumanFaceShape::fromJson(Json::parse(data));
            const auto& face=sculpts[i];
            if(!face.isPortraitLibrary() || !face.values.empty() || !face.identities.empty() ||
               face.landmarks.empty() || face.landmarks.size()>30)
                throw std::runtime_error("Expected a VividHead landmark recipe");
        }
        EM_ASM({document.getElementById("identity").hidden=false;});
#endif
        original=render::loadModel("portrait.gltf",readFile);
        if(!original||!renderer.init(dev))throw std::runtime_error("Portrait initialization failed");
        auto& contact=scene.get<Contact>(subject);
        contact.bust=original->findMaterial("Jersey")>=0;
        contact.fitted=studioPortrait || original->findMaterial("VIVID_TRANSFER_Skin")>=0;
        vivid::HumanPortraitHair::separate(*original);
        render::prepareModelUpload(*original);
        renderer.lighting.fogDensity=0;
#ifdef NEMI_PORTRAIT_STUDIO_LIGHT
        // Spread received key shadows on skin only. Preserve crisp eye
        // contact and fine ribbon silhouettes in the caster pass.
        for(auto& material:original->materials)
            if(material.name=="VIVID_AGE_Skin" || material.name=="VIVID_TRANSFER_Skin")material.shadowDiffusion=.012f;
        // Stable head-local bounds include the shoulders throughout aging.
        renderer.setShadowBounds({-.38f,-.54f,-.31f},{.38f,.16f,.10f});
        renderer.setMobileShadowFilter(false);
        renderer.setShadowQuality(render::ShadowQuality::High);
        if(!renderer.setShadowPrecision(.02f,.06f,.06f,.85f,12.f) ||
           !renderer.setShadowMapSize(2048))
            throw std::runtime_error("Portrait shadow map unavailable");
        renderer.lighting.shadowSoftness=.006f;
        EM_ASM({document.getElementById("keyControl").hidden=false;document.getElementById("lens").hidden=false;});
#else
        renderer.setShadowQuality(render::ShadowQuality::Off);
        renderer.lighting.sunDir={.25f,.4f,1};
        renderer.lighting.sunIntensity=1.35f;
#endif
    };
    cb.frame=[](gfx::Device& dev,double dt){
        const bool changed=dirty;
        if(changed){
            inputs.update(float(dt));
            auto axis=[](int i){return inputs.state(actions[i])->value.x;};
            scene.get<Settings>(subject)={8+82*axis(0),axis(1),axis(2),2*axis(3)-1,60*axis(4)-20,int(std::round(3*axis(5))),24*axis(11)-12,axis(12),axis(13)>.5f,120*axis(14)-60,int(std::round(2*axis(15)))};
            auto& current=scene.get<Settings>(subject);
            current.wind=std::round(70*axis(18)-35);
            current.jawOpen=axis(19);
            const bool wide=studioPortrait || scene.get<Contact>(subject).bust;
            render::float2 start{axis(6),axis(7)},end{axis(8),axis(9)};
#ifdef NEMI_PORTRAIT_STUDIO_LIGHT
            current.orbit=80*axis(16)-40;
            current.zoom=1+2*axis(17);
            if(axis(10)>.5f){
                const auto lens=portrait::view(wide,current.orbit,current.zoom);
                start=portrait::homePoint(lens,wide,start);
                end=portrait::homePoint(lens,wide,end);
            }
#endif
            if(axis(10)>.5f)current.side=vivid::portraitTouch(start,end,current.grip,wide);
        }
        auto& current=scene.get<Settings>(subject);
        auto frame=vivid::humanPreviewExpressionFrame(expressions[current.expression],0);
        auto& jaw=frame.values[size_t(vivid::Channel::JawOpen)];
        jaw=std::max(jaw,current.jawOpen);
        auto& contact=scene.get<Contact>(subject);
        contact.elapsed=current.idle?contact.elapsed+std::clamp(dt,0.,.1):0.;
        const float time=float(std::floor(contact.elapsed*120.)/120.);
        float blink=current.blink;
        bool stepped=false;
        if(current.idle){
            const float gaze=24*inputs.state(actions[11])->value.x-12+10*vivid::humanIdleGaze(time,42)[0];
            stepped=current.gaze!=gaze;
            current.gaze=gaze;
            blink=std::max(blink,vivid::humanIdleNaturalBlink(time,42));
        }
        for(int i=0;i<2;++i){
            auto touch=vivid::CheekTouch{i==0?current.pressure:0.f};
            if(current.side==(i==0?1:-1))touch=current.grip;
            stepped|=vivid::advanceCheek(contact.cheeks[i],touch,frame,i==0,dt);
        }
        render::Camera camera;
        camera.zNear=.01f;
#ifdef NEMI_PORTRAIT_STUDIO_LIGHT
        camera=portrait::view(studioPortrait || contact.bust,current.orbit,current.zoom);
        const auto rig=vivid::portraitLight(camera,current.keyDegrees);
#else
        camera.target={0,-.015f,0};camera.distance=.42f;
        camera.pitch=0;camera.yaw=0;
#endif
        if(changed || stepped)refresh(camera.eye());
        renderer.beginScene(camera,platform::framebufferWidth(),platform::framebufferHeight());
#ifdef NEMI_PORTRAIT_STUDIO_LIGHT
        vivid::applyPortraitSources(renderer,rig,{},1.f);
#endif
        render::ModelDraw draw;
        draw.model=visible.get();
        if(contact.lids.available())draw.flags|=render::kDrawKeepMorphPipeline;
        auto& weather=scene.get<vivid::FaceWeather>(subject);
        const float wet=weather.film*(1.f-weather.frost);
        draw.pose=contact.lids.sample(blink,wet);
        if(!contact.hair.step(weather.wind.x,wet,weather.frost,dt))
            throw std::runtime_error("Invalid portrait wind");
        draw.pose=contact.hair.overlay(draw.pose,contact.lids);
        draw.pose=contact.motion.overlay(draw.pose,frame,contact.lids,wet);
        draw.world=render::mat4::identity();
        const auto elapsed=std::clamp(dt,0.,.1);
        contact.releases.clear();
        vivid::advanceFaceRunoff(weather.runoff,weather.film,weather.frost,weather.wind.x,elapsed,
                                 current.age,contact.fitted?&contact.releases:nullptr);
        if(!contact.releases.empty() && dropFx<0){
            if(!spray.init(&dev) || (dropFx=spray.defineEffect(vivid::fallingDrop()))<0)
                throw std::runtime_error("Portrait drop initialization failed");
        }
        if(dropFx>=0){
            const int w=platform::framebufferWidth(),h=platform::framebufferHeight();
            const auto projection=camera.proj(float(w)/std::max(1,h),dev.info().clipDepthZeroToOne);
            spray.setView(camera,projection*camera.view(),w,h);
            for(const auto& drop:contact.releases){
                if(const auto point=contact.jaw.origin(drop))
                    spray.play(dropFx,*point,{0,-1,.1f});
            }
            spray.update(float(elapsed));
        }
        const auto& left=contact.cheeks[0];
        const auto& right=contact.cheeks[1];
        const render::float2 blanch{left.remaining?left.sample.blanch:-1.f,
                                    right.remaining?right.sample.blanch:-1.f};
        const std::span<const render::NodePose> posed=draw.pose?std::span<const render::NodePose>(*draw.pose):std::span<const render::NodePose>{};
        draw.materials=overrides.overrideFor(*visible,posed,profile,&frame,0,&weather,
                                              left.remaining || right.remaining?&blanch:nullptr);
        renderer.drawModel(draw);
        gfx::PassDesc pass;
#ifdef NEMI_PORTRAIT_STUDIO_LIGHT
        pass.clearColor[0]=.116f;pass.clearColor[1]=.116f;pass.clearColor[2]=.13f;
#else
        pass.clearColor[0]=.012f;pass.clearColor[1]=.018f;pass.clearColor[2]=.032f;
#endif
        renderer.render(pass);
        if(dropFx>=0)spray.draw();
        dev.endPass();
        if(changed || current.idle)EM_ASM({
            const canvas=document.getElementById("canvas");
            canvas.dataset.closure=$0;
            canvas.dataset.yaw=$1;
        },draw.pose?blink:0.f,current.gaze);
        if(changed || stepped)EM_ASM({window.portraitReady($0,$1,$2);},
            current.age,current.side,contact.cheeks[0].remaining || contact.cheeks[1].remaining);
    };
    cb.shutdown=[]{
        spray.shutdown();
        dropFx=-1;
        renderer.shutdown();
        if(visible)render::releaseModel(*device,*visible);
        visible.reset();original.reset();device=nullptr;
    };
    return platform::run(cfg,cb);
}

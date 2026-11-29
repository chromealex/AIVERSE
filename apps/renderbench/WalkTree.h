// Walk mode: a TerraWeave tree that grows, ages and dies on demand (presentation only).
// The life cycle is the engine's own: PlantEnvironment age/mature/lifespan ticks ->
// treeProfileAtGrowth (size + branching orders), treeCanopyAtAge (foliage),
// treeDeadwoodAtAge (shed twigs, broken limbs, snag) -> makeArborModel. Every age
// step is generated and uploaded ONCE at startup (geometry only: textures are
// borrowed from the exported tree asset) and swapped into the scene slot, so a
// slider drag never allocates or retires GPU memory mid-frame. Box3D colliders
// follow the visible trunk and limbs (TerraWeaveTreeLimbColliders) of each step.
//
// Host hooks (WalkHost owns one WalkTree and one WalkBar):
//   WalkTree::initialize(device, walk.tree JSON, SceneAssets&, physics::Scene*)
//   WalkTree::event(e)       keys: G play/pause, [ ] previous/next stage
//   WalkTree::update(dt)     playback + model swap + collider rebuild
//   WalkTree::drawControls() ImGui widgets for any bottom bar (stage buttons, age slider)
//   WalkTree::setAge(ticks), stages(), minAge()/maxAge()
//   WalkTree::release(device) before SceneAssets::release
#pragma once
#include "SceneAssets.h"
#include "engine/render/ImGuiLayer.h"
#include "engine/render/TerraWeaveModelAdapter.h"
#include "engine/world/TerraWeaveBotanicalAppearance.h"
#include "engine/world/TerraWeaveTreeLimbColliders.h"
#ifdef AIVERSE_BENCH_WALK
#include "engine/world/TerraWeaveTreeCollidersBox3D.h"
#endif
#include "imgui.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace aiverse::bench {

struct WalkTreeStage { std::string name; float ageTicks=0; };

struct WalkTree {
    bool enabled=false,playing=false;
    float age=100,speed=40;               // ticks, ticks per second while playing
    std::vector<WalkTreeStage> stageList;
    std::vector<float> stepAges;          // pre-generated ages (ascending)
    std::vector<std::unique_ptr<render::Model>> steps; // null at the step currently in the scene slot
    std::unique_ptr<render::Model> original;           // exported asset: owns the borrowed textures
    SceneAsset* slot=nullptr; size_t assetIndex=0;
    int shown=-1;
    const terraweave::TreePreset* preset=nullptr;
    uint64_t seed=0; float scale=1; render::float3 origin{};
    terraweave::PlantEnvironment environment;
    terraweave::TreeLimbColliderSettings colliderSettings;
    double generateMs=0; size_t colliderCount=0; uint32_t lastDeadwood=0,lastFoliage=0;
#ifdef AIVERSE_BENCH_WALK
    physics::Scene* physicsScene=nullptr;
    std::vector<physics::BodyHandle> bodies;
#endif

    float minAge()const{return stepAges.empty()?0:stepAges.front();}
    float maxAge()const{return stepAges.empty()?0:stepAges.back();}
    const std::vector<WalkTreeStage>& stages()const{return stageList;}
    void setAge(float ticks){age=std::clamp(ticks,minAge(),maxAge());}

    terraweave::PlantEnvironment environmentAt(float ticks)const{
        auto e=environment;e.ageTicks=uint64_t(std::max(0.f,ticks));return e;
    }
    terraweave::ArborMeshSettings meshAt(const terraweave::PlantEnvironment& e)const{
        auto mesh=terraweave::botanicalArborMeshSettings(*preset);
        terraweave::CanopyPhenology summer;
        mesh.leafCoveragePermille=terraweave::treeCanopyAtGrowth(*preset,e,summer);
        mesh.deadwoodPermille=terraweave::treeDeadwoodAtAge(e);
        return mesh;
    }

    // settings: {"asset": "terra/tree-4.gltf", "preset": "oak", "seed": "N", "scale": 0.58,
    //  "translation": [x,y,z], "matureTicks": 100, "lifespanTicks": 400, "maxAgeTicks": 500,
    //  "ageTicks": 100, "steps": 28, "collider": {"minRadiusCm": 5, "maxLowestPointCm": 450}}
    void initialize(gfx::Device& d,const Json& settings,SceneAssets& assets,void* physicsWorld) {
        const auto path=settings.getStr("asset");
        for(size_t i=0;i<assets.audit.size()&&i<assets.assets.size();++i)
            if(assets.audit[i].getStr("path")==path){slot=&assets.assets[i];assetIndex=i;}
        if(!slot)throw std::runtime_error("walk.tree: asset not loaded: "+path);
        preset=terraweave::findBotanicalPreset(settings.getStr("preset","oak"));
        if(!preset)throw std::runtime_error("walk.tree: unknown botanical preset");
        seed=std::stoull(settings.getStr("seed","2718"));
        scale=float(settings["scale"].toDouble(1));
        origin=SceneAssets::vector3(settings["translation"],{0,0,0});
        environment.matureTicks=uint64_t(settings["matureTicks"].toDouble(100));
        environment.lifespanTicks=uint64_t(settings["lifespanTicks"].toDouble(400));
        const float maxTicks=float(settings["maxAgeTicks"].toDouble(double(environment.lifespanTicks)*1.3));
        const int count=std::clamp(int(settings["steps"].toDouble(28)),2,96);
        speed=float(settings["ticksPerSecond"].toDouble(40));
        colliderSettings.minRadiusCm=int32_t(settings["collider"]["minRadiusCm"].toDouble(5));
        colliderSettings.maxLowestPointCm=int32_t(settings["collider"]["maxLowestPointCm"].toDouble(100000));
        const float mature=float(environment.matureTicks),life=float(environment.lifespanTicks);
        stageList={{"Росток",mature*.06f},{"Саженец",mature*.25f},{"Молодое",mature*.55f},{"Зрелое",mature},
                   {"Старое",life*.8f},{"Увядание",life*.95f},{"Отмирание",life*1.1f},{"Сухостой",maxTicks}};
        // Steps: dense while growing, then even through old age and death.
        const float first=mature*.04f;
        for(int i=0;i<count;++i) {
            const float f=float(i)/float(count-1);
            stepAges.push_back(f<.4f?first+(mature-first)*(f/.4f)*(f/.4f):mature+(maxTicks-mature)*(f-.4f)/.6f);
        }
        original=std::move(slot->model);
        const auto start=std::chrono::steady_clock::now();
        for(float ticks:stepAges)steps.push_back(build(d,ticks));
        generateMs=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();
        std::fprintf(stderr,"walk tree: %zu age steps of %s generated and uploaded in %.0f ms\n",steps.size(),std::string(preset->name).c_str(),generateMs);
#ifdef AIVERSE_BENCH_WALK
        physicsScene=static_cast<physics::Scene*>(physicsWorld);
#else
        (void)physicsWorld;
#endif
        enabled=true;
        const char* forced=std::getenv("AIVERSE_WALK_TREE_AGE");
        setAge(forced?float(std::atof(forced)):float(settings["ageTicks"].toDouble(mature)));
        playing=std::getenv("AIVERSE_WALK_TREE_PLAY")!=nullptr;
        show(nearestStep());
    }
    std::unique_ptr<render::Model> build(gfx::Device& d,float ticks)const {
        const auto e=environmentAt(ticks);
        const auto mesh=meshAt(e);
        auto model=terraweave::makeArborModel(terraweave::treeProfileAtGrowth(*preset,e,seed),seed,mesh);
        // Same PBR materials and GPU textures as the exported tree (borrowed, never released here).
        if(original->materials.size()>=2&&model->materials.size()==2) {
            model->materials.assign(original->materials.begin(),original->materials.begin()+2);
            model->images=original->images;
            for(auto& image:model->images){if(image.tex.valid())image.borrowedTexture=true;image.rgba.clear();}
            const float dead=float(mesh.deadwoodPermille)*.001f;
            const float aging=float(terraweave::plantAppearance(e).agingPermille)*.001f;
            auto& bark=model->materials[0].baseColor;   // weathered grey dead wood
            const float grey=(bark.x+bark.y+bark.z)/3.f*1.08f;
            bark={bark.x+(grey-bark.x)*dead*.8f,bark.y+(grey-bark.y)*dead*.8f,bark.z+(grey-bark.z)*dead*.8f,bark.w};
            auto& leaf=model->materials[1].baseColor;   // senescent leaves yellow and brown
            const render::float3 autumn{leaf.x*1.35f+.10f,leaf.y*.95f,leaf.z*.45f};
            leaf={leaf.x+(autumn.x-leaf.x)*aging,leaf.y+(autumn.y-leaf.y)*aging,leaf.z+(autumn.z-leaf.z)*aging,leaf.w};
            model->markMaterialChanged();
        }
        if(!render::uploadModel(d,*model))throw std::runtime_error("walk.tree: model upload failed: "+d.lastError());
        return model;
    }
    int nearestStep()const{
        int best=0;
        for(int i=1;i<int(stepAges.size());++i)if(std::abs(stepAges[size_t(i)]-age)<std::abs(stepAges[size_t(best)]-age))best=i;
        return best;
    }
    void show(int step) {
        if(step==shown||step<0||step>=int(steps.size()))return;
        if(shown>=0)std::swap(slot->model,steps[size_t(shown)]);   // previous step back to its cache slot
        std::swap(slot->model,steps[size_t(step)]);
        shown=step;
        const auto e=environmentAt(stepAges[size_t(step)]);
        const auto mesh=meshAt(e);lastDeadwood=mesh.deadwoodPermille;lastFoliage=mesh.leafCoveragePermille;
        rebuildColliders(e,mesh);
    }
    void rebuildColliders(const terraweave::PlantEnvironment& e,const terraweave::ArborMeshSettings& mesh) {
        const auto skeleton=terraweave::generateTree(terraweave::treeProfileAtGrowth(*preset,e,seed),seed,terraweave::TreeLOD::High);
        auto settings=colliderSettings;
        // Settings are world centimetres; the skeleton is unscaled.
        settings.minRadiusCm=std::max(1,int32_t(float(colliderSettings.minRadiusCm)/std::max(.01f,scale)));
        if(colliderSettings.maxLowestPointCm<100000)settings.maxLowestPointCm=int32_t(float(colliderSettings.maxLowestPointCm)/std::max(.01f,scale));
        const auto capsules=terraweave::treeLimbCapsules(skeleton,mesh,settings);
        colliderCount=capsules.size();
#ifdef AIVERSE_BENCH_WALK
        if(!physicsScene)return;
        for(auto h:bodies)if(physicsScene->valid(h))physicsScene->destroy(h);
        bodies.clear();
        for(const auto& c:capsules) {
            const auto body=physicsScene->create(terraweave::makeTreeLimbBox3DBody(c,scale*.01f,{origin.x,origin.y,origin.z}));
            if(body!=physics::kNoBody)bodies.push_back(body);
        }
#endif
    }
    bool event(const platform::Event& e) {
        if(!enabled||e.type!=platform::EventType::KeyDown||e.repeat)return false;
        using platform::Key;
        if(e.key==Key::G){playing=!playing;if(playing&&age>=maxAge()-.5f)age=minAge();return true;}
        if(e.key==Key::LeftBracket||e.key==Key::RightBracket) {
            playing=false;
            const bool next=e.key==Key::RightBracket;
            float target=next?maxAge():minAge();
            for(const auto& s:stageList){
                if(next&&s.ageTicks>age+.5f){target=s.ageTicks;break;}
                if(!next&&s.ageTicks<age-.5f)target=s.ageTicks;
            }
            setAge(target);return true;
        }
        return false;
    }
    void update(double dt) {
        if(!enabled)return;
        if(playing){age+=float(dt)*speed;if(age>=maxAge()){age=maxAge();playing=false;}}
        show(nearestStep());
    }
    const char* stageName()const{
        const char* name=stageList.empty()?"":stageList.front().name.c_str();
        for(const auto& s:stageList)if(age+.5f>=s.ageTicks)name=s.name.c_str();
        return name;
    }
    void drawControls() {
        if(!enabled)return;
        ImGui::Text("Дуб · %s · возраст %.0f тиков · листва %u‰ · сухостой %u‰",stageName(),age,lastFoliage,lastDeadwood);
        if(ImGui::Button(playing?"Пауза (G)":"Рост (G)")){playing=!playing;if(playing&&age>=maxAge()-.5f)age=minAge();}
        for(const auto& s:stageList){ImGui::SameLine();if(ImGui::Button(s.name.c_str())){playing=false;setAge(s.ageTicks);}}
        ImGui::SetNextItemWidth(-1);
        float value=age;
        if(ImGui::SliderFloat("##age",&value,minAge(),maxAge(),"%.0f")){playing=false;setAge(value);}
    }
    Json report()const{
        Json r=Json::object();
        r.set("preset",Json::string(preset?std::string(preset->name):""));
        r.set("ageTicks",Json::number(double(age)));r.set("step",Json::number(int64_t(shown)));
        r.set("steps",Json::number(int64_t(steps.size())));r.set("generateAndUploadMs",Json::number(generateMs));
        r.set("colliders",Json::number(int64_t(colliderCount)));
        r.set("deadwoodPermille",Json::number(int64_t(lastDeadwood)));r.set("foliagePermille",Json::number(int64_t(lastFoliage)));
        return r;
    }
    void release(gfx::Device& d) {
        // The shown step stays in the scene slot (SceneAssets::release frees it).
        for(auto& m:steps)if(m)render::releaseModel(d,*m);
        steps.clear();
        if(original){render::releaseModel(d,*original);original.reset();}
        enabled=false;
    }
};

// Minimal bottom bar over the walk view (ImGui); only receives the mouse while it is released.
struct WalkBar {
    render::ImGuiLayer gui; bool ready=false;
    std::chrono::steady_clock::time_point last{};
    void initialize(gfx::Device& d,const std::string& font){ready=gui.init(d,font.empty()?nullptr:font.c_str(),17.f);}
    bool event(const platform::Event& e){
        if(!ready||platform::pointerLocked())return false;
        const bool wants=gui.handleEvent(e);
        using platform::EventType;
        return wants&&(e.type==EventType::MouseDown||e.type==EventType::MouseUp||e.type==EventType::MouseWheel);
    }
    // Call inside the open UI pass (after Renderer3D::resolvePrisma, before endPass).
    void draw(int width,int height,const std::function<void()>& body){
        if(!ready)return;
        const auto now=std::chrono::steady_clock::now();
        const double dt=last==std::chrono::steady_clock::time_point{}?1.0/60:std::chrono::duration<double>(now-last).count();last=now;
        gui.newFrame(std::max(1e-4,dt));
        const ImGuiIO& io=ImGui::GetIO();(void)width;(void)height;
        ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x*.5f,io.DisplaySize.y-12),ImGuiCond_Always,ImVec2(.5f,1));
        ImGui::SetNextWindowSize(ImVec2(std::min(io.DisplaySize.x-24,980.f),0));
        ImGui::SetNextWindowBgAlpha(.55f);
        ImGui::Begin("walkbar",nullptr,ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoSavedSettings);
        body();
        if(platform::pointerLocked())ImGui::TextDisabled("Esc — освободить мышь для панели · G рост · [ ] стадии");
        ImGui::End();
        gui.render();
    }
    void shutdown(){if(ready)gui.shutdown();ready=false;}
};
}

// Walk mode: a TerraWeave tree that grows, ages and dies CONTINUOUSLY (presentation only).
// The life cycle is the engine's own: one mature seeded skeleton is the topology for the
// whole life (planArborLife); each branch is born, extends its tip along its mature path,
// thickens, sheds from the tip inward and breaks (arborGrowthView over the ecology clock
// arborLifeStateAt: plantAppearance / treeCanopyAtGrowth / treeDeadwoodAtAge). Vertex keys
// of that single topology are built once at startup (makeArborLifeKeys) and blended per
// frame into ONE dynamic vertex buffer (ArborLifeResident), so the slider and playback move
// the tree smoothly at any speed. Bark and leaf tints are per-vertex (young olive bark ->
// brown -> silver-grey dead wood, moss; green -> yellow -> brown leaves one by one) and the
// bark normal/roughness follow arborBarkSurface. Textures are borrowed from the exported
// tree asset. Box3D colliders follow the exact current pose (treeLimbCapsules(view)).
//
// Host hooks (WalkHost owns one WalkTree; its controls are drawn inside the shared WalkBar.h bar):
//   WalkTree::initialize(device, walk.tree JSON, SceneAssets&, physics::Scene*)
//   WalkTree::event(e)       keys: T play/pause, [ ] previous/next stage
//   WalkTree::update(dt)     playback + vertex blend + material + collider follow
//   WalkTree::drawControls() ImGui widgets for any bottom bar (stage buttons, age slider)
//   WalkTree::setAge(ticks), stages(), minAge()/maxAge()
//   WalkTree::release(device) before SceneAssets::release
#pragma once
#include "SceneAssets.h"
#include "engine/render/ImGuiLayer.h"
#include "engine/render/TerraWeaveArborLifeModel.h"
#include "engine/world/TerraWeaveBotanicalAppearance.h"
#include "engine/world/TerraWeaveTreeLimbColliders.h"
#ifdef AIVERSE_BENCH_WALK
#include "engine/world/TerraWeaveTreeCollidersBox3D.h"
#endif
#include "imgui.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <string>
#include <vector>

namespace aiverse::bench {

struct WalkTreeStage { std::string name; float ageTicks=0; };

struct WalkTree {
    bool enabled=false,playing=false,sliding=false;
    float age=100,speed=40;               // ticks, ticks per second while playing
    float minTicks=0,maxTicks=0;
    std::vector<WalkTreeStage> stageList;
    terraweave::ArborLifePlan plan;
    terraweave::ArborMeshSettings mesh;
    terraweave::ArborLifeKeys keys;
    terraweave::ArborLifeResident resident;
    std::unique_ptr<render::Model> original;           // exported asset: owns the borrowed textures
    render::Material barkBase,leafBase;
    float authoredAge=-1;
    bool showingAuthored=false;
    void selectAuthoredTree(bool show) {
        if(show==showingAuthored || !slot || !original)return;
        slot->model.swap(original);
        showingAuthored=show;
    }
    SceneAsset* slot=nullptr;
    gfx::Device* device=nullptr;
    const terraweave::TreePreset* preset=nullptr;
    uint64_t seed=0; float scale=1; render::float3 origin{};
    terraweave::PlantEnvironment environment;
    terraweave::TreeLimbColliderSettings colliderSettings;
    terraweave::ArborLifeState shownState;
    double generateMs=0,colliderClock=0; size_t colliderCount=0; int64_t colliderTick=-1,materialTick=-1;
#ifdef AIVERSE_BENCH_WALK
    physics::Scene* physicsScene=nullptr;
    std::vector<physics::BodyHandle> bodies;
#endif

    float minAge()const{return minTicks;}
    float maxAge()const{return maxTicks;}
    const std::vector<WalkTreeStage>& stages()const{return stageList;}
    void setAge(float ticks){age=std::clamp(ticks,minAge(),maxAge());}

    terraweave::ArborLifeState stateAt(float ticks)const{
        auto e=environment;e.ageTicks=uint64_t(std::max(0.f,std::round(ticks)));
        terraweave::CanopyPhenology summer;
        return terraweave::arborLifeStateAt(*preset,e,summer);
    }

    // settings: {"asset": "terra/tree-4.gltf", "preset": "oak", "seed": "N", "scale": 0.58,
    //  "translation": [x,y,z], "matureTicks": 100, "lifespanTicks": 400, "maxAgeTicks": 500,
    //  "ageTicks": 100, "keys": 44, "collider": {"minRadiusCm": 5, "maxLowestPointCm": 450}}
    void initialize(gfx::Device& d,const Json& settings,SceneAssets& assets,void* physicsWorld) {
        const auto path=settings.getStr("asset");
        for(size_t i=0;i<assets.audit.size()&&i<assets.assets.size();++i)
            if(assets.audit[i].getStr("path")==path)slot=&assets.assets[i];
        if(!slot)throw std::runtime_error("walk.tree: asset not loaded: "+path);
        preset=terraweave::findBotanicalPreset(settings.getStr("preset","oak"));
        if(!preset)throw std::runtime_error("walk.tree: unknown botanical preset");
        seed=std::stoull(settings.getStr("seed","2718"));
        scale=float(settings["scale"].toDouble(1));
        origin=SceneAssets::vector3(settings["translation"],{0,0,0});
        environment.matureTicks=uint64_t(settings["matureTicks"].toDouble(100));
        environment.lifespanTicks=uint64_t(settings["lifespanTicks"].toDouble(400));
        maxTicks=float(settings["maxAgeTicks"].toDouble(double(environment.lifespanTicks)*1.3));
        const int count=std::clamp(int(settings["keys"].toDouble(44)),8,160);
        speed=float(settings["ticksPerSecond"].toDouble(40));
        colliderSettings.minRadiusCm=int32_t(settings["collider"]["minRadiusCm"].toDouble(5));
        colliderSettings.maxLowestPointCm=int32_t(settings["collider"]["maxLowestPointCm"].toDouble(100000));
        const float mature=float(environment.matureTicks),life=float(environment.lifespanTicks);
        stageList={{"Росток",mature*.06f},{"Саженец",mature*.25f},{"Молодое",mature*.55f},{"Зрелое",mature},
                   {"Старое",life*.8f},{"Увядание",life*.95f},{"Отмирание",life*1.1f},{"Сухостой",maxTicks}};
        const auto start=std::chrono::steady_clock::now();
        plan=terraweave::planArborLife(preset->profile,seed);
        mesh=terraweave::botanicalArborMeshSettings(*preset);
        // Integer-tick keys (the ecology clock is integral), dense in growth and death.
        std::vector<float> ages;std::vector<terraweave::ArborLifeState> states;
        for(float a:terraweave::arborLifeKeyAges(environment,maxTicks,uint32_t(count))) {
            const float tick=std::max(1.f,std::round(a));
            if(!ages.empty()&&tick<=ages.back())continue;
            ages.push_back(tick);states.push_back(stateAt(tick));
        }
        minTicks=ages.front();maxTicks=ages.back();
        keys=terraweave::makeArborLifeKeys(plan,mesh,ages,states);
        authoredAge=float(settings["authoredAgeTicks"].toDouble(-1));
        original=std::move(slot->model);
        // Same PBR materials and GPU textures as the exported tree (borrowed, never released here);
        // the base colour carries the tint headroom, the per-vertex tint does the rest.
        auto& model=*keys.model;
        if(original&&original->materials.size()>=2&&model.materials.size()==2) {
            model.materials.assign(original->materials.begin(),original->materials.begin()+2);
            const auto growthLeaf=settings.getStr("growthFoliageMaterial");
            if(!growthLeaf.empty()) {
                const auto it=std::find_if(original->materials.begin(),original->materials.end(),
                    [&](const auto& material){return material.name==growthLeaf;});
                if(it==original->materials.end())throw std::runtime_error("walk.tree: missing "+growthLeaf);
                model.materials[1]=*it;
            }
            model.images=original->images;
            for(auto& image:model.images){if(image.tex.valid())image.borrowedTexture=true;image.rgba.clear();}
        }
        auto& bark=model.materials[0];auto& leaf=model.materials[1];
        // COLOR_0 carries the age tint here: a borrowed material with baked vertex/back-face AO
        // (MeshOcclusion) would read the tint as occlusion, so those flags are cleared.
        for(auto* m:{&bark,&leaf}){m->vertexColors=true;m->vertexOcclusion=false;m->backOcclusion=false;}
        for(int c=0;c<3;++c) {
            (&bark.baseColor.x)[c]*=terraweave::kArborBarkTintHeadroom[c];
            (&leaf.baseColor.x)[c]*=terraweave::kArborLeafTintHeadroom[c];
        }
        barkBase=bark;leafBase=leaf;
        model.markMaterialChanged();
        device=&d;
        const char* forced=std::getenv("AIVERSE_WALK_TREE_AGE");
        setAge(forced?float(std::atof(forced)):float(settings["ageTicks"].toDouble(mature)));
        resident.upload(d,keys,age);
        slot->model=std::move(keys.model);   // the scene slot draws the one life model
        generateMs=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();
        std::fprintf(stderr,"walk tree: %s life model, %zu keys x %zu vertices (one topology) built and uploaded in %.0f ms\n",
            std::string(preset->name).c_str(),keys.keys.size(),keys.vertexCount(),generateMs);
#ifdef AIVERSE_BENCH_WALK
        physicsScene=static_cast<physics::Scene*>(physicsWorld);
#else
        (void)physicsWorld;
#endif
        enabled=true;
        playing=std::getenv("AIVERSE_WALK_TREE_PLAY")!=nullptr;
        applyMaterial();
        selectAuthoredTree(!playing && age==authoredAge);
        rebuildColliders();
    }
    void applyMaterial() {
        const int64_t tick=int64_t(std::round(age));
        if(tick==materialTick||!resident.model)return;
        materialTick=tick;
        shownState=stateAt(age);
        const auto surface=terraweave::arborBarkSurface(shownState);
        auto& bark=resident.model->materials[0];
        bark.normalScale=barkBase.normalScale*surface.normalScale;
        bark.roughness=std::min(1.f,surface.roughness);
        bark.occlusionStrength=barkBase.occlusionStrength*surface.occlusion;
        auto& leaf=resident.model->materials[1];
        const float dry=float(shownState.agingPermille)*.001f;
        leaf.roughness=std::min(1.f,leafBase.roughness+.12f*dry);
        resident.model->markMaterialChanged();
    }
    void rebuildColliders() {
        const int64_t tick=int64_t(std::round(age));
        if(tick==colliderTick)return;
        colliderTick=tick;
        const auto state=stateAt(age);
        const auto view=terraweave::arborGrowthView(plan,state);
        const float size=std::max(.01f,scale*float(state.sizePermille)*.001f);
        auto settings=colliderSettings;
        // Settings are world centimetres; the reference skeleton is unscaled.
        settings.minRadiusCm=std::max(1,int32_t(float(colliderSettings.minRadiusCm)/size));
        if(colliderSettings.maxLowestPointCm<100000)settings.maxLowestPointCm=int32_t(float(colliderSettings.maxLowestPointCm)/size);
        const auto capsules=terraweave::treeLimbCapsules(view,mesh,settings);
        colliderCount=capsules.size();
#ifdef AIVERSE_BENCH_WALK
        if(!physicsScene)return;
        for(auto h:bodies)if(physicsScene->valid(h))physicsScene->destroy(h);
        bodies.clear();
        for(const auto& c:capsules) {
            const auto body=physicsScene->create(terraweave::makeTreeLimbBox3DBody(c,size*.01f,{origin.x,origin.y,origin.z}));
            if(body!=physics::kNoBody)bodies.push_back(body);
        }
#endif
    }
    bool event(const platform::Event& e) {
        if(!enabled||e.type!=platform::EventType::KeyDown||e.repeat)return false;
        using platform::Key;
        if(e.key==Key::T){playing=!playing;if(playing&&age>=maxAge()-.5f)age=minAge();return true;}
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
        if(device)resident.update(*device,keys,age);
        applyMaterial();
        // The life model keeps its GPU buffers and its borrowed texture references
        // while the static, fully modelled tree is visible at the authored age.
        selectAuthoredTree(!playing && !sliding && age==authoredAge);
        // Colliders follow the pose: at most 5 rebuilds/s while it moves, exact once it rests.
        colliderClock+=dt;
        const bool moving=playing||sliding;
        if(!moving||colliderClock>=.2){colliderClock=0;rebuildColliders();}
    }
    const char* stageName()const{
        const char* name=stageList.empty()?"":stageList.front().name.c_str();
        for(const auto& s:stageList)if(age+.5f>=s.ageTicks)name=s.name.c_str();
        return name;
    }
    void drawControls() {
        if(!enabled)return;
        ImGui::Text("Дуб · %s · возраст %.1f тиков · листва %u‰ · сухостой %u‰",stageName(),age,
                    shownState.leafCoveragePermille,shownState.deadwoodPermille);
        if(ImGui::Button(playing?"Пауза (T)":"Рост (T)")){playing=!playing;if(playing&&age>=maxAge()-.5f)age=minAge();}
        for(const auto& s:stageList){ImGui::SameLine();if(ImGui::Button(s.name.c_str())){playing=false;setAge(s.ageTicks);}}
        ImGui::SetNextItemWidth(-1);
        float value=age;
        if(ImGui::SliderFloat("##age",&value,minAge(),maxAge(),"%.1f")){playing=false;setAge(value);}
        sliding=ImGui::IsItemActive();
    }
    Json report()const{
        Json r=Json::object();
        r.set("preset",Json::string(preset?std::string(preset->name):""));
        r.set("ageTicks",Json::number(double(age)));
        r.set("keys",Json::number(int64_t(keys.keys.size())));r.set("vertices",Json::number(int64_t(keys.vertexCount())));
        r.set("vertexUploads",Json::number(int64_t(resident.uploads)));
        r.set("generateAndUploadMs",Json::number(generateMs));
        r.set("colliders",Json::number(int64_t(colliderCount)));
        r.set("maturityPermille",Json::number(int64_t(shownState.maturityPermille)));
        r.set("deadwoodPermille",Json::number(int64_t(shownState.deadwoodPermille)));
        r.set("foliagePermille",Json::number(int64_t(shownState.leafCoveragePermille)));
        return r;
    }
    void release(gfx::Device& d) {
        selectAuthoredTree(false);
        // The life model stays in the scene slot (SceneAssets::release frees it).
        if(original){render::releaseModel(d,*original);original.reset();}
        enabled=false;
    }
};

}

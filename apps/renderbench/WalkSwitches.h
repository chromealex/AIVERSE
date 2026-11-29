// Light switches for renderbench --walk (presentation only, no simulation state).
// Scene data, scene.json "walk": {"switches": [...], "switchReach": 1.5, "switchFadeSeconds": 0.3}:
//   { "id": "hall1", "label": "Зал 1",                       label: optional, shown in the hint
//     "position": [x, y, z],                                  "pos" accepted
//     "normal": [x, y, z],                                    optional: the switch faces it; only
//                                                             usable from the front
//     "lights": [3, "hall1-key", ...],                        indices into scene "pointLights" or
//                                                             their "id"/"name" ("pointLights" accepted)
//     "emissive": [{"model": "detail.gltf", "node": "Hall_x_CeilLed0"}, "LedStrip_Hall1", ...]
//                                                             node entries: the node's materials are
//                                                             cloned for this switch (shared materials
//                                                             elsewhere keep their glow); a plain string
//                                                             is a material name in every model.
//                                                             "model": the scene "model" or a "models"
//                                                             path/id; empty: every model
//                                                             ("emissiveMaterials", "materials" accepted)
//     "emissiveOff": 0,                                       emissive fraction left when off (0..1)
//     "rocker": "SwitchRocker_hall1", "rockerDegrees": 12,    node flipped about its local X; default
//                                                             "SwitchRocker_<id>" when that node exists
//     "on": true }                                            initial state ("initiallyOn" accepted)
// Unknown keys are ignored; a reference that matches nothing is reported once and skipped.
// The host (Bench) applies levels: static grid lights (LightSystem::updateStaticLightGrid), the
// dynamic light list, dynamic GI light intensities, emissive strengths and the rocker node.
#pragma once
#include "engine/data/Json.h"
#include "engine/render/Math3D.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

namespace aiverse::bench {
struct WalkSwitch {
    std::string id, label, rocker;
    render::float3 position{}, normal{};
    std::vector<size_t> lights;              // indices into the host light list (SceneAssets::lights)
    struct Emissive { std::string model, node, material; };
    std::vector<Emissive> emissive;
    float emissiveOff=0, rockerDegrees=12;
    bool on=true;
    float level=1;                           // 0..1, follows `on` over fadeSeconds
};

struct WalkSwitches {
    std::vector<WalkSwitch> items;
    float reach=1.5f, fadeSeconds=.3f;
    int targeted=-1;
    std::vector<std::string> warnings;

    static bool vec(const Json& j,render::float3& out) {
        if(!j.isArray()||j.size()!=3)return false;
        render::float3 v{float(j[0].toDouble()),float(j[1].toDouble()),float(j[2].toDouble())};
        if(!std::isfinite(v.x)||!std::isfinite(v.y)||!std::isfinite(v.z))return false;
        out=v;return true;
    }
    static const Json& first(const Json& j,std::initializer_list<const char*> keys) {
        for(const char* k:keys)if(j.has(k))return j[k];
        return j["\x01none"];
    }
    // `pointLights`: the scene's recipe lights; recipe light k is host light `firstRecipeLight + k`.
    void load(const Json& walk,const Json& pointLights,size_t firstRecipeLight,size_t hostLights) {
        items.clear();warnings.clear();targeted=-1;
        const float r=float(walk["switchReach"].toDouble(1.5));if(std::isfinite(r)&&r>.2f&&r<10)reach=r;
        const float f=float(walk["switchFadeSeconds"].toDouble(.3));if(std::isfinite(f)&&f>=0&&f<10)fadeSeconds=f;
        const auto& list=walk["switches"];
        if(!list.isArray())return;
        for(const auto& j:list.items()) {
            if(!j.isObject())continue;
            WalkSwitch s;s.id=j.getStr("id","switch"+std::to_string(items.size()+1));s.label=j.getStr("label");
            if(!vec(first(j,{"position","pos"}),s.position)){warnings.push_back("switch "+s.id+": no position, skipped");continue;}
            if(vec(j["normal"],s.normal)&&render::dot(s.normal,s.normal)>1e-8f)s.normal=render::normalize(s.normal);else s.normal={};
            for(const auto& ref:first(j,{"lights","pointLights"}).items()) {
                long index=-1;
                if(ref.isNumber())index=long(ref.toDouble(-1));
                else if(ref.isString())for(size_t k=0;k<pointLights.size();++k){
                    const auto& p=pointLights[k];
                    if(p.getStr("id")==ref.str()||p.getStr("name")==ref.str()){index=long(k);break;}
                }
                if(index<0||size_t(index)>=pointLights.size()||firstRecipeLight+size_t(index)>=hostLights){
                    warnings.push_back("switch "+s.id+": light "+ref.dump()+" not found");continue;}
                s.lights.push_back(firstRecipeLight+size_t(index));
            }
            for(const auto& m:first(j,{"emissive","emissiveMaterials","materials"}).items()) {
                if(m.isString())s.emissive.push_back({"","",m.str()});
                else if(m.isObject()&&(m.has("node")||m.has("material")))s.emissive.push_back({m.getStr("model"),m.getStr("node"),m.getStr("material")});
            }
            s.emissiveOff=std::clamp(float(j["emissiveOff"].toDouble(0)),0.f,1.f);
            s.rocker=j.getStr("rocker","SwitchRocker_"+s.id);
            const float deg=float(j["rockerDegrees"].toDouble(12));if(std::isfinite(deg)&&std::abs(deg)<=90)s.rockerDegrees=deg;
            s.on=j.has("on")?j["on"].boolean(true):j["initiallyOn"].boolean(true);s.level=s.on?1.f:0.f;
            items.push_back(std::move(s));
        }
        for(const auto& w:warnings)std::fprintf(stderr,"walk: %s\n",w.c_str());
    }
    // The switch the player looks at: within reach, near the view centre, from its front side.
    int pick(render::float3 eye,render::float3 forward) {
        targeted=-1;float best=1e9f;
        for(size_t i=0;i<items.size();++i) {
            const auto d=items[i].position-eye;const float dist=std::sqrt(render::dot(d,d));
            if(dist>reach||dist<1e-4f)continue;
            const float aim=render::dot(d*(1.f/dist),forward);
            if(aim<.94f)continue;                                   // about 20 degrees around the centre
            if(render::dot(items[i].normal,items[i].normal)>0&&render::dot(items[i].normal,d)>0)continue;   // behind the wall
            const float score=dist*(2.f-aim);
            if(score<best){best=score;targeted=int(i);}
        }
        return targeted;
    }
    bool toggle(int i){if(i<0||size_t(i)>=items.size())return false;items[size_t(i)].on=!items[size_t(i)].on;return true;}
    // Advances the fades; returns true when any level changed.
    bool update(double dt) {
        bool changed=false;
        const float step=fadeSeconds>0?float(std::max(0.0,dt))/fadeSeconds:1.f;
        for(auto& s:items) {
            const float goal=s.on?1.f:0.f;if(s.level==goal)continue;
            s.level=goal>s.level?std::min(goal,s.level+step):std::max(goal,s.level-step);changed=true;
        }
        return changed;
    }
    // Brightness factor of host light `light`: the lowest level of the switches that own it (1: none).
    float lightLevel(size_t light,bool target=false) const {
        float v=1;
        for(const auto& s:items)if(std::find(s.lights.begin(),s.lights.end(),light)!=s.lights.end())v=std::min(v,target?(s.on?1.f:0.f):s.level);
        return v;
    }
    // Smooth perceptual fade of the level (lights look linear in brightness that way).
    static float shaped(float level){return level*level*(3-2*level);}
};
}

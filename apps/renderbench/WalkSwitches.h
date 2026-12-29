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
// The rules are in engine/fledge/bench_switches.fdg.
#pragma once
#include "engine/data/Json.h"
#include "engine/render/fledge/BenchWalk.h"
#include "engine/render/Math3D.h"
#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

namespace nemi::bench {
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

    // `pointLights`: the scene's recipe lights; recipe light k is host light `firstRecipeLight + k`.
    void load(const Json& walk,const Json& pointLights,size_t firstRecipeLight,size_t hostLights) {
        targeted=-1;
        auto said=fledge::benchSwitches(walk.dump(-1),pointLights.dump(-1),firstRecipeLight,hostLights,reach,fadeSeconds);
        reach=said.reach;fadeSeconds=said.seconds;warnings=std::move(said.warnings);
        items.clear();
        for(auto& k:said.list) {
            WalkSwitch s{std::move(k.id),std::move(k.label),std::move(k.rocker),k.place,k.facing,std::move(k.lights),{},k.off,k.degrees,k.on,k.on?1.f:0.f};
            for(auto& p:k.parts)s.emissive.push_back({std::move(p.model),std::move(p.node),std::move(p.material)});
            items.push_back(std::move(s));
        }
        for(const auto& w:warnings)std::fprintf(stderr,"walk: %s\n",w.c_str());
    }
    // The switch the player looks at: within reach, near the view centre, from its front side.
    int pick(render::float3 eye,render::float3 forward) {
        std::vector<float> rows;rows.reserve(items.size()*6);
        for(const auto& s:items)rows.insert(rows.end(),{s.position.x,s.position.y,s.position.z,s.normal.x,s.normal.y,s.normal.z});
        return targeted=fledge::benchSwitchPick(rows,eye,forward,reach);
    }
    bool toggle(int i){if(i<0||size_t(i)>=items.size())return false;items[size_t(i)].on=!items[size_t(i)].on;return true;}
    // Advances the fades; returns true when any level changed.
    bool update(double dt) {
        std::vector<float> levels;std::vector<uint8_t> on;
        for(const auto& s:items){levels.push_back(s.level);on.push_back(s.on);}
        if(!fledge::benchSwitchFade(levels,on,fadeSeconds,dt))return false;
        for(size_t i=0;i<items.size();++i)items[i].level=levels[i];
        return true;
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

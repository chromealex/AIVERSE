// Time-of-day presets for renderbench --walk (presentation only, no simulation state).
// Data: scene.json "walk": {"timeOfDay": {...}} or "timeOfDay": "<file relative to the scene>":
//   { "blendSeconds": 1.5, "start": "day",
//     "presets": [ { "id": "morning", "label": "Утро · Morning", "key": 1,
//       "sunDirection": [x,y,z], "sunColor": [r,g,b], "sunIntensity": 3,
//       "skyColor": [..], "groundColor": [..], "fogColor": [..], "clearColor": [..],
//       "nightGlow": 0,                       emissive boost (Lights::setNightGlow)
//       "physicalSky": {"sunRadiance": 20, "coverage": 0.35, "haze": 0.00001},   optional overlay
//       "volumetricLight": {"density": 0.05, "tint": [..], "ambient": [..]},     optional overlay
//       "dynamicGI": {"sunColor": [..], "sunIntensity": 3, "skyColor": [..], "skyIntensity": 0.5} } ] }
// Missing fields keep the scene's own value (the scene recipe is the base for every preset).
// A preset switch blends every value over blendSeconds (smoothstep). The sun direction is
// interpolated and renormalized; the dynamic GI environment is published once per switch
// (each publication invalidates every probe) and retraces while the blend runs.
#pragma once
#include "engine/data/Json.h"
#include "engine/render/Math3D.h"
#include "engine/render/GiEnvironmentLight.h"
#include "engine/render/PhysicalSky.h"
#include "engine/render/Renderer3D.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

namespace aiverse::bench {
struct TimeOfDayState {
    render::float3 sunDirection{0,1,0}, sunColor{1,1,1}, skyColor{}, groundColor{}, fogColor{}, clearColor{};
    float sunIntensity=1, nightGlow=0;
    float skySunRadiance=20, skyCoverage=.45f, skyHaze=.00001f;
    float volumeDensity=0; render::float3 volumeTint{1,1,1}, volumeAmbient{};
    render::GiEnvironmentLight gi;
    static TimeOfDayState mix(const TimeOfDayState& a,const TimeOfDayState& b,float t) {
        auto l=[t](float x,float y){return x+(y-x)*t;};
        auto v=[t](render::float3 x,render::float3 y){return x+(y-x)*t;};
        TimeOfDayState r;
        const render::float3 d=v(a.sunDirection,b.sunDirection);
        // Opposite directions would pass through zero: keep the end direction then.
        r.sunDirection=render::dot(d,d)>1e-6f?render::normalize(d):b.sunDirection;
        r.sunColor=v(a.sunColor,b.sunColor);r.skyColor=v(a.skyColor,b.skyColor);r.groundColor=v(a.groundColor,b.groundColor);
        r.fogColor=v(a.fogColor,b.fogColor);r.clearColor=v(a.clearColor,b.clearColor);
        r.sunIntensity=l(a.sunIntensity,b.sunIntensity);r.nightGlow=l(a.nightGlow,b.nightGlow);
        r.skySunRadiance=l(a.skySunRadiance,b.skySunRadiance);r.skyCoverage=l(a.skyCoverage,b.skyCoverage);r.skyHaze=l(a.skyHaze,b.skyHaze);
        r.volumeDensity=l(a.volumeDensity,b.volumeDensity);r.volumeTint=v(a.volumeTint,b.volumeTint);r.volumeAmbient=v(a.volumeAmbient,b.volumeAmbient);
        r.gi=b.gi;   // published once per switch, not blended
        return r;
    }
};

struct TimeOfDayPreset {
    std::string id, label;
    int key=0;                      // 1..9: keyboard shortcut (0: none)
    TimeOfDayState state;
};

struct WalkTimeOfDay {
    std::vector<TimeOfDayPreset> presets;
    float blendSeconds=1.5f, elapsed=0;
    int current=-1, target=-1;
    bool changed=false;             // the target changed since the last takeChange()
    TimeOfDayState from, now;

    bool empty() const { return presets.empty(); }
    static render::float3 vec(const Json& j,render::float3 fallback,const char* what) {
        if(j.isNull())return fallback;
        if(!j.isArray()||j.size()!=3)throw std::runtime_error(std::string("walk.timeOfDay: ")+what+" must be [x, y, z]");
        render::float3 v{float(j[0].toDouble()),float(j[1].toDouble()),float(j[2].toDouble())};
        if(!std::isfinite(v.x)||!std::isfinite(v.y)||!std::isfinite(v.z))throw std::runtime_error(std::string("walk.timeOfDay: ")+what+" is not finite");
        return v;
    }
    static float num(const Json& j,float fallback,float lo,float hi,const char* what) {
        if(j.isNull())return fallback;
        const float v=float(j.toDouble(fallback));
        if(!std::isfinite(v)||v<lo||v>hi)throw std::runtime_error(std::string("walk.timeOfDay: ")+what+" out of range");
        return v;
    }
    // `data`: the timeOfDay object; `base`: the scene's own lighting (the defaults of every preset).
    void load(const Json& data,const TimeOfDayState& base) {
        presets.clear();current=target=-1;
        if(data.isNull())return;
        if(!data.isObject())throw std::runtime_error("walk.timeOfDay must be an object or a file name");
        blendSeconds=num(data["blendSeconds"],1.5f,0,30,"blendSeconds");
        for(const auto& p:data["presets"].items()) {
            TimeOfDayPreset t;t.id=p.getStr("id");t.label=p.getStr("label",t.id);
            if(t.id.empty())throw std::runtime_error("walk.timeOfDay: every preset needs an id");
            t.key=int(num(p["key"],float(presets.size()+1),0,9,"key"));
            auto& s=t.state;s=base;
            s.sunDirection=vec(p["sunDirection"],base.sunDirection,"sunDirection");
            if(render::dot(s.sunDirection,s.sunDirection)<1e-8f)throw std::runtime_error("walk.timeOfDay: zero sunDirection");
            s.sunDirection=render::normalize(s.sunDirection);
            s.sunColor=vec(p["sunColor"],base.sunColor,"sunColor");
            s.sunIntensity=num(p["sunIntensity"],base.sunIntensity,0,100,"sunIntensity");
            s.skyColor=vec(p["skyColor"],base.skyColor,"skyColor");
            s.groundColor=vec(p["groundColor"],base.groundColor,"groundColor");
            s.fogColor=vec(p["fogColor"],base.fogColor,"fogColor");
            s.clearColor=vec(p["clearColor"],base.clearColor,"clearColor");
            s.nightGlow=num(p["nightGlow"],base.nightGlow,0,10,"nightGlow");
            const auto& sky=p["physicalSky"];
            s.skySunRadiance=num(sky["sunRadiance"],base.skySunRadiance,0,100,"physicalSky.sunRadiance");
            s.skyCoverage=num(sky["coverage"],base.skyCoverage,0,1,"physicalSky.coverage");
            s.skyHaze=num(sky["haze"],base.skyHaze,0,.002f,"physicalSky.haze");
            const auto& vol=p["volumetricLight"];
            s.volumeDensity=num(vol["density"],base.volumeDensity,0,1,"volumetricLight.density");
            s.volumeTint=vec(vol["tint"],base.volumeTint,"volumetricLight.tint");
            s.volumeAmbient=vec(vol["ambient"],base.volumeAmbient,"volumetricLight.ambient");
            const auto& gi=p["dynamicGI"];
            s.gi.sunDirection=s.sunDirection;
            s.gi.sunColor=vec(gi["sunColor"],base.gi.sunColor,"dynamicGI.sunColor");
            s.gi.sunIntensity=num(gi["sunIntensity"],base.gi.sunIntensity,0,100,"dynamicGI.sunIntensity");
            s.gi.skyColor=vec(gi["skyColor"],base.gi.skyColor,"dynamicGI.skyColor");
            s.gi.skyIntensity=num(gi["skyIntensity"],base.gi.skyIntensity,0,100,"dynamicGI.skyIntensity");
            if(!s.gi.valid())throw std::runtime_error("walk.timeOfDay: invalid dynamicGI values in "+t.id);
            presets.push_back(std::move(t));
        }
        now=from=base;
        const auto start=data.getStr("start");
        for(size_t i=0;i<presets.size();++i)if(presets[i].id==start){current=target=int(i);now=from=presets[i].state;changed=true;}
    }
    int byKey(int key) const { for(size_t i=0;i<presets.size();++i)if(presets[i].key==key)return int(i);return -1; }
    void select(int index) {
        if(index<0||size_t(index)>=presets.size()||index==target)return;
        from=now;target=index;elapsed=0;changed=true;
        if(blendSeconds<=0){now=presets[size_t(index)].state;current=index;}
    }
    bool takeChange(){const bool c=changed;changed=false;return c;}
    // Advances the blend; returns true while values change.
    bool update(double dt) {
        if(target<0||current==target)return false;
        elapsed+=float(std::max(0.0,dt));
        const float x=blendSeconds>0?std::clamp(elapsed/blendSeconds,0.f,1.f):1.f;
        now=TimeOfDayState::mix(from,presets[size_t(target)].state,x*x*(3-2*x));
        if(x>=1){now=presets[size_t(target)].state;current=target;}
        return true;
    }
    bool blending() const { return target>=0&&current!=target; }
};
}

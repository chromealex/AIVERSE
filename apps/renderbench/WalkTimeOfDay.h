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
// The rules are in engine/fledge/bench_day.fdg.
#pragma once
#include "engine/data/Json.h"
#include "engine/render/fledge/BenchWalk.h"
#include "engine/render/Math3D.h"
#include "engine/render/GiEnvironmentLight.h"
#include "engine/render/PhysicalSky.h"
#include "engine/render/Renderer3D.h"
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>

namespace nemi::bench {
struct TimeOfDayState {
    render::float3 sunDirection{0,1,0}, sunColor{1,1,1}, skyColor{}, groundColor{}, fogColor{}, clearColor{};
    float sunIntensity=1, nightGlow=0;
    float skySunRadiance=20, skyCoverage=.45f, skyHaze=.00001f;
    float volumeDensity=0; render::float3 volumeTint{1,1,1}, volumeAmbient{};
    render::GiEnvironmentLight gi;
    // `x` of the way in time.
    static TimeOfDayState mix(const TimeOfDayState& a,const TimeOfDayState& b,float x) {
        TimeOfDayState r;
        fledge::benchDayMixed({&a.sunDirection.x,fledge::BenchDaySize},{&b.sunDirection.x,fledge::BenchDaySize},x,{&r.sunDirection.x,fledge::BenchDaySize});
        return r;
    }
};
static_assert(sizeof(TimeOfDayState)==fledge::BenchDaySize*sizeof(float));   // bench_day.fdg reads the fields in this order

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
    // `data`: the timeOfDay object; `base`: the scene's own lighting (the defaults of every preset).
    void load(const Json& data,const TimeOfDayState& base) {
        presets.clear();current=target=-1;
        if(data.isNull())return;
        auto days=fledge::benchDays(data.dump(-1),{&base.sunDirection.x,fledge::BenchDaySize});
        blendSeconds=days.seconds;
        for(auto& p:days.presets) {
            TimeOfDayPreset t{std::move(p.id),std::move(p.label),p.key,{}};
            std::memcpy(static_cast<void*>(&t.state),p.look.data(),sizeof t.state);
            presets.push_back(std::move(t));
        }
        now=from=base;
        if(days.start>=0){current=target=days.start;now=from=presets[size_t(target)].state;changed=true;}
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
        now=TimeOfDayState::mix(from,presets[size_t(target)].state,x);
        if(x>=1){now=presets[size_t(target)].state;current=target;}
        return true;
    }
    bool blending() const { return target>=0&&current!=target; }
};
}

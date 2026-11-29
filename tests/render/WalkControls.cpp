// renderbench --walk controls: time-of-day presets (parse, blend, keys) and light switches
// (schema, light/id resolution, look-at pick, fades). CPU only; optional argument: a museum
// scene.json to check its walk.switches against its pointLights.
#include "apps/renderbench/WalkTimeOfDay.h"
#include "apps/renderbench/WalkSwitches.h"
#include <cassert>
#include <cstdio>
using namespace aiverse;
using namespace aiverse::bench;
int main(int argc,char** argv) {
    // --- time of day
    TimeOfDayState base;base.sunDirection={0,1,0};base.sunIntensity=4.5f;base.skyColor={.3f,.33f,.38f};
    base.gi.sunIntensity=3;base.gi.skyIntensity=.5f;base.gi.sunColor={1,1,1};base.gi.skyColor={1,1,1};
    const auto data=Json::parse(R"({"blendSeconds":1.5,"start":"day","presets":[
        {"id":"morning","label":"Утро · Morning","sunDirection":[1,1,0],"sunIntensity":3},
        {"id":"day","label":"День · Day","key":2},
        {"id":"night","label":"Ночь · Night","key":4,"sunIntensity":0.1,"nightGlow":1,"dynamicGI":{"sunIntensity":0.05}}]})");
    WalkTimeOfDay t;t.load(data,base);
    assert(t.presets.size()==3&&t.current==1&&t.target==1);
    assert(t.presets[0].key==1&&t.byKey(2)==1&&t.byKey(4)==2&&t.byKey(3)<0);
    assert(t.presets[1].state.sunIntensity==4.5f);                         // missing fields keep the scene value
    assert(std::abs(render::length(t.presets[0].state.sunDirection)-1)<1e-5f);
    assert(t.takeChange()&&!t.takeChange());
    t.select(2);assert(t.blending()&&t.takeChange());
    t.update(.75);assert(t.now.sunIntensity<4.5f&&t.now.sunIntensity>.1f&&t.blending());
    t.update(.75);assert(!t.blending()&&t.now.sunIntensity==.1f&&t.now.nightGlow==1&&t.now.gi.sunIntensity==.05f);
    assert(!t.update(.1));
    bool threw=false;try{t.load(Json::parse(R"({"presets":[{"id":"x","sunDirection":[0,0,0]}]})"),base);}catch(const std::runtime_error&){threw=true;}assert(threw);
    threw=false;try{t.load(Json::parse(R"({"presets":[{"id":"x","sunIntensity":-1}]})"),base);}catch(const std::runtime_error&){threw=true;}assert(threw);
    t.load(Json(),base);assert(t.empty());
    std::puts("walk time of day: presets, defaults, keys, blend, validation PASS");

    // --- switches
    const auto lights=Json::parse(R"([{"id":"hall1-0"},{"id":"hall1-1"},{"id":"hall2-0","name":"key"}])");
    const auto walk=Json::parse(R"({"switches":[
        {"id":"hall1","position":[0,1.1,-5],"normal":[0,0,1],"lights":["hall1-0","hall1-1","missing"],
         "emissive":[{"model":"museum.gltf","node":"Hall_1_CeilLed0"},"LedStrip"],"on":true},
        {"id":"hall2","pos":[5,1.1,0],"pointLights":[2],"initiallyOn":false},
        {"id":"broken"}]})");
    WalkSwitches s;s.load(walk,lights,4,7);    // recipe lights start at host light 4
    assert(s.items.size()==2&&s.warnings.size()==2);  // "missing" light, switch without position
    assert(s.items[0].lights.size()==2&&s.items[0].lights[0]==4&&s.items[0].lights[1]==5);
    assert(s.items[1].lights.size()==1&&s.items[1].lights[0]==6&&!s.items[1].on&&s.items[1].level==0);
    assert(s.items[0].emissive.size()==2&&s.items[0].emissive[0].node=="Hall_1_CeilLed0"&&s.items[0].emissive[1].material=="LedStrip");
    assert(s.items[0].rocker=="SwitchRocker_hall1");
    // look-at: in front, near the view centre, within reach
    assert(s.pick({0,1.6f,-4},render::normalize(render::float3{0,-.5f,-1}))==0);
    assert(s.pick({0,1.6f,-4},{1,0,0})<0);                      // looking away
    assert(s.pick({0,1.1f,-8},{0,0,1})<0);                      // behind the wall (normal check) and out of reach
    assert(s.pick({0,1.1f,-2},{0,0,-1})<0);                     // 3 m: out of reach
    assert(s.lightLevel(4)==1&&s.lightLevel(6)==0&&s.lightLevel(0)==1);
    assert(s.toggle(0)&&!s.items[0].on);
    assert(s.update(.15)&&std::abs(s.items[0].level-.5f)<1e-5f);
    assert(s.lightLevel(4,true)==0&&std::abs(s.lightLevel(4)-.5f)<1e-5f);
    s.update(.2);assert(s.items[0].level==0&&!s.update(.1));
    assert(WalkSwitches::shaped(0)==0&&WalkSwitches::shaped(1)==1&&WalkSwitches::shaped(.5f)==.5f);
    std::puts("walk switches: schema, id/index lights, look-at pick, toggle and fade PASS");

    if(argc>1) {   // a generated museum scene: every switch resolves all its lights
        const auto scene=Json::parseFile(argv[1]);
        const auto& pl=scene["pointLights"];
        WalkSwitches m;m.load(scene["walk"],pl,0,pl.size());
        size_t refs=0;for(const auto& j:scene["walk"]["switches"].items())refs+=j["lights"].size();
        size_t resolved=0;for(const auto& it:m.items)resolved+=it.lights.size();
        std::printf("scene %s: %zu switches, %zu/%zu light references resolved, %zu warnings\n",argv[1],m.items.size(),resolved,refs,m.warnings.size());
        assert(m.items.size()==scene["walk"]["switches"].size()&&resolved==refs&&m.warnings.empty());
    }
    return 0;
}

// renderbench --walk controls: time-of-day presets (parse, blend, keys) and light switches
// (schema, light/id resolution, look-at pick, fades, binding to resident and streamed models). CPU only; optional argument: a museum
// scene.json to check its walk.switches against its pointLights.
#include "apps/renderbench/WalkTimeOfDay.h"
#include "apps/renderbench/WalkSwitches.h"
#include "apps/renderbench/WalkSwitchBindings.h"
#include "engine/render/Renderer3D.h"
#include <cstring>
#include <filesystem>
#include <fstream>
#include <set>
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

    // --- switch bindings: emissive nodes / rockers in a model streamed in after startup
    {
        auto hallModel=[]{   // a streamed hall: LED node, sign node, rocker (fresh copy on each publish)
            render::MeshBuilder box;box.box({0,0,0},{.1f,.1f,.1f});
            render::Material led;led.name="LedStrip";led.emissiveStrength=16;
            render::Material sign;sign.name="Sign";sign.emissiveStrength=2;
            return render::modelFromParts("detail_hall1.gltf",{{"Hall_1_Led0",&box,led,render::mat4{}},{"Sign_hall1",&box,sign,render::mat4{}},
                                                              {"SwitchRocker_hall1",&box,sign,render::mat4::translate({0,1.1f,-5})}});
        };
        auto mainModel=[]{render::MeshBuilder box;box.box({0,0,0},{.1f,.1f,.1f});render::Material m;m.name="Wall";
                          return render::modelFromParts("museum.gltf",{{"Wall",&box,m,render::mat4{}}});};
        const auto sw=Json::parse(R"({"switches":[{"id":"hall1","position":[0,1.1,-5],
            "emissive":[{"model":"detail-hall1","node":"Hall_1_Led0"},{"node":"Sign_hall1"},{"model":"museum.gltf","node":"Missing_Led"}]}]})");
        WalkSwitches ws;ws.load(sw,Json::array(),0,0);
        WalkSwitchBindings b;b.reset(ws);b.declareStreamed("detail-hall1","detail_hall1.gltf");
        auto main=mainModel();std::vector<render::mat4> mainWorld;
        const WalkSwitchBindings::Target mainTarget{main.get(),&mainWorld,"museum.gltf","main"};
        b.noteStartup(mainTarget);b.bind(mainTarget,ws);
        assert(b.warnings.size()==1&&b.warnings[0].find("Missing_Led")!=std::string::npos);   // named resident model lacks it
        b.finish(ws);
        assert(b.warnings.size()==1&&b.materials.empty()&&b.rockers.empty());                  // streamed refs wait, no false warning
        // published after startup
        auto hall=hallModel();std::vector<render::mat4> hallWorld;
        assert(b.bind({hall.get(),&hallWorld,"detail_hall1.gltf","detail-hall1"},ws)==3);      // LED, sign, rocker
        assert(b.warnings.size()==1&&b.unresolvedEmissive()==1&&b.rockers.size()==1&&hallWorld.size()==hall->nodes.size());
        const int led=hall->findNode("Hall_1_Led0");
        const int ledMat=hall->meshes[size_t(hall->nodes[size_t(led)].mesh)].primitives[0].material;
        assert(hall->materials[size_t(ledMat)].name=="LedStrip#switch:hall1"&&b.clones==2);
        ws.toggle(0);ws.update(1);b.apply(ws);
        assert(hall->materials[size_t(ledMat)].emissiveStrength==0);
        {const size_t r=size_t(hall->findNode("SwitchRocker_hall1"));
         assert(std::memcmp(hallWorld[r].m,hall->bindWorld[r].m,sizeof(hallWorld[r].m))!=0);}               // rocker flipped
        // released, then re-published as a fresh model: copies and the current (off) state come back
        b.unbind(hall.get());assert(b.materials.empty()&&b.rockers.empty());
        hall.reset();hallWorld.clear();
        auto again=hallModel();
        assert(b.bind({again.get(),&hallWorld,"detail_hall1.gltf","detail-hall1"},ws)==3&&b.materials.size()==2&&b.rockers.size()==1);
        const int led2=again->meshes[size_t(again->nodes[size_t(again->findNode("Hall_1_Led0"))].mesh)].primitives[0].material;
        assert(again->materials[size_t(led2)].name=="LedStrip#switch:hall1"&&again->materials[size_t(led2)].emissiveStrength==0);
        ws.toggle(0);ws.update(1);b.apply(ws);
        assert(again->materials[size_t(led2)].emissiveStrength==16);
        assert(b.warnings.size()==1);                                                           // still only the truly missing node
        // a stale reference naming a model that does not exist anywhere is reported at finish()
        const auto stale=Json::parse(R"({"switches":[{"id":"x","position":[0,0,0],"emissive":[{"model":"nowhere.gltf","node":"N"}]}]})");
        WalkSwitches ws2;ws2.load(stale,Json::array(),0,0);WalkSwitchBindings b2;b2.reset(ws2);b2.declareStreamed("detail-hall1","detail_hall1.gltf");
        b2.finish(ws2);assert(b2.warnings.size()==1);
    }
    std::puts("walk switch bindings: resident + streamed models, publish after startup, release and re-publish, missing-node warnings PASS");

    if(argc>1) {   // a generated museum scene: every switch resolves all its lights
        const auto scene=Json::parseFile(argv[1]);
        const auto& pl=scene["pointLights"];
        WalkSwitches m;m.load(scene["walk"],pl,0,pl.size());
        size_t refs=0;for(const auto& j:scene["walk"]["switches"].items())refs+=j["lights"].size();
        size_t resolved=0;for(const auto& it:m.items)resolved+=it.lights.size();
        std::printf("scene %s: %zu switches, %zu/%zu light references resolved, %zu warnings\n",argv[1],m.items.size(),resolved,refs,m.warnings.size());
        assert(m.items.size()==scene["walk"]["switches"].size()&&resolved==refs&&m.warnings.empty());
        // every emissive node and rocker resolves in the model the reference names (streamed ones too)
        const std::string dir=std::filesystem::path(argv[1]).parent_path().string();
        render::FileReader read=[&](const std::string& f,std::string& out){
            std::ifstream in(std::filesystem::path(f).is_absolute()?std::filesystem::path(f):std::filesystem::path(dir)/f,std::ios::binary);
            if(!in)return false;out.assign(std::istreambuf_iterator<char>(in),{});return true;};
        std::set<std::string> streamedIds;
        for(const auto& c:scene["streaming"]["cells"].items())for(const auto& id:c["models"].items())streamedIds.insert(id.str());
        WalkSwitchBindings b;b.reset(m);
        struct Loaded { std::unique_ptr<render::Model> model; std::unique_ptr<std::vector<render::mat4>> world; WalkSwitchBindings::Target t; };
        std::vector<Loaded> loaded;
        auto load=[&](const std::string& path,const std::string& id){
            if(path.size()<5||path.substr(path.size()-5)!=".gltf")return;
            if(!std::filesystem::exists(std::filesystem::path(dir)/path))return;   // e.g. the TerraWeave tree placeholder before museum_terra.py
            Loaded l;l.model=render::loadModel(path,read);l.world=std::make_unique<std::vector<render::mat4>>();
            l.t={l.model.get(),l.world.get(),path,id};loaded.push_back(std::move(l));
        };
        load(scene.getStr("model"),"main");
        for(const auto& e:scene["models"].items()){
            if(e["animation"].isObject()||e.has("animation"))continue;
            if(streamedIds.count(e.getStr("id")))b.declareStreamed(e.getStr("id"),e.getStr("path"));
            load(e.getStr("path"),e.getStr("id"));
        }
        for(auto& l:loaded)if(!streamedIds.count(l.t.id)){b.noteStartup(l.t);b.bind(l.t,m);}
        b.finish(m);
        for(auto& l:loaded)if(streamedIds.count(l.t.id))b.bind(l.t,m);   // "published" later
        std::printf("scene switch bindings: %zu material refs, %zu rockers, %zu unresolved emissive, %zu warnings\n",
                    b.materials.size(),b.rockers.size(),b.unresolvedEmissive(),b.warnings.size());
        assert(b.warnings.empty()&&b.unresolvedEmissive()==0&&b.rockers.size()==m.items.size());
    }
    return 0;
}

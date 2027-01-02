// Reference for process_installers_test.fdg. Use the actual suite and hydrateMap.
#include "nemilib/world/WorldProcessesMapHydration.h"
#include "tests/AlwaysCheck.h"
#include <chrono>
#include <iostream>

using namespace nemi;
namespace wp=nemi::lib::worldprocess;
namespace wa=nemi::lib::worldprocess::authoring;

struct Host {
    std::string name() const { return "suite"; }
    void setup(Simulation&,const Json&,const Json&) {}
    void applyCommand(Simulation&,const Command&) {}
    void hashState(Simulation&,Hasher&) {}
    int result(Simulation&) { return 0; }
    bool serializeState(Simulation&,Archive& a) { return a.ok(); }
};
static Simulation fresh() { return Simulation(SimConfig{},std::make_unique<Host>()); }
static std::string names(const Simulation& s) {
    std::string result;
    for(size_t i=0;i<s.systemCount();++i) {
        if(i)result+=",";
        result+=s.systemName(i);
    }
    return result;
}
static void reject(std::string config,std::string expected,bool suite=false,bool missing=false) {
    auto s=fresh();
    auto flags=wp::suiteFlags(Json::parse(config));
    try {
        if(suite)wp::installSuite(s,flags);
        else wa::hydrateMap(s,missing?Json::object():Json::parse(R"({"entities":[]})"),{},flags);
    } catch (const std::invalid_argument& e) {
        NEMI_TEST_CHECK(expected==e.what()&&s.systemCount()==0);
        return;
    }
    NEMI_TEST_CHECK(false);
}
int main() {
    NEMI_TEST_CHECK(!wp::suiteFlags(Json::object()).any());
    const std::string gravity=R"({"morphGravity":true})";
    const std::string crowd=R"({"crowdGravitySupport":true,"morphGravity":true})";
    reject(gravity,"MORPH gravity requires a native frame owner",true);
    reject(gravity,"MORPH gravity requires a native frame owner",false,true);
    reject(gravity,"World Processes: MORPH gravity needs native frame installer");
    reject(crowd,"CROWD gravity support requires a native surface owner",true);
    reject(crowd,"World Processes: CROWD gravity support needs native surface owner");
    reject(R"({"aetherStratification":true,"crowdGravitySupport":true})",
        "World Processes: AETHER stratification needs a native spatial owner");
    auto world=fresh();
    const auto plot=world.world().create();
    const auto map=Json::parse(R"({"entities":[
        {"id":"plot","pos":[-0.125,7,0.125],"components":{
            "EvolveRegion":{"durability":1000000000,"fertility":500000000,"succession":0,"pollution":0,"enabled":true},
            "EvolveArea":{"halfWidthCm":1000,"halfDepthCm":1000,"offsetXcm":0,"offsetZcm":0,"enabled":true}
        }},{"id":"alias","pos":[5,8]}]})");
    const auto counts=wa::hydrateMap(world,map,{plot,plot});
    const auto& bounds=world.world().get<evolve::Area>(plot);
    NEMI_TEST_CHECK(counts.extra.evolve&&bounds.centerXcm==-13&&bounds.centerZcm==13);
    const auto flags=wp::suiteFlags(Json::parse(R"({"morphGravity":true,"crowdGravitySupport":true,"imprint":true,"circuit":true,"granular":true,"evolve":true,"society":true})"));
    NEMI_TEST_CHECK(flags.any()&&flags.morph&&flags.crowd);
    auto s=fresh();
    wp::installSuite(s,flags,
        [](Simulation& m){ m.addSystem("host.trails",[](Simulation&){}); },
        [](Simulation& m){ m.addSystem("host.crowd",[](Simulation&){}); },
        [](Simulation& m){ m.addSystem("host.areas",[](Simulation&){}); },
        [](Simulation& m){ m.addSystem("host.granular",[](Simulation&){}); },
        [](Simulation& m){ m.addSystem("host.morph",[](Simulation&){}); });
    std::cout << names(s) << '\n';
    const auto cfg=Json::parse(R"({"morph":true,"crowd":true,"imprint":true,"circuit":true,"granular":true,"evolve":true,"society":true})");
    auto ordinary=fresh();
    wp::installSuite(ordinary,cfg);
    std::cout << names(ordinary) << '\n';
    const auto start=std::chrono::steady_clock::now();
    for(int i=0;i<100;++i) {
        auto sim=fresh();
        wp::installSuite(sim,cfg);
        NEMI_TEST_CHECK(sim.systemCount()==ordinary.systemCount());
    }
    std::cout << "100 setups in " << std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count() << " ms\n";
}

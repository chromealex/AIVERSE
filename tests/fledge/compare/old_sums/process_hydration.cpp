// Run the original complete hydration, including schema registration, on
// the same authoring cases as tests/fledge/modules/process_hydration_test.fdg.
#include "nemilib/world/WorldProcessesMapHydration.h"
#include "tests/AlwaysCheck.h"
#include <chrono>
#include <iostream>
using namespace nemi;
namespace wp=nemi::lib::worldprocess::authoring;
struct Host {
    wp::MapHydration totals;
    std::string name() const { return "hydration"; }
    void setup(Simulation& sim,const Json&,const Json& map) {
        std::vector<Entity> placed;
        for(const auto& row:map["entities"].items()) {
            const auto id=row.getStr("id");
            placed.push_back(id=="alias"?placed.at(0):id=="dead"?kNullEntity:sim.world().create());
        }
        totals=wp::hydrateMap(sim,map,placed);
    }
    void applyCommand(Simulation&,const Command&){}
    void hashState(Simulation&,Hasher&){}
    int result(Simulation&){return 0;}
    bool serializeState(Simulation&,Archive& a){return a.ok();}
};
static wp::MapHydration runMap(const Json& map) {
    Simulation sim(SimConfig{12,20,0,true},std::make_unique<Host>());
    sim.setup(Json::object(),map);
    return sim.module().as<Host>().totals;
}
static void rejected(std::string rows,std::string why) {
    try { runMap(Json::parse("{\"entities\":["+rows+"]}")); }
    catch(const std::invalid_argument& e) {
        std::cout << e.what() << '\n';
        NEMI_TEST_CHECK(e.what()=="World Processes: "+why);
        return;
    }
    NEMI_TEST_CHECK(false);
}
int main() {
    const std::string receiver=R"({"components":{"EchoReceiver":{"zone":"alias","threshold":1,"enabled":false}}})";
    const std::string slot=R"({"components":{"CrowdSlot":{"x":0,"z":0,"enabled":true}}})";
    const std::string force=R"({"components":{"MorphForce":{"node":"missing","x":0,"y":0,"z":0,"enabled":false}}})";
    const auto scene=Json::parse(R"({"entities":[{"id":"hall","components":{"EchoZone":{"enabled":true}}},{"id":"alias"},)"+receiver+","+slot+"]}");
    auto t=runMap(scene);
    NEMI_TEST_CHECK(t.zones==1&&t.receivers==1&&t.extra.crowd&&!t.extra.morph);
    rejected(force+","+receiver,"stale map entity ref alias");
    rejected(force,"stale extended map link missing");
    rejected(R"({"id":"missing"},)"+force,"incompatible extended target missing");
    rejected(R"({"id":"live"},{"id":"alias"},)"+receiver,"incompatible target for EchoReceiver");
    rejected(R"({"id":"dead","components":{"CrowdSlot":{"x":0,"z":0,"enabled":true}}})","linked feature on unspawned entity");
    rejected(R"({"components":{"EchoPortal":{"to":"z","from":"a","loss":0,"bidirectional":true,"enabled":false}}})","stale map entity ref z");
    std::string fields;
    for(int i=0;i<17;++i) {
        if(i) fields+=",";
        fields+=R"({"components":{"GranularField":{"capacity":1000,"initialMass":0,"enabled":true}}})";
    }
    rejected(fields,"too many GRANULAR fields");
    rejected(fields+R"(,{"id":"dead","components":{"EchoZone":{"enabled":true}}})","component on unspawned entity");
    const auto start=std::chrono::steady_clock::now();
    for(int i=0;i<100;++i) NEMI_TEST_CHECK(runMap(scene).receivers==1);
    std::cout << "100 setups in " << std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count() << " ms\n";
}

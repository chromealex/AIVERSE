#include "tools/medical-sdk/Hospital.h"
#include "tests/AlwaysCheck.h"
#include "tools/medical-sdk/FacilityFlow.h"
#include <set>
#include <iostream>
#include <stdexcept>

using namespace aiverse;
using namespace aiverse::medical;
namespace aiverse::platform {bool readContentFile(const std::string&,std::string&){return false;}}
static Json& byId(Json& list,const std::string& id){
    for(auto& row:list.itemsMut())if(row.getStr("id")==id)return row;
    throw std::runtime_error("Missing fixture ID");
}
template<class F> static bool rejects(F fn){
    try{fn();return false;}catch(const std::exception&){return true;}
}
static bool uses(const Json& path,const std::string& id){
    for(const auto& leg:path["legs"].items())if(leg.getStr("edge")==id)return true;
    return false;
}
static void access(){
    auto doc=exampleHospital();
    auto layout=doc["layout"],trip=doc["journey"];
    auto& edges=layout.member("edges");
    auto path=[&]{return hospitalRoute(layout,trip);};
    auto initial=path();
    AIVERSE_TEST_CHECK(initial.getBool("reachable")&&initial.getInt("ticks")==20&&uses(initial,"east-lift"));
    byId(edges,"lower-front").set("closed",Json::fromBool(true));
    AIVERSE_TEST_CHECK(path().getBool("reachable")&&!uses(path(),"lower-front"));
    byId(edges,"east-lift").set("closed",Json::fromBool(true));
    AIVERSE_TEST_CHECK(uses(path(),"west-lift"));
    byId(edges,"west-lift").set("depth",Json::number(int64_t(150)));
    AIVERSE_TEST_CHECK(uses(path(),"west-lift"));
    trip.set("mode",Json::string("stretcher"));
    auto blocked=path();
    AIVERSE_TEST_CHECK(!blocked.getBool("reachable")&&!blocked.getStr("reason").empty()&&blocked["excluded"].size()>=3);
    trip.set("mode",Json::string("walk"));
    AIVERSE_TEST_CHECK(uses(path(),"stair"));
    byId(edges,"stair").set("closed",Json::fromBool(true));
    byId(edges,"west-lift").set("closed",Json::fromBool(true));
    AIVERSE_TEST_CHECK(!path().getBool("reachable"));
    trip.set("to",Json::string("entry"));
    AIVERSE_TEST_CHECK(path().getBool("reachable")&&path()["legs"].size()==0);
    trip.set("to",Json::string("absent"));
    AIVERSE_TEST_CHECK(rejects(path));
    trip=doc["journey"];
    byId(edges,"lower-front").set("to",Json::string("imaging"));
    AIVERSE_TEST_CHECK(rejects(path));
    layout=doc["layout"];
    byId(layout.member("rooms"),"hall").set("x",Json::number(int64_t(0)));
    AIVERSE_TEST_CHECK(rejects(path));
    std::cout<<"HOSPITAL: detour, lift clearance, stairs, closure and invalid topology\n";
}
static void flow(){
    auto doc=exampleHospital();
    auto& settings=doc.member("flow");
    settings.set("count",Json::number(int64_t(0)));
    settings.set("appointments",Json::parse(R"([
        {"tick":0,"priority":0,"mode":"walk","duration":5},
        {"tick":0,"priority":9,"mode":"walk","duration":5}])"));
    auto run=[&]{return facility::simulate(doc["layout"],facility::Stream(settings),10,true).report;};
    // The east lift is exclusive for ten ticks. First verify priority at
    // boarding, then isolate the service queue by routing both via stairs.
    auto lift=run();
    AIVERSE_TEST_CHECK(lift["people"][1].getInt("serviceStart")+10==lift["people"][0].getInt("serviceStart"));
    byId(doc.member("layout").member("edges"),"east-lift").set("closed",Json::fromBool(true));
    auto report=run();
    AIVERSE_TEST_CHECK(report==run()&&report.getInt("finished")==2&&report.getInt("held")==0);
    AIVERSE_TEST_CHECK(report["people"][1].getInt("serviceStart")+5==report["people"][0].getInt("serviceStart"));
    auto& inventory=doc.member("layout").member("resources");
    byId(inventory,"scanner").set("start",Json::number(int64_t(45)));
    AIVERSE_TEST_CHECK(run()["people"][1].getInt("serviceStart")==45);
    settings.set("evacuate",Json::number(int64_t(47)));
    auto alarm=run();
    AIVERSE_TEST_CHECK(alarm.getInt("evacuated")==2&&alarm.getInt("finished")==0&&alarm.getInt("held")==0);
    settings.set("evacuate",Json::number(int64_t(0)));
    AIVERSE_TEST_CHECK(run().getInt("cancelled")==2);
    settings.set("evacuate",Json::number(int64_t(-1)));
    byId(inventory,"scanner").set("end",Json::number(int64_t(40)));
    AIVERSE_TEST_CHECK(rejects(run));
    std::cout<<"FLOW: priority, shift, cancellation, evacuation, resource balance\n";
}
static void experiments(){
    auto doc=exampleHospital();
    auto result=compareHospitals(doc,2);
    AIVERSE_TEST_CHECK(result["layouts"].size()==10&&result["streams"].size()==2);
    AIVERSE_TEST_CHECK(result["streams"][0]["input"]!=result["streams"][1]["input"]);
    std::set<std::string> placements;
    for(const auto& layout:result["layouts"].items()){
        for(const auto& room:layout["layout"]["rooms"].items())if(room.getStr("id")=="imaging")
            placements.insert(room["floor"].dump(-1)+":"+room["x"].dump(-1)+":"+room["z"].dump(-1));
        AIVERSE_TEST_CHECK(layout["personTicks"].size()==12&&layout["runs"].size()==2);
        for(int i=0;i<2;++i){
            const auto& r=layout["runs"][i];
            AIVERSE_TEST_CHECK(r["input"]==result["streams"][i]["input"]);
            AIVERSE_TEST_CHECK(r.getInt("capacity")==r.getInt("held")+r.getInt("free"));
            AIVERSE_TEST_CHECK(r.getInt("admitted")==r.getInt("waiting")+r.getInt("moving")+r.getInt("serving")+
                r.getInt("blocked")+r.getInt("evacuated")+r.getInt("finished"));
        }
    }
    AIVERSE_TEST_CHECK(placements.size()==10&&result==compareHospitals(doc,2));
    auto& f=doc.member("flow");f.set("count",Json::number(int64_t(0)));
    auto& appointments=f.member("appointments");
    auto arrival=Json::parse(R"({"tick":0,"mode":"wheelchair","priority":1,"duration":5})");
    for(int i=0;i<1000;++i)appointments.push(arrival);
    auto run=facility::simulate(doc["layout"],facility::Stream(f),1,true);
    AIVERSE_TEST_CHECK(run.frame.size()==1000&&run.report.getInt("peak")==1000&&run.report.getInt("maxQueue")==999);
    std::cout<<"SIMULATION LAB: 10 placements, 2 shared inputs, 1000 simultaneous arrivals\n";
}
int main(){
    access();flow();experiments();
}

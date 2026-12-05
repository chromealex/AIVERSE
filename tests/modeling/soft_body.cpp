#include "tools/medical-sdk/SoftBody.h"
#include "tests/AlwaysCheck.h"
#include <iostream>
#include <cmath>
using namespace aiverse;
using namespace aiverse::medical;
namespace aiverse::platform {bool readContentFile(const std::string&,std::string&){return false;}}
struct Sink final:HapticSink{
    bool watchdog=true,accept=true,on=false;
    bool armWatchdog(unsigned ms) noexcept override{return watchdog&&ms==50;}
    bool write(const Cue& c) noexcept override{on=c.forceN>0;return accept;}
    void disable() noexcept override{on=false;}
};
void safety(){
    Sink sink;Feedback f(sink);
    AIVERSE_TEST_CHECK(f.arm({.1f,.5f,1,1}));
    auto cue=f.sample(0,5,true);
    AIVERSE_TEST_CHECK(cue.forceN==1&&cue.fingers[1]==1&&cue.fingers[0]==0&&sink.on);
    f.sample(50000,1,true);AIVERSE_TEST_CHECK(!f.active()&&!sink.on);
    f.sample(60000,1,true);AIVERSE_TEST_CHECK(!sink.on);
    AIVERSE_TEST_CHECK(f.arm({}));f.sample(0,1,false);AIVERSE_TEST_CHECK(!f.active());
    sink.accept=false;AIVERSE_TEST_CHECK(f.arm({}));f.sample(0,1,true);
    AIVERSE_TEST_CHECK(!sink.on&&!f.active()&&!f.arm({0,1,20,2}));
    sink.watchdog=false;AIVERSE_TEST_CHECK(!f.arm({}));
}
void gloves(){
    for(bool v4:{false,true}){
        auto packets=Json::array();
        for(int i=0;i<3;i++){
            auto p=Json::parse(v4?R"({"scene":{"newtons":[{"meta":{"hasLeftHand":true},"joints":[
              {"name":"LeftFinger2Proximal","position":{"x":0,"y":0,"z":0}},
              {"name":"LeftFinger2Medial","position":{"x":1,"y":0,"z":0}},
              {"name":"LeftFinger2Distal","position":{"x":1,"y":1,"z":0}}]}]}})":
              R"({"scene":{"actors":[{"meta":{"hasRightGlove":true},"body":{
              "rightIndexProximal":{"position":{"x":0,"y":0,"z":0}},
              "rightIndexMedial":{"position":{"x":1,"y":0,"z":0}},
              "rightIndexDistal":{"position":{"x":1,"y":1,"z":0}}}}]}})");
            auto scene=i==2?Json::object():p["scene"];scene.set("timestamp",Json::number(i*.02,3));
            p.set("scene",scene);packets.push(p);
        }
        auto rows=fingerRecording(packets,v4);
        AIVERSE_TEST_CHECK(rows[0][1].toDouble()==90&&rows[2][1].isNull());
    }
}
void contact(){
    cloth::Lattice l;l.pinBase=false;l.bulkPa=10000;
    l.lower=l.upper={3000,1000,0,0,1};
    std::array<cloth::Probe,1> idle{};
    auto initial=cloth::simulateVolume(l,idle,sphereContact).rest;
    for(auto& p:initial)p=p*.08f;
    auto run=cloth::simulateVolume(l,idle,sphereContact,nullptr,initial);
    AIVERSE_TEST_CHECK(run.frames[0].selfPairs>0);
    l.selfContact=false;
    AIVERSE_TEST_CHECK(!cloth::simulateVolume(l,idle,sphereContact,nullptr,initial).frames[0].selfPairs);
}
int main(int argc,char** argv){
 try{
    const bool metal=argc>1&&std::string(argv[1])=="--metal";
    if(argc>1&&std::string(argv[1])=="--rokoko"){
        auto req=Json::parse(R"({"capture":true,"compact":true})");
        auto r=softBody(req);auto& rows=r["document"]["finger"];
        int valid=0;double lo=180,hi=0;
        for(auto& row:rows.items())if(row[1].isNumber()){
            ++valid;lo=std::min(lo,row[1].toDouble());hi=std::max(hi,row[1].toDouble());
        }
        std::cout<<"right samples="<<rows.size()<<" tracked="<<valid<<" angle="<<lo<<".."<<hi<<" peakN="<<r["peakN"].toDouble()<<std::endl;
        req.set("capture",Json::fromBool(false));req.set("document",r["document"]);
        AIVERSE_TEST_CHECK(valid>=2&&r.dump(-1)==softBody(req).dump(-1));return 0;
    }
    if(!metal){safety();gloves();contact();}
    auto demo=softBody(Json::object());
    for(int cells:{2,4}){
        auto doc=demo["document"];doc.set("cells",Json::number(int64_t(cells)));
        auto req=Json::object();req.set("document",doc);req.set("compareGpu",Json::fromBool(metal));
        auto r=softBody(req);
        std::cout<<"cells="<<cells;
        for(auto key:{"maxDriftPct","peakSpeed","peakN","minRatio","gpuMaxMm"})if(r.has(key))std::cout<<" "<<key<<"="<<r[key].toDouble();
        std::cout<<std::endl;
        AIVERSE_TEST_CHECK(r["tetrahedra"].toDouble()==6*cells*cells*cells&&r["peakN"].toDouble()>0);
        AIVERSE_TEST_CHECK(r["minRatio"].toDouble()>0&&r["maxDriftPct"].toDouble()<3&&r["peakSpeed"].toDouble()<2);
        AIVERSE_TEST_CHECK(r["frames"][50]["points"][0].dump(-1)==r["rest"][0].dump(-1));
        if(metal){AIVERSE_TEST_CHECK(r.has("gpuMaxMm")&&r["gpuMaxMm"].toDouble()<.1);continue;}
        AIVERSE_TEST_CHECK(r.dump(-1)==softBody(req).dump(-1)&&r.getStr("recording").starts_with("AITS1"));
        auto layer=doc["upper"];layer.set("kPa",Json::number(int64_t(55)));doc.set("upper",layer);req.set("document",doc);
        auto stiff=softBody(req);
        AIVERSE_TEST_CHECK(stiff["peakN"].toDouble()!=r["peakN"].toDouble()&&stiff.dump(-1)==softBody(req).dump(-1));
        doc.set("disconnect",Json::number(int64_t(45)));req.set("document",doc);
        auto stopped=softBody(req);
        AIVERSE_TEST_CHECK(stopped["frames"][44].getBool("enabled")&&!stopped["frames"][45].getBool("enabled")&&stopped["frames"][45]["force"].toDouble()==0);
        doc.set("cells",Json::number(int64_t(3)));req.set("document",doc);
        bool rejected=false;try{softBody(req);}catch(const std::exception&){rejected=true;}
        AIVERSE_TEST_CHECK(rejected);
    }
    return 0;
 }catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
}

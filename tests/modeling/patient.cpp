#include "tools/medical-sdk/Patient.h"
#include "tests/AlwaysCheck.h"
#include <algorithm>
#include <iostream>

using namespace aiverse;
using namespace aiverse::medical;
namespace aiverse::platform {bool readContentFile(const std::string&,std::string&){return false;}}
static Json perform(const Json& doc,int choose=-1,int fork=-1){
    auto req=Json::object();req.set("document",doc);
    if(choose>=0)req.set("choose",Json::number(int64_t(choose)));
    if(fork>=0)req.set("fork",Json::number(int64_t(fork)));
    return patient(req);
}
template<class F> static bool rejects(F fn){
    try{fn();return false;}catch(const std::exception&){return true;}
}
int main(){
    auto doc=examplePatient();auto& model=doc["case"]["pulse"];
    auto full=pulse(model,80);
    AIVERSE_TEST_CHECK(full["rows"].size()==81&&full["rows"][14][0].toDouble()==66);
    AIVERSE_TEST_CHECK(full["rows"][1][1].toDouble()==24&&full["rows"][80][0].toDouble()==0);
    for(int t:{0,1,5,6,13,14,34,44,79,80}){
        auto save=Json::parse(pulse(model,t)["checkpoint"].dump(-1));
        auto& keys=save.member("network").membersMut();
        std::reverse(keys.begin(),keys.end());
        auto resumed=pulse(model,80,save);
        for(int j=t;j<=80;++j)AIVERSE_TEST_CHECK(resumed["rows"][j-t]==full["rows"][j]);
    }
    auto changed=model;changed.member("links").itemsMut()[0].set("delay",Json::number(int64_t(0)));
    AIVERSE_TEST_CHECK(rejects([&]{pulse(changed,80);}));
    changed=model;changed.set("inputs",Json::array());
    AIVERSE_TEST_CHECK(rejects([&]{pulse(changed,80,full["checkpoint"]);}));
    auto net=doc["case"]["neuron"];
    auto visits=neuron(net,80);
    AIVERSE_TEST_CHECK(visits==Json::parse(R"([{"tick":4,"node":"brain"},{"tick":16,"node":"cord"},{"tick":31,"node":"heart"},{"tick":39,"node":"lung.L"}])"));
    net.member("links").push(Json::parse(R"({"from":1,"to":0,"delay":1})"));
    AIVERSE_TEST_CHECK(neuron(net,80)==visits);
    net.set("source",Json::number(int64_t(2)));AIVERSE_TEST_CHECK(neuron(net,80).size()==1);
    net.member("nodes").itemsMut()[1]=Json::string("unknown");
    AIVERSE_TEST_CHECK(rejects([&]{neuron(net,80);}));
    auto start=perform(doc);
    AIVERSE_TEST_CHECK(start["known"].size()==0&&start["choices"].size()==2&&start["atlas"]["response"].getStr("emotion")=="fear");
    auto actor=doc;
    actor.member("case").set("character",Json::parse(R"({"name":"Alex_1","guid":"project-model","look":{"version":1,"materials":{},"values":{"skin.freckles":0.3}}})"));
    AIVERSE_TEST_CHECK(perform(actor,0)["document"]["case"]["character"]==actor["case"]["character"]);
    for(auto bad:{R"({"name":"../look"})",R"({"name":"Test","look":false})",R"({"name":"Test","face":false})"}){
        actor.member("case").set("character",Json::parse(bad));
        AIVERSE_TEST_CHECK(rejects([&]{perform(actor);}));
    }
    auto first=perform(doc,0);
    AIVERSE_TEST_CHECK(first["known"].size()==1&&first.getInt("trust")==60&&first["choices"].size()==2);
    auto second=perform(first["document"],0);
    auto good=perform(second["document"],0);
    AIVERSE_TEST_CHECK(good.getBool("passed")&&good.getInt("score")==5&&good["known"].size()==2);
    AIVERSE_TEST_CHECK(good["document"]["case"]==doc["case"]&&rejects([&]{perform(good["document"],0);}));
    auto branch=perform(good["document"],-1,0);
    auto low=perform(branch["document"],1);
    auto reluctant=perform(low["document"],0);
    AIVERSE_TEST_CHECK(reluctant["choices"].size()==1&&rejects([&]{perform(reluctant["document"],0);}));
    auto missed=perform(low["document"],1);
    AIVERSE_TEST_CHECK(!missed.getBool("passed")&&missed.getInt("score")==0&&missed["summaries"][0].getInt("score")==5);
    auto restored=Json::parse(missed["document"].dump(-1));restored.set("score",Json::number(int64_t(100)));
    AIVERSE_TEST_CHECK(perform(restored).getInt("score")==0);
    auto midway=perform(good["document"],-1,1);
    AIVERSE_TEST_CHECK(midway["history"]==first["history"]&&midway["known"]==first["known"]);
    auto bad=doc;bad.member("case").member("nodes").itemsMut()[0].member("choices").itemsMut()[0].set("to",Json::number(int64_t(0)));
    AIVERSE_TEST_CHECK(rejects([&]{perform(bad);}));
    std::string pcm;
    for(int i=0;i<8000;i++)pcm+=(i/30)%2?"4030":"c000";
    auto& line=doc.member("case").member("nodes").itemsMut()[0];line.set("voice",Json::string(pcm));
    auto audio=perform(doc);
    AIVERSE_TEST_CHECK(audio["jaw"].size()==50&&std::any_of(audio["jaw"].items().begin(),audio["jaw"].items().end(),[](auto& v){return v.toDouble()>0;}));
    AIVERSE_TEST_CHECK(audio.dump(-1)==perform(Json::parse(audio["document"].dump(-1))).dump(-1));
    line.set("voice",Json::string("xxxx"));AIVERSE_TEST_CHECK(rejects([&]{perform(doc);}));
    std::cout<<"PULSE 81 rows, 10 restores. NEURON "<<visits.dump(-1)<<" branches 5/5 and 0/5. Offline PCM 50 jaw frames.\n";
}

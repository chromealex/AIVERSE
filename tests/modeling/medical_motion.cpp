#include "tools/medical-sdk/Motion.h"
#include "tools/medical-sdk/Rehab.h"
#include "tests/AlwaysCheck.h"
#include <iostream>
#include <cmath>
using namespace aiverse;
using namespace aiverse::medical;
namespace aiverse::platform { bool readContentFile(const std::string&,std::string&) {return false;} }

static bool rejected(const Json& doc){
    try{analyze(doc);return false;}catch(const std::exception&){return true;}
}
static Json review(const Json& book){
    auto req=Json::object();req.set("workbook",book);return rehabilitation(req);
}
static bool invalidBook(const Json& book){
    try{review(book);return false;}catch(const std::exception&){return true;}
}
static void rehabCases(){
    auto book=exampleRehab();
    auto report=review(book);
    AIVERSE_TEST_CHECK(report["durationRatio"].toDouble()==2&&report["rmsMm"].toDouble()<.01);
    AIVERSE_TEST_CHECK(report.getStr("outcome")=="Complete"&&report["repetitions"].toDouble()==1);
    AIVERSE_TEST_CHECK(!report["frames"][56]["deviations"].has("wrist.L"));
    AIVERSE_TEST_CHECK(report["frames"][40]["supportN"].toDouble()>0);
    const auto& ref=report["summaries"][0];const auto& cur=report["summaries"][1];
    AIVERSE_TEST_CHECK(std::abs(ref["range"].toDouble()-1.52*180/3.14159265)<.1);
    AIVERSE_TEST_CHECK(std::abs(cur["peakSpeed"].toDouble()*2-ref["peakSpeed"].toDouble())<.001);
    AIVERSE_TEST_CHECK(cur["meanAsymmetry"].toDouble()>10&&cur["swayMm"].toDouble()>0);
    book.set("alignment",Json::string("elapsed"));
    auto elapsed=review(book);
    AIVERSE_TEST_CHECK(elapsed["rmsMm"].toDouble()>10&&!elapsed["frames"][41]["reference"].has("angle"));
    book.set("alignment",Json::string("phase"));
    auto& session=book.member("history").at(1);
    session.member("notes").push(Json::parse(R"({"tick":35,"text":"A note"})"));
    auto& samples=session.member("session").member("streams").at(0).member("samples");
    samples.at(40).at(1).member("wrist.L").at(0)=Json::number(.2);
    auto changed=review(book);
    AIVERSE_TEST_CHECK(changed["frames"][40]["deviations"]["wrist.L"].toDouble()>100);
    AIVERSE_TEST_CHECK(review(Json::parse(changed["workbook"].dump(-1))).dump(-1)==changed.dump(-1));
    auto& graph=book.member("graph");
    graph.set("max",Json::number(80.));
    AIVERSE_TEST_CHECK(review(book).getStr("outcome")=="Stopped at limit");
    graph.member("nodes").at(2).set("target",Json::number(81.));
    AIVERSE_TEST_CHECK(invalidBook(book));
    graph.member("nodes").at(2).set("target",Json::number(72.));
    graph.member("nodes").at(2).set("count",Json::number(2.));
    graph.set("max",Json::number(105.));graph.set("step",Json::number(50.));
    auto adapted=review(book);
    AIVERSE_TEST_CHECK(adapted["frames"][80]["target"].toDouble()==105&&adapted["repetitions"].toDouble()==1);
    samples.at(40).at(1).erase("elbow.L");
    auto gap=review(book);
    AIVERSE_TEST_CHECK(!gap["frames"][40].has("angle")&&!gap["frames"][41].has("speed")&&gap["repetitions"].toDouble()==0);
    graph.member("nodes").at(2).set("count",Json::number(1.5));
    AIVERSE_TEST_CHECK(invalidBook(book));
    book=exampleRehab();book.member("graph").member("nodes").eraseAt(0);
    AIVERSE_TEST_CHECK(invalidBook(book));
    book=exampleRehab();book.member("history").at(1).member("notes").push(Json::parse(R"({"tick":81,"text":"Bad"})"));
    AIVERSE_TEST_CHECK(invalidBook(book));
    book=exampleRehab();book.set("current",Json::number(0.));
    AIVERSE_TEST_CHECK(invalidBook(book));
    std::cout<<"Rehab: speed vs pose, measurements, limits, gaps, adaptive sequence and progress replay passed\n";
}
int main(){
    rehabCases();
    auto request=Json::parse(R"({"exportSeries":true,"settings":{"smoothing":1}})");
    auto result=analyze(request);
    const auto& f=result["frames"];
    AIVERSE_TEST_CHECK(f.size()==81 && f[0]["skin"].size()>=12 && result["streams"].size()==8);
    AIVERSE_TEST_CHECK(f[0]["signals"]["demo-plate.y"]["value"].integer()==682);
    AIVERSE_TEST_CHECK(f[0]["supportN"].integer()==682 && f[0].getBool("contact.L"));
    AIVERSE_TEST_CHECK(result["streams"][1].getInt("offsetUs")==-25000);
    AIVERSE_TEST_CHECK(result["streams"][2].getInt("offsetUs")==4000);
    AIVERSE_TEST_CHECK(f[40]["ik"]["wrist.L"][0].toDouble()>.6 && f[40]["ik"]["wrist.R"][0].toDouble()<0);
    AIVERSE_TEST_CHECK(!f[54]["joints"].has("wrist.L")&&!f[54].has("center")&&!f[54].has("supportN"));
    AIVERSE_TEST_CHECK(!f[54]["skin"].has("hand.L")&&f[54]["skin"].has("hand.R"));
    AIVERSE_TEST_CHECK(f[59]["joints"].has("wrist.L")&&f[59].has("center"));
    for(const auto& s:result["streams"].items())if(s.has("series")){
        series::Recording restored;
        AIVERSE_TEST_CHECK(restored.restore(s.getStr("series"))&&restored.encode()==s.getStr("series"));
    }
    request.set("session",Json::parse(result["session"].dump(-1)));
    AIVERSE_TEST_CHECK(analyze(request)["frames"].dump(-1)==f.dump(-1));
    auto& sources=request.member("session").member("streams");
    auto& camera=sources.at(0);
    auto& samples=camera.member("samples");
    samples.itemsMut().resize(3);
    auto& p=samples.at(0).at(1);
    for(const std::string side:{".L",".R"}){
        const int sign=side==".L"?1:-1;
        for(auto key:{"shoulder","hip","elbow","knee","wrist","ankle"}){
            auto& pt=p.member(key+side);
            pt.at(0)=Json::number(double(sign)*(key==std::string("wrist")?2:1));
            pt.at(1)=Json::number(key==std::string("shoulder")||key==std::string("hip")?2.:key==std::string("ankle")?0.:1.);
            pt.at(2)=Json::number(0.);
        }
    }
    p.set("head",Json::parse("[0,3,0,1]"));
    samples.at(1).at(1).member("wrist.L").at(3)=Json::number(.1);
    auto known=analyze(request);
    const auto& first=known["frames"][0];
    AIVERSE_TEST_CHECK(std::abs(first["center"][0].toDouble())<1e-5);
    AIVERSE_TEST_CHECK(std::abs(first["center"][1].toDouble()-(.58*2.5+.26*1.5+.10))<1e-5);
    AIVERSE_TEST_CHECK(std::abs(first["angles"]["elbow.L"].toDouble()-90)<.001);
    AIVERSE_TEST_CHECK(!known["frames"][1]["joints"].has("wrist.L"));
    request.member("settings").set("smoothing",Json::number(.2));
    auto recovered=analyze(request);
    AIVERSE_TEST_CHECK(std::abs(recovered["frames"][2]["joints"]["wrist.L"][0].toDouble()-
        samples[2][1]["wrist.L"][0].toDouble())<1e-5);
    request.member("settings").set("origin",Json::parse("[1,0,0]"));
    request.member("settings").set("scale",Json::number(2.));
    AIVERSE_TEST_CHECK(analyze(request)["frames"][0]["joints"]["wrist.L"][0].integer()==2);
    for(const auto& type:{"body","vr"}){
        camera.set("kind",Json::string(type));
        AIVERSE_TEST_CHECK(analyze(request)["frames"].size()==3);
    }
    sources.at(1).set("sync",Json::parse("[[25000,0],[1025000,1500000]]"));
    AIVERSE_TEST_CHECK(!analyze(request)["streams"][1].getBool("synchronized"));
    sources.eraseAt(1);
    AIVERSE_TEST_CHECK(!analyze(request)["frames"][2].has("supportN"));
    samples.at(2).at(0)=Json::number(0.);
    AIVERSE_TEST_CHECK(rejected(request));
    auto invalid=Json::parse(R"({"session":{"version":1,"streams":[]}})");
    AIVERSE_TEST_CHECK(rejected(invalid));
    auto channel=Json::parse(R"({"session":{"version":1,"streams":[{"id":"lead","kind":"ecg","unit":"mV","sync":[[0,0]],"samples":[[0,[1]],[2500,null],[5000,[2]]]}]}})");
    auto volt=analyze(channel);
    AIVERSE_TEST_CHECK(volt["frames"][1]["signals"]["lead.lead"].getStr("quality")=="missing");
    channel.member("session").member("streams").at(0).set("unit",Json::string("m"));
    AIVERSE_TEST_CHECK(rejected(channel));
    std::cout<<"Motion: 81 frames, 8 streams, deterministic replay, IK, confidence, calibration, COM, force and sync passed\n";
}

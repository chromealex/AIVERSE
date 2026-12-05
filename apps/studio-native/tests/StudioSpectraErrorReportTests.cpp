// Scene SpectraFX runtime errors reach the Console, the inspector and fx_graph_* results.
#include "apps/studio-native/StudioSpectraErrorReport.h"
#include "tests/TestCheck.h"
#include <iostream>

using namespace aiverse;
using namespace aiverse::studio;
namespace {
Json status(const char* general,std::initializer_list<std::pair<const char*,const char*>> effects){
    Json out=Json::object(),map=Json::object();
    for(const auto& [name,why]:effects)map.set(name,Json::string(why));
    out.set("error",Json::string(general));out.set("effects",std::move(map));
    return out;
}
}
int main(){
    StudioSpectraErrorReport report;
    std::vector<StudioSpectraErrorReport::Line> lines;
    // No rendered frame: nothing changes, nothing logged.
    AIVERSE_TEST_CHECK(!report.update(Json(),lines)&&lines.empty());
    AIVERSE_TEST_CHECK(!report.update(status("",{}),lines)&&lines.empty());
    // A hybrid pipeline that fails to compile on Metal (the 2026-12-05 bug).
    const char* compile="Volume render pipeline unavailable (hybrid variant): program_source:596:11: error: redefinition of 'masks'";
    AIVERSE_TEST_CHECK(report.update(status(compile,{{"fn_hybrid",compile}}),lines));
    AIVERSE_TEST_CHECK(lines.size()==1&&lines[0].error&&lines[0].text.find("fn_hybrid")!=std::string::npos&&
                       lines[0].text.find("redefinition of 'masks'")!=std::string::npos);
    AIVERSE_TEST_CHECK(report.effectError("fn_hybrid")==compile&&report.effectError("fn_fire").empty());
    // The same error every frame is logged once.
    lines.clear();
    AIVERSE_TEST_CHECK(!report.update(status(compile,{{"fn_hybrid",compile}}),lines)&&lines.empty());
    // fx_graph_* results carry the scene status; other ops and failed results do not.
    Json args=Json::object();args.set("name",Json::string("fn_hybrid"));
    Json result=Json::object();result.set("ok",Json::fromBool(true));
    report.annotate("fx_graph_set",args,result);
    AIVERSE_TEST_CHECK(result["sceneErrors"].getStr("fn_hybrid")==compile&&result.getStr("effectSceneError")==compile&&
                       result.getStr("sceneError")==compile);
    Json other=Json::object();other.set("ok",Json::fromBool(true));
    report.annotate("map_open",args,other);
    AIVERSE_TEST_CHECK(!other.has("sceneErrors"));
    Json failed=Json::object();failed.set("error",Json::string("x"));
    report.annotate("fx_graph_get",args,failed);
    AIVERSE_TEST_CHECK(!failed.has("sceneErrors"));
    Json unrelated=Json::object();unrelated.set("ok",Json::fromBool(true));
    Json fireArgs=Json::object();fireArgs.set("name",Json::string("fn_fire"));
    report.annotate("fx_graph_get",fireArgs,unrelated);
    AIVERSE_TEST_CHECK(unrelated["sceneErrors"].has("fn_hybrid")&&!unrelated.has("effectSceneError"));
    // A general error not attributed to an effect is logged on its own.
    lines.clear();
    AIVERSE_TEST_CHECK(report.update(status("Scene volume capacity reached",{{"fn_hybrid",compile}}),lines));
    AIVERSE_TEST_CHECK(lines.size()==1&&lines[0].text=="SpectraFX: Scene volume capacity reached");
    // Recovery is reported as an info line and clears the inspector field.
    lines.clear();
    AIVERSE_TEST_CHECK(report.update(status("",{}),lines));
    AIVERSE_TEST_CHECK(lines.size()==1&&!lines[0].error&&lines[0].text.find("recovered")!=std::string::npos);
    AIVERSE_TEST_CHECK(report.effectError("fn_hybrid").empty());
    Json clean=Json::object();clean.set("ok",Json::fromBool(true));
    report.annotate("fx_graph_validate",args,clean);
    AIVERSE_TEST_CHECK(clean["sceneErrors"].isObject()&&clean["sceneErrors"].size()==0&&!clean.has("sceneError"));
    // Bounded: oversized texts are clipped.
    lines.clear();
    const std::string huge(5000,'e');
    Json big=Json::object(),map=Json::object();map.set("fx",Json::string(huge));big.set("effects",map);
    AIVERSE_TEST_CHECK(report.update(big,lines)&&report.effectError("fx").size()==StudioSpectraErrorReport::maxText);
    std::cout<<"Studio SpectraFX error report PASS\n";
}

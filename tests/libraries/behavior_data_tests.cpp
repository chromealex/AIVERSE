#include <aiverselib/BehaviorData.h>
#include <cstdlib>
#include <iostream>
#include <string>

using namespace aiverse;
using namespace aiverse::lib;
static void check(bool value) {if (!value) std::abort();}
template<class Fn>
static void rejects(Fn fn,std::string_view path) {
    try {fn();} catch (const JsonError& e) {
        check(std::string_view(e.what()).find(path)!=std::string_view::npos);return;
    }
    std::abort();
}
int main(int argc,char** argv) {
    check(argc==2);
    const std::string root=argv[1];
    const auto load=[&](const char* file){return Json::parseFile(root+"/"+file);};
    const auto authored=readAiPlanning(load("planning.json"));
    check(authored.definitions.size()==3 && authored.tickCredits==128);
    for (const auto& d:authored.definitions) {
        const auto result=evaluateAiDefinition(d,0,{2,0},{});
        check(result.status==AiPlanStatus::Found && result.action==1);
    }
    const auto canonical=writeAiPlanning(authored);
    check(writeAiPlanning(readAiPlanning(Json::parse(canonical.dump(-1))))==canonical);
    auto reordered=load("planning.json");
    std::reverse(reordered.find("definitions")->itemsMut().begin(),reordered.find("definitions")->itemsMut().end());
    check(writeAiPlanning(readAiPlanning(reordered))==canonical);
    auto bad=load("planning.json");bad.set("typo",Json::fromBool(true));
    rejects([&]{(void)readAiPlanning(bad);},"ai.typo");
    rejects([]{(void)readAiPlanning(Json::parse(R"({"schema":1,"schema":1,"definitions":[]})"));},"ai.schema");
    rejects([]{(void)readAiPlanning(Json::parse(R"({"schema":1.0,"definitions":[]})"));},"ai.schema");
    rejects([]{(void)readAiPlanning(Json::parse(R"({"schema":1e0,"definitions":[]})"));},"ai.schema");
    bad=load("planning.json");bad.set("tickCredits",Json::number(std::int64_t{1}));
    rejects([&]{(void)readAiPlanning(bad);},"ai.definitions[0]");
    auto tree=load("planning.json");auto& nodes=tree.find("definitions")->at(2).member("nodes");
    nodes.at(0).set("children",Json::parse("[0,2]"));
    rejects([&]{(void)readAiPlanning(tree);},"ai.definitions[2]");
    auto htn=load("planning.json");
    htn.find("definitions")->at(1).member("methods").at(0).set("subtasks",Json::parse("[999]"));
    rejects([&]{(void)readAiPlanning(htn);},"ai.definitions[1]");
    auto masks=load("planning.json");
    auto& action=masks.find("definitions")->at(0).member("actions").at(0);
    action.set("set",Json::string("18446744073709551615"));
    check(readAiPlanning(masks).definitions[0].actions[0].set==UINT64_MAX);
    action.set("clear",Json::string("1"));
    rejects([&]{(void)readAiPlanning(masks);},"ai.definitions[0].actions[0]");
    action.erase("clear");action.set("set",Json::string("18446744073709551616"));
    rejects([&]{(void)readAiPlanning(masks);},".set");
    action.set("set",Json::numberText("9007199254740993"));
    rejects([&]{(void)readAiPlanning(masks);},".set");

    const auto model=readAiModel(load("model.json"));
    const auto data=readAiDataset(load("dataset.json"),model);
    check(data.size()==2 && data[0].id==9007199254740993ULL && data[1].id==UINT64_MAX);
    const auto dataset=writeAiDataset(data,model);
    check(writeAiDataset(readAiDataset(Json::parse(dataset.dump(-1)),model),model)==dataset);
    auto duplicate=load("dataset.json");
    duplicate.find("samples")->at(1).set("id",Json::string("18446744073709551615"));
    rejects([&]{(void)readAiDataset(duplicate,model);},"dataset.samples");
    auto unknown=load("dataset.json");
    unknown.find("samples")->at(0).set("action",Json::number(std::int64_t{3}));
    rejects([&]{(void)readAiDataset(unknown,model);},".action");
    auto malformed=load("model.json");
    malformed.find("actions")->at(0).set("weights",Json::parse("[0,0,0,0,0,0,0,1.5]"));
    rejects([&]{(void)readAiModel(malformed);},".weights[7]");
    auto trained=trainAiImitation(model,data,4,1);
    check(trained.has_value());
    const auto modelJson=writeAiModel(*trained);
    const auto frozen=readAiModel(Json::parse(modelJson.dump(-1)));
    check(writeAiModel(frozen)==modelJson);
    for (const auto& s:data)
        check(chooseLearnedAction(frozen,s.features,[](auto){return true;})==s.demonstrated);
    auto reversed=data;std::reverse(reversed.begin(),reversed.end());
    const auto trainedAgain=trainAiImitation(model,reversed,4,1);
    check(trainedAgain && writeAiModel(*trainedAgain)==modelJson);
    const auto director=readAiDirectorConfig(load("director.json"));
    check(director.minimum==100 && director.maximum==900);
    rejects([]{(void)readAiDirectorConfig(Json::parse(R"({"schema":1,"restAt":100,"challengeAt":200})"));},"director");
    const auto query=readAiQueryConfig(load("environment.json"));
    check(query.requiredTags==(std::uint64_t{1}<<63) && query.excludedTags==4);
    rejects([]{(void)readAiQueryConfig(Json::parse(R"({"schema":1,"requiredTags":"1","excludedTags":"1"})"));},"environment");
    const auto shared=readAiPlanning(load("shared-planning.json"));
    check(shared.sharedBudget && shared.capture && shared.tickCredits==9121);
    check(aiVisitCredits(*shared.sharedBudget)==9121);
    check(shared.capture->capacity==8 && shared.capture->labels==std::vector<std::uint32_t>{1,2});
    const auto sharedJson=writeAiPlanning(shared);
    check(writeAiPlanning(readAiPlanning(Json::parse(sharedJson.dump(-1))))==sharedJson);
    check(!sharedJson["sharedBudget"].has("motivation")&&!sharedJson["sharedBudget"].has("group"));
    auto extendedShared=sharedJson;
    extendedShared.set("tickCredits",Json::number(std::int64_t{9221}));
    extendedShared.member("sharedBudget").set("motivation",Json::number(std::int64_t{40}));
    extendedShared.member("sharedBudget").set("group",Json::number(std::int64_t{60}));
    const auto extended=readAiPlanning(extendedShared);
    check(aiVisitCredits(*extended.sharedBudget)==9221);
    check(writeAiPlanning(extended)["sharedBudget"].getInt("group")==60);
    check(!authored.sharedBudget && !authored.capture);
    auto invalidShared=sharedJson;
    invalidShared.member("sharedBudget").set("planning",Json::number(std::int64_t{127}));
    rejects([&]{(void)readAiPlanning(invalidShared);},"ai.sharedBudget.planning");
    invalidShared=sharedJson;
    invalidShared.member("sharedBudget").set("environment",Json::number(std::int64_t{257}));
    rejects([&]{(void)readAiPlanning(invalidShared);},"ai.sharedBudget");
    invalidShared=sharedJson;
    invalidShared.member("capture").set("labels",Json::parse("[1,1]"));
    rejects([&]{(void)readAiPlanning(invalidShared);},"ai.capture");
    invalidShared=sharedJson;
    invalidShared.member("capture").set("labels",Json::parse("[2,1]"));
    check(readAiPlanning(invalidShared).capture->labels==std::vector<std::uint32_t>{1,2});
    auto profiles=canonical;
    profiles.set("livingProfiles",Json::parse(R"([{"id":2,"traits":[900,500,100,500,500,520],"recoveryPerTick":1,"memory":{"capacity":32,"decayInterval":1000,"decayPerInterval":1}},{"id":1,"traits":[100,500,900,500,500,500],"recoveryPerTick":0,"memory":{"capacity":64,"decayInterval":4294967295,"decayPerInterval":0}}])"));
    const auto living=readAiPlanning(profiles);
    check(living.livingProfiles.size()==2&&living.livingProfiles[0].id==1&&living.livingProfiles[1].traits[0]==900);
    const auto livingJson=writeAiPlanning(living);
    check(writeAiPlanning(readAiPlanning(livingJson))==livingJson&&!canonical.has("livingProfiles"));
    auto badProfile=profiles;badProfile.member("livingProfiles").at(1).set("id",Json::number(std::int64_t{2}));
    rejects([&]{(void)readAiPlanning(badProfile);},"ai.livingProfiles");
    badProfile=profiles;badProfile.member("livingProfiles").at(0).member("memory").set("capacity",Json::number(std::int64_t{65}));
    rejects([&]{(void)readAiPlanning(badProfile);},".capacity");
    badProfile=profiles;badProfile.member("livingProfiles").at(0).set("affect",Json::array());
    rejects([&]{(void)readAiPlanning(badProfile);},".affect");
    std::cout<<"AI authoring and offline model roundtrip passed\n";
}

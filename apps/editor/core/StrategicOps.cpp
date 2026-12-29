// The campaign that strategic_* works on (apps/editor/fledge/strategic_ops.fdg): it lives with the open project. See engine/game/Strategic.h.
#include "StrategicOps.h"
#include <algorithm>
#include <filesystem>
#include <memory>
#include <stdexcept>
#include "Workspace.h"
#include "ProjectDocumentJournal.h"
#include "engine/game/Strategic.h"

namespace nemi::editor {

namespace fs = std::filesystem;
using strategic::StrategicGame;

struct StrategicCampaignSession {
    std::string project;
    uint64_t lifetime{},generation{};
    StrategicGame game;
};
namespace {
Json str(const std::string& s) { return Json::string(s); }
StrategicCampaignSession* campaign(Workspace& ws){
    auto* s=ws.strategicCampaign.get();
    return s&&s->project==ws.project.dir&&s->lifetime==ws.projectLifetime()?s:nullptr;
}
StrategicGame& game(Workspace& ws) {
    const auto s=campaign(ws);
    if(!s)throw std::runtime_error("no strategic map loaded for this project lifetime (strategic_load)");
    return s->game;
}
std::string campaignToken(Workspace& ws){
    const auto* s=campaign(ws);
    const auto prefix=std::to_string(ws.projectLifetime())+":";
    return s?prefix+std::to_string(s->generation)+":"+std::to_string(strategic::campaignChecksum(s->game)):prefix+"absent";
}
void installCampaign(Workspace& ws,StrategicGame g){
    const auto* old=campaign(ws);
    if(old&&old->generation==UINT64_MAX)throw std::runtime_error("Campaign generation exhausted");
    const auto generation=old?old->generation+1:1;
    ws.strategicCampaign=std::make_shared<StrategicCampaignSession>(StrategicCampaignSession{
        ws.project.dir,ws.projectLifetime(),generation,std::move(g)});
}
Json loadCampaignDefinition(Workspace& ws,const Json& p){
    if(ws.project.dir.empty())throw std::runtime_error("Open a project first");
    if(p.has("text")){
        if(!p["text"].isString())throw std::runtime_error("Expected campaign JSON text");
        const auto text=p.getStr("text");
        if(text.size()>8u*1024u*1024u)throw std::runtime_error("Campaign JSON exceeds 8 MiB");
        const auto def=Json::parse(text);
        if(!def.isObject())throw std::runtime_error("Expected campaign object");
        return def;
    }
    if(p["def"].isObject())return p["def"];
    const auto file=p.getStr("file","strategic.json");
    if(!file.ends_with(".json"))throw std::runtime_error("Expected project-relative campaign JSON");
    const auto path=project_file_detail::safeTarget(fs::canonical(ws.project.dir),file);
    if(fs::file_size(path)>8u*1024u*1024u)throw std::runtime_error("Campaign JSON exceeds 8 MiB");
    return Json::parseFile(path.string());
}
int64_t count(size_t n) { return int64_t(n); }

// How the campaign stands, without its battles and armies.
Json standing(Workspace& ws) {
    Json r = Json::object();
    r.set("token", str(campaignToken(ws)));
    const auto* s = campaign(ws);
    r.set("available", Json::fromBool(s != nullptr));
    if (!s) return r;
    const StrategicGame& g = s->game;
    r.set("turn", Json::number(int64_t(strategic::campaignTurn(g))));
    r.set("current", Json::number(int64_t(strategic::campaignCurrent(g))));
    r.set("winner", Json::number(int64_t(strategic::campaignWinner(g))));
    Json owners = Json::object();
    for (auto& p : strategic::campaignProvinces(g)) owners.set(p.id, Json::number(int64_t(p.owner)));
    r.set("owners", owners);
    r.set("armies", Json::number(count(strategic::campaignArmies(g).size())));
    r.set("battles", Json::number(count(strategic::campaignBattles(g).size())));
    r.set("canBotPlay", Json::fromBool(strategic::campaignCanBotPlay(g, strategic::campaignCurrent(g))));
    const Json state = strategic::campaignToJson(g);
    if (state.has("diplomacy")) r.set("diplomacy", state["diplomacy"]);
    return r;
}

Json everything(const StrategicGame& g) {
    Json r = Json::object(), state = strategic::campaignToJson(g);
    r.set("saveText", str(state.dump(2))); // whole numbers stay exact in it: a window never makes a save out of `state`
    r.set("state", std::move(state));
    r.set("diplomacy", strategic::campaignDiplomacyView(g));
    r.set("checksum", Json::number(int64_t(strategic::campaignChecksum(g) & 0x7FFFFFFFFFFFFull)));
    return r;
}

void botTurn(StrategicGame& g, int player) {
    if (!strategic::campaignCanBotPlay(g, player)) throw std::runtime_error("Current seat is not an autonomous faction");
    const auto round = strategic::campaignTurn(g);
    strategic::campaignBotTurn(g, player);
    if (strategic::campaignCurrent(g) == player && strategic::campaignTurn(g) == round && !strategic::campaignWinner(g))
        throw std::runtime_error("Bot could not finish its turn");
}

void order(StrategicGame& g, const std::string& what, int player, const Json& value) {
    std::string error;
    bool done = true;
    if (what == "move") {
        done = strategic::campaignMove(g, player, int(value.getInt("army")), strategic::campaignFindProvince(g, value.getStr("to")), &error);
    } else if (what == "recruit") {
        done = strategic::campaignRecruit(g, player, strategic::campaignFindProvince(g, value.getStr("province")), value.getStr("type"),
                                          int(value.getInt("count", 1)), &error);
    } else if (what == "endTurn") done = strategic::campaignEndTurn(g, player, &error);
    else if (what == "diplomacy") done = strategic::campaignDiplomaticOrder(g, player, value, &error);
    else if (what == "battles") strategic::campaignState(g).battleMode = value.str();
    else botTurn(g, player);
    if (!done) throw std::runtime_error(error);
}

// The map of the battle that an army would fight if it went to a province.
Json battle(const StrategicGame& g, const Json& with) {
    const int to = strategic::campaignFindProvince(g, with.getStr("to"));
    if (to < 0) throw std::runtime_error("unknown province");
    const std::vector<strategic::Army> armies = strategic::campaignArmies(g);
    const auto army = std::find_if(armies.begin(), armies.end(), [&](const auto& x) { return x.id == int(with.getInt("army")); });
    if (army == armies.end()) throw std::runtime_error("no such army");
    if (!strategic::campaignMayConquerProvince(g, army->owner, to)) throw std::runtime_error("No hostile battle permitted by diplomacy");
    const auto enemy = std::find_if(armies.rbegin(), armies.rend(), [&](const auto& x) { return x.at == to && x.owner != army->owner; });
    if (enemy == armies.rend()) throw std::runtime_error("no enemy army there");
    return strategic::campaignBattleMap(g, *army, *enemy, to);
}
} // namespace

std::optional<Json> campaignAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (what == "campaign.now") return standing(ws);
    if (what == "campaign.state") return everything(game(ws));
    if (what == "campaign.battle") return battle(game(ws), with);
    if (what == "campaign.load") {
        installCampaign(ws, strategic::campaignCreate(loadCampaignDefinition(ws, with), ws.project.rulesJson, uint64_t(with.getInt("seed", 1))));
        return standing(ws);
    }
    if (what != "campaign.order") return std::nullopt;
    StrategicGame next = game(ws);
    order(next, with.getStr("what"), int(with.getInt("player", strategic::campaignCurrent(next))), with["value"]);
    installCampaign(ws, std::move(next));
    return standing(ws);
}

} // namespace nemi::editor

// Rules of a game (rules.json). In Fledge: engine/fledge/rules_*.fdg.
#include "GameData.h"
#include "fledge/RulesRead.h"
#include "engine/data/JsonCompose.h"
#include "engine/data/ProjectKeys.h"
#include "engine/game/ObjectDeformation.h"
#include "AIControllers.h"
#include "ProgressionData.h"
#include <algorithm>

namespace nemi::game {
using namespace fledge::detail;

bool isAIPreset(const std::string& name) { return nemi_fdg_rules_preset(given(name)); }

AIPlayerRules parseAIPlayerRules(const Json& j, const std::string& where) {
    const fledge::RulesDoc doc(j);
    const ThreadMemory memory;
    fl_arr_long out{};
    doc.done(NEMI_RULES_READER(rules_computer_player)(doc.texts(), doc.spots(), doc.hears(), doc.tell(), given(where), &out));
    return fledge::Unpacked(out).get<AIPlayerRules>();
}

Stat parseStat(const std::string& s, bool* ok) {
    const int stat = nemi_fdg_rules_stat(given(s));
    if (ok) *ok = stat >= 0;
    return stat < 0 ? Stat::Damage : Stat(stat);
}

int Rules::findType(const std::string& id) const {
    for (size_t i = 0; i < types.size(); ++i) if (types[i].id == id) return int(i);
    return -1;
}
int Rules::findResource(const std::string& id) const {
    for (size_t i = 0; i < resources.size(); ++i) if (resources[i].id == id) return int(i);
    return -1;
}
int Rules::findRoom(const std::string& id) const {
    for (size_t i = 0; i < rooms.size(); ++i) if (rooms[i].id == id) return int(i);
    return -1;
}
int Rules::findDiggable(char c) const {
    for (size_t i = 0; i < diggables.size(); ++i) if (diggables[i].ch == c) return int(i);
    return -1;
}
int Rules::findStatus(const std::string& id) const {
    for (size_t i = 0; i < statuses.size(); ++i) if (statuses[i].id == id) return int(i);
    return -1;
}
int Rules::findPlayerAbility(const std::string& id) const {
    for (size_t i = 0; i < playerAbilities.size(); ++i) if (playerAbilities[i].id == id) return int(i);
    return -1;
}
int Rules::findTech(const std::string& id) const {
    for (size_t i = 0; i < techs.size(); ++i) if (techs[i].id == id) return int(i);
    return -1;
}
int Rules::findFaction(const std::string& id) const {
    for (size_t i = 0; i < factions.size(); ++i) if (factions[i].id == id) return int(i);
    return -1;
}
uint64_t Rules::tagMask(const std::string& name) const {
    const auto at = std::find(tagNames.begin(), tagNames.end(), name);
    return at == tagNames.end() ? 0 : uint64_t(1) << (at - tagNames.begin());
}
Real Rules::damageMult(uint16_t d, uint16_t a) const {
    if (d < damageTable.size() && a < damageTable[d].size()) return damageTable[d][a];
    return Real::fromInt(1);
}
bool Rules::matches(const ModTarget& t, uint16_t type) const {
    if (t.all) return true;
    if (t.type != kNoType) return t.type == type;
    return (types[type].tags & t.tags) != 0;
}

VictoryRules loadVictory(const Json& j, const VictoryRules& def) {
    return readRules<VictoryRules>(j, NEMI_RULES_READER(rules_victory), rulesPacked(def));
}
void loadFlowFieldRules(const Json& ff, FlowFieldRules& fr, const std::string& where) {
    fr = readRules<FlowFieldRules>(ff, NEMI_RULES_READER(rules_flow_fields), rulesPacked(fr), given(where));
}

std::string characterUnitType(const Json& rules) { return rules["actor"].getStr("unitType", "character"); }

namespace {
// Rules with characters and unit types: the characters' type exists even when the project does not describe it, so
// every reader of the rules sees the same type list. Without a model it is not drawn.
Json withCharacterType(const Json& j) {
    Json type = Json::parse(R"({"name": "Character", "selectable": false, "health": {"max": 100}})");
    Json move = Json::object();
    move.set("speed", Json::number(int64_t(0)));
    const Json& motor = j["actor"]["motor"];
    move.set("radius", motor.has("radius") ? motor["radius"] : Json::parse("0.3"));
    type.set("move", move);
    Json out = j;
    out.member("types").set("character", type);
    return out;
}
} // namespace

Rules loadRules(const Json& j) {
    if (needsExtends(j)) return loadRules(resolveExtends(j));   // "extends" / "abstract" entries (engine/data/JsonCompose.h)
    if (j.has("designs")) return loadRules(expandDesigns(j));   // agent-mech UD
    if (j["actor"].isObject() && !j["actor"].has("unitType") && j["types"].isObject() && !j["types"].members().empty() && !j["types"].has("character"))
        return loadRules(withCharacterType(j));
    // Module blocks whose parsers treat a non-object as "no block": a JSON text stored as a string (an agent's rules_set)
    // would otherwise switch the whole module off without an error. null still means no block.
    const char* controlKey = project_keys::readKey(j, project_keys::directControl, project_keys::oldControl);
    for (const char* block : {"encounters", controlKey, "arsenal", "careers", "commerce"})
        if (j.has(block) && !j[block].isNull() && !j[block].isObject())
            throw std::runtime_error(std::string(block) + ": expected an object");
    Rules r;
    {
        const std::vector<std::string> controllers = aiControllerNames();
        const fledge::RulesDoc doc(j);
        const ThreadMemory memory;
        fl_arr_long out{};
        doc.done(NEMI_RULES_READER(rules_read)(doc.texts(), doc.spots(), doc.hears(), doc.tell(), GivenTexts(controllers), &out));
        fledge::Unpacked(out, [&](int64_t row) -> const Json& { return doc.at(row); })(r);
    }
    for (const UnitType& t : r.types)
        if (t.view.has("deformation")) (void)readDeformation(t.view["deformation"], false);
    loadProgressionRules(r, j);
    loadRaidRules(r, j);
    if (auto* k = findAIController(r.aiController); k && k->load) k->load(nullptr, j["ai"], Json(), r);   // validate the controller settings now (map part at setup)
    return r;
}

} // namespace nemi::game

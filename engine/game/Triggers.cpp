#include "Triggers.h"
#include "fledge/RulesRead.h"

namespace nemi::game {
// Triggers of rules and maps (Triggers.h). In Fledge: engine/fledge/rules_triggers.fdg.
bool TrigFilter::matches(const Rules& r, uint16_t t) const {
    if (type != kNoType && type != t) return false;
    if (tags && !(r.types[t].tags & tags)) return false;
    if (structures && !r.types[t].structure) return false;
    if (units && r.types[t].structure) return false;
    return true;
}

int TriggerSet::findArea(const std::string& n) const {
    for (size_t i = 0; i < areaNames.size(); ++i) if (areaNames[i] == n) return int(i);
    return -1;
}
int TriggerSet::findTrigger(const std::string& id) const {
    for (size_t i = 0; i < defs.size(); ++i) if (defs[i].id == id) return int(i);
    return -1;
}

void loadTriggers(const Rules& rules, const Json& rulesJson, const Json& mapJson, TriggerSet& out) {
    const fledge::RulesDoc doc({&rulesJson["triggers"], &mapJson["areas"], &mapJson["triggers"]});
    out = readRules<TriggerSet>(doc, NEMI_RULES_READER(rules_triggers), rulesPacked(rules));
}

// runtime: engine/game/lua/triggers.lua (standard Lua library, std.triggers)

} // namespace nemi::game

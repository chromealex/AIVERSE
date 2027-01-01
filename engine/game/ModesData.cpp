// Modes of matches (ModesData.h). In Fledge: engine/fledge/rules_modes.fdg.
#include "GameData.h"
#include "fledge/RulesRead.h"

namespace nemi::game {
std::vector<TimedRule> parseTimedRules(const Rules& r, const std::string& where, const Json& list) {
    return readRules<std::vector<TimedRule>>(list, NEMI_RULES_READER(rules_timed), rulesPacked(r), fledge::detail::given(where));
}
ModesRules parseModes(const Rules& r, const Json& m) { return readRules<ModesRules>(m, NEMI_RULES_READER(rules_modes), rulesPacked(r)); }

// Merges rules "modes", the chosen rules "matchModes" preset and map "modes" (a key in a later block replaces
// the earlier one; false switches it off). Null when no block has modes.
Json effectiveModes(const Json& rules, const Json& map, std::string* presetId) {
    Json out;
    auto merge = [&](const Json& src) {
        if (src.isNull()) return;
        if (src.type() == Json::Type::Bool && !src.boolean(true)) { out = Json(); return; }
        if (!src.isObject()) return;
        if (!out.isObject()) out = Json::object();
        for (auto& [k, v] : src.members()) {
            if (v.type() == Json::Type::Bool && !v.boolean(true)) out.erase(k);
            else out.set(k, v);
        }
    };
    merge(rules["modes"]);
    std::string id = map.getStr("matchMode", rules.getStr("matchMode"));
    if (!id.empty()) {
        const Json& p = rules["matchModes"][id];
        if (!p.isObject()) throw std::runtime_error("matchMode: unknown preset '" + id + "'");
        merge(p["modes"].isNull() ? Json::object() : p["modes"]);
    }
    merge(map["modes"]);
    if (presetId) *presetId = id;
    return out;
}

} // namespace nemi::game

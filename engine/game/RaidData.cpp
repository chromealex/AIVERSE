// Rules and maps "raid" (RaidData.h). In Fledge: engine/fledge/rules_raid.fdg.
#include "GameData.h"
#include "fledge/RulesRead.h"

namespace nemi::game {
void loadRaidRules(Rules& r, const Json& j) {
    if (!j["raid"].isNull()) r.raid = readRules<RaidRules>(j, NEMI_RULES_READER(rules_raid), rulesPacked(r));
}
RaidRules raidRulesForMap(const Rules& r, const Json& map) {
    if (map["raid"].isNull()) return r.raid;
    return readRules<RaidRules>(map, NEMI_RULES_READER(rules_map_raid), rulesPacked(r));
}
} // namespace nemi::game

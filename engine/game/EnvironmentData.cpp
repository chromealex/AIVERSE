// Rules and maps "environment" (Environment.h). In Fledge: engine/fledge/rules_environment.fdg.
#include "Environment.h"
#include "fledge/RulesRead.h"

namespace nemi::game {
void loadEnvironment(EnvDef& d, const Rules& r, const Json& rules, const Json& map) {
    if (!rules["environment"].isObject() && !map["environment"].isObject()) return;
    const fledge::RulesDoc doc({&rules["environment"], &map["environment"]});
    d = readRules<EnvDef>(doc, NEMI_RULES_READER(rules_environment), rulesPacked(r));
    for (EnvSpline& s : d.splines) s.build(s.points, s.loop);
}
} // namespace nemi::game

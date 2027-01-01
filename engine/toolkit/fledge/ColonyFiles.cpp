// Settlements, grids and rules of the bot from JSON (settlement_files.fdg); apart from Colony.cpp, which does without Json.
#include "engine/toolkit/fledge/ColonyRows.h"
#include "engine/data/Json.h"

namespace nemi::lib::mechanics {

using namespace fledge::detail;

namespace {

systems::Quantities quantities(const int64_t*& at) {
    systems::Quantities out;
    for (int64_t i = *at++; i > 0; --i, at += 2) out.emplace_hint(out.end(), at[0], at[1]);
    return out;
}

} // namespace

ColonyDefs readColonyDefinitions(const Json& j, const ColonyConfig& config) {
    const std::string text = j.dump(-1);
    const ThreadMemory memory;
    fl_arr_long row{};
    if (nemi_fdg_settle_read(given(text), value(config), &row) != 0) throw JsonError(nemi_fdg_error());
    const int64_t* at = row.ptr;
    ColonyDefs d;
    d.config = config;
    d.restNeed = *at++;
    for (int64_t i = *at++; i > 0; --i) {
        ColonyNeedDef n{at[0], at[1], at[2], at[3], at[4], at[5], {}};
        at += 6;
        for (int64_t k = *at++; k > 0; --k, at += 2) n.mood.push_back({at[0], at[1]});
        d.needs.emplace(n.id, std::move(n));
    }
    for (int64_t i = *at++; i > 0; --i, at += 3) d.restores.push_back({ColonyActivity(at[0]), at[1], at[2]});
    for (int64_t i = *at++; i > 0; --i, at += 4) d.meals.push_back({at[0], at[1], at[2], at[3]});
    for (int64_t i = *at++; i > 0; --i, at += 2) d.workTypes.emplace(at[0], ColonyWorkTypeDef{at[0], int(at[1])});
    for (int64_t i = *at++; i > 0; --i) {
        ColonyRecipeDef r{at[0], at[1], at[2], at[3], {}, {}};
        at += 4;
        r.inputs = quantities(at);
        r.outputs = quantities(at);
        d.recipes.emplace(r.id, std::move(r));
    }
    for (int64_t i = *at++; i > 0; --i) {
        ColonyBlueprintDef b{at[0], at[1], at[2], at[3], at[4] != 0, {}};
        at += 5;
        b.cost = quantities(at);
        d.blueprints.emplace(b.id, std::move(b));
    }
    for (int64_t i = *at++; i > 0; --i, at += 5) d.gathers.emplace(at[0], ColonyGatherDef{at[0], at[1], at[2], at[3], at[4]});
    for (int64_t i = *at++; i > 0; --i, at += 8) d.hauls.emplace(at[0], ColonyHaulDef{at[0], at[1], at[2], at[3], at[4], at[5], at[6], at[7]});
    for (int64_t i = *at++; i > 0; --i, at += 7) d.alerts.emplace(at[0], ColonyAlertDef{at[0], at[1], at[2], at[3], at[4], at[5] != 0, at[6] != 0});
    return d;
}

PowerGridState readPowerGrid(const Json& j) {
    const std::string text = j.dump(-1);
    const ThreadMemory memory;
    fl_arr_long row{};
    if (nemi_fdg_power_read(given(text), &row) != 0) throw JsonError(nemi_fdg_error());
    const int64_t *at = row.ptr, *end = at + row.len;
    PowerGridState s;
    s.restoreDelayTicks = *at++;
    for (int64_t i = *at++; i > 0; --i, at += 10) {
        PowerNode n;
        n.id = at[0];
        n.medium = at[1];
        n.kind = PowerNodeKind(at[2]);
        n.output = at[3];
        n.demand = at[4];
        n.priority = at[5];
        n.capacity = at[6];
        n.rate = at[7];
        n.charge = at[8];
        n.enabled = at[9] != 0;
        s.nodes.emplace_hint(s.nodes.end(), n.id, n);
    }
    for (; at != end; at += 2) s.links.emplace_back(at[0], at[1]);
    return s;
}

} // namespace nemi::lib::mechanics

namespace nemi::lib::bots {

using namespace mechanics;
using namespace fledge::detail;

ColonyPlannerConfig readColonyPlanner(const Json& j, const ColonyDefs& defs) {
    const std::string text = j.dump(-1);
    const ThreadMemory memory;
    const ColonyIds& l = ColonyIds::of(defs);
    fl_arr_long row{};
    if (nemi_fdg_settle_read_plan(given(text), COLONY_IDS(l), &row) != 0) throw JsonError(nemi_fdg_error());
    const int64_t* at = row.ptr;
    ColonyPlannerConfig c;
    c.intervalTicks = *at++;
    c.maxCommands = *at++;
    for (int64_t i = *at++; i > 0; --i) {
        ColonyPlanRule r{at[0], at[1], {}, ColonyPlanAction(at[2]), at[3], at[4], at[5], at[6], at[7]};
        at += 8;
        for (int64_t k = *at++; k > 0; --k, at += 4) r.when.push_back({ColonyPlanMetric(at[0]), at[1], at[2] != 0, at[3]});
        c.rules.push_back(std::move(r));
    }
    return c;
}

} // namespace nemi::lib::bots

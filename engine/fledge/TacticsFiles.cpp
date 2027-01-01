// Fights from JSON (tactics_files.fdg); apart from Tactics.cpp, which does without Json.
#include "TacticsRows.h"
#include "engine/data/Json.h"

namespace nemi::lib::mechanics {

using namespace fledge::detail;

TacticsRules readTacticsRules(const Json& j, TacticsRules r) {
    const std::string text = j.dump(-1);
    const ThreadMemory memory;
    TacticsLaws out{};
    if (nemi_fdg_tactics_read_laws(given(text), lawsOf(r), &out) != 0) throw JsonError(nemi_fdg_error());
    return {value(out.fire), out.rounds, out.attack_ends};
}

TacticsScenarioData readTacticsScenario(const Json& root, const TacticsRules& defaults) {
    const std::string text = root.dump(-1);
    const ThreadMemory memory;
    fl_arr_long row{};
    if (nemi_fdg_tactics_read(given(text), lawsOf(defaults), &row) != 0) throw JsonError(nemi_fdg_error());
    const int64_t *at = row.ptr, *end = at + row.len;
    const auto next = [&] { return int32_t(*at++); };
    TacticsScenarioData out;
    TacticsGrid& g = out.scenario.grid;
    g.shape = TacticsShape(next());
    g.width = next();
    g.height = next();
    TacticsRules& r = out.scenario.rules;
    TacticsFireRules& f = r.fire;
    for (int32_t* to : {&f.halfCoverMilli, &f.fullCoverMilli, &f.flankBonusMilli, &f.rangePenaltyMilli, &f.overwatchPenaltyMilli, &f.minHitMilli, &f.maxHitMilli, &f.coverCosMilli, &r.roundLimit})
        *to = next();
    r.attackEndsTurn = next() != 0;
    const size_t kinds = size_t(next());
    g.cells.resize(size_t(g.width) * size_t(g.height));
    for (TacticsCell& c : g.cells) {
        c.cost = uint8_t(next());
        c.cover = TacticsCover(next());
        c.blocksSight = next() != 0;
    }
    for (size_t i = 0; i < kinds; ++i) {
        TacticsUnitDef d;
        d.id = *at++;
        d.name = root["unitTypes"][i]["name"].str();
        for (int32_t* to : {&d.hp, &d.ap, &d.mobility, &d.aimMilli, &d.damage, &d.flankDamage, &d.optimalRange, &d.maxRange, &d.sight, &d.initiative}) *to = next();
        out.scenario.defs.emplace(d.id, std::move(d));
    }
    while (at != end) {
        TacticsUnit u;
        u.id = *at++;
        u.def = *at++;
        u.team = next();
        u.cell = next();
        out.units.push_back(std::move(u));
    }
    return out;
}

} // namespace nemi::lib::mechanics

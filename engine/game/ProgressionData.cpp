// rules "progression": the library reads the definitions, Fledge the rest (engine/fledge/progression_rules.fdg).
#include "ProgressionData.h"
#include "GameData.h"
#include "fledge/RulesRead.h"
#include "engine/mechanics/PerksData.h"
#include "engine/mechanics/PerksPersistence.h"
#include <stdexcept>

namespace nemi::game {

template <class F> void fields(ProgFlightVariant& v, F&& f) { f(v.type, v.weapon, v.mask, v.flight, v.perkOf, v.baseCount); }

namespace {
namespace lg = nemi::lib::mechanics;

// The numbers of `extra` in progression_rules.fdg.
struct Extension {
    int64_t id = 0;
    ProgPerkExt perk;
};
template <class F> void fields(Extension& v, F&& f) { f(v.id, v.perk.bullets, v.perk.onHit, v.perk.onHitChance, v.perk.everyNth); }
struct Extra {
    ProgressionRules& p;
    std::vector<uint16_t> kinds;
    std::vector<Extension> more;
};
template <class F> void take(Extra& v, F&& f) {
    ProgressionRules& p = v.p;
    f(p.perk.choices, p.perk.rerolls, p.perk.maxLevel, p.perk.maxRecruitsPerSlot, p.perk.maxSquad, p.perk.rerollAvoidsRepeat, p.perk.xpGrowth);
    f(p.pickup.collectRadius, p.pickup.magnetRadius, p.pickup.grabRadius, p.pickup.attractSpeed, p.pickup.attractAccel, p.pickup.maxSpeed, p.pickup.lifetime,
      p.pickup.landing, p.pickup.maxOrbs);
    f(p.summon.progressTicks, p.summon.cooldownTicks, p.summon.maxAllies, p.summon.charges, p.summon.chargeRecharge, p.summon.resetOnExit);
    f(p.allyFollow, p.allyLifetimeSeconds, p.critDamageMilli, p.players, p.killXp, p.orbs, p.orbsForKiller, p.autoOpen, p.pauseOnOffer, p.offerAtCircles,
      p.decks, p.defaultDeck, v.kinds, p.typeUnit, v.more, p.bulletPerks, p.bulletMaskOf, p.restrictedVariants, p.variants);
}

// What the reader has to know: weapons, units and perks.
fledge::Packed known(const Rules& r, const ProgressionRules& p) {
    fledge::Packed out;
    out(r.types.size());
    for (const UnitType& t : r.types) {
        const size_t weapons = std::min<size_t>(t.weapons.size(), 4);
        out(t.id, weapons);
        for (size_t w = 0; w < weapons; ++w) out(t.weapons[w].projectileSpeed > Real{}, t.weapons[w].flight);
    }
    out(p.defs.units.size());
    for (const auto& [id, unit] : p.defs.units) out(id, unit.hero);
    out(p.defs.perks.size());
    for (const auto& [id, perk] : p.defs.perks) out(id, perk.bearer, perk.scope == lg::PerkScope::Slot, perk.units, perk.maxSelections);
    out(r.perkHits, p.pickup.collectRadius, p.pickup.magnetRadius, p.pickup.grabRadius, p.pickup.attractSpeed, p.pickup.attractAccel, p.allyFollow);
    return out;
}
} // namespace

void loadProgressionRules(Rules& r, const Json& j0) {
    const Json& j = j0["progression"];
    if (j.isNull()) return;
    auto made = std::make_shared<ProgressionRules>();
    ProgressionRules& p = *made;
    p.enabled = true;
    const fledge::RulesDoc doc(j);
    {
        const fledge::detail::ThreadMemory memory;
        fl_str text{};
        doc.done(NEMI_RULES_READER(progression_library)(doc.texts(), doc.spots(), doc.hears(), doc.tell(), &text));
        const Json library = Json::parse(fledge::detail::text(text));
        try {
            p.defs = lg::readPerkDefinitions(library);
            p.points = lg::readSummonPoints(library);
        } catch (const JsonError& e) { throw std::runtime_error(std::string("progression: ") + e.what()); }
    }
    {
        const fledge::Packed sent = known(r, p);
        const fledge::detail::ThreadMemory memory;
        fl_arr_long out{};
        doc.done(NEMI_RULES_READER(progression_rules)(doc.texts(), doc.spots(), doc.hears(), doc.tell(), fledge::detail::items(std::span(sent.n)), &out));
        Extra extra{p, {}, {}};
        fledge::Unpacked in(out, [&](int64_t row) -> const Json& { return doc.at(row); });
        take(extra, in);
        for (Extension& e : extra.more) {
            p.anyNth |= e.perk.everyNth > 0;
            p.ext[e.id] = std::move(e.perk);
        }
        for (uint16_t kind : extra.kinds) p.unitType[p.typeUnit[kind]] = kind;
        for (size_t i = 0; i < p.variants.size(); ++i) {
            const ProgFlightVariant& v = p.variants[i];
            p.variantOf[uint64_t(v.type) << 40 | uint64_t(v.weapon) << 32 | v.mask] = int(i);
        }
    }
    p.defsHash = lg::perkDefinitionsHash(p.defs);
    p.configHash = lg::progressionConfigHash(p.perk, p.pickup, p.summon);
    r.progression = std::move(made);
}

} // namespace nemi::game

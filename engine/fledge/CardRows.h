#pragma once
// A card library as rows for the functions of card_library.fdg. Only for CardGame.cpp and CardLibrary.cpp.
#include "CardGame.h"
#include "Call.h"
#include <algorithm>

namespace nemi::lib::mechanics {

static_assert(sizeof(CardEffectDef) == sizeof(CardWork) && offsetof(CardEffectDef, to) == offsetof(CardWork, to));

inline CardVariant variantOf(const CardRules& r) {
    return {r.seats, r.startingHand, r.maxHand, r.startingHealth, r.energyStart, r.energyGain, r.energyMax, r.drawPerTurn, r.boardLimit, r.turnLimit, r.mulliganPenalty,
            r.deckMin, r.deckMax, int32_t(r.mulligan), r.firstPlayerSkipsDraw, r.fatigue, r.separateCombat, r.unitsAttackImmediately};
}

struct CardLaws {
    CardVariant rules;
    std::vector<CardLaw> cards;
    std::vector<CardEffectDef> works;

    static const CardLaws& of(const CardLibrary& lib) {
        static thread_local CardLaws l;
        l.rules = variantOf(lib.rules);
        l.cards.clear();
        l.works.clear();
        for (const auto& [id, d] : lib.cards) {
            const size_t effects = std::min<size_t>(d.effects.size(), 1000);
            l.cards.push_back({id, int32_t(d.kind), d.cost, d.power, d.health, int32_t(d.target), int32_t(d.side), int32_t(l.works.size()), d.id == id ? int32_t(effects) : -1, d.guard, d.rush});
            l.works.insert(l.works.end(), d.effects.begin(), d.effects.begin() + ptrdiff_t(effects));
        }
        return l;
    }
};
#define CARD_LAWS(l) (l).rules, items(std::span<const CardLaw>((l).cards)), items(std::span<const CardEffectDef>((l).works))

} // namespace nemi::lib::mechanics

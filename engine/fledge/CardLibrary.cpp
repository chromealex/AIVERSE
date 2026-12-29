// Card libraries from JSON (card_library.fdg); apart from CardGame.cpp, which does without Json.
#include "CardRows.h"
#include "engine/data/Json.h"

namespace nemi::lib::mechanics {

using namespace fledge::detail;

CardLibrary readCardLibrary(const Json& root, const CardRules& defaults) {
    const std::string text = root.dump(-1);
    const ThreadMemory memory;
    fl_arr_long row{};
    if (nemi_fdg_card_read_library(given(text), variantOf(defaults), &row) != 0) throw JsonError(nemi_fdg_error());
    const int64_t* at = row.ptr;
    CardLibrary lib;
    CardRules& r = lib.rules;
    for (int32_t* to : {&r.seats, &r.startingHand, &r.maxHand, &r.startingHealth, &r.energyStart, &r.energyGain, &r.energyMax, &r.drawPerTurn, &r.boardLimit, &r.turnLimit, &r.mulliganPenalty,
                        &r.deckMin, &r.deckMax})
        *to = int32_t(*at++);
    r.mulligan = CardMulligan(*at++);
    for (bool* to : {&r.firstPlayerSkipsDraw, &r.fatigue, &r.separateCombat, &r.unitsAttackImmediately}) *to = *at++ != 0;
    const size_t many = size_t(*at++);
    const int64_t* effect = at + many * 10;
    for (size_t i = 0; i < many; ++i, at += 10) {
        CardDef d;
        d.id = at[0];
        d.name = root["cards"][i]["name"].str();
        d.kind = CardKind(at[1]);
        d.cost = int32_t(at[2]);
        d.power = int32_t(at[3]);
        d.health = int32_t(at[4]);
        d.target = CardTarget(at[5]);
        d.side = CardSide(at[6]);
        d.guard = at[7] != 0;
        d.rush = at[8] != 0;
        for (int64_t k = 0; k < at[9]; ++k, effect += 3) d.effects.push_back({CardEffectOp(effect[0]), int32_t(effect[1]), CardEffectTo(effect[2])});
        lib.cards.emplace(d.id, std::move(d));
    }
    return lib;
}

std::vector<std::vector<int64_t>> readCardDecks(const Json& root, const CardLibrary& lib) {
    const std::string text = root.dump(-1);
    const ThreadMemory memory;
    const CardLaws& l = CardLaws::of(lib);
    fl_arr_long row{};
    if (nemi_fdg_card_read_decks(given(text), l.rules, items(std::span<const CardLaw>(l.cards)), &row) != 0) throw JsonError(nemi_fdg_error());
    std::vector<std::vector<int64_t>> out;
    for (const int64_t *at = row.ptr, *end = at + row.len; at != end; at += 1 + *at) out.emplace_back(at + 1, at + 1 + *at);
    return out;
}

} // namespace nemi::lib::mechanics

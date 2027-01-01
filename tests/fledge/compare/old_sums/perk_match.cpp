// Match the public Perks.h API, including admission events, the full
// progression record and owner decisions for each revision.
#include "engine/mechanics/PerksData.h"
#include "engine/mechanics/PerksPersistence.h"
#include <cstdio>
#include <cstdlib>

using namespace nemi;
using namespace nemi::lib::mechanics;

static uint64_t sum = 14695981039346656037ull;
static void word(uint64_t x) { sum = (sum ^ x) * 1099511628211ull; }
static void events(const std::optional<std::vector<PerkEvent>>& list) {
    if (!list) std::abort();
    word(list->size());
    for (const auto& e : *list) {
        word(int(e.kind)); word(e.player); word(e.perk); word(e.slot); word(e.value); word(e.extra);
        word(e.hook.size());
        for (auto c : e.hook) word(c);
    }
}
static void record(const PerkState& s) {
    const auto bytes = save(s);
    if (bytes.empty()) std::abort();
    for (unsigned char c : bytes) word(c);
}

int main() {
    auto d = readPerkDefinitions(Json::parse(R"({"units":[{"id":1,"hero":true,"perks":[1]},{"id":2,"perks":[1]}],
        "perks":[{"id":1,"hook":"initial"},{"id":2,"scope":"slot","effects":[{"stat":"moveSpeed","value":35}]},
            {"id":3,"maxSelections":2},{"id":4,"scope":"slot"},{"id":5,"maxSelections":3}],
        "xp":{"toNext":[3,6,9],"kill":[{"kind":7,"xp":2}]},"offers":{"default":["recruit","slotPerk","playerPerk"]}})"));
    PerkConfig c;
    c.rerolls=1;
    for (int seed=1; seed<=32; ++seed) {
        auto deck=readBattleDeck(Json::parse(R"({"player":1,"slots":[{"unit":1,"perks":[2]},{"unit":2}]})"));
        PerkState s;
        seedPerks(s,seed);
        events(addPlayer(d,s,deck,17));
        if (addPlayer(d,s,deck)) std::abort();
        deck.slots[0].perks.clear();
        auto& p=s.players.at(1);
        record(s);
        events(grantXp(d,c,s,1,13));
        events(openOffer(d,c,s,1));
        events(rerollOffer(d,c,s,1,p.offer.revision));
        for (int level=0; level<2; ++level) {
            for (const auto& i : p.offer.items) word(itemValid(d,c,p,i));
            if (selectOffer(d,c,s,1,p.offer.revision,size_t(-1),23)) std::abort();
            const auto choice=seed%2 ? *botOfferChoice(d,c,p,false) : size_t(seed%p.offer.items.size());
            events(selectOffer(d,c,s,1,p.offer.revision,choice,23+level));
            record(s);
        }
        word(levelProgressMilli(d,c,p));
        word(*xpToNext(d,c,p.level));
        word(killXp(d,7)); word(killXp(d,42));
        word(squadSize(p)); word(slotActive(p,1)); word(recruitsOf(p,0));
        word(canSelect(d,p,3,-1)); word(canSelect(d,p,4,0));
        word(hasPerkFor(p,1,1)); word(hasPerkFor(p,2,1));
        word(perkCount(p,1,PerkScope::Player,4)); word(perkCount(p,2,PerkScope::Slot,0));
        word(evaluateStat(d,p,perk_stat::MoveSpeed,1000,0));
        word(clearPerks(s,1,-1,true)); word(clearPerks(s,1,0,false));
        record(s);
        word(clearPerks(s,1,-2,false));
        record(s);
        p.offer.open=true;
        p.offer.revision=UINT32_MAX;
        if (!closeOffer(s,1) || p.offer.revision!=0) std::abort();
        p.nextOccurrence=uint64_t(1)<<63;
        if (!grantPerk(d,s,1,3,-1,88) || !valid(s) || p.mods.back().id!=(uint64_t(1)<<63)) std::abort();
    }
    std::printf("%llu\n",static_cast<unsigned long long>(sum));
}

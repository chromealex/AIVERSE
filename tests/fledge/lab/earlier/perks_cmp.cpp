// Perks, decks, points on the ground and calls for allies over perks.fdg, pickups.fdg and summons.fdg. The digests come from the C++ that they
// took the place of.
#include "engine/mechanics/PerksPersistence.h"
#include <bit>
#include <cstdio>
#include <chrono>
#include <cstdlib>
#include <set>
using namespace nemi;
using namespace nemi::lib::mechanics;

namespace {

uint64_t state, sum;
int failures = 0;
long kinds[60];std::set<std::string> texts;
int64_t pick(int64_t low, int64_t high) {
    state = splitMix64(state);
    return low + int64_t(state % uint64_t(high - low + 1));
}
bool once(int64_t in) { return pick(1, in) == 1; }
// In hundredths: from low/100 to high/100.
Real part(int64_t low, int64_t high) { return Real::fromRatio(pick(low, high), 100); }
Vec3 point(int64_t reach) {
    const auto x = part(-reach, reach), y = part(-50, 50), z = part(-reach, reach);
    return {x, y, z};
}
std::vector<int64_t> ids(int64_t most, int64_t high) {
    std::vector<int64_t> out;
    for (int64_t id = 1; id <= high && int64_t(out.size()) < most; ++id) if (once(high / most + 2)) out.push_back(id);
    if (once(300) && !out.empty()) out.push_back(out[0]);
    if (once(300)) out.push_back(high + 1);
    return out;
}

void add(uint64_t v) { sum = splitMix64(sum ^ v); }
void add(const std::string& text) { Hasher h; h.str(text); add(h.value()); texts.insert(text); }
void add(const std::optional<std::vector<PerkEvent>>& events) {
    add(uint64_t(events.has_value()));
    if (events) for (const auto& e : *events) { ++kinds[int(e.kind)]; add(uint64_t(e.kind)); add(uint64_t(e.player)); add(uint64_t(e.perk)); add(uint64_t(e.slot)); add(uint64_t(e.value)); add(uint64_t(e.extra)); add(e.hook); }
}
template <class T> void spoil(T& v, int64_t low, int64_t high) { if (once(400)) v = T(pick(low, high)); }

PerkDefinitions definitions() {
    PerkDefinitions d;
    const int64_t perks = pick(1, 14), units = pick(2, 6);
    for (int64_t id = 1; id <= 5; ++id) if (once(2)) d.stats[id] = {id, "s", pick(-500, 0), pick(500, 5000)};
    for (int64_t id = 1; id <= units; ++id) d.units[id] = {id, pick(0, 9), id == 1, ids(3, perks)};
    for (int64_t id = 1; id <= perks; ++id) {
        PerkDef p;
        p.id = id;
        p.hook = once(3) ? "hook" + std::to_string(id) : "";
        p.scope = PerkScope(pick(0, 1));
        p.bearer = once(4) ? pick(1, 3) : 0;
        for (int64_t k = pick(0, 4); k > 0; --k) {
            ModEffect e{pick(1, 5), ModOp(pick(0, 2)), pick(0, 3000), int32_t(once(3) ? pick(0, 4) : -1), once(5) ? pick(1, 3) : 0};
            spoil(e.stat, -1, 0); spoil(e.op, 3, 4); spoil(e.value, -5, 2000000); spoil(e.stage, -2, 16);
            p.effects.push_back(e);
        }
        p.maxSelections = uint32_t(pick(0, 3)); p.minLevel = uint32_t(once(3) ? pick(0, 6) : 0); p.weight = pick(0, 200);
        if (once(4)) p.needs = ids(2, perks);
        if (once(4)) p.excludes = ids(2, perks);
        if (once(4)) p.units = ids(2, units);
        p.offerable = !once(6); p.aiPriority = int32_t(pick(0, 6)); p.aiPriorityLowHealth = int32_t(pick(-1, 4));
        spoil(p.maxSelections, 1000, 1001); spoil(p.weight, -1, 0); spoil(p.id, 1, 3); spoil(p.upgrades, 1, perks + 1);
        d.perks[id] = p;
    }
    for (auto& [id, p] : d.perks) if (id > 1 && once(4) && d.perks.at(id - 1).scope == p.scope) p.upgrades = id - 1;
    d.deck.maxSlots = uint32_t(pick(4, 8)); d.deck.maxSameUnit = uint32_t(once(2) ? 0 : 3); d.deck.budget = once(3) ? pick(10, 60) : 0; d.deck.heroSlot0 = !once(5);
    for (int64_t k = pick(0, 2), tech = 0; k > 0; --k) d.deck.choices.push_back({tech += pick(once(40) ? 0 : 1, 9), uint32_t(pick(once(80) ? 0 : 1, 5))});
    if (once(2)) for (int64_t k = pick(1, 9); k > 0; --k) d.xpToNext.push_back(pick(once(200) ? 0 : 1, 30));
    else for (int64_t k = pick(0, 5), x = 0; k > 0; --k) d.xpCurve.push_back({x += pick(once(100) ? 0 : 1, 4), pick(once(200) ? 0 : 1, 40)});
    auto variants = [&] {
        std::vector<VariantDef> list;
        for (int64_t k = pick(0, 4); k > 0; --k) {
            VariantDef v{OfferVariant(pick(0, 3)), 0};
            if (once(3)) { v.perk = pick(1, perks); v.type = once(9) ? OfferVariant(pick(0, 3)) : d.perks.at(v.perk).scope == PerkScope::Slot ? OfferVariant::SlotPerk : OfferVariant::PlayerPerk; }
            list.push_back(v);
        }
        return list;
    };
    d.defaultVariants = variants();
    for (int64_t k = pick(0, 3); k > 0; --k) d.levels[uint32_t(pick(once(80) ? 0 : 1, 6))] = variants();
    for (int64_t k = pick(0, 3); k > 0; --k) d.killXp[pick(1, 9)] = pick(once(90) ? -1 : 0, 50);
    d.preferNewRecruitAtLevel = uint32_t(pick(0, 3)); d.recruitWeight = pick(0, 200); d.recruitAiPriority = int32_t(pick(0, 5));
    spoil(d.recruitWeight, -1, -1); spoil(d.deck.budget, -1, -1); spoil(d.deck.maxSlots, 0, 65);
    return d;
}

PerkConfig config() {
    PerkConfig c;
    c.choices = uint32_t(pick(once(90) ? 0 : 1, 5)); c.rerolls = uint32_t(pick(0, 3)); c.maxLevel = uint32_t(once(3) ? pick(3, 12) : 0); c.maxRecruitsPerSlot = uint32_t(pick(0, 3)); c.maxSquad = uint32_t(pick(0, 9));
    c.rerollAvoidsRepeat = !once(3); c.xpGrowth = once(2) ? pick(0, 9) : 0;
    spoil(c.rerolls, 100, 101); spoil(c.maxSquad, 1000, 1001); spoil(c.xpGrowth, -1, 0);
    return c;
}

void perks() {
    auto d = definitions();
    const auto c = config();
    add(perkConfigError(c));
    add(perkDefinitionsError(d));
    for (int i = 0; i < 20 && !valid(d); ++i) d = definitions();
    if (!valid(d)) return;
    BattleDeck deck;
    deck.player = pick(once(90) ? 0 : 1, 3); deck.techLevel = pick(0, 20); deck.choiceCount = uint32_t(once(3) ? pick(1, 4) : 0); deck.enforceUnlocks = !once(3);
    const int64_t slots = pick(1, 6);
    for (int64_t i = 0; i < slots; ++i) {
        DeckSlot s;
        s.slot = int32_t(i); s.unit = i == 0 && !once(30) ? 1 : pick(once(30) ? 1 : 2, int64_t(d.units.size())); s.level = uint32_t(pick(1, 9)); s.opened = !once(6); s.inTeam = !once(6);
        s.perks = ids(2, int64_t(d.perks.size()));
        spoil(s.slot, 0, 3); spoil(s.level, 0, 1001); spoil(s.unit, 7, 8);
        deck.slots.push_back(s);
    }
    add(battleDeckError(d.units, d.deck, deck, [&](int64_t id) { return d.perks.contains(id); }));
    add(uint64_t(deckChoiceCount(d.deck, deck, 3)));
    PerkState s;
    if (!once(60)) seedPerks(s, uint64_t(pick(0, 1000000)));
    add(addPlayer(d, s, deck, 1));
    auto* p = progressOf(s, deck.player);
    if (!p) return;
    PerkHooks hooks;
    if (once(3)) hooks.weight = [](int64_t player, const OfferItem& i, int64_t w) { return i.perk % 3 == 0 ? w * 2 : i.slot == 2 ? player - 2 : w; };
    std::vector<StatStep> steps;
    for (uint32_t tick = 1; tick < 60; ++tick) {
        if (!once(3)) add(grantXp(d, c, s, deck.player, once(50) ? -1 : pick(0, 60), once(2)));
        if (once(2)) add(openOffer(d, c, s, deck.player, hooks));
        if (once(4)) add(rerollOffer(d, c, s, deck.player, p->offer.revision + (once(9) ? 1 : 0), hooks));
        const auto choice = botOfferChoice(d, c, *p, once(2));
        add(uint64_t(choice ? *choice : 99));
        for (const auto& i : p->offer.items) add(uint64_t(itemValid(d, c, *p, i)));
        if (once(2)) add(selectOffer(d, c, s, deck.player, p->offer.revision + (once(20) ? 1 : 0), choice && !once(3) ? *choice : size_t(pick(0, 4)), tick, hooks));
        if (once(12)) add(uint64_t(closeOffer(s, deck.player)));
        const int64_t perk = pick(0, int64_t(d.perks.size()) + 1);
        const int32_t slot = int32_t(pick(-1, slots));
        add(uint64_t(canSelect(d, *p, perk, slot))); add(uint64_t(canRecruit(d, c, *p, slot)));
        if (once(6)) if (auto e = grantPerk(d, s, deck.player, perk, slot, tick)) add(std::vector<PerkEvent>{*e});
        if (once(25)) add(uint64_t(clearPerks(s, deck.player, int32_t(pick(-2, slots)), once(2))));
        for (int k = 0; k < 3; ++k) {
            steps.clear();
            add(uint64_t(evaluateStat(d, *p, pick(1, 5), pick(-2000, 5000), int32_t(pick(-1, slots)), pick(0, 3), once(2) ? &steps : nullptr)));
            for (const auto& x : steps) { add(uint64_t(x.perk)); add(x.occurrence); add(uint64_t(x.op)); add(uint64_t(x.value)); add(uint64_t(x.after)); }
        }
        if (once(400)) p->level = 1001;
        if (once(400) && !p->mods.empty()) p->mods[0].slot += 1;
        const auto need = xpToNext(d, c, uint32_t(pick(0, 15)));
        add(uint64_t(need ? *need : -1)); add(uint64_t(availableLevels(d, c, *p))); add(uint64_t(levelProgressMilli(d, c, *p))); add(uint64_t(valid(s)));
        add(progressionHash(s));
    }
    add(uint64_t(scaleAmount(uint32_t(pick(0, 5000000000)), pick(-5, 3000)))); add(uint64_t(rescaleHealth(pick(-1, 900), pick(0, 900), pick(0, 900))));
}

void pickups() {
    PickupConfig c;
    c.collectRadius = part(0, 300); c.magnetRadius = part(100, 900); c.grabRadius = part(10, 90); c.maxSpeed = part(50, 200); c.attractSpeed = once(2) ? Real{} : part(1, 50); c.attractAccel = part(0, 10);
    c.lifetime = uint32_t(once(2) ? 0 : pick(5, 60)); c.landing = uint32_t(pick(0, 4)); c.maxOrbs = uint32_t(pick(once(50) ? 0 : 1, 25));
    if (once(40)) c.grabRadius = {};
    if (once(40)) c.collectRadius = part(-10, 0);
    spoil(c.lifetime, 10000001, 10000002);
    add(pickupConfigError(c));
    PickupState s;
    std::vector<XpCollector> takers;
    for (int64_t id = 1; id <= 4; ++id) if (!once(3)) takers.insert(takers.begin() + pick(0, int64_t(takers.size())), {id, point(1000), once(2) ? Real{} : part(1, 400)});
    uint32_t tick = 0;
    for (int i = 0; i < 80; ++i) {
        PickupInput in;
        for (int64_t k = pick(0, 4); k > 0; --k) in.spawns.push_back({once(3) ? pick(1, 4) : 0, pick(once(400) ? 0 : 1, 50), point(once(900) ? 20000000 : 1000)});
        for (auto& t : takers) { t.position = t.position + point(60); t.magnet = once(20); if (once(20)) t.active = !t.active; }
        in.collectors = takers;
        if (once(150) && !takers.empty()) in.collectors.push_back(takers[0]);
        if (!once(30)) tick += uint32_t(pick(1, 2));
        if (once(400) && !s.orbs.empty()) s.orbs[0].value = 0;
        add(uint64_t(valid(s)));
        const auto r = stepPickups(c, s, tick, in);
        add(uint64_t(r.has_value()));
        if (r) {
            for (const auto& e : r->events) { ++kinds[15+int(e.kind)]; add(uint64_t(e.kind)); add(uint64_t(e.orb)); add(uint64_t(e.player)); add(uint64_t(e.value)); }
            for (auto [who, xp] : r->collected) { add(uint64_t(who)); add(uint64_t(xp)); }
        }
        add(progressionHash(s));
    }
}

void summons() {
    SummonConfig c;
    c.progressTicks = uint32_t(pick(once(50) ? 0 : 1, 6)); c.cooldownTicks = uint32_t(pick(0, 9)); c.maxAllies = uint32_t(pick(0, 6)); c.charges = uint32_t(once(2) ? 0 : pick(1, 4)); c.chargeRecharge = uint32_t(pick(0, 15)); c.resetOnExit = once(2);
    spoil(c.charges, 1000, 1001);
    add(summonConfigError(c));
    std::vector<SummonPointDef> defs;
    for (int64_t id = 1; id <= 5; ++id) if (once(2)) {
        SummonPointDef p{id, once(3) ? pick(1, 2) : 0, point(500), part(100, 500), uint32_t(once(2) ? 0 : pick(1, 5)), uint32_t(once(2) ? 0 : pick(1, 9)), once(3), SummonAction(pick(0, 2))};
        spoil(p.team, -1, 0); spoil(p.action, 3, 4); if (once(200)) p.radius = {};
        add(summonPointError(p));
        defs.push_back(p);
    }
    SummonState s;
    std::vector<SummonPresence> players;
    for (int64_t id = 1; id <= 3; ++id) if (!once(4)) { players.insert(players.begin() + pick(0, int64_t(players.size())), {id, pick(1, 2), point(500)}); if (!once(6)) add(uint64_t(addSummoner(c, s, id, 0))); }
    std::vector<SummonRequest> waiting;
    uint32_t tick = 0;
    int64_t next = 100;
    for (int i = 0; i < 100; ++i) {
        SummonInput in;
        for (auto& p : players) { if (once(6)) p.position = point(500); if (once(20)) p.canSummon = !p.canSummon; }
        in.players = players;
        if (once(200) && !players.empty()) in.players.push_back(players[0]);
        for (const auto& [id, a] : s.allies) { if (once(20)) in.died.insert(in.died.begin(), id); if (once(60)) in.removed.insert(in.removed.begin(), id); }
        if (once(30)) in.died.push_back(pick(90, 120));
        if (!once(40)) tick += uint32_t(pick(1, 2));
        const auto r = stepSummons(c, defs, s, tick, in);
        add(uint64_t(r.has_value()));
        if (r) {
            for (const auto& e : r->events) { ++kinds[25+int(e.kind)]; add(uint64_t(e.kind)); add(uint64_t(e.point)); add(uint64_t(e.player)); add(uint64_t(e.ally)); add(uint64_t(e.value)); }
            for (auto id : r->despawn) add(uint64_t(id));
            for (const auto& q : r->requests) { add(uint64_t(q.point)); add(uint64_t(q.player)); add(uint64_t(q.restore)); add(uint64_t(q.unit)); add(uint64_t(q.slot)); add(uint64_t(q.recruit)); waiting.push_back(q); }
        }
        while (!waiting.empty() && !once(3)) {
            const auto q = waiting.back();
            if (!once(6)) add(uint64_t(confirmSummon(c, defs, s, q, once(20) ? 100 : ++next, q.unit ? q.unit : pick(1, 4), q.slot >= 0 ? q.slot : int32_t(pick(-1, 3)), tick, uint32_t(once(2) ? 0 : pick(1, 40)), !once(3))));
            else add(uint64_t(cancelSummon(c, s, q)));
            waiting.pop_back();
        }
        if (once(40)) add(uint64_t(registerAlly(s, {++next, pick(once(5) ? 0 : 1, 3), 2, int32_t(pick(0, 3)), tick, once(2) ? 0 : tick + uint32_t(pick(0, 9)), false, once(2)})));
        if (once(90)) for (auto id : removeSummoner(s, pick(1, 3))) add(uint64_t(id));
        if (once(60)) add(uint64_t(useSummonCharge(s, pick(1, 3))));
        for (const auto& p : defs) {
            int64_t milli = 0;
            add(uint64_t(summonPointView(c, p, s, pick(1, 3), tick, &milli))); add(uint64_t(milli));
            const auto q = summonFor(c, p, s, pick(1, 3));
            add(uint64_t(q ? q->restore + q->slot * 1000 : -7));
        }
        if (once(300) && !s.allies.empty()) s.allies.begin()->second.owner = 0;
        add(uint64_t(valid(s))); add(progressionHash(s));
    }
}

} // namespace
int main(int argc,char** argv){uint64_t seed=std::strtoull(argv[1],nullptr,10);int runs=std::atoi(argv[2]);
struct{const char*name;void(*run)();}all[]={{"perks",perks},{"pickups",pickups},{"summons",summons}};
for(auto&p:all){auto a=std::chrono::steady_clock::now();for(int i=0;i<runs;++i){state=splitMix64(seed*1000003+uint64_t(i));sum=0;p.run();if(argc<4)std::printf("%s %d %llx\n",p.name,i,(unsigned long long)sum);}
if(argc>3)std::printf("%s %.1f us\n",p.name,std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-a).count()/runs);}
if(argc<4){for(long k:kinds)std::printf("%ld ",k);std::printf("\n");if(argc==3&&seed==1){for(auto&t:texts)std::fprintf(stderr,"%s\n",t.c_str());}}}

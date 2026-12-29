// Relations between factions, treaties, and what a machine chooses of offers over diplomacy.fdg and ai_choices.fdg. The digests come from the C++
// that they took the place of.
#include "engine/core/Hash.h"
#include "engine/mechanics/AiSocialPolicy.h"
#include "engine/mechanics/Diplomacy.h"
#include <bit>
#include <chrono>
#include <cstdio>
#include <cstdlib>
using namespace nemi;
using namespace nemi::lib::mechanics;

namespace {

uint64_t state, sum;
long steps = 0, refused = 0;

int64_t pick(int64_t low, int64_t high) {
    state = splitMix64(state);
    return low + int64_t(state % uint64_t(high - low + 1));
}
bool once(int64_t in) { return pick(1, in) == 1; }
void add(uint64_t v) { sum = splitMix64(sum ^ v); }

void add(const DiplomacyState& s) {
    for (const auto& [k, p] : s.pairs) {
        for (const auto v : {k.first, k.second, int64_t(p.truceUntil)}) add(uint64_t(v));
        for (const auto& m : p.modifiers) for (const auto v : {m.key, m.value, int64_t(m.expires), m.decayPerTurn}) add(uint64_t(v));
        for (const auto& [t, since] : p.treaties) { add(uint64_t(t)); add(uint64_t(since)); }
    }
    for (const auto f : s.factions) add(uint64_t(f));
    add(uint64_t(s.turn) * 2 + s.initialized);
}
void factions() {
    DiplomacyConfig c;
    c.truceTurns = uint32_t(pick(0, 12));
    c.sharedEnemyBonus = pick(-50, 300);
    c.warRelation = pick(-600, 0);
    if (once(3)) for (auto& [t, r] : c.rules) r = {pick(-1000, 300), once(3) ? 0 : pick(1, 400), 0};
    if (once(6)) c.rules.erase(Treaty::NonAggression);
    DiplomacyState s;
    const auto many = pick(2, 9);
    std::map<int64_t, FactionFacts> facts;
    std::map<int64_t, std::map<int64_t, int64_t>> values;
    for (int64_t f = 1; f <= many; ++f) {
        if (!once(9)) facts[f] = {f, pick(0, 5000), pick(0, 900), pick(0, 90), !once(4)};
        if (once(2)) for (int64_t k = 1; k < 4; ++k) if (once(2)) values[f][k] = pick(-3, 9);
    }
    uint32_t turn = once(30) ? 4294967200u : uint32_t(pick(0, 5));
    const auto deal = [&] {
        Deal d{pick(1, many), pick(1, many), {}, {}, false};
        if (d.from == d.to && !once(20)) d.to = d.from % many + 1;
        for (auto n = pick(0, 3); n > 0; --n) d.items.push_back({once(2) ? d.from : d.to, pick(1, 4), pick(0, 60), pick(0, 9)});
        for (auto n = pick(0, 2); n > 0; --n) d.treaties.push_back(Treaty(pick(0, 6)));
        return d;
    };
    for (int i = 0; i < 50; ++i) {
        std::vector<DiploCommand> all;
        if (!i) for (int64_t f = 1; f <= many; ++f) all.push_back({DiploCommand::AddFaction, f});
        for (auto n = pick(0, 4); n > 0; --n) {
            DiploCommand x;
            x.kind = DiploCommand::Kind(once(400) ? pick(0, 5) : pick(1, 4));
            x.a = pick(1, many);
            x.b = once(300) ? x.a : x.a % many + 1;
            if (once(2) && many > 2 && x.b != x.a) x.b = x.b % many + 1;
            x.treaty = Treaty(pick(1, 6));
            x.modifier = {pick(0, 3), pick(-500, 500), uint32_t(once(3) ? 0 : turn + pick(1, 9)), once(2) ? 0 : pick(1, 60)};
            x.forceAccept = once(4);
            if (x.kind == DiploCommand::Propose) x.deal = deal();
            all.push_back(x);
        }
        const auto out = stepDiplomacy(c, s, turn, all, facts, values);
        ++steps;
        add(uint64_t(out.has_value()));
        if (!out) ++refused;
        else for (const auto& e : *out) for (const auto v : {int64_t(e.kind), e.a, e.b, int64_t(e.treaty), e.value}) add(uint64_t(v));
        add(s);
        const auto a = pick(1, many), b = pick(1, many + 1);
        add(uint64_t(relation(s, c, a, b)));
        add(uint64_t(atWar(s, a, b)));
        add(uint64_t(valid(s)));
        add(uint64_t(dealUtility(s, c, deal(), facts, values[pick(1, many)], uint32_t(pick(0, 20)))));
        const auto t = adviseStrategy(s, c, facts, pick(1, many));
        for (const auto v : {t.faction, int64_t(t.stance), t.target}) add(uint64_t(v));
        for (const auto& p : t.proposals) for (const auto v : {p.from, p.to, int64_t(p.treaties.at(0))}) add(uint64_t(v));
        turn += uint32_t(once(100) ? 0 : pick(1, 3));
    }
}

void choices() {
    using namespace nemi::lib;
    for (int i = 0; i < 60; ++i) {
        std::vector<AiSocialOption> options(size_t(pick(0, 9)));
        for (size_t k = 0; k < options.size(); ++k) options[k] = {uint64_t(once(300) ? 0 : k + 1), uint64_t(once(2) ? 0 : pick(0, 7)), int32_t(pick(0, once(400) ? 1001 : 1000)), int32_t(pick(0, 700)), int32_t(pick(-9, 9)), !once(3)};
        if (once(2) && options.size() > 2) std::swap(options[0], options[2]);
        if (once(4) && !options.empty()) options[0].id += uint64_t(1) << 63;
        const auto act = chooseSocialAction(uint64_t(pick(0, 7)), options, size_t(pick(once(90) ? 0 : 9, 12)));
        add(uint64_t(act.valid));
        add(act.action);
        std::vector<AiNegotiatingParty> parties(size_t(pick(once(90) ? 1 : 2, 5)));
        for (size_t k = 0; k < parties.size(); ++k) parties[k] = {uint64_t(once(300) ? 1 : k + 1) * 7, int32_t(pick(-20, 20))};
        if (once(2)) std::swap(parties[0], parties.back());
        std::vector<AiNegotiationOffer> offers(size_t(pick(0, 9)));
        for (size_t k = 0; k < offers.size(); ++k) {
            offers[k].id = uint64_t(once(400) ? 1 : 20 - k);
            for (const auto& p : parties) offers[k].utilities.push_back({once(600) ? 99 : p.id, int32_t(pick(-25, 60))});
            if (once(2)) std::swap(offers[k].utilities[0], offers[k].utilities.back());
        }
        const auto deal = chooseNegotiation(parties, offers, size_t(once(90) ? 3 : 4096));
        ++steps;
        if (!deal.valid) ++refused;
        for (const auto v : {uint64_t(deal.valid), deal.offer, uint64_t(deal.minimumSurplus), uint64_t(deal.totalSurplus)}) add(v);
    }
}

} // namespace

int main(int argc, char** argv) {
    const uint64_t seed = std::strtoull(argv[1], nullptr, 10);
    const int runs = std::atoi(argv[2]);
    const struct { const char* name; void (*run)(); } all[] = {{"factions", factions}, {"choices", choices}};
    for (const auto& part : all) {
        const auto start = std::chrono::steady_clock::now();
        const long before = steps, off = refused;
        for (int i = 0; i < runs; ++i) {
            state = splitMix64(seed * 1000003 + uint64_t(i));
            sum = 0;
            part.run();
            if (argc < 4) std::printf("%s %d %llx\n", part.name, i, (unsigned long long)sum);
        }
        if (argc > 3) std::printf("%s %.1f us\n", part.name, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count() / runs);
        else std::printf("%s steps %ld refused %ld\n", part.name, steps - before, refused - off);
    }
}

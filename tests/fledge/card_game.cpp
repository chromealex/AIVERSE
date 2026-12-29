// Card games and their bot (engine/fledge/CardGame.h): random libraries, games and files. The digests come from the C++ that they took the place of.
#include "engine/fledge/CardGame.h"
#include "engine/data/Json.h"
#include <cstdio>
#include <string>

using namespace nemi;
using namespace nemi::lib;
using namespace nemi::lib::mechanics;
using namespace nemi::lib::bots;

namespace {

uint64_t sum = 0;

// A digest of all that a call says.
struct H {
    uint64_t v = 1469598103934665603ull;
    template <class T>
        requires std::is_arithmetic_v<T> || std::is_enum_v<T>
    void a(T x) {
        v = (v ^ uint64_t(int64_t(x))) * 1099511628211ull;
        v ^= v >> 29;
    }
    template <class T> void a(const std::vector<T> &x) {
        a(x.size());
        for (auto &e : x) a(e);
    }
    void a(const std::string &s) {
        a(s.size());
        for (char c : s) a(c);
    }
    template <class K, class V> void a(const std::map<K, V> &x) {
        a(x.size());
        for (auto &[k, e] : x) {
            a(k);
            a(e);
        }
    }
    void a(const CardTargetRef &t) {
        a(t.type);
        a(t.value);
    }
    void a(const CardGameCard &c) {
        a(c.id);
        a(c.def);
        a(c.owner);
        a(c.zone);
        a(c.known);
        a(c.damage);
        a(c.bonus);
        a(c.exhausted);
    }
    void a(const CardGameSeat &s) {
        a(s.health);
        a(s.energy);
        a(s.maxEnergy);
        a(s.fatigue);
        a(s.turnsTaken);
        a(s.eliminated);
        a(s.mulliganed);
        a(s.deck);
        a(s.hand);
        a(s.board);
        a(s.discard);
        a(s.exile);
    }
    void a(const CardStackItem &f) {
        a(f.id);
        a(f.kind);
        a(f.source);
        a(f.controller);
        a(f.target);
    }
    void a(const CardGameState &s) {
        a(s.seats);
        a(s.cards);
        a(s.stack);
        a(s.phase);
        a(s.turn);
        a(s.nextStackId);
        a(s.active);
        a(s.priority);
        a(s.passes);
        a(s.winner);
        a(s.lastCommand);
    }
    void a(const CardAction &x) {
        a(x.kind);
        a(x.card);
        a(x.target);
        a(x.replaceMask);
    }
    void a(const CardEvent &e) {
        a(e.kind);
        a(e.player);
        a(e.card);
        a(e.def);
        a(e.target);
        a(e.value);
        a(e.visible);
    }
    void a(const CardViewCard &c) {
        a(c.id);
        a(c.def);
        a(c.owner);
        a(c.power);
        a(c.health);
        a(c.exhausted);
    }
    void a(const CardSeatView &s) {
        a(s.health);
        a(s.energy);
        a(s.maxEnergy);
        a(s.fatigue);
        a(s.eliminated);
        a(s.mulliganed);
        a(s.deckCount);
        a(s.handCount);
        a(s.hand);
        a(s.board);
        a(s.discard);
        a(s.exile);
    }
    void a(const CardStackView &f) {
        a(f.id);
        a(f.kind);
        a(f.source);
        a(f.controller);
        a(f.target);
    }
    void a(const CardGameView &v) {
        a(v.viewer);
        a(v.phase);
        a(v.turn);
        a(v.active);
        a(v.priority);
        a(v.passes);
        a(v.winner);
        a(v.seats);
        a(v.stack);
    }
    void a(const CardStepReport &r) { a(r.events); }
    void a(const CardSetupResult &r) {
        a(r.state);
        a(r.events);
    }
    void a(const CardBotChoice &c) {
        a(c.action);
        a(c.score);
        a(c.nodes);
    }
    void a(const CardEffectDef &e) {
        a(e.op);
        a(e.amount);
        a(e.to);
    }
    void a(const CardDef &d) {
        a(d.id);
        a(d.name);
        a(d.kind);
        a(d.cost);
        a(d.power);
        a(d.health);
        a(d.target);
        a(d.side);
        a(d.guard);
        a(d.rush);
        a(d.effects);
    }
    void a(const CardRules &r) {
        a(r.seats);
        a(r.startingHand);
        a(r.maxHand);
        a(r.startingHealth);
        a(r.energyStart);
        a(r.energyGain);
        a(r.energyMax);
        a(r.drawPerTurn);
        a(r.boardLimit);
        a(r.turnLimit);
        a(r.mulliganPenalty);
        a(r.deckMin);
        a(r.deckMax);
        a(r.firstPlayerSkipsDraw);
        a(r.fatigue);
        a(r.separateCombat);
        a(r.unitsAttackImmediately);
        a(r.mulligan);
    }
    void a(const CardLibrary &l) {
        a(l.rules);
        a(l.cards);
    }
    template <class T> void a(const std::optional<T> &x) {
        a(bool(x));
        if (x) a(*x);
    }
};

// From a to b
int R(Random &r, int a, int b) { return a + int(r.below(uint32_t(b - a + 1))); }

CardLibrary make(Random &r, bool wild) {
    CardLibrary l;
    auto &u = l.rules;
    u.seats = R(r, 2, 4);
    u.startingHand = R(r, 0, 5);
    u.maxHand = R(r, u.startingHand < 1 ? 1 : u.startingHand, 10);
    u.startingHealth = R(r, 5, 25);
    u.energyMax = R(r, 1, 10);
    u.energyStart = R(r, 0, u.energyMax);
    u.energyGain = R(r, 0, 3);
    u.drawPerTurn = R(r, 0, 2);
    u.boardLimit = R(r, 1, 8);
    u.turnLimit = R(r, 0, 3) ? R(r, 5, 60) : 0;
    u.mulliganPenalty = R(r, 0, u.startingHand);
    u.deckMin = 0;
    u.deckMax = 60;
    u.firstPlayerSkipsDraw = R(r, 0, 1);
    u.fatigue = R(r, 0, 3) > 0;
    u.separateCombat = R(r, 0, 2) == 0;
    u.unitsAttackImmediately = R(r, 0, 2) == 0;
    u.mulligan = CardMulligan(R(r, 0, 2));
    int n = R(r, 1, 14);
    for (int i = 0; i < n; ++i) {
        CardDef d;
        d.id = wild ? R(r, 1, 99) : i + 1;
        d.name = "c";
        d.kind = CardKind(R(r, 0, 2));
        d.cost = R(r, 0, 4);
        if (d.kind == CardKind::Unit) {
            d.power = R(r, 0, 5);
            d.health = R(r, 1, 6);
            d.guard = R(r, 0, 3) == 0;
            d.rush = R(r, 0, 3) == 0;
        } else
            d.target = CardTarget(R(r, 0, 4));
        d.side = CardSide(R(r, 0, 2));
        for (int k = R(r, 0, 3); k > 0; --k) {
            CardEffectDef e{CardEffectOp(R(r, 0, 7)), R(r, 0, 20) == 0 ? 1000 : R(r, 0, 4), CardEffectTo(R(r, 0, 4))};
            d.effects.push_back(e);
            CardLibrary one;
            one.rules = l.rules;
            one.cards[d.id] = d;
            if (!wild && !valid(one)) {
                d.effects.pop_back();
                if (d.effects.empty() && d.target != CardTarget::None && k == 1) {
                    d.target = CardTarget::None;
                }
            }
        }
        if (!wild) {
            CardLibrary one;
            one.rules = l.rules;
            one.cards[d.id] = d;
            if (!valid(one)) {
                d.target = CardTarget::None;
                d.effects.clear();
            }
        }
        l.cards[d.id] = d;
    }
    return l;
}

void game(int c, bool bot) {
    Random r(c, bot ? 12 : 11);
    H h;
    CardLibrary l = make(r, false);
    h.a(l);
    h.a(valid(l));
    std::vector<int64_t> ids;
    for (auto &[k, d] : l.cards) ids.push_back(k);
    std::vector<std::vector<int64_t>> decks(l.rules.seats);
    for (auto &d : decks)
        for (int k = R(r, 0, c % 5 ? 24 : 60); k > 0; --k) d.push_back(ids[r.below(ids.size())]);
    Random g(c, 7);
    auto s = cardGameSetup(l, decks, R(r, 0, l.rules.seats - 1), g);
    h.a(s);
    h.a(g.state());
    if (!s) return;
    auto st = s->state;
    uint64_t q = 0;
    CardBotConfig cfg;
    cfg.nodeBudget = R(r, 1, c % 3 ? 60 : 256);
    cfg.depth = R(r, 1, 4);
    for (int k = 0; k < (bot ? 60 : 200) && st.phase != CardPhase::GameOver; ++k) {
        int me = st.priority;
        auto v = cardViewFor(l, st, R(r, 0, 3) ? me : R(r, -2, 4));
        h.a(v);
        auto open = cardLegalActions(l, st, me);
        h.a(open);
        if (open.empty()) break;
        if (v) h.a(cardLegalActions(l, *v));
        CardAction a = open[r.below(open.size())];
        if (a.kind == CardActionKind::Pass && R(r, 0, 2)) a = open[r.below(open.size())];
        if (bot) {
            auto w = cardViewFor(l, st, me);
            auto b = cardBotChoose(l, *w, cfg);
            h.a(b);
            if (b) a = b->action;
        }
        if (R(r, 0, 15) == 0) {
            auto b = a;
            int w = R(r, 0, 4);
            if (w == 0) b.card = R(r, 0, 40);
            if (w == 1) b.target.value = R(r, 0, 40);
            if (w == 2) b.target.type = CardTargetType(R(r, 0, 4));
            if (w == 3) b.kind = CardActionKind(R(r, 0, 4));
            if (w == 4) b.replaceMask = R(r, 0, 9);
            auto t = st;
            h.a(stepCardGame(l, t, {q + 1, R(r, 0, 3) ? me : R(r, -1, 4), b}, g));
            h.a(t);
            h.a(g.state());
        }
        if (R(r, 0, 15) == 0) {
            auto t = st;
            auto &p = t.seats[r.below(t.seats.size())];
            auto &cd = std::next(t.cards.begin(), t.cards.empty() ? 0 : r.below(t.cards.size()))->second;
            int w = R(r, 0, 18);
            if (t.cards.empty()) w = 0;
            if (w == 0) p.health = R(r, -3, 1000001);
            if (w == 1) p.energy = R(r, 0, 1000001);
            if (w == 2) p.fatigue = R(r, -1, 9);
            if (w == 3) cd.zone = CardGameZone(R(r, 0, 6));
            if (w == 4) cd.owner = R(r, -1, 4);
            if (w == 5) cd.damage = R(r, -1, 6);
            if (w == 6) cd.bonus = R(r, -1, 6);
            if (w == 7) cd.def = R(r, 0, 20);
            if (w == 8) cd.known = R(r, 0, 255);
            if (w == 9) p.hand.push_back(1);
            if (w == 10 && !p.deck.empty()) p.deck.pop_back();
            if (w == 11) t.active = R(r, -1, 4);
            if (w == 12) t.passes = R(r, -1, 4);
            if (w == 13) t.winner = R(r, -3, 4);
            if (w == 14) t.nextStackId = R(r, 0, 2) - 1;
            if (w == 15 && !t.stack.empty()) t.stack[0].target.value = R(r, 0, 50);
            if (w == 16 && !t.stack.empty()) t.stack[0].controller = R(r, 0, 4);
            if (w == 17) p.eliminated = !p.eliminated;
            if (w == 18) cd.id++;
            h.a(valid(t));
            h.a(cardStateCompatible(l, t));
            h.a(cardViewFor(l, t, 0));
            auto o = cardLegalActions(l, t, t.priority);
            h.a(o);
            if (!o.empty() && valid(t)) {
                Random g2(5, 5);
                h.a(stepCardGame(l, t, {q + 1, t.priority, o[r.below(o.size())]}, g2));
                h.a(t);
                h.a(g2.state());
            }
            auto w2 = cardViewFor(l, st, R(r, 0, int(st.seats.size()) - 1));
            if (w2) {
                if (R(r, 0, 1)) {
                    auto &z = w2->seats[0].board;
                    if (!z.empty()) {
                        z[0].power += R(r, -1, 1);
                        z[0].health += R(r, -1, 1);
                        if (R(r, 0, 9) == 0) z[0].owner = 1;
                    }
                }
                auto x = cardStateFromView(l, *w2);
                h.a(x);
                if (x) h.a(cardEvaluate(l, *x, me, cfg));
            }
        }
        auto rep = stepCardGame(l, st, {q += (R(r, 0, 30) > 0), me, a}, g);
        h.a(rep);
        h.a(st);
        h.a(g.state());
        if (rep) h.a(cardEventsFor(rep->events, R(r, -1, 3)));
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}

void library(int c) {
    Random r(c, 13);
    H h;
    auto l = make(r, true);
    for (int k = R(r, 0, 4); k > 0; --k) {
        auto &d = l.cards.begin()->second;
        int w = R(r, 0, 12);
        if (w == 0) l.rules.seats = R(r, 1, 5);
        if (w == 1) l.rules.startingHand = R(r, -1, 20);
        if (w == 2) l.rules.deckMax = R(r, -1, 300);
        if (w == 3) l.rules.mulligan = CardMulligan(R(r, 0, 4));
        if (w == 4) d.cost = R(r, -1, 1001);
        if (w == 5) d.power = R(r, -1, 2);
        if (w == 6) d.id = R(r, 0, 2);
        if (w == 7) d.effects.resize(R(r, 0, 12));
        if (w == 8) d.kind = CardKind(R(r, 0, 4));
        if (w == 9) d.rush = true;
        if (w == 10) l.cards.clear();
        if (w == 10) break;
        if (w == 11) l.rules.energyStart = R(r, -1, 12);
        if (w == 12) l.rules.boardLimit = R(r, 0, 14);
    }
    auto e = cardLibraryErrors(l);
    h.a(e);
    h.a(valid(l));
    sum = (sum ^ h.v) * 1099511628211ull;
}

void text(int c) {
    Random r(c, 14);
    static const char *good =
        R"({"rules":{"seats":2,"startingHand":4,"energy":[1,1,10],"deck":[1,40],"mulligan":"partial","fatigue":true},"cards":[{"id":1,"name":"a","kind":"instant","cost":1,"target":"character","side":"enemy","effects":[{"op":"damage","amount":2,"to":"target"}]},{"id":5,"name":"b","kind":"unit","cost":2,"power":2,"health":3,"guard":true}],"decks":[[1,1,5,5],[5,5,1]]})";
    std::string s = good;
    static const char *parts[] = {"\"seats\"", "2",         "1",  "4",        "\"partial\"", "true",  "\"unit\"",     "\"damage\"",   "\"target\"",
                                  "[1,1,10]",  "\"enemy\"", "40", "\"id\":5", "[5,5,1]",     "\"a\"", "\"health\":3", "\"amount\":2", "\"character\""};
    static const char *news[] = {"\"x\"",           "0",        "99",   "-1",  "\"none\"", "false", "\"spell\"", "\"heal\"",
                                 "\"controller\"",  "[1,2]",    "null", "1.5", "\"id\":1", "[7]",   "\"\"",      "{}",
                                 "\"amount\":1001", "\"unit\"", "[]",   "3"};
    for (int k = c ? R(r, 1, 2) : 0; k > 0; --k) {
        std::string p = parts[r.below(18)];
        size_t n = 0, at = std::string::npos, want = r.below(4);
        for (size_t i = s.find(p); i != std::string::npos; i = s.find(p, i + 1)) {
            at = i;
            if (n++ == want) break;
        }
        if (at != std::string::npos) s.replace(at, p.size(), news[r.below(20)]);
    }
    H h;
    std::string say;
    try {
        auto j = Json::parse(s);
        auto l = readCardLibrary(j);
        h.a(l);
        say = "ok";
        auto d = readCardDecks(j, l);
        h.a(d);
    } catch (const JsonError &e) {
        say = e.what();
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}

struct Part {
    const char *name;
    void (*run)(int);
    int cases;
    uint64_t expected;
};
const Part parts[] = {
    {"games", [](int c) { game(c, false); }, 60, 0xafc5838610871789ull},
    {"bot", [](int c) { game(c, true); }, 12, 0xaf18133eaf9dc27eull},
    {"libraries", library, 150, 0x9977f1e4d8abbccull},
    {"files", text, 200, 0x2d70b62878a0f040ull},
};

} // namespace

int main() {
    int failures = 0;
    for (const Part &part : parts) {
        sum = 14695981039346656037ull;
        for (int i = 0; i < part.cases; ++i) part.run(i);
        if (sum == part.expected) continue;
        std::printf("%s: 0x%llxull\n", part.name, static_cast<unsigned long long>(sum));
        ++failures;
    }
    if (!failures) std::puts("card game: ok");
    return failures;
}

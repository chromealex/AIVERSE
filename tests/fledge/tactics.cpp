// Turn tactics (engine/fledge/Tactics.h): random boards, fights and files, wrong ones among them. The digests come from the C++ that they took the place of.
#include "engine/fledge/Tactics.h"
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
    template <class T> void a(const std::vector<T>& x) {
        a(x.size());
        for (auto& e : x) a(e);
    }
    void a(const std::string& s) {
        a(s.size());
        for (char c : s) a(c);
    }
    template <class K, class V> void a(const std::map<K, V>& x) {
        a(x.size());
        for (auto& [k, e] : x) {
            a(k);
            a(e);
        }
    }
    void a(const TacticsCell& c) {
        a(c.cost);
        a(c.cover);
        a(c.blocksSight);
    }
    void a(const TacticsGrid& g) {
        a(g.shape);
        a(g.width);
        a(g.height);
        a(g.cells);
    }
    void a(const TacticsReach& r) {
        a(r.start);
        a(r.cost);
        a(r.parent);
    }
    void a(const TacticsLine& l) {
        a(l.cells);
        a(l.blocked);
        a(l.blocker);
    }
    void a(const TacticsCoverInfo& c) {
        a(c.cover);
        a(c.flanked);
        a(c.exposed);
    }
    void a(const TacticsShot& s) {
        a(s.line);
        a(s.cover);
        a(s.distance);
        a(s.hitMilli);
        a(s.inRange);
        a(s.clear);
    }
    void a(const LevelCoord& c) {
        a(c.level);
        a(c.index);
    }
    void a(const LevelReach& r) {
        a(r.cost);
        a(r.parent);
    }
    void a(const TacticsSpeedModifier& m) {
        a(m.tag);
        a(m.delta);
        a(m.untilRound);
    }
    void a(const TacticsUnit& u) {
        a(u.id);
        a(u.def);
        a(u.team);
        a(u.cell);
        a(u.hp);
        a(u.ap);
        a(u.alive);
        a(u.delayed);
        a(u.speed);
    }
    void a(const TacticsReservation& r) {
        a(r.unit);
        a(r.spent);
    }
    void a(const TacticsState& s) {
        a(s.units);
        a(s.order);
        a(s.cursor);
        a(s.round);
        a(s.reservations);
        a(s.winner);
        a(s.lastCommand);
    }
    void a(const TacticsAction& x) {
        a(x.kind);
        a(x.cell);
        a(x.target);
    }
    void a(const TacticsEvent& e) {
        a(e.kind);
        a(e.unit);
        a(e.target);
        a(e.cell);
        a(e.value);
    }
    void a(const TacticsReport& r) { a(r.events); }
    void a(const TacticsUnitView& u) {
        a(u.id);
        a(u.def);
        a(u.team);
        a(u.cell);
        a(u.hp);
        a(u.ap);
        a(u.overwatch);
    }
    void a(const TacticsView& v) {
        a(v.team);
        a(v.round);
        a(v.active);
        a(v.winner);
        a(v.units);
        a(v.order);
    }
    void a(const TacticsOrder& o) {
        a(o.unit);
        a(o.moveTo);
        a(o.attack);
        a(o.overwatch);
    }
    void a(const TacticsOrders& o) {
        a(o.round);
        a(o.teams);
    }
    void a(const TacticsBotChoice& c) {
        a(c.action);
        a(c.score);
        a(c.evaluated);
    }
    void a(const TacticsFireRules& f) {
        a(f.halfCoverMilli);
        a(f.fullCoverMilli);
        a(f.flankBonusMilli);
        a(f.rangePenaltyMilli);
        a(f.overwatchPenaltyMilli);
        a(f.minHitMilli);
        a(f.maxHitMilli);
        a(f.coverCosMilli);
    }
    void a(const TacticsUnitDef& d) {
        a(d.id);
        a(d.name);
        a(d.hp);
        a(d.ap);
        a(d.mobility);
        a(d.aimMilli);
        a(d.damage);
        a(d.flankDamage);
        a(d.optimalRange);
        a(d.maxRange);
        a(d.sight);
        a(d.initiative);
    }
    void a(const TacticsRules& r) {
        a(r.fire);
        a(r.roundLimit);
        a(r.attackEndsTurn);
    }
    void a(const TacticsScenario& s) {
        a(s.grid);
        a(s.rules);
        a(s.defs);
    }
    void a(const TacticsScenarioData& d) {
        a(d.scenario);
        a(d.units);
    }
    template <class T> void a(const std::optional<T>& x) {
        a(bool(x));
        if (x) a(*x);
    }
};

// From a to b
int R(Random& r, int a, int b) { return a + int(r.below(uint32_t(b - a + 1))); }
TacticsGrid board(Random& r, int most) {
    TacticsGrid g;
    g.shape = R(r, 0, 1) ? TacticsShape::Hex : TacticsShape::Square;
    g.width = R(r, 2, most);
    g.height = R(r, 2, most);
    int walls = R(r, 2, 12);
    for (int i = 0; i < g.width * g.height; ++i) {
        TacticsCell c;
        int k = R(r, 0, walls);
        if (k == 0)
            c = {0, TacticsCover::Full, true};
        else if (k == 1)
            c = {0, TacticsCover::Half, false};
        else if (k == 2)
            c.cost = uint8_t(R(r, 1, 4));
        if (R(r, 0, 30) == 0) c.cover = TacticsCover(R(r, 0, 2));
        if (R(r, 0, 40) == 0) c.cost = 50;
        if (R(r, 0, 40) == 0) c.blocksSight = true;
        g.cells.push_back(c);
    }
    return g;
}
TacticsFireRules fire(Random& r) {
    TacticsFireRules f;
    if (R(r, 0, 1)) {
        f.halfCoverMilli = R(r, 0, 300);
        f.fullCoverMilli = R(r, 300, 1000);
        f.flankBonusMilli = R(r, 0, 500);
        f.rangePenaltyMilli = R(r, 0, 100);
        f.overwatchPenaltyMilli = R(r, 0, 400);
        f.minHitMilli = R(r, 0, 1) * R(r, 0, 100);
        f.maxHitMilli = R(r, 500, 1000);
        f.coverCosMilli = R(r, 0, 1000);
    }
    return f;
}

void grid(int c) {
    Random r(c, 21);
    H h;
    auto g = board(r, c % 5 ? 14 : 70);
    h.a(valid(g));
    int n = int(g.cells.size());
    std::vector<uint8_t> occ(n);
    for (auto& o : occ) o = uint8_t(std::max(0, R(r, -9, 2)));
    for (int k = 0; k < 5; ++k) {
        int s = R(r, 0, n - 1);
        int b = R(r, 0, 3) ? R(r, 0, 80) : R(r, 0, 5000);
        auto w = tacticsReachable(g, s, b, occ);
        h.a(w);
        for (int i = 0; i < 6; ++i) h.a(tacticsPath(*w, int(i * n / 6) - (i == 0)));
    }
    auto f = fire(r);
    h.a(valid(f));
    for (int k = 0; k < 60; ++k) {
        int a = R(r, 0, n - 1), b = R(r, 0, n - 1);
        h.a(tacticsLine(g, a, b));
        h.a(tacticsCoverAgainst(g, a, b, f.coverCosMilli));
        bool ow = R(r, 0, 1);
        int aim = R(r, 0, 1000), op = R(r, 0, 8);
        h.a(tacticsPreviewShot(g, f, a, b, {aim, op, op + 4}, ow));
        int si = R(r, 0, 20);
        h.a(tacticsCanSee(g, a, b, si));
        h.a(tacticsDistance(g, a, b));
        for (int t : tacticsNeighbors(g, a, ow)) {
            h.a(t);
            h.a(tacticsStepCost(g, a, t));
        }
    }
    auto x = g;
    int w = R(r, 0, 5);
    if (w == 0) x.width++;
    if (w == 1) x.cells[0].cost = 51;
    if (w == 2) x.cells.back().cover = TacticsCover(3);
    if (w == 3) x.shape = TacticsShape(2);
    if (w == 4) f.halfCoverMilli = f.fullCoverMilli + 1;
    if (w == 5) f.minHitMilli = 1001;
    h.a(valid(x));
    h.a(valid(f));
    sum = (sum ^ h.v) * 1099511628211ull;
}

void levels(int c) {
    Random r(c, 22);
    H h;
    LevelBoard b;
    auto g = board(r, c % 5 ? 12 : 40);
    int n = int(g.cells.size()), L = R(r, 1, 5);
    for (int i = 0; i < L; ++i) {
        for (auto& x : g.cells)
            if (R(r, 0, 9) == 0) x = TacticsCell{uint8_t(R(r, 0, 3)), TacticsCover(R(r, 0, 2)), R(r, 0, 2) == 0};
        b.levels.push_back(g);
        std::vector<uint8_t> f(n);
        for (auto& x : f) x = R(r, 0, 3) == 0;
        b.floor.push_back(f);
    }
    for (int k = R(r, 0, 12); k > 0; --k) {
        LevelConnector q;
        q.a = {R(r, 0, L - 1), R(r, 0, n - 1)};
        q.b = {R(r, 0, L - 1), R(r, 0, n - 1)};
        q.cost = R(r, 0, 9) ? R(r, 1, 12) : R(r, 1, 1000);
        q.bidirectional = R(r, 0, 1);
        b.connectors.push_back(q);
    }
    b.heightBonusMilli = R(r, 0, 200);
    h.a(valid(b));
    auto f = fire(r);
    for (int k = 0; k < 4; ++k) {
        LevelCoord s{R(r, 0, L - 1), R(r, 0, n - 1)};
        int bud = R(r, 0, 2) ? R(r, 0, 60) : R(r, 0, 3000);
        int m = R(r, 2, 9);
        auto w = levelReachable(b, s, bud, [&](int32_t l, int32_t i) { return (l * 7 + i) % m == 1; });
        h.a(w);
        if (w)
            for (int i = 0; i < 4; ++i) h.a(levelPath(*w, {R(r, 0, L - 1), R(r, 0, n - 1)}));
    }
    for (int k = 0; k < 20; ++k) {
        LevelCoord p{R(r, 0, L - 1), R(r, 0, n - 1)};
        LevelCoord q{R(r, 0, L - 1), R(r, 0, n - 1)};
        int si = R(r, 0, 20);
        bool ow = R(r, 0, 1);
        h.a(levelCanSee(b, p, q, si));
        h.a(levelPreviewShot(b, f, p, q, {700, 4, 9}, ow));
    }
    int w = R(r, 0, 6);
    if (w == 0) b.levels[0].width++;
    if (w == 1) b.floor.pop_back();
    if (w == 2) b.connectors.push_back({{L, 0}, {0, 0}, 2, true});
    if (w == 3) b.connectors.push_back({{0, 0}, {0, 0}, 0, true});
    if (w == 4) b.heightBonusMilli = 1001;
    if (w == 5) b.levels.back().cells.pop_back();
    if (w == 6) b.levels.back().cells[0].cost = 60;
    h.a(valid(b));
    h.a(levelCanSee(b, {0, 0}, {0, 1}, 9));
    sum = (sum ^ h.v) * 1099511628211ull;
}

struct Battle {
    TacticsScenario sc;
    std::vector<TacticsUnit> units;
};
Battle battle(Random& r, int c) {
    Battle b;
    auto& s = b.sc;
    s.grid = board(r, c % 6 ? 12 : 30);
    s.rules.fire = fire(r);
    s.rules.roundLimit = R(r, 0, 3) ? R(r, 3, 30) : 0;
    s.rules.attackEndsTurn = R(r, 0, 1);
    for (int k = R(r, 1, 5); k > 0; --k) {
        TacticsUnitDef d;
        d.id = c % 3 ? k : R(r, 1, 100);
        d.name = "u";
        d.hp = R(r, 1, 12);
        d.ap = R(r, 1, 4);
        d.mobility = R(r, 0, 9) ? R(r, 1, 7) : 0;
        d.aimMilli = R(r, 0, 1000);
        d.damage = R(r, 0, 5);
        d.flankDamage = R(r, 0, 3);
        d.maxRange = R(r, 1, 14);
        d.optimalRange = R(r, 0, d.maxRange);
        d.sight = R(r, 0, 16);
        d.initiative = R(r, -5, 20);
        s.defs[d.id] = d;
    }
    int teams = R(r, 2, 4), n = c % 6 ? R(r, 2, 14) : R(r, 20, 60);
    for (int k = 0; k < n; ++k) {
        TacticsUnit u;
        u.id = c % 4 ? k + 1 : R(r, 1, 1000);
        auto it = s.defs.begin();
        std::advance(it, r.below(uint32_t(s.defs.size())));
        u.def = it->first;
        u.team = R(r, 1, teams);
        for (int t = 0; t < 30; ++t) {
            u.cell = int(r.below(uint32_t(s.grid.cells.size())));
            if (!s.grid.cells[u.cell].cost) continue;
            bool ok = true;
            for (auto& o : b.units)
                if (o.cell == u.cell || o.id == u.id) ok = false;
            if (ok) break;
        }
        for (int q = R(r, -3, 3); q > 0; --q) u.speed.push_back({R(r, 1, 20), R(r, -9, 9), uint32_t(R(r, 0, 9))});
        bool clash = false;
        for (auto& o : b.units)
            if (o.cell == u.cell || o.id == u.id) clash = true;
        for (size_t q = 1; q < u.speed.size(); ++q)
            for (size_t p = 0; p < q; ++p)
                if (u.speed[p].tag == u.speed[q].tag) u.speed[q].tag += 100 * int(q);
        if ((!clash && s.grid.cells[u.cell].cost) || R(r, 0, 60) == 0) b.units.push_back(u);
    }
    return b;
}
TacticsState bad(Random& r, TacticsState s) {
    int w = R(r, 0, 17);
    auto it = s.units.begin();
    std::advance(it, r.below(uint32_t(s.units.size())));
    auto& u = it->second;
    if (w == 0) u.id++;
    if (w == 1) u.def = R(r, -1, 7);
    if (w == 2) u.team = R(r, -1, 1);
    if (w == 3) u.cell = R(r, -1, 2000);
    if (w == 4) u.hp = R(r, -1, 1);
    if (w == 5) u.ap = R(r, -1, 11);
    if (w == 6) u.alive = !u.alive;
    if (w == 7 && !s.order.empty()) s.order.push_back(s.order[0]);
    if (w == 8 && !s.order.empty()) s.order[0] = R(r, 0, 20);
    if (w == 9) s.cursor = uint32_t(R(r, -1, 30));
    if (w == 10) s.round = 0;
    if (w == 11) s.winner = R(r, -2, 3);
    if (w == 12) s.reservations.push_back({R(r, 0, 20), false});
    if (w == 13) s.units.erase(it);
    if (w == 14) u.speed = {{3, 1, 1}, {2, 1, 1}};
    if (w == 15) u.speed.resize(17);
    if (w == 16) s.order.clear();
    if (w == 17 && s.units.size() > 1) u.cell = s.units.begin()->second.cell;
    return s;
}

void play(int c, bool bot) {
    Random r(c, bot ? 24 : 23);
    H h;
    auto b = battle(r, c);
    auto& sc = b.sc;
    h.a(valid(sc));
    auto e = tacticsScenarioErrors(sc);
    h.a(e);
    Random g(c, 7);
    auto s0 = tacticsBegin(sc, b.units);
    h.a(s0);
    if (!s0) {
        sum = (sum ^ h.v) * 1099511628211ull;
        return;
    }
    auto s = *s0;
    uint64_t q = 0;
    TacticsBotConfig cfg;
    cfg.searchBudget = uint32_t(R(r, 1, c % 3 ? 300 : 3000));
    cfg.advanceWeight = R(r, 0, 20);
    for (int k = 0; k < (bot ? 80 : 150) && s.winner == kTacticsNoWinner; ++k) {
        auto me = tacticsActiveUnit(s);
        auto& u = s.units.at(me);
        int team = u.team;
        auto acts = tacticsLegalActions(sc, s, me);
        h.a(acts);
        if (acts.empty()) break;
        auto a = acts[r.below(uint32_t(acts.size()))];
        if (R(r, 0, 1)) a = acts.back().kind == TacticsActionKind::Delay && acts.size() > 2 ? acts[acts.size() - 3 + R(r, 0, 1)] : acts.back();
        auto v = tacticsViewFor(sc, s, R(r, 0, 5) ? team : R(r, -1, 4));
        h.a(v);
        if (bot) {
            auto w = tacticsViewFor(sc, s, team);
            int goal = R(r, -1, int(sc.grid.cells.size()) - 1);
            auto x = tacticsBotChoose(sc, *w, goal, cfg);
            h.a(x);
            if (x) a = x->action;
        }
        if (R(r, 0, 9) == 0) {
            auto z = bad(r, s);
            h.a(valid(z));
            h.a(tacticsCompatible(sc, z));
            if (tacticsCompatible(sc, z) && tacticsActiveUnit(z)) {
                auto o = tacticsLegalActions(sc, z, tacticsActiveUnit(z));
                h.a(o);
                h.a(tacticsViewFor(sc, z, 1));
                if (!o.empty()) {
                    Random g2(4, 4);
                    auto at = o[r.below(uint32_t(o.size()))];
                    int tm = z.units.at(tacticsActiveUnit(z)).team;
                    h.a(stepTactics(sc, z, {q + 1, tm, tacticsActiveUnit(z), at}, g2));
                    h.a(z);
                    h.a(g2.state());
                }
            }
        }
        if (R(r, 0, 9) == 0) {
            auto t = s;
            auto w = a;
            int k2 = R(r, 0, 4);
            if (k2 == 0) w.cell = R(r, -2, 200);
            if (k2 == 1) w.target = R(r, 0, 30);
            if (k2 == 2) w.kind = TacticsActionKind(R(r, 0, 5));
            uint64_t sq = q + (k2 != 3);
            int tm = k2 == 4 ? team + 1 : team;
            Random g2(4, 5);
            h.a(stepTactics(sc, t, {sq, tm, me, w}, g2));
            h.a(t);
            h.a(g2.state());
        }
        if (R(r, 0, 9) == 0) {
            int64_t id = R(r, 0, 5) ? me : R(r, 0, 30);
            TacticsSpeedModifier m{R(r, 0, 20), R(r, -1001, 1001), uint32_t(R(r, 0, 12))};
            h.a(tacticsSetSpeedModifier(s, id, m));
        }
        if (R(r, 0, 5) == 0) {
            int cell = R(r, -1, int(sc.grid.cells.size()));
            h.a(tacticsMoveCost(sc, s, me, cell));
        }
        auto rep = stepTactics(sc, s, {++q, team, me, a}, g);
        h.a(rep);
        h.a(s);
        h.a(g.state());
        if (rep && v) h.a(tacticsEventsFor(*v, rep->events));
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}

void orders(int c) {
    Random r(c, 25);
    H h;
    auto b = battle(r, c);
    auto& sc = b.sc;
    Random g(c, 8);
    auto s0 = tacticsBegin(sc, b.units);
    if (!s0) {
        return;
    }
    auto s = *s0;
    uint64_t q = 0;
    for (int k = 0; k < 25 && s.winner == kTacticsNoWinner; ++k) {
        TacticsOrders o;
        for (int t = 1; t <= 4; ++t) {
            auto v = tacticsViewFor(sc, s, t);
            std::vector<TacticsOrder> l;
            for (auto& [id, u] : s.units) {
                if (!u.alive || u.team != t || R(r, 0, 9) == 0) continue;
                TacticsOrder w;
                w.unit = id;
                if (R(r, 0, 3) == 0)
                    w.overwatch = true;
                else {
                    if (R(r, 0, 3)) {
                        auto z = s;
                        for (auto& [i2, u2] : z.units) u2.ap = 0;
                        z.units.at(id).ap = 1;
                        std::vector<uint8_t> occ = tacticsOccupancy(sc, s, t);
                        auto w2 = tacticsReachable(sc.grid, u.cell, sc.defs.at(u.def).mobility * 2, occ);
                        std::vector<int> can;
                        for (int i = 0; i < int(occ.size()); ++i)
                            if (w2->canStop(i, occ)) can.push_back(i);
                        if (!can.empty()) w.moveTo = can[r.below(uint32_t(can.size()))];
                    }
                    if (v && R(r, 0, 3))
                        for (auto& x : v->units)
                            if (x.team != t && R(r, 0, 2)) {
                                w.attack = x.id;
                                break;
                            }
                }
                if (R(r, 0, 40) == 0) w.moveTo = R(r, -2, 300);
                if (R(r, 0, 40) == 0) w.attack = R(r, 0, 30);
                l.insert(l.begin() + int(r.below(uint32_t(l.size() + 1))), w);
            }
            bool ok = tacticsSubmitOrders(sc, s, o, t, l);
            h.a(ok);
            if (!ok) h.a(tacticsSubmitOrders(sc, s, o, t, {}));
        }
        h.a(o);
        h.a(valid(o));
        h.a(tacticsOrdersComplete(s, o));
        if (R(r, 0, 9) == 0) h.a(tacticsResolveWeGo(sc, s, o, q, g));
        auto rep = tacticsResolveWeGo(sc, s, o, ++q, g);
        h.a(rep);
        h.a(s);
        h.a(o);
        h.a(g.state());
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}

void wrong(int c) {
    Random r(c, 26);
    H h;
    auto b = battle(r, c);
    auto& s = b.sc;
    for (int k = R(r, 1, 3); k > 0; --k) {
        auto& d = s.defs.begin()->second;
        int w = R(r, 0, 14);
        if (w == 0) s.grid.width = 0;
        if (w == 1) s.rules.fire.minHitMilli = 2000;
        if (w == 2) s.rules.roundLimit = -1;
        if (w == 3) s.defs.clear();
        if (w == 3) break;
        if (w == 4) d.id = R(r, 0, 3);
        if (w == 5) d.hp = 0;
        if (w == 6) d.ap = 11;
        if (w == 7) d.aimMilli = 1001;
        if (w == 8) d.maxRange = 0;
        if (w == 9) d.sight = 257;
        if (w == 10) d.initiative = 1001;
        if (w == 11) d.mobility = 65;
        if (w == 12) d.optimalRange = 300;
        if (w == 13) s.defs[-3] = d;
        if (w == 14) d.damage = -1;
    }
    h.a(tacticsScenarioErrors(s));
    h.a(valid(s));
    h.a(tacticsBegin(s, b.units));
    sum = (sum ^ h.v) * 1099511628211ull;
}

void text(int c) {
    Random r(c, 27);
    static const char* good =
        R"({"grid":{"shape":"hex","rows":["..h..",".r#,~","H...."],"legend":{"r":{"cost":2,"cover":"half","blocksSight":true}}},"rules":{"roundLimit":30,"attackEndsTurn":false,"halfCoverMilli":100,"minHitMilli":20},"unitTypes":[{"id":1,"name":"a","hp":6,"ap":2,"mobility":4,"aimMilli":700,"damage":3,"range":[5,8],"sight":10},{"id":7,"name":"b"}],"units":[{"id":1,"type":1,"team":1,"at":[0,0]},{"id":2,"type":7,"team":2,"at":[4,2]}]})";
    std::string s = good;
    static const char* parts[] = {"\"hex\"", "\"..h..\"", "\"r\"", "2", "\"half\"",   "true",       "30",    "100",   "20",       "\"id\":1",
                                  "\"a\"",   "6",         "[5,8]", "8", "\"type\":7", "\"team\":2", "[0,0]", "[4,2]", "\"id\":2", "{\"id\":7,\"name\":\"b\"}",
                                  "false"};
    static const char* news[] = {"\"square\"", "0",        "\"x\"", "-1",   "\"none\"", "null", "\"..x..\"", "\"....\"", "[1]",      "[9,9]", "[0,0]",
                                 "2000",       "\"id\":7", "{}",    "\"\"", "\"rr\"",   "1.5",  "[]",        "[8,5]",    "\"id\":1", "3"};
    for (int k = c ? R(r, 1, 2) : 0; k > 0; --k) {
        std::string p = parts[r.below(21)];
        size_t n = 0, at = std::string::npos, want = r.below(3);
        for (size_t i = s.find(p); i != std::string::npos; i = s.find(p, i + 1)) {
            at = i;
            if (n++ == want) break;
        }
        if (at != std::string::npos) s.replace(at, p.size(), news[r.below(21)]);
    }
    H h;
    std::string say;
    try {
        auto j = Json::parse(s);
        auto d = readTacticsScenario(j);
        h.a(d);
        say = "ok";
    } catch (const JsonError& e) {
        say = e.what();
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}

struct Part {
    const char* name;
    void (*run)(int);
    int cases;
    uint64_t expected;
};
const Part parts[] = {
    {"boards", grid, 100, 0x64e8d491429f352full},
    {"levels", levels, 100, 0x94651c6b3822836eull},
    {"fights", [](int c) { play(c, false); }, 100, 0xbda4f3b66bc82175ull},
    {"bot", [](int c) { play(c, true); }, 20, 0xfaa86ffda2b0e74aull},
    {"orders", orders, 60, 0x9a9e85495a294296ull},
    {"faults", wrong, 100, 0x129de2529e8789a7ull},
    {"files", text, 200, 0x66c55601f2eaa133ull},
};

} // namespace

int main() {
    int failures = 0;
    for (const Part& part : parts) {
        sum = 14695981039346656037ull;
        for (int i = 0; i < part.cases; ++i) part.run(i);
        if (sum == part.expected) continue;
        std::printf("%s: 0x%llxull\n", part.name, static_cast<unsigned long long>(sum));
        ++failures;
    }
    if (!failures) std::puts("tactics: ok");
    return failures;
}

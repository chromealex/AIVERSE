#include "Tactics.h"
#include "RandomCall.h"
#include "TacticsRows.h"
#include <algorithm>

namespace nemi::lib::mechanics {

using namespace fledge::detail;

namespace {

template <class T> Items list(const std::vector<T>& from) { return items(std::span<const T>(from)); }

TacticsCoverInfo coverOf(const TacticsShelter& s) { return {TacticsCover(s.cover), s.flanked, s.exposed}; }

TacticsLine lineOf(const TacticsGrid& g, std::span<const TacticsCell> cells, int32_t from, int32_t to) {
    int32_t row[kTacticsMaxSide * 2];
    const TacticsTrace t = nemi_fdg_tactics_line(g.shape == TacticsShape::Hex, g.width, g.height, items(cells), from, to, items(std::span(row)));
    return {{row, row + t.cells}, t.blocker >= 0, t.blocker};
}

TacticsShot shotOf(const TacticsGrid& g, std::span<const TacticsCell> cells, const TacticsHit& h, int32_t from, int32_t to) {
    TacticsShot s;
    if (!h.exposed || h.distance > 0) s.line = lineOf(g, cells, from, to); // else there was none
    s.cover = {TacticsCover(h.cover), h.flanked, h.exposed};
    s.distance = h.distance;
    s.hitMilli = h.chance;
    s.inRange = h.near;
    s.clear = h.clear;
    return s;
}

} // namespace

// ---------------------------------------------------------------- the board
bool valid(const TacticsGrid& g) {
    const SmallMemory memory;
    return uint8_t(g.shape) <= uint8_t(TacticsShape::Hex) && nemi_fdg_tactics_grid(TACTICS_BOARD(g));
}
bool valid(const TacticsFireRules& r) {
    const SmallMemory memory;
    return nemi_fdg_tactics_fire(value(r));
}
int32_t tacticsDistance(const TacticsGrid& g, int32_t a, int32_t b) {
    const SmallMemory memory;
    return nemi_fdg_tactics_distance(g.shape == TacticsShape::Hex, g.width, g.height, a, b);
}
std::vector<int32_t> tacticsNeighbors(const TacticsGrid& g, int32_t index, bool orthogonalOnly) {
    const SmallMemory memory;
    return copiedAs<int32_t>(nemi_fdg_tactics_neighbours(g.shape == TacticsShape::Hex, g.width, g.height, index, orthogonalOnly));
}
int32_t tacticsStepCost(const TacticsGrid& g, int32_t from, int32_t to) {
    const SmallMemory memory;
    return nemi_fdg_tactics_step(TACTICS_BOARD(g), from, to);
}
std::optional<TacticsReach> tacticsReachable(const TacticsGrid& g, int32_t start, int32_t budget, std::span<const uint8_t> occupancy) {
    if (uint8_t(g.shape) > uint8_t(TacticsShape::Hex)) return std::nullopt;
    const ThreadMemory memory;
    std::optional<TacticsReach> r(std::in_place);
    r->start = start;
    r->cost.resize(g.cells.size());
    r->parent.resize(g.cells.size());
    if (!nemi_fdg_tactics_reach(TACTICS_BOARD(g), start, budget, items(occupancy), list(r->cost), list(r->parent))) r.reset();
    return r;
}
std::vector<int32_t> tacticsPath(const TacticsReach& r, int32_t target) {
    const SmallMemory memory;
    return copiedAs<int32_t>(nemi_fdg_tactics_path(list(r.cost), list(r.parent), r.start, target));
}
TacticsLine tacticsLine(const TacticsGrid& g, int32_t from, int32_t to) {
    const SmallMemory memory;
    return lineOf(g, g.cells, from, to);
}
TacticsCoverInfo tacticsCoverAgainst(const TacticsGrid& g, int32_t target, int32_t attacker, int32_t coverCosMilli) {
    if (!tacticsInside(g, target) || !tacticsInside(g, attacker)) return {};
    const SmallMemory memory;
    return coverOf(nemi_fdg_tactics_shelter(TACTICS_BOARD(g), target, attacker, coverCosMilli));
}
TacticsShot tacticsPreviewShot(const TacticsGrid& g, const TacticsFireRules& r, int32_t from, int32_t to, TacticsWeapon w, bool overwatch) {
    if (!tacticsInside(g, from) || !tacticsInside(g, to)) return {};
    const SmallMemory memory;
    return shotOf(g, g.cells, nemi_fdg_tactics_shot(TACTICS_BOARD(g), value(r), from, to, value(w), overwatch), from, to);
}
bool tacticsCanSee(const TacticsGrid& g, int32_t from, int32_t to, int32_t sight) {
    if (!tacticsInside(g, from) || !tacticsInside(g, to)) return false;
    const SmallMemory memory;
    return nemi_fdg_tactics_sees(TACTICS_BOARD(g), from, to, sight);
}

// ---------------------------------------------------------------- boards on each other
namespace {

static_assert(sizeof(LevelConnector) == sizeof(TacticsStairs) && offsetof(LevelConnector, bidirectional) == offsetof(TacticsStairs, both));

// The cells of all levels, one after the other.
struct Tower {
    std::vector<TacticsCell>& cells;
    std::vector<uint8_t>& floors;
    TacticsGrid size; // without cells
    int32_t levels = 0; // 0 if they do not fit together
    explicit Tower(const LevelBoard& b) : cells(allCells()), floors(allFloors()) {
        cells.clear();
        floors.clear();
        if (b.levels.empty() || b.levels.size() > 16 || b.floor.size() != b.levels.size()) return;
        const TacticsGrid& first = b.levels[0];
        for (size_t i = 0; i < b.levels.size(); ++i) {
            const TacticsGrid& g = b.levels[i];
            if (g.width != first.width || g.height != first.height || g.shape != first.shape || g.cells.size() != first.cells.size() || b.floor[i].size() != g.cells.size()) return;
            cells.insert(cells.end(), g.cells.begin(), g.cells.end());
            floors.insert(floors.end(), b.floor[i].begin(), b.floor[i].end());
        }
        if (uint8_t(first.shape) > uint8_t(TacticsShape::Hex) || first.width < 1 || first.height < 1) return;
        size = {first.shape, first.width, first.height, {}};
        levels = int32_t(b.levels.size());
    }

private:
    static std::vector<TacticsCell>& allCells() {
        static thread_local std::vector<TacticsCell> v;
        return v;
    }
    static std::vector<uint8_t>& allFloors() {
        static thread_local std::vector<uint8_t> v;
        return v;
    }
};
#define TOWER(t, b) (t).size.shape == TacticsShape::Hex, (t).size.width, (t).size.height, list((t).cells), (t).levels, list((t).floors), (b).heightBonusMilli

bool fits(const Tower& t, const LevelBoard& b) { return t.levels > 0 && nemi_fdg_tower_valid(TOWER(t, b), list(b.connectors)); }
bool on(const Tower& t, LevelCoord c) { return c.level >= 0 && c.level < t.levels && tacticsInside(t.size, c.index); }

} // namespace

bool valid(const LevelBoard& b) {
    const SmallMemory memory;
    return fits(Tower(b), b);
}
std::optional<LevelReach> levelReachable(const LevelBoard& b, LevelCoord start, int32_t budget, const std::function<bool(int32_t, int32_t)>& occupied) {
    const ThreadMemory memory;
    const Tower t(b);
    if (budget < 0 || !on(t, start) || !fits(t, b)) return std::nullopt;
    const int32_t each = tacticsCellCount(t.size);
    struct Ask {
        const std::function<bool(int32_t, int32_t)>& occupied;
        int32_t each;
    } ask{occupied, each};
    std::vector<int32_t> cost(t.cells.size()), parent(t.cells.size());
    nemi_fdg_tower_reach(TOWER(t, b), list(b.connectors), start.level * each + start.index, budget,
                         {[](void* ctx, int64_t i) -> int64_t { return static_cast<Ask*>(ctx)->occupied(int32_t(i) / static_cast<Ask*>(ctx)->each, int32_t(i) % static_cast<Ask*>(ctx)->each); }, &ask},
                         list(cost), list(parent));
    std::optional<LevelReach> r(std::in_place);
    for (int32_t i = 0; i < int32_t(cost.size()); ++i) {
        if (cost[size_t(i)] < 0) continue;
        const LevelCoord at{i / each, i % each};
        r->cost.emplace_hint(r->cost.end(), at, cost[size_t(i)]);
        if (const int32_t p = parent[size_t(i)]; p >= 0) r->parent.emplace_hint(r->parent.end(), at, LevelCoord{p / each, p % each});
    }
    return r;
}
std::vector<LevelCoord> levelPath(const LevelReach& r, LevelCoord target) {
    std::vector<LevelCoord> p;
    if (!r.cost.contains(target)) return p;
    p.push_back(target);
    for (auto it = r.parent.find(target); it != r.parent.end(); it = r.parent.find(it->second)) p.push_back(it->second);
    std::reverse(p.begin(), p.end());
    return p;
}
bool levelCanSee(const LevelBoard& b, LevelCoord from, LevelCoord to, int32_t sight) {
    const SmallMemory memory;
    const Tower t(b);
    return on(t, from) && on(t, to) && fits(t, b) && nemi_fdg_tower_sees(TOWER(t, b), from.level, from.index, to.level, to.index, sight);
}
TacticsShot levelPreviewShot(const LevelBoard& b, const TacticsFireRules& rules, LevelCoord from, LevelCoord to, TacticsWeapon w, bool overwatch) {
    const SmallMemory memory;
    const Tower t(b);
    if (!on(t, from) || !on(t, to) || !fits(t, b)) return {};
    const std::span<const TacticsCell> top = b.levels[size_t(std::max(from.level, to.level))].cells;
    return shotOf(t.size, top, nemi_fdg_tower_shot(TOWER(t, b), value(rules), from.level, from.index, to.level, to.index, value(w), overwatch), from.index, to.index);
}

// ---------------------------------------------------------------- fights
namespace {

static_assert(sizeof(TacticsSpeedModifier) == sizeof(TacticsSpeed) && sizeof(TacticsReservation) == sizeof(TacticsGuard));
static_assert(sizeof(TacticsEvent) == sizeof(TacticsNews) && offsetof(TacticsEvent, cell) == offsetof(TacticsNews, cell));
static_assert(sizeof(TacticsUnitView) == sizeof(TacticsSight) && offsetof(TacticsUnitView, overwatch) == offsetof(TacticsSight, overwatch));

// A state as rows. The lists have room for all units.
struct Rows {
    std::vector<TacticsFighter> units;
    std::vector<TacticsSpeedModifier> speeds;
    std::vector<int64_t> order;
    std::vector<TacticsReservation> guards;
    TacticsPlace p{};

    void add(int64_t id, const TacticsUnit& u) {
        const size_t many = std::min(u.speed.size(), kTacticsMaxModifiers + 1);
        units.push_back({id, u.def, -1, u.team, u.cell, u.hp, u.ap, int32_t(speeds.size()), int32_t(many), u.alive, u.delayed});
        speeds.insert(speeds.end(), u.speed.begin(), u.speed.begin() + ptrdiff_t(many));
    }
    static Rows& clean() {
        static thread_local Rows r;
        r.units.clear();
        r.speeds.clear();
        return r;
    }
    static Rows& of(const TacticsState& s) {
        Rows& r = clean();
        r.p = {int64_t(s.lastCommand), int64_t(s.round), int32_t(std::min<uint32_t>(s.cursor, 1 << 30)), int32_t(std::min<size_t>(s.order.size(), 1 << 20)),
               int32_t(std::min<size_t>(s.reservations.size(), 1 << 20)), s.winner};
        if (s.units.size() > kTacticsMaxUnits) { // no fight is as large
            r.p.round = 0;
            return r;
        }
        for (const auto& [id, u] : s.units) r.add(u.id == id ? id : 0, u);
        r.order = s.order;
        r.guards = s.reservations;
        r.room();
        return r;
    }
    void room() {
        order.resize(std::max(order.size(), units.size()));
        guards.resize(std::max(guards.size(), units.size()));
    }
    void back(TacticsState& s) const {
        s.order.assign(order.begin(), order.begin() + p.orders);
        s.reservations.assign(guards.begin(), guards.begin() + p.guards);
        s.cursor = uint32_t(p.cursor);
        s.round = uint32_t(p.round);
        s.winner = p.winner;
        s.lastCommand = uint64_t(p.last);
        size_t i = 0;
        for (auto& [id, u] : s.units) {
            const TacticsFighter& f = units[i++];
            u.cell = f.cell;
            u.hp = f.health;
            u.ap = f.points;
            u.alive = f.alive;
            u.delayed = f.delayed;
        }
    }
};
#define FIGHT(r) list((r).units), list((r).speeds), list((r).order), list((r).guards)
Items place(Rows& r) { return items(std::span<TacticsPlace, 1>(&r.p, 1)); }

TacticsDeed deedOf(const TacticsAction& a) { return {a.target, int32_t(a.kind), a.cell}; }
TacticsAction actionOf(const TacticsDeed& d) { return {TacticsActionKind(d.kind), d.cell, d.target}; }

} // namespace

std::vector<std::string> tacticsScenarioErrors(const TacticsScenario& s) {
    const ThreadMemory memory;
    const TacticsScene c(s);
    std::vector<int64_t> ids;
    for (const auto& [id, d] : s.defs) ids.push_back(id);
    return texts(nemi_fdg_tactics_faults(TACTICS_SCENE(c), list(ids)));
}
bool valid(const TacticsScenario& s) {
    const SmallMemory memory;
    const TacticsScene c(s);
    return uint8_t(s.grid.shape) <= uint8_t(TacticsShape::Hex) && nemi_fdg_tactics_scene(TACTICS_SCENE(c));
}
bool valid(const TacticsState& s) {
    const SmallMemory memory;
    const Rows& r = Rows::of(s);
    return nemi_fdg_tactics_valid(FIGHT(r), r.p);
}
bool tacticsCompatible(const TacticsScenario& sc, const TacticsState& s) {
    const ThreadMemory memory;
    const TacticsScene c(sc);
    const Rows& r = Rows::of(s);
    return nemi_fdg_tactics_fits(TACTICS_SCENE(c), FIGHT(r), r.p);
}
std::vector<uint8_t> tacticsOccupancy(const TacticsScenario& sc, const TacticsState& s, int32_t team) {
    std::vector<uint8_t> occ(sc.grid.cells.size(), kTacticsFree);
    for (const auto& [id, u] : s.units)
        if (u.alive && tacticsInside(sc.grid, u.cell)) occ[size_t(u.cell)] = u.team == team ? kTacticsPassOnly : kTacticsBlocked;
    return occ;
}
bool tacticsVisibleTo(const TacticsScenario& sc, const TacticsState& s, int32_t team, const TacticsUnit& u) {
    if (u.team == team || !u.alive) return u.team == team;
    const ThreadMemory memory;
    const TacticsScene c(sc);
    return nemi_fdg_tactics_visible(TACTICS_SCENE(c), list(Rows::of(s).units), team, u.cell);
}
std::vector<TacticsAction> tacticsLegalActions(const TacticsScenario& sc, const TacticsState& s, int64_t unit) {
    if (unit == 0 || tacticsActiveUnit(s) != unit) return {};
    const ThreadMemory memory;
    const TacticsScene c(sc);
    const Rows& r = Rows::of(s);
    const auto row = nemi_fdg_tactics_actions(TACTICS_SCENE(c), FIGHT(r), r.p, unit);
    std::vector<TacticsAction> out(size_t(row.len));
    std::transform(row.ptr, row.ptr + row.len, out.begin(), actionOf);
    return out;
}
int32_t tacticsMoveCost(const TacticsScenario& sc, const TacticsState& s, int64_t unit, int32_t cell) {
    const ThreadMemory memory;
    const TacticsScene c(sc);
    const Rows& r = Rows::of(s);
    return nemi_fdg_tactics_move_cost(TACTICS_SCENE(c), FIGHT(r), r.p, unit, cell);
}
std::optional<TacticsState> tacticsBegin(const TacticsScenario& sc, const std::vector<TacticsUnit>& units) {
    if (units.empty() || units.size() > kTacticsMaxUnits) return std::nullopt;
    const ThreadMemory memory;
    std::optional<TacticsState> s(std::in_place);
    for (const TacticsUnit& u : units) {
        const auto [it, fresh] = s->units.emplace(u.id, u);
        if (!fresh) return std::nullopt;
        std::sort(it->second.speed.begin(), it->second.speed.end(), [](const auto& a, const auto& b) { return a.tag < b.tag; });
    }
    const TacticsScene c(sc);
    Rows& r = Rows::clean();
    for (const auto& [id, u] : s->units) r.add(id, u);
    r.room();
    nemi_fdg_tactics_begin(TACTICS_SCENE(c), FIGHT(r), place(r));
    if (r.p.orders < 0) return std::nullopt;
    r.back(*s);
    return s;
}
bool tacticsSetSpeedModifier(TacticsState& s, int64_t unit, TacticsSpeedModifier m) {
    const auto it = s.units.find(unit);
    if (it == s.units.end()) return false;
    const SmallMemory memory;
    std::vector<TacticsSpeedModifier>& v = it->second.speed;
    const size_t many = v.size();
    v.resize(many + 1);
    const int32_t now = nemi_fdg_tactics_quicken(list(v), int32_t(many), value(m));
    v.resize(now < 0 ? many : size_t(now));
    return now >= 0;
}
std::optional<TacticsReport> stepTactics(const TacticsScenario& sc, TacticsState& state, const TacticsCommand& cmd, Random& rng) {
    if (cmd.seq <= state.lastCommand || tacticsActiveUnit(state) != cmd.unit || cmd.unit == 0) return std::nullopt;
    const ThreadMemory memory;
    const TacticsScene c(sc);
    Rows& r = Rows::of(state);
    Stream stream(rng);
    const auto news = nemi_fdg_tactics_act(TACTICS_SCENE(c), FIGHT(r), place(r), Items(stream), cmd.team, cmd.unit, deedOf(cmd.action), int64_t(cmd.seq));
    if (r.p.orders < 0) return std::nullopt;
    r.back(state);
    return TacticsReport{copiedAs<TacticsEvent>(news)};
}

std::optional<TacticsView> tacticsViewFor(const TacticsScenario& sc, const TacticsState& s, int32_t team) {
    const ThreadMemory memory;
    const TacticsScene c(sc);
    const Rows& r = Rows::of(s);
    std::optional<TacticsView> v(std::in_place);
    v->units.resize(r.units.size());
    v->order.resize(r.units.size());
    const TacticsSeen seen = nemi_fdg_tactics_view(TACTICS_SCENE(c), FIGHT(r), r.p, team, list(v->units), list(v->order));
    if (seen.units < 0) return std::nullopt;
    v->team = team;
    v->round = s.round;
    v->winner = s.winner;
    v->active = seen.active;
    v->units.resize(size_t(seen.units));
    v->order.resize(size_t(seen.orders));
    return v;
}
std::vector<TacticsEvent> tacticsEventsFor(const TacticsView& view, const std::vector<TacticsEvent>& events) {
    const SmallMemory memory;
    std::vector<TacticsEvent> out = events;
    out.resize(size_t(nemi_fdg_tactics_heard(list(view.units), list(out))));
    return out;
}

// ---------------------------------------------------------------- rounds of orders
namespace {

std::vector<TacticsWish> wishesOf(const std::vector<TacticsOrder>& list) {
    std::vector<TacticsWish> out;
    for (const TacticsOrder& o : list) out.push_back({o.unit, o.attack, o.moveTo, o.overwatch});
    return out;
}

} // namespace

bool valid(const TacticsOrders& o) {
    if (o.teams.size() > kTacticsMaxUnits) return false;
    for (const auto& [team, list] : o.teams) {
        if (team <= 0 || list.size() > kTacticsMaxUnits) return false;
        for (size_t i = 0; i < list.size(); ++i)
            if (list[i].unit <= 0 || (i > 0 && list[i - 1].unit >= list[i].unit)) return false;
    }
    return true;
}
bool tacticsSubmitOrders(const TacticsScenario& sc, const TacticsState& s, TacticsOrders& orders, int32_t team, std::vector<TacticsOrder> given) {
    if ((!orders.teams.empty() && orders.round != s.round) || orders.teams.contains(team)) return false;
    std::sort(given.begin(), given.end(), [](const TacticsOrder& a, const TacticsOrder& b) { return a.unit < b.unit; });
    const ThreadMemory memory;
    const TacticsScene c(sc);
    const Rows& r = Rows::of(s);
    if (!nemi_fdg_tactics_may_order(TACTICS_SCENE(c), FIGHT(r), r.p, team, list(wishesOf(given)))) return false;
    orders.round = s.round;
    orders.teams[team] = std::move(given);
    return true;
}
bool tacticsOrdersComplete(const TacticsState& s, const TacticsOrders& orders) {
    if (orders.round != s.round) return false;
    for (const auto& [id, u] : s.units)
        if (u.alive && !orders.teams.contains(u.team)) return false;
    return true;
}
std::optional<TacticsReport> tacticsResolveWeGo(const TacticsScenario& sc, TacticsState& state, TacticsOrders& orders, uint64_t seq, Random& rng) {
    if (seq <= state.lastCommand || state.winner != kTacticsNoWinner || !valid(orders) || !tacticsOrdersComplete(state, orders)) return std::nullopt;
    std::vector<TacticsWish> all;
    for (const auto& [team, list] : orders.teams)
        for (const TacticsWish& w : wishesOf(list)) all.push_back(w);
    const ThreadMemory memory;
    const TacticsScene c(sc);
    Rows& r = Rows::of(state);
    Stream stream(rng);
    const auto news = nemi_fdg_tactics_resolve(TACTICS_SCENE(c), FIGHT(r), place(r), Items(stream), list(all), int64_t(seq));
    if (r.p.orders < 0) return std::nullopt;
    r.back(state);
    orders = {};
    return TacticsReport{copiedAs<TacticsEvent>(news)};
}

} // namespace nemi::lib::mechanics

namespace nemi::lib::bots {

using namespace fledge::detail;

namespace {

TacticsWeights weightsOf(const TacticsBotConfig& c) {
    return {int64_t(c.searchBudget), c.damageWeight, c.killBonus, c.threatWeight, c.coverWeight, c.advanceWeight, c.overwatchValue};
}

} // namespace

bool valid(const TacticsBotConfig& c) {
    const SmallMemory memory;
    return nemi_fdg_tactics_weights(weightsOf(c));
}
std::optional<TacticsBotChoice> tacticsBotChoose(const mechanics::TacticsScenario& sc, const mechanics::TacticsView& view, int32_t advanceTo, const TacticsBotConfig& cfg) {
    using mechanics::TacticsCell;
    using mechanics::TacticsShape;
    const ThreadMemory memory;
    const mechanics::TacticsScene c(sc);
    const TacticsChoice best = nemi_fdg_tactics_choose(TACTICS_SCENE(c), items(std::span<const mechanics::TacticsUnitView>(view.units)), view.team, view.active, view.winner, advanceTo, weightsOf(cfg));
    if (best.looks < 0) return std::nullopt;
    return TacticsBotChoice{{mechanics::TacticsActionKind(best.kind), best.cell, best.target}, best.score, uint32_t(best.looks)};
}

} // namespace nemi::lib::bots

// GameCore map -> softlock model (engine/fledge/softlock_map.fdg), report and frames (SoftlockMap.h, docs/softlock-check.md).
// GPU-TWIN: exempt — an on-demand authoring check that reads a map once; no per-tick work.
#include "SoftlockMap.h"
#include <bit>
#include <memory>
#include <stdexcept>
#include "GameCore.h"
#include "MapZone.h"
#include "fledge/RulesRead.h"
#include "engine/fledge/SoftlockLook.h"
#include "engine/playtest/Playtest.h"

namespace nemi::playtest {
template <class F> void fields(SoftlockNeed& v, F&& f) { f(v.var, v.cmp, v.value); }
template <class F> void fields(SoftlockEffect& v, F&& f) { f(v.var, v.add, v.value); }
template <class F> void fields(SoftlockVar& v, F&& f) { f(v.name, v.initial, v.floorZero); }
template <class F> void fields(SoftlockGate& v, F&& f) { f(v.name, v.cells, v.open); }
template <class F> void fields(SoftlockAction& v, F&& f) {
    f(v.name, v.when, v.cells, v.needs, v.rise, v.effects, v.opens, v.closes, v.once, v.goal, v.lose, v.possible);
}
template <class F> void fields(SoftlockLink& v, F&& f) { f(v.name, v.from, v.to, v.needs); }
} // namespace nemi::playtest

namespace nemi::game {
namespace {
using fledge::detail::given;

// The words that softlock_map.fdg knows; what is not here does not change where the player can go.
const char* wordOf(TrigCondition::Kind kind) {
    switch (kind) {
        case TrigCondition::Count: return "count";
        case TrigCondition::Resource: return "resource";
        case TrigCondition::Variable: return "variable";
        case TrigCondition::Random: return "random";
        case TrigCondition::Time: return "time";
        case TrigCondition::Alive: return "alive";
        default: return "";
    }
}
const char* wordOf(TrigAction::Kind kind) {
    switch (kind) {
        case TrigAction::SetVariable: return "setVariable";
        case TrigAction::AddVariable: return "addVariable";
        case TrigAction::Give: return "give";
        case TrigAction::Take: return "take";
        case TrigAction::SetResource: return "setResource";
        case TrigAction::EnableTrigger: return "enable";
        case TrigAction::DisableTrigger: return "disable";
        case TrigAction::Kill: case TrigAction::Remove: return "kill";
        case TrigAction::Spawn: return "spawn";
        case TrigAction::Victory: return "victory";
        case TrigAction::Defeat: return "defeat";
        case TrigAction::EndMission: return "endMission";
        case TrigAction::Script: return "script";
        case TrigAction::SetOwner: return "setOwner";
        case TrigAction::Damage: return "damage";
        default: return "";
    }
}

struct Who { const TrigPlayer& p; };
template <class F> void fields(Who& v, F&& f) { f(uint8_t(v.p.slot), v.p.rel); }

// A match as `Scene` in softlock_map.fdg.
fledge::Packed packed(Simulation& sim, GameCore& core, const MapGrid& grid, const SoftlockMapOptions& o) {
    const Rules& rules = core.rules();
    const World& w = static_cast<const Simulation&>(sim).world();
    fledge::Packed out;
    out(o.player, o.unit, o.destroyWalls, kHostileNeutral, kNoType, grid.w, grid.h, grid.sphere());
    std::vector<int> players;
    for (auto& p : sim.players()) players.push_back(p.slot);
    out(players, rules.types.size());
    for (const UnitType& t : rules.types)
        out(t.id, t.name, t.structure, t.speed > Real{}, t.hero, t.pathLayer, !t.weapons.empty(), t.footprintW, t.footprintH, t.mech.gate, t.invulnerable, t.tags);
    out(rules.resources.size());
    for (const auto& r : rules.resources) out(r.id);

    fledge::Packed units;
    int count = 0;
    w.eachExistingConst<Unit>([&](Entity e, const Unit& u) {
        const auto* own = w.tryGetConst<Owner>(e);
        const auto* at = w.tryGetConst<Transform>(e);
        units(u.type, own ? int(own->player) : -1, at != nullptr, at ? at->pos : Vec3{});
        ++count;
    });
    out(count);
    out.n.insert(out.n.end(), units.n.begin(), units.n.end());

    fledge::Packed solids;
    count = 0;
    w.eachExistingConst<Footprint>([&](Entity e, const Footprint& f) {
        const auto* u = w.tryGetConst<Unit>(e);
        const auto* own = w.tryGetConst<Owner>(e);
        const auto* at = w.tryGetConst<Transform>(e);
        if (!u || !at) return;
        solids(f.x, f.y, f.w, f.h, u->type, own ? own->player : uint8_t(0), at->pos);
        ++count;
    });
    out(count);
    out.n.insert(out.n.end(), solids.n.begin(), solids.n.end());

    const TriggerSet& set = core.triggers();
    out(set.areas.size());
    for (size_t i = 0; i < set.areas.size(); ++i) out(set.areaNames[i], set.areas[i].x, set.areas[i].z, set.areas[i].w, set.areas[i].h);
    out(set.defs.size());
    for (const TriggerDef& d : set.defs) {
        out(d.id, d.once, d.enabled, d.forEachPlayer, d.event, d.area, d.filter, Who{d.player}, d.index, d.name, d.cmp, d.value, d.conditions.size());
        for (const TrigCondition& c : d.conditions) out(std::string(wordOf(c.kind)), Who{c.player}, c.filter, c.index, c.name, c.cmp, c.value, c.negate);
        out(d.actions.size());
        for (const TrigAction& a : d.actions)
            out(std::string(wordOf(a.kind)), Who{a.player}, a.filter, a.area, a.triggeringUnit, a.type == kNoType ? -1 : int(a.type), a.index, a.amount, a.name, a.op, a.hasAt, a.at);
    }
    const auto& vars = triggerState(w).vars;
    out(vars.size());
    for (const auto& [name, value] : vars) out(name);
    out(vars.size());
    for (const auto& [name, value] : vars) out(value);
    return out;
}

// What the model asks about the match.
struct Host {
    Simulation& sim;
    GameCore& core;
    const SoftlockMapOptions& options;
    const fledge::RulesDoc& doc;
    MapGrid grid;   // a copy: gates are opened on it
    std::string text;

    // Numbers of the simulation with all their bits.
    template <class R = Real> static R number(int64_t bits) {
        if constexpr (std::is_same_v<R, Fixed>) return Fixed::fromRaw(bits);
        else return R::fromDouble(std::bit_cast<double>(bits));
    }
    template <class R> static int64_t bits(R v) {
        if constexpr (std::is_same_v<R, Fixed>) return v.raw;
        else return std::bit_cast<int64_t>(v.v);
    }
    int64_t ask(int32_t what, int64_t a, int64_t b, int64_t c, int64_t d) {
        switch (what) {
            case 0: return sim.allied(uint8_t(a), uint8_t(b));
            case 1: return core.hostile(sim, uint8_t(a), uint8_t(b));
            case 2: return grid.offsetCell(int(a), int(b), int(c));
            case 3: return grid.canMoveCells(int(a), int(b), uint8_t(c));
            case 4: if (auto& n = grid.blocked[size_t(a)]; n > 0) --n; return 0;
            case 5: return grid.passable(int(a) % grid.w, int(a) / grid.w, uint8_t(b));
            case 6: return grid.cellOf({number(a), number(b), number(c)});
            case 7: {
                const Vec3 p = grid.centerOf(int(a));
                return bits(b == 0 ? p.x : p.z);
            }
            case 8: {
                const auto& stock = sideEconomy(static_cast<const Simulation&>(sim).world(), size_t(b)).stock;
                return bits(size_t(a) < stock.size() ? stock[size_t(a)] : Real{});
            }
            default: {
                int x = 0, y = 0;
                GameCore::footprintAt(core.rules().types[size_t(a)], {number(b), number(c), number(d)}, x, y);
                return what == 9 ? x : y;
            }
        }
    }
    // "1" for a puzzle that can be solved, "0" for one that cannot, or why nobody knows.
    fl_str solve(fl_str row) {
        std::string why;
        const int solved = options.puzzle ? options.puzzle(doc.at(std::stoll(fledge::detail::text(row))), why) : -1;
        text = solved < 0 ? why : solved ? "1" : "0";
        return given(text);
    }
};

void read(fledge::Unpacked& in, SoftlockModel& m, uint8_t& layer) {
    in(m.player, m.unit, layer, m.unreachable, m.notModelled, m.assumptions, m.map.walkable, m.map.starts, m.map.vars, m.map.gates, m.map.actions, m.map.links);
}

// The model and what the search found, as softlock_report.fdg reads them.
fledge::softlock::Look lookOf(const SoftlockModel& m, const playtest::SoftlockResult& r) {
    fledge::softlock::Look l;
    const auto moves = [&](const std::vector<playtest::SoftlockMove>& way) {
        l.add(way.size());
        for (const auto& s : way) l.add(s.kind), l.add(s.index), l.add(s.cell), l.add(s.arrive);
    };
    for (const int64_t v : {int64_t(r.status), int64_t(r.returnOnly), int64_t(r.states), int64_t(r.regions), int64_t(m.player), int64_t(m.unreachable), int64_t(m.width), int64_t(m.height), int64_t(m.map.cells)}) l.add(v);
    l.names = {r.error, m.unit};
    l.add(m.map.vars.size());
    for (const auto& v : m.map.vars) l.names.push_back(v.name);
    l.add(m.map.gates.size());
    for (const auto& g : m.map.gates) l.names.push_back(g.name), l.add(g.open), l.list(g.cells);
    l.add(m.map.links.size());
    for (const auto& k : m.map.links) l.names.push_back(k.name);
    l.add(m.map.actions.size());
    for (const auto& a : m.map.actions) {
        l.names.push_back(a.name);
        l.add(a.goal);
        l.list(a.cells);
        l.add(a.needs.size());
        for (const auto& n : a.needs) l.add(n.var), l.add(n.cmp), l.add(n.value);
    }
    l.add(r.findings.size());
    for (const auto& f : r.findings) moves(f.way), l.list(f.area), l.list(f.vars), l.list(f.closedGates), l.list(f.missed);
    moves(r.solution);
    l.list(r.neverUsed);
    l.list(r.impossible);
    for (const auto* list : {&m.notModelled, &m.assumptions}) {
        l.add(list->size());
        l.names.insert(l.names.end(), list->begin(), list->end());
    }
    return l;
}
} // namespace

SoftlockModel softlockModel(Simulation& sim, GameCore& core, const Json& map, const SoftlockMapOptions& options) {
    const fledge::RulesDoc doc({&map["softlock"], &map["players"]});
    Host host{sim, core, options, doc, core.state(sim).grid, {}};
    const fledge::Packed match = packed(sim, core, host.grid, options);
    fl_fn_int_long_long_long_long__long ask{};
    ask.ctx = &host;
    ask.fn = [](void* user, int32_t what, int64_t a, int64_t b, int64_t c, int64_t d) { return static_cast<Host*>(user)->ask(what, a, b, c, d); };
    fl_fn_str__str solve{};
    solve.ctx = &host;
    solve.fn = [](void* user, fl_str row) { return static_cast<Host*>(user)->solve(row); };
    const fledge::detail::ThreadMemory memory;
    fl_arr_long out{};
    doc.done(NEMI_RULES_READER(softlock_model)(doc.texts(), doc.spots(), doc.hears(), doc.tell(), fledge::detail::items(std::span(match.n)), ask, solve, &out));

    SoftlockModel m;
    uint8_t layer = 0;
    fledge::Unpacked in(out);
    read(in, m, layer);
    const auto g = std::make_shared<const MapGrid>(std::move(host.grid));
    m.map.cells = g->w * g->h;
    m.map.steps = [g, layer](int c, std::vector<playtest::SoftlockStep>& to) {
        for (int dy = -1; dy <= 1; ++dy) for (int dx = -1; dx <= 1; ++dx) {
            if (!dx && !dy) continue;
            const int n = g->offsetCell(c, dx, dy);
            if (n < 0 || !g->canMoveCells(c, n, layer)) continue;
            if (dx && dy) to.push_back({n, g->offsetCell(c, dx, 0), g->offsetCell(c, 0, dy)}); else to.push_back({n, -1, -1});
        }
    };
    if (!g->sphere()) { m.width = g->w; m.height = g->h; }
    m.position = [g](int c) { return g->centerOf(c); };
    return m;
}

Json softlockReport(const SoftlockModel& m, const playtest::SoftlockResult& r) {
    return Json::parse(fledge::softlock::report(lookOf(m, r), playtest::softlockStatusName(r.status), [&](int cell, int axis) {
        const Vec3 p = m.position(cell);
        return (axis == 0 ? p.x : axis == 1 ? p.y : p.z).toDouble();
    }));
}

std::vector<uint8_t> softlockFrame(const SoftlockModel& m, const playtest::SoftlockResult& r, size_t finding, int size) {
    if (!m.width || finding >= r.findings.size()) return {};
    int w = 0, h = 0;
    const auto px = fledge::softlock::picture(lookOf(m, r), m.map.walkable, int(finding), size, w, h);
    return playtest::encodePng(w, h, px);
}

SoftlockRun runSoftlockCheck(Simulation& sim, const Json& map, const SoftlockMapOptions& options, const playtest::SoftlockOptions& search, bool frames) {
    auto* core = sim.module().getIf<GameCore>();
    if (!core) throw std::runtime_error("the check needs a grid map");
    if (core->state(sim).grid.w <= 0) throw std::runtime_error("the map has no grid");
    const auto model = softlockModel(sim, *core, map, options);
    const auto result = playtest::checkSoftlock(model.map, search);
    if (result.status == playtest::SoftlockStatus::Invalid) throw std::runtime_error(result.error);
    SoftlockRun run{softlockReport(model, result), {}};
    if (frames) for (size_t i = 0; i < result.findings.size(); ++i) run.frames.push_back(softlockFrame(model, result, i));
    return run;
}

} // namespace nemi::game

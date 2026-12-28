#include "StdRules.h"
#include "Internal.h"
#include "Raid.h"
#include "engine/fledge/MatchRules.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;
using fledge::MatchSide;

// ---------------------------------------------------------------- questions about the world

bool sendsWaves(const GameState& state, uint8_t slot) {
    return std::find(state.wavePlayers.begin(), state.wavePlayers.end(), slot) != state.wavePlayers.end();
}

int ownedKinds(Simulation& sim, uint8_t slot) {
    const Rules& rules = hostOf(sim).rules();
    int kinds = 0;
    sim.world().each<Unit, Owner>([&](Entity, Unit& u, Owner& o) {
        if (o.player != slot || u.hp <= Real{}) return;
        const UnitType& t = rules.types[u.type];
        if (!t.countsForVictory) return;
        kinds |= MatchSide::Any;
        if (t.structure) kinds |= MatchSide::Structure;
        if (t.structure && !(u.flags & kUnitUnderConstruction)) kinds |= MatchSide::Built;
        if (!t.structure) kinds |= MatchSide::Units;
        if (t.key) kinds |= MatchSide::Key;
        if (t.deploysTo != kNoType) kinds |= MatchSide::Deployer;
    });
    return kinds;
}

bool anyKeyType(const Rules& rules) {
    return std::any_of(rules.types.begin(), rules.types.end(), [](const UnitType& t) { return t.key; });
}

int64_t victoryLimit(Simulation& sim) {
    return (hostOf(sim).state(sim).victory.surviveSeconds * int64_t(sim.tickRate())).toInt();
}

int64_t laneWaveTicks(Simulation& sim) {
    const Real clock = hostOf(sim).rules().waveClock;
    return clock > Real{} ? (clock * int64_t(sim.tickRate())).toInt() : -1;
}

// Every structure with a wave spawner (built, powered, its owner in the match) in ECS order.
std::vector<LaneSpawner> laneSpawners(Simulation& sim) {
    const Rules& rules = hostOf(sim).rules();
    std::vector<LaneSpawner> out;
    sim.world().each<Unit, Owner>([&](Entity e, Unit& u, Owner& o) {
        const UnitType& t = rules.types[u.type];
        if (t.waveUnit == kNoType || (u.flags & (kUnitUnderConstruction | kUnitDisabled)) || o.player == 0) return;
        if (auto* p = sim.player(o.player); p && !p->alive) return;
        out.push_back({e, t.waveUnit, t.waveCount, o.player});
    });
    return out;
}

// The nearest hostile key structure, else any structure, else any unit that counts for victory.
std::optional<Vec3> waveObjective(Simulation& sim, uint8_t player, Vec3 from) {
    GameCore& core = hostOf(sim);
    const Rules& rules = core.rules();
    std::optional<Vec3> best;
    Real nearest{};
    int bestRank = 9;
    sim.world().each<Unit, Owner, Transform>([&](Entity, Unit& u, Owner& o, Transform& t) {
        if (!core.hostile(sim, player, o.player) || o.player == kHostileNeutral || u.hp <= Real{}) return;
        const UnitType& type = rules.types[u.type];
        if (!type.countsForVictory) return;
        const int rank = type.key ? 0 : type.structure ? 1 : 2;
        const Real d = dist2D(t.pos, from);
        if (!best || rank < bestRank || (rank == bestRank && d < nearest)) { best = t.pos; nearest = d; bestRank = rank; }
    });
    return best;
}

Entity spawnOnCell(Simulation& sim, uint16_t type, uint8_t owner, Vec3 at, int radius) {
    GameCore& core = hostOf(sim);
    const auto& grid = core.state(sim).grid;
    int cx, cy;
    grid.cellXY(at, cx, cy);
    if (!grid.nearestPassable(cx, cy, core.rules().types[type].pathLayer, radius)) return kNullEntity;
    return core.spawn(sim, type, owner, grid.cellCenter(cx, cy));
}

// ---------------------------------------------------------------- victory

namespace {

struct Match {
    fledge::MatchRules rules{};
    std::vector<MatchSide> sides;
    std::vector<Real> tickets, score;   // of the team of each side
};

Match readMatch(Simulation& sim) {
    GameCore& core = hostOf(sim);
    GameState& gs = core.state(sim);
    Match m;
    m.rules = {victoryLimit(sim), int32_t(gs.victory.mode), gs.victory.keyLoses, anyKeyType(core.rules()), core.rules().territory.enabled,
               core.modes().conquestTeam, gs.wavePlayers.empty() ? 0 : core.teamOf(sim, gs.wavePlayers[0])};
    for (const auto& p : sim.players()) {
        MatchSide side{core.territoryOf(sim, p.slot), p.slot, p.team, p.alive, sendsWaves(gs, p.slot), size_t(p.team) < gs.tickets.size(), 0};
        if (side.alive && !side.waves) side.owns = ownedKinds(sim, p.slot);
        m.sides.push_back(side);
        m.tickets.push_back(side.hasTickets ? gs.tickets[size_t(p.team)] : Real{});
        m.score.push_back(size_t(p.team) < gs.score.size() ? gs.score[size_t(p.team)] : Real{});
    }
    return m;
}

} // namespace

void sysVictoryRules(Simulation& sim) {
    GameCore& core = hostOf(sim);
    GameState& gs = core.state(sim);
    if (gs.winnerTeam >= 0 || raidActive(sim.world())) return;   // extraction raids decide the match themselves (Raid.cpp)
    Match m = readMatch(sim);
    for (const int32_t slot : fledge::lostSides<Real>(m.rules, m.sides, m.tickets)) {
        auto* p = sim.player(uint8_t(slot));
        if (!core.defeatAllowed(sim, p->slot)) continue;   // game code may keep a side in the match (DefeatGuard)
        p->alive = false;
        sim.emit({kEvPlayerDefeated, p->slot, kNullEntity, kNullEntity, 0, {}});
        for (auto& side : m.sides) if (side.slot == slot) side.alive = 0;
    }
    const int team = fledge::wonBy<Real>(m.rules, m.sides, m.score, sim.tick(), gs.victory.share, gs.territoryTotal);
    if (team >= 0) gs.winnerTeam = team;
}

// ---------------------------------------------------------------- waves

namespace {

// Sends the map's waves of this tick. `routed`: those that walk waypoints first, with their waves.
void sendMapWaves(Simulation& sim, std::vector<Entity>& spawned, std::vector<std::pair<Entity, size_t>>& routed) {
    World& w = sim.world();
    const GameState& gs = hostOf(sim).state(sim);
    std::vector<fledge::MatchWave> waves;
    std::vector<Real> growth;
    std::vector<fledge::WaveGroup> groups;
    for (size_t i = 0; i < gs.waves.size(); ++i) {
        const WaveDef& wave = mapWave(w, gs, i);
        const int first = int(groups.size());
        for (const auto& [type, count] : wave.spawn) groups.push_back({type, count});
        waves.push_back({wave.tick, wave.every, wave.repeats, wave.done, first, int(groups.size())});
        growth.push_back(wave.growth);
    }
    for (const auto& step : fledge::dueWaves<Real>(waves, growth, groups, sim.tick())) {
        const size_t i = size_t(step.wave);
        if (step.kind < 0) {
            const WaveDef& wave = mapWave(w, gs, i);
            sim.emit({kEvWave, wave.player, kNullEntity, kNullEntity, wave.done, wave.at});
            w.get<MapWave>(gs.waves[i]).definition.done = int(step.count);
            continue;
        }
        const WaveDef wave = mapWave(w, gs, i);   // a copy: spawning may move the components
        for (int64_t n = 0; n < step.count; ++n) {
            const Real x = fledge::waveOffset<Real>(sim.rng().unit(), wave.spread);
            const Real z = fledge::waveOffset<Real>(sim.rng().unit(), wave.spread);
            const Entity e = spawnOnCell(sim, uint16_t(step.kind), wave.player, {wave.at.x + x, wave.at.y, wave.at.z + z}, 6);
            if (!e.valid()) continue;
            spawned.push_back(e);
            if (!wave.route.empty()) routed.push_back({e, i});
        }
    }
}

// Lane waves: every structure with a wave spawner releases its squad on the shared clock.
void sendLaneWaves(Simulation& sim, int64_t clock, std::vector<Entity>& spawned) {
    GameCore& core = hostOf(sim);
    GameState& gs = core.state(sim);
    if (clock < 0 || gs.nextWaveTick == 0 || sim.tick() < gs.nextWaveTick) return;
    const auto spawners = laneSpawners(sim);
    for (const auto& s : spawners)
        for (int n = 0; n < s.count; ++n) {
            const Vec3 at = core.freeSpotNear(sim, s.from, core.rules().types[s.type].pathLayer);
            const Entity e = core.spawn(sim, s.type, s.owner, at);
            spawned.push_back(e);
            sim.emit({kEvTrainDone, s.owner, e, s.from, s.type, at});
        }
    gs.nextWaveTick = uint32_t(sim.tick() + clock);
    sim.emit({kEvWave, 0, kNullEntity, kNullEntity, int64_t(spawners.size()), {}});
}

} // namespace

void sysWaveRules(Simulation& sim) {
    GameCore& core = hostOf(sim);
    World& w = sim.world();
    const GameState& gs = core.state(sim);
    const int64_t clock = laneWaveTicks(sim);
    if (gs.waves.empty() && clock < 0) return;
    std::vector<Entity> spawned;
    std::vector<std::pair<Entity, size_t>> routed;
    if (!gs.waves.empty()) sendMapWaves(sim, spawned, routed);
    sendLaneWaves(sim, clock, spawned);
    // everything that a wave brought attack-moves; hordes share flow fields (movement.flowField.waves)
    const bool flow = core.rules().movement.flow.waves;
    for (const Entity e : spawned) {
        if (!w.has<Orders>(e)) continue;
        const auto goal = waveObjective(sim, w.get<Owner>(e).player, w.get<Transform>(e).pos);
        if (!goal) continue;
        Order order;
        order.type = OrderType::AttackMove;
        order.point = {goal->x, Real{}, goal->z};
        order.param = flow ? int32_t(std::min<size_t>(spawned.size(), 400)) : 4;   // the area of the goal is for the whole wave
        order.flow = flow;
        core.issue(sim, e, order, false);
    }
    for (const auto& [e, wave] : routed) if (w.alive(e)) core.mechWaveRoute(sim, e, mapWave(w, gs, wave).route);
}

// ---------------------------------------------------------------- commands

void autoBuild(Simulation& sim, uint8_t player, int64_t wanted) {
    GameCore& core = hostOf(sim);
    World& w = sim.world();
    const Rules& rules = core.rules();
    const std::vector<int32_t> pool(rules.autoBuildPool.begin(), rules.autoBuildPool.end());
    std::vector<int32_t> open;
    for (const int32_t type : pool) open.push_back(core.canTrain(sim, player, uint16_t(type)));
    const auto below = [](void* rng, int32_t n) { return int32_t(static_cast<Random*>(rng)->below(uint32_t(n))); };
    const int type = fledge::pickBuilding(pool, open, wanted, int32_t(rules.types.size()), {below, &sim.rng()});
    if (type < 0 || !core.canTrain(sim, player, uint16_t(type))) return;
    Vec3 at;
    if (!core.findAutoSpot(sim, player, uint16_t(type), at)) {
        sim.emit({kEvNotEnough, player, kNullEntity, kNullEntity, 254, {}});
        return;
    }
    int* const built = player < sideCount<SideAutoBuilt>(w) ? &sideOf<SideAutoBuilt>(w, player).count : nullptr;
    std::vector<Amount> cost = rules.autoBuildCost.empty() ? rules.types[size_t(type)].cost : rules.autoBuildCost;
    for (auto& part : cost) part.value = fledge::grownCost<Real>(part.value, rules.autoBuildGrowth, built ? *built : 0);
    if (!core.pay(sim, player, cost, {})) return;
    if (built) ++*built;
    core.placeStructure(sim, player, uint16_t(type), at, kNullEntity, false);
}

void sellStructure(Simulation& sim, uint8_t player, Entity e) {
    GameCore& core = hostOf(sim);
    World& w = sim.world();
    Unit& unit = w.get<Unit>(e);
    const Rules& rules = core.rules();
    const UnitType& type = rules.types[unit.type];
    if (!type.structure || !type.sellable) return;
    core.refund(sim, player, type.cost, fledge::sellShare<Real>(rules.sellRefund, unit.hp, type.maxHp));
    const auto* at = w.tryGet<Transform>(e);
    sim.emit({kEvSold, player, e, kNullEntity, unit.type, at ? at->pos : Vec3{}});
    unit.hp = Real{};
    unit.flags |= uint8_t(kUnitSilent);
}

} // namespace nemi::game

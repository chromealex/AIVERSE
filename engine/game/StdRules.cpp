#include "StdRules.h"
#include "engine/game/fledge/MatchSession.h"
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

Entity spawnOnCell(Simulation& sim, uint16_t type, uint8_t owner, Vec3 at, int radius) { return Entity::fromPacked(uint64_t(callMatch(sim, MatchCall::SpawnOnCell, MatchArgs().add(int64_t(type)).add(int64_t(owner)).add(at).add(int64_t(radius))))); }

// ---------------------------------------------------------------- victory

namespace {

struct Match {
    fledge::MatchRules rules{};
    std::vector<MatchSide> sides;
    std::vector<Real> tickets, score;   // of the team of each side
};

} // namespace

void sysVictoryRules(Simulation& sim) { callMatch(sim, MatchCall::VictoryRules, MatchArgs()); }

// ---------------------------------------------------------------- waves

namespace {

} // namespace

void sysWaveRules(Simulation& sim) { callMatch(sim, MatchCall::WaveRules, MatchArgs()); }

// ---------------------------------------------------------------- commands

void autoBuild(Simulation& sim, uint8_t player, int64_t wanted) { callMatch(sim, MatchCall::AutoBuild, MatchArgs().add(int64_t(player)).add(wanted)); }

void sellStructure(Simulation& sim, uint8_t player, Entity e) { callMatch(sim, MatchCall::SellStructure, MatchArgs().add(int64_t(player)).add(e)); }

} // namespace nemi::game

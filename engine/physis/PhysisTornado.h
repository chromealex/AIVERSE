// PHYSIS tornado (2026-11-22): a moving vortex as a deterministic ECS phenomenon.
//
// A tornado is an ordinary StormEvent (kind Tornado, PhysisStorm.h: tangential
// + inflow + updraft wind that every PHYSIS wind reader already sees through
// windWithStormsAt) plus a TornadoTrack on the same entity that adds:
//   * a path: authored drift, deterministic wander (own RNG state) or waypoints;
//   * a life: start / duration of the StormEvent and a spin-up / decay ramp that
//     scales the vortex wind (TornadoTrack::intensity, 0..1);
//   * effects on the world, once per committed PHYSIS tick:
//       - fire (PhysisDisasters HazardCell): blown out in the core, fanned in
//         the ring (only where fuel remains);
//       - debris: light pieces torn up in the core, carried by the same wind
//         (quadratic drag + PHYSIS gravity), landing and expiring
//         (TornadoDebrisField resource — no entities, so other modules'
//         entity allocation is not disturbed);
//       - opt-in host objects (Transform + NatureCarriable): lifted when the
//         wind exceeds their lift speed, carried, dropped;
//       - damage to host entities with a Transform through a host callback
//         (Simulation: GameModule::environmentDamage) — the module applies its
//         own health / armour rules, PHYSIS keeps no health copy;
//       - vegetation: trees/structures with NatureStress receivers already load
//         from windWithStormsAt (forces -> nature stress -> fracture outbox).
// Fixed-point only, stable entity-index order, explicit RNG: lockstep / replay
// safe. No renderer, audio, Box3D, NEREID, TerraWeave or game-specific dependency.
//
// Optional TornadoNature on the same entity (PhysisTornadoNature.h, every map
// tornado has one) adds the fire whirl (drawn fire -> fireness, ignition,
// embers, heat damage), water (land tornado weakens over water, waterspouts)
// and ground scour. Without it the pass is exactly the one above.
#pragma once
#include "PhysisStorm.h"
#include "PhysisTornadoNature.h"
#include "engine/core/Archive.h"
#include "engine/core/FixedMath.h"
#include "engine/fledge/Tornado.h"
#include "engine/sim/CommonComponents.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace nemi::physis {

enum class TornadoPathMode : std::uint8_t { Drift = 0, Wander = 1, Waypoints = 2 };

// Lives on the StormEvent entity. All rates are per committed PHYSIS tick
// (the map loader converts authored per-second values with the tick rate).
struct TornadoTrack {
    // The numbers come first, in the order of tornado.fdg.
    Real speedPerTick{};            // metres per tick (Wander, Waypoints)
    Real heading{};                 // turns [0,1): 0 = +X, 0.25 = +Z
    Real turnPerTick{};             // max random heading change per tick, turns
    Vec3 boundsMin{}, boundsMax{};   // x/z wander box; empty box = PHYSIS grid
    Real baseTangential{}, baseInflow{}, baseUpdraft{};
    Real intensity{};               // 0..1 published every tick
    Vec3 lastMove{};                 // last tick's displacement (presentation)
    // effects
    Real damagePerTick{};           // at intensity 1 inside the core
    Real damageRadiusMeters{};      // 0 = 2 x core (eye) radius
    Real fireSuppression{};         // share of core fire removed per tick, 0..1
    Real fireFanning{};             // relative ring fire growth per tick, 0..1
    Real debrisPerTick{};           // spawn rate at intensity 1
    Real debrisAccumulator{};
    Real debrisMassKg = Real::fromRatio(1, 2);
    Real debrisAreaSqMeters = Real::fromRatio(1, 20);

    std::uint64_t rng = 1;           // explicit RNG state (wander, debris)
    std::uint32_t nextWaypoint = 0;
    std::uint32_t rampTicks = 0;     // spin-up and decay
    std::uint32_t maxDebris = 0;
    std::uint32_t debrisLifeTicks = 400;
    TornadoPathMode mode = TornadoPathMode::Drift;
    bool loop = false;
    std::vector<Vec3> waypoints;     // x/z, y ignored
};

struct TornadoDebrisPiece {
    Vec3 position{}, velocity{};     // metres, m/s
    Real massKg = Real::fromRatio(1, 2);
    Real areaSqMeters = Real::fromRatio(1, 20);
    std::uint32_t id = 0;            // stable presentation key
    Entity owner{};                  // tornado entity that tore it up
    std::uint32_t ageTicks = 0, lifeTicks = 400;
    std::uint32_t restTicks = 0;     // ticks on the ground
    std::uint32_t airborne = 1;      // 0 or 1
};

struct TornadoDebrisField {
    std::vector<TornadoDebrisPiece> pieces; // creation order (stable)
    std::uint32_t nextId = 1;
};

// Opt-in for host objects (crates, barrels, props, light vehicles) that the
// wind may carry. PHYSIS writes Transform::pos only while airborne. Do not put
// it on bodies a physics engine (Box3D) owns: use applyPhysisToBody there.
struct NatureCarriable {
    // The numbers come first, in the order of tornado.fdg.
    Real massKg = Real::fromInt(5);
    Real areaSqMeters = Real::fromRatio(1, 4);
    Real dragCoefficient = Real::fromInt(1);
    Real liftWindSpeed = Real::fromInt(20); // horizontal m/s that lifts it
    Vec3 velocity{};
    Real groundY{};                 // where it rests (set when lifted)
    std::uint32_t airborneTicks = 0;
    bool airborne = false;
    bool enabled = true;
};

inline void io(Archive& a, TornadoTrack& v) {
    a(v.mode, v.speedPerTick, v.heading, v.turnPerTick, v.rng, v.boundsMin,
      v.boundsMax, v.waypoints, v.nextWaypoint, v.loop, v.rampTicks,
      v.baseTangential, v.baseUpdraft, v.baseInflow, v.intensity, v.lastMove,
      v.damagePerTick, v.damageRadiusMeters, v.fireSuppression, v.fireFanning,
      v.maxDebris, v.debrisPerTick, v.debrisAccumulator, v.debrisMassKg,
      v.debrisAreaSqMeters, v.debrisLifeTicks);
}
inline void io(Archive& a, TornadoDebrisPiece& v) {
    bool airborne = v.airborne != 0;
    a(v.id, v.owner, v.position, v.velocity, v.massKg, v.areaSqMeters,
      v.ageTicks, v.lifeTicks, v.restTicks, airborne);
    v.airborne = airborne;
}
inline void io(Archive& a, TornadoDebrisField& v) { a(v.pieces, v.nextId); }
inline void io(Archive& a, NatureCarriable& v) {
    a(v.massKg, v.areaSqMeters, v.dragCoefficient, v.liftWindSpeed, v.velocity,
      v.groundY, v.airborneTicks, v.airborne, v.enabled);
}

// Host damage: target entity (has a Transform), amount (host units, e.g. hp),
// source = the tornado entity. Called in stable entity-index order.
// waterDepth: open surface water at (x, z) in metres (0 = dry), from the host
// (Simulation: GameModule::environmentWaterDepth). Must be deterministic.
struct TornadoHooks {
    Real secondsPerTick = Real::fromRatio(1, 20);
    void* user = nullptr;
    void (*damage)(void* user, Entity target, Real amount, Entity source) = nullptr;
    Real (*waterDepth)(void* user, Real x, Real z) = nullptr;
};

struct TornadoTickStats {
    std::uint32_t active = 0, debris = 0, carried = 0, damaged = 0;
    std::uint32_t embers = 0, ignitions = 0, scoured = 0;
};

namespace tornado_detail {
using Rules = fledge::TornadoRules<Real>;
using Lists = fledge::TornadoLists<Real>;

// The first Count numbers of a struct that begins with them.
template<std::size_t Count, class T> std::span<Real> numbersIn(T& v) { return {reinterpret_cast<Real*>(&v), Count}; }

static_assert(offsetof(StormEvent, pressureDrop) == 13 * sizeof(Real) && offsetof(TornadoTrack, debrisAreaSqMeters) == 23 * sizeof(Real) &&
              offsetof(TornadoNature, soil) == 24 * sizeof(Real) && offsetof(TornadoNature, fire) == offsetof(TornadoNature, kind) + 5 &&
              offsetof(NatureCarriable, groundY) == 7 * sizeof(Real));
static_assert(sizeof(TornadoDebrisPiece) == 12 * sizeof(Real) && offsetof(TornadoDebrisPiece, airborne) == 22 * sizeof(std::uint32_t));
static_assert(sizeof(TornadoEmber) == 9 * sizeof(Real) && offsetof(TornadoEmber, lifeTicks) == 16 * sizeof(std::uint32_t));
static_assert(sizeof(GroundScourCell) == 2 * sizeof(Real) && offsetof(GroundScourCell, delta) == sizeof(Real));

inline Lists listsOf(StormEvent& storm, TornadoTrack& track, TornadoNature* n) {
    Lists l{numbersIn<14>(storm), numbersIn<24>(track), {}, {}, {}, {&track.rng, 1}, {}};
    if (n) {
        l.nature = numbersIn<25>(*n);
        l.ticks = {&n->surfaceTicks, 1};
        l.marks = {reinterpret_cast<std::uint8_t*>(&n->kind), 6};
        l.natureDice = {&n->rng, 1};
    }
    return l;
}
template<class T> std::span<std::uint32_t> wordsOf(std::vector<T>& list) {
    return {reinterpret_cast<std::uint32_t*>(list.data()), list.size() * (sizeof(T) / sizeof(std::uint32_t))};
}
template<class T> std::span<Real> numbersOf(std::vector<T>& list) { return physisNumbers(list.data(), list.size()); }

inline Real groundAt(const World& world, Vec3 p, Real fallback) {
    const Entity cell = cellAtPosition(world, p);
    if (cell == kNullEntity) return fallback;
    const auto* c = world.tryGetConst<Cell>(cell);
    return c ? c->elevation : fallback;
}
// The wind and gravity fields of one moment of the pass, for any number of points.
struct Fields {
    WindRows wind;
    GravityRows gravity;
};
inline Fields fieldsOf(const World& world) { return {windRows(world), gravityRows(world)}; }
inline std::vector<Vec3> windsAt(const World& world, const WindRows& rows, std::span<const Vec3> places) {
    std::vector<Vec3> out(places.size());
    windsWithStorms(world, rows, places, out);
    return out;
}
inline std::vector<Vec3> pullsAt(const GravityRows& rows, std::span<const Vec3> places) {
    std::vector<Vec3> out(places.size());
    fledge::gravityAt<Real>(rows.view(), places, out);
    return out;
}
inline std::array<std::int32_t, 5> gridOf(const State& state) {
    const auto& s = state.settings;
    return {std::int32_t(s.originX), std::int32_t(s.originZ), std::int32_t(s.width), std::int32_t(s.height), std::int32_t(s.cellSizeMeters)};
}
} // namespace tornado_detail

inline bool isTornado(const StormEvent& e) { return e.kind == StormKind::Tornado; }

// Spin-up / decay envelope for the climate tick `tick`; 0 when inactive.
inline Real tornadoEnvelope(const StormEvent& e, const TornadoTrack& t,
                             std::uint64_t tick) {
    if (!stormActive(e, tick)) return Real{};
    return tornado_detail::Rules::envelope(tick - e.startTick, e.durationTicks, t.rampTicks);
}

// Pairs a fresh track with its storm: remembers the authored wind as the base
// and keeps drift only for TornadoPathMode::Drift. Call before adding both.
inline void prepareTornado(StormEvent& storm, TornadoTrack& track) {
    storm.kind = StormKind::Tornado;
    track.baseTangential = storm.tangentialWind;
    track.baseUpdraft = storm.updraft;
    track.baseInflow = storm.radialInflow;
    if (track.mode != TornadoPathMode::Drift) storm.driftPerTick = {};
    if (track.rng == 0) track.rng = 1;
}

// Creates a tornado entity at runtime (persistence must have been registered
// with InstallOptions::enableTornadoes for saves/replays to include it).
inline Entity spawnTornado(World& world, StormEvent storm, TornadoTrack track) {
    prepareTornado(storm, track);
    const Entity e = world.create();
    world.add<StormEvent>(e, storm);
    world.add<TornadoTrack>(e, std::move(track));
    return e;
}

// Same, with fire / water / soil behaviour (PhysisTornadoNature.h). Register
// persistence with InstallOptions::enableTornadoes (it covers TornadoNature).
inline Entity spawnTornado(World& world, StormEvent storm, TornadoTrack track,
                           const TornadoNature& nature) {
    const Entity e = spawnTornado(world, std::move(storm), std::move(track));
    TornadoNature n = nature;
    if (n.rng == 0) n.rng = 1;
    world.add<TornadoNature>(e, n);
    if (!world.resourceConst<GroundScourField>()) world.setResource<GroundScourField>(GroundScourField{});
    if (!world.resourceConst<TornadoEmberField>()) world.setResource<TornadoEmberField>(TornadoEmberField{});
    return e;
}

namespace tornado_detail {
// Open water depth at a point: host water (NEREID / map water through the
// hook) or the PHYSIS local shallow-flood depth, whichever is deeper.
inline Real waterDepthAt(const World& world, const TornadoHooks& hooks, Vec3 p) {
    Real d{};
    if (hooks.waterDepth) d = fxMax(d, hooks.waterDepth(hooks.user, p.x, p.z));
    const Entity cell = cellAtPosition(world, p);
    if (cell != kNullEntity)
        if (const auto* hz = world.tryGetConst<HazardCell>(cell)) d = fxMax(d, hz->waterDepth);
    return d;
}

// The hazards of the PHYSIS cells near the storm, row by row.
struct HazardWindow {
    Rules::Box box{};
    std::vector<Entity> entities;
    std::vector<HazardCell> cells;
    std::vector<std::uint8_t> live;
};
inline HazardWindow hazardsNear(const World& world, const State& state, const Lists& l, Real radius) {
    HazardWindow w;
    w.box = Rules::window(l, radius, gridOf(state));
    const std::size_t many = w.box.cells();
    w.entities.reserve(many);
    w.cells.resize(many);
    w.live.resize(many);
    for (std::int32_t z = w.box.at[1]; z <= w.box.at[3]; ++z)
        for (std::int32_t x = w.box.at[0]; x <= w.box.at[2]; ++x) {
            const std::size_t i = w.entities.size();
            const Entity e = w.entities.emplace_back(cellAt(world, x, z));
            const auto* hz = e != kNullEntity ? world.tryGetConst<HazardCell>(e) : nullptr;
            w.live[i] = hz != nullptr;
            if (hz) w.cells[i] = *hz;
        }
    return w;
}

// Blows fires out and fans them; with a nature draws, spreads and carries them too. Returns the cells it set on fire.
inline std::uint32_t burn(World& world, const Lists& l, const TornadoTrack& t, const TornadoNature* n) {
    const auto* state = world.resourceConst<State>();
    const bool acts = state && t.intensity > Real{} && world.resourceConst<DisasterState>() &&
        (n ? n->fire : t.fireSuppression > Real{} || t.fireFanning > Real{});
    if (!acts) return n ? Rules::fire(l, 1, {{0, 0, -1, -1}}, {}, {}) : 0;
    HazardWindow w = hazardsNear(world, *state, l, l.storm[7]);
    const auto before = w.cells;
    const auto lit = Rules::fire(l, std::int32_t(state->settings.cellSizeMeters), w.box, numbersOf(w.cells), w.live);
    for (std::size_t i = 0; i < w.cells.size(); ++i)
        if (w.live[i] && w.cells[i].fire != before[i].fire) world.tryGet<HazardCell>(w.entities[i])->fire = w.cells[i].fire;
    return lit;
}

// Scour under the core (land only), soil carried, dropped in a band around it.
inline std::uint32_t scourGround(World& world, const Lists& l, const TornadoNature& n) {
    auto* field = world.resource<GroundScourField>();
    if (!field || field->cellMeters <= 0) return 0;
    const auto* state = world.resourceConst<State>();
    const std::size_t old = field->cells.size();
    HazardWindow w;
    w.box = {{0, 0, -1, -1}};
    std::vector<Real> water;
    if (!n.overWater) {
        if (n.scourPerTick > Real{}) w = hazardsNear(world, *state, l, l.storm[6] * 2);
        water.reserve(w.cells.size());
        for (const auto& c : w.cells) water.push_back(c.waterDepth);
        field->cells.resize(old + Rules::room(l, field->cellMeters));
    }
    fledge::GroundLists<Real> ground{field->cellMeters, {reinterpret_cast<std::int32_t*>(field->cells.data()), field->cells.size() * 4}, numbersOf(field->cells), {std::int32_t(old), 0}};
    const auto touched = Rules::scour(l, ground, gridOf(*state), w.box, water, w.live);
    field->cells.resize(std::size_t(ground.counts[0]));
    field->revision += std::uint32_t(ground.counts[1]);
    return touched;
}

// Heights and first speeds of the things from `from` on, which a rule has just added.
template<class T> void launch(const World& world, std::vector<T>& list, std::size_t from, Real height, Real up, Real rush) {
    if (from == list.size()) return;
    constexpr auto kStep = std::int32_t(sizeof(T) / sizeof(Real));
    std::vector<Real> ground;
    std::vector<Vec3> places;
    for (std::size_t i = from; i < list.size(); ++i) ground.push_back(groundAt(world, list[i].position, height));
    Rules::raise(numbersOf(list), kStep, from, ground, up);
    for (std::size_t i = from; i < list.size(); ++i) places.push_back(list[i].position);
    Rules::launch(numbersOf(list), kStep, from, windsAt(world, windRows(world), places), rush);
}
template<class T> std::int32_t countOf(const std::vector<T>& list, Entity owner) {
    return std::int32_t(std::count_if(list.begin(), list.end(), [&](const T& p) { return p.owner == owner; }));
}
constexpr std::size_t kMostNew = 64;

// Embers thrown from the fire ring; carried by the vortex wind.
inline void spawnEmbers(World& world, Entity e, const Lists& l, const StormEvent& storm, const TornadoNature& n) {
    if (n.emberPerTick <= Real{} || n.maxEmbers == 0 || n.overWater ||
        n.fireness < Real::fromRatio(1, 20) || !world.resourceConst<DisasterState>()) return;
    auto* field = world.resource<TornadoEmberField>();
    if (!field) return;
    auto& list = field->embers;
    const std::size_t old = list.size();
    const auto mine = countOf(list, e);
    list.resize(old + kMostNew);
    list.resize(Rules::embers(l, {n.maxEmbers, n.emberLifeTicks, e.index, e.gen, &field->nextId, std::int32_t(old), mine}, numbersOf(list), wordsOf(list)));
    launch(world, list, old, storm.center.y, storm.eyeRadiusMeters * 2, Real{});
}

// Debris torn up inside the core.
inline void tearUp(World& world, Entity e, const Lists& l, const StormEvent& storm, const TornadoTrack& t, TornadoDebrisField& field) {
    auto& list = field.pieces;
    const std::size_t old = list.size();
    const auto mine = countOf(list, e);
    list.resize(old + kMostNew);
    list.resize(Rules::debris(l, {t.maxDebris, t.debrisLifeTicks, e.index, e.gen, &field.nextId, std::int32_t(old), mine}, numbersOf(list), wordsOf(list)));
    launch(world, list, old, storm.center.y, Real::fromRatio(1, 2), Real::fromInt(3));
}

// Tells the host of all entities with a Transform that the storm harms, in the order of their indices.
inline std::uint32_t harm(World& world, const TornadoHooks& hooks, Entity e, const Lists& l, bool heat) {
    const Real reach = Rules::harmFar(l, heat);
    const Real x = l.storm[0], z = l.storm[2];
    std::vector<std::pair<Entity, Vec3>> near;
    world.eachExistingConst<Transform>([&](Entity target, const Transform& tr) {
        if (fxAbs(tr.pos.x - x) > reach || fxAbs(tr.pos.z - z) > reach) return;
        if (!world.tryGetConst<StormEvent>(target)) near.push_back({target, tr.pos});
    });
    std::sort(near.begin(), near.end(), [](const auto& a, const auto& b) { return a.first.packed() < b.first.packed(); });
    std::vector<Vec3> places;
    for (const auto& n : near) places.push_back(n.second);
    std::vector<Real> amounts(near.size());
    Rules::harm(l, heat, places, amounts);
    std::uint32_t many = 0;
    for (std::size_t i = 0; i < near.size(); ++i)
        if (amounts[i] > Real{}) { hooks.damage(hooks.user, near[i].first, amounts[i], e); ++many; }
    return many;
}

// Debris already in the air, in the wind of the last tick.
inline void flyDebris(const World& world, const Fields& fields, TornadoDebrisField& field, Real dt) {
    auto& list = field.pieces;
    if (list.empty()) return;
    std::vector<Vec3> places;
    for (const auto& p : list) places.push_back(p.airborne ? p.position : p.position + Vec3{Real{}, Real::fromInt(1), Real{}});
    const auto winds = windsAt(world, fields.wind, places);
    Rules::fly(numbersOf(list), wordsOf(list), winds, pullsAt(fields.gravity, places), dt);
    std::vector<Real> ground;
    for (const auto& p : list) ground.push_back(groundAt(world, p.position, Real{}));
    list.resize(Rules::settle(numbersOf(list), wordsOf(list), winds, ground));
}

// Embers of fire whirls: carried, burn out in the air, ignite fuel where they
// land (chance from the owner's TornadoNature, own RNG).
inline std::uint32_t flyEmbers(World& world, const TornadoHooks& hooks, const Fields& fields, TornadoEmberField& field, Real dt) {
    auto& list = field.embers;
    if (list.empty()) return 0;
    std::vector<Vec3> places;
    for (const auto& p : list) places.push_back(p.position);
    Rules::flyEmbers(numbersOf(list), windsAt(world, fields.wind, places), pullsAt(fields.gravity, places), dt);
    std::vector<Real> ground;
    std::uint32_t lit = 0;
    for (const auto& p : list) {
        ground.push_back(groundAt(world, p.position, Real{}));
        if (p.position.y > ground.back()) continue;
        auto* owner = world.tryGet<TornadoNature>(p.owner);
        const Entity cell = cellAtPosition(world, p.position);
        auto* hz = cell != kNullEntity ? world.tryGet<HazardCell>(cell) : nullptr;
        if (!owner || !hz || !world.resourceConst<DisasterState>()) continue;
        Lists l;
        l.nature = numbersIn<25>(*owner);
        l.natureDice = {&owner->rng, 1};
        lit += Rules::catches(l, numbersIn<4>(*hz).first<4>(), waterDepthAt(world, hooks, p.position));
    }
    field.ignitions += lit;
    list.resize(Rules::glow(numbersOf(list), wordsOf(list), ground));
    return lit;
}

// Opt-in host objects in the wind. Returns how many fly.
inline std::uint32_t carryObjects(World& world, Real dt) {
    std::vector<Entity> all;
    world.eachExistingConst<NatureCarriable>([&](Entity e, const NatureCarriable& c) {
        if (c.enabled && world.tryGetConst<Transform>(e)) all.push_back(e);
    });
    if (all.empty()) return 0;
    std::sort(all.begin(), all.end(), [](Entity a, Entity b) { return a.packed() < b.packed(); });
    std::vector<Real> things;
    std::vector<std::uint32_t> words;
    std::vector<Vec3> places, above;
    for (const Entity e : all) {
        auto c = *world.tryGetConst<NatureCarriable>(e);
        const auto numbers = numbersIn<8>(c);
        things.insert(things.end(), numbers.begin(), numbers.end());
        words.insert(words.end(), {c.airborneTicks, c.airborne ? 1u : 0u});
        places.push_back(world.tryGetConst<Transform>(e)->pos);
        above.push_back(places.back() + Vec3{Real{}, Real::fromInt(1), Real{}});
    }
    const Fields fields = fieldsOf(world);
    Rules::lift(things, words, places, windsAt(world, fields.wind, above));
    // What rests drops out of the lists.
    std::size_t many = 0;
    for (std::size_t i = 0; i < all.size(); ++i) {
        if (!words[2 * i + 1]) continue;
        all[many] = all[i];
        places[many] = places[i];
        std::copy_n(things.begin() + std::ptrdiff_t(8 * i), 8, things.begin() + std::ptrdiff_t(8 * many));
        std::copy_n(words.begin() + std::ptrdiff_t(2 * i), 2, words.begin() + std::ptrdiff_t(2 * many));
        ++many;
    }
    if (many == 0) return 0;
    all.resize(many); places.resize(many); things.resize(8 * many); words.resize(2 * many);
    const auto winds = windsAt(world, fields.wind, places);
    const auto pulls = pullsAt(fields.gravity, places);
    Rules::carry(things, places, winds, pulls, dt);
    std::vector<Real> ground;
    for (std::size_t i = 0; i < many; ++i) ground.push_back(groundAt(world, places[i], things[8 * i + 7]));
    const auto flying = Rules::drop(things, words, places, ground);
    for (std::size_t i = 0; i < many; ++i) {
        auto& c = *world.tryGet<NatureCarriable>(all[i]);
        std::copy_n(things.begin() + std::ptrdiff_t(8 * i), 8, numbersIn<8>(c).begin());
        c.airborneTicks = words[2 * i];
        c.airborne = words[2 * i + 1] != 0;
        world.tryGet<Transform>(all[i])->pos = places[i];
    }
    return flying;
}
} // namespace tornado_detail

// The tornado pass. Runs once per committed PHYSIS tick, after the climate /
// storm / disaster update (install() registers it as "physis.tornadoes").
inline TornadoTickStats advanceTornadoes(World& world, const TornadoHooks& hooks = {}) {
    using namespace tornado_detail;
    TornadoTickStats stats;
    const auto* state = world.resourceConst<State>();
    if (!state) return stats;
    const std::uint64_t now = state->tick;          // next climate tick to run
    const Real dt = hooks.secondsPerTick > Real{} ? hooks.secondsPerTick
                                                    : Real::fromRatio(1, 20);
    // Stable order: entity index, never pool (dense) order.
    std::vector<Entity> tornadoes;
    world.eachExistingConst<TornadoTrack>([&](Entity e, const TornadoTrack&) {
        if (const auto* s = world.tryGetConst<StormEvent>(e); s && isTornado(*s))
            tornadoes.push_back(e);
    });
    std::sort(tornadoes.begin(), tornadoes.end(),
              [](Entity a, Entity b) { return a.packed() < b.packed(); });

    // 1) What is already in the air (last tick's wind field).
    {
        auto* debris = world.resource<TornadoDebrisField>();
        auto* embers = world.resource<TornadoEmberField>();
        const bool any = (debris && !debris->pieces.empty()) || (embers && !embers->embers.empty());
        const Fields before = any ? fieldsOf(world) : Fields{};
        if (debris) flyDebris(world, before, *debris, dt);
        if (embers) stats.ignitions += flyEmbers(world, hooks, before, *embers, dt);
    }

    // 2) Each tornado: life envelope, effects at the current centre, move.
    for (const Entity e : tornadoes) {
        StormEvent* storm = nullptr;
        TornadoTrack* track = nullptr;
        TornadoNature* nature = nullptr;
        Lists lists;
        // Callbacks and new resources may change pools: fetch our components again after them.
        const auto fetch = [&] {
            storm = world.tryGet<StormEvent>(e);
            track = world.tryGet<TornadoTrack>(e);
            nature = world.tryGet<TornadoNature>(e);
            if (storm && track) lists = listsOf(*storm, *track, nature);
            return storm && track;
        };
        if (!fetch()) continue;
        const Real envelope = tornadoEnvelope(*storm, *track, now);
        const bool gone = nature && nature->dissipated;
        std::array<Real, 5> depths{};
        if (nature && !gone && envelope > Real{}) {
            std::array<Vec3, 5> places;
            Rules::probes(lists, places);
            for (std::size_t i = 0; i < places.size(); ++i) depths[i] = waterDepthAt(world, hooks, places[i]);
        }
        Rules::blow(lists, depths, envelope);
        if (nature && nature->dissipated && !gone) storm->enabled = false;
        if (track->intensity <= Real{}) {
            if (nature) (void)burn(world, lists, *track, nature);   // heat decays
            continue;
        }
        ++stats.active;

        stats.ignitions += burn(world, lists, *track, nature);
        if (nature) {
            stats.scoured += scourGround(world, lists, *nature);
            spawnEmbers(world, e, lists, *storm, *nature);
        }
        if (track->maxDebris > 0 && track->debrisPerTick > Real{}) {
            if (!world.resourceConst<TornadoDebrisField>()) {
                world.setResource<TornadoDebrisField>(TornadoDebrisField{});
                fetch();
            }
            tearUp(world, e, lists, *storm, *track, *world.resource<TornadoDebrisField>());
        }
        if (hooks.damage && track->damagePerTick > Real{}) {
            stats.damaged += harm(world, hooks, e, lists, false);
            if (!fetch()) continue;
        }
        // Heat of a fire whirl: burns host entities within the outer ring.
        if (hooks.damage && nature && nature->heatDamagePerTick > Real{} && nature->fireness > Real::fromRatio(1, 50)) {
            stats.damaged += harm(world, hooks, e, lists, true);
            if (!fetch()) continue;
        }
        // Drift mode: advanceStormTracks already applied StormEvent::driftPerTick.
        Rules::move(lists, std::int32_t(track->mode), track->loop, track->nextWaypoint, track->waypoints, gridOf(*world.resourceConst<State>()));
    }

    // 3) Opt-in host objects carried by the (now updated) wind.
    stats.carried = carryObjects(world, dt);
    if (const auto* debris = world.resourceConst<TornadoDebrisField>()) stats.debris = std::uint32_t(debris->pieces.size());
    if (const auto* embers = world.resourceConst<TornadoEmberField>())
        stats.embers = std::uint32_t(embers->embers.size());
    return stats;
}

} // namespace nemi::physis

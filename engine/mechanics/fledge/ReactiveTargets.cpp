// The C++ side of plates.fdg: plates that answer to shots, and the systems of a shooting range.
#include "engine/fledge/Call.h"
#include "engine/mechanics/EcsReactiveTargets.h"
#include <cstddef>

namespace nemi::lib::mechanics {

using namespace fledge::detail;

#define CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)

namespace {

// The places that plates.fdg names.
using T = ReactiveTargetComponent;
constexpr std::size_t at(std::size_t bytes) { return bytes / sizeof(Real); }
static_assert(sizeof(Real) == 8 && at(sizeof(T)) == 25 && at(offsetof(T, width)) == 3 && at(offsetof(T, height)) == 4 && at(offsetof(T, bullHeight)) == 6 &&
              at(offsetof(T, ringWidth)) == 7 && at(offsetof(T, knockHeight)) == 8 && at(offsetof(T, spinEdge)) == 9 && at(offsetof(T, fallAngle)) == 11 &&
              at(offsetof(T, fallImpulse)) == 12 && at(offsetof(T, fallGravity)) == 13 && at(offsetof(T, riseSpeed)) == 14 && at(offsetof(T, wobbleImpulse)) == 15 &&
              at(offsetof(T, spinImpulse)) == 16 && at(offsetof(T, springStiffness)) == 17 && at(offsetof(T, springDamping)) == 18 && at(offsetof(T, pitch)) == 20 &&
              at(offsetof(T, pitchRate)) == 21 && at(offsetof(T, yaw)) == 22 && at(offsetof(T, yawRate)) == 23);
static_assert(at(offsetof(StationItemComponent, pickupRadius)) == 3 && at(offsetof(StationItemComponent, zoneMin)) == 4 && at(offsetof(StationItemComponent, zoneMax)) == 6);

auto numbers(const T& t) { return items(std::span(reinterpret_cast<Real*>(const_cast<T*>(&t)), at(sizeof(T)))); }
auto place(const StationItemComponent& item) { return items(std::span(const_cast<Real*>(&item.stand.x), 8)); }

} // namespace

bool insideStationZone(const StationItemComponent& item, Vec3 holder) { return CALL(stand_inside)(place(item), value(holder.x), value(holder.z)); }

StationItemAction stepStationItem(StationItemComponent& item, Vec3 holder, bool usePressed) {
    const auto action = StationItemAction(CALL(stand_taken)(place(item), value(holder.x), value(holder.z), item.held, usePressed));
    if (action != StationItemAction::None) item.held = action == StationItemAction::PickedUp;
    return action;
}

bool stationFireAllowed(const StationItemComponent& item, Vec3 holder) { return item.held && insideStationZone(item, holder); }

int32_t reactiveTargetScore(const ReactiveTargetComponent& t, Real localX, Real localY) { return CALL(plate_points)(numbers(t), value(localX), value(localY)); }

bool reactiveTargetHittable(const ReactiveTargetComponent& t) { return CALL(plate_open)(numbers(t), int32_t(t.phase)); }

ReactiveTargetReaction applyReactiveHit(ReactiveTargetComponent& t, Real localX, Real localY, uint32_t tick) {
    ++t.hits;
    const PlateHit hit = CALL(plate_hit)(numbers(t), int32_t(t.phase), value(localX), value(localY));
    t.phase = ReactiveTargetPhase(hit.phase);
    t.phaseTick = tick;
    return ReactiveTargetReaction(hit.answer);
}

void stepReactiveTarget(ReactiveTargetComponent& t, uint32_t tick, Real dt) {
    if (t.phase == ReactiveTargetPhase::Ready) return;
    const auto next = ReactiveTargetPhase(CALL(plate_moved)(numbers(t), int32_t(t.phase), tick - t.phaseTick, t.resetTicks, value(dt)));
    // The end of a fall, of the rest on the ground and of the way up are remembered, that of a swing is not.
    if (next != t.phase && t.phase >= ReactiveTargetPhase::Falling) t.phaseTick = tick;
    t.phase = next;
}

void addReactiveRangeSystems(Simulation& sim, const std::string& prefix) {
    sim.world().setResource<ReactiveRangeSession>();
    sim.world().setResource<ReactiveTargetCandidates>();
    sim.addSystem(SystemAccess::named(prefix + ".gate")
        .write<RangeStationInputComponent, StationItemComponent, WeaponStateComponent,
               WeaponReloadComponent, HitscanIntentComponent>()
        .read<WeaponParametersComponent>().writeResource<ReactiveRangeSession>()
        .changesStructure().hasOrderedEffects(), [](Simulation& current) {
        World& world = current.world();
        auto* session = world.resource<ReactiveRangeSession>();
        if (!session) return;
        session->events.clear();
        auto* inputs = world.prepareExistingWrite<RangeStationInputComponent>();
        if (!inputs) return;
        const uint32_t tick = current.tick();
        for (size_t i = 0; i < inputs->size(); ++i) {
            const Entity firer = inputs->entityAt(i);
            if (!world.alive(firer)) continue;
            auto& in = inputs->dataAt(i);
            const bool use = in.use, trigger = in.trigger, reload = in.reload;
            in.use = in.trigger = in.reload = false;
            auto* item = world.tryGet<StationItemComponent>(firer);
            auto* weapon = world.tryGet<WeaponStateComponent>(firer);
            auto* magazine = world.tryGet<WeaponReloadComponent>(firer);
            in.lastAction = item ? stepStationItem(*item, in.holder, use) : StationItemAction::None;
            if (!item || !weapon) continue;
            const bool allowed = stationFireAllowed(*item, in.holder);
            if (magazine) stepWeaponReload(*weapon, *magazine, tick, allowed && reload);
            if (!trigger || !allowed) continue;
            const bool reloading = magazine && magazine->finishesAt != 0;
            if (reloading || tick < weapon->nextFireTick) continue;
            ReactiveShotEvent event;
            event.firer = firer;
            if (weapon->ammo <= 0) { event.dry = true; session->events.push_back(event); continue; }
            const auto* params = world.tryGetConst<WeaponParametersComponent>(firer);
            commitAcceptedShot(weapon->ammo, weapon->nextFireTick, tick, params ? params->fireInterval : 1u, &session->shots);
            event.fired = true;
            event.shotId = session->nextShotId++;
            session->events.push_back(event);
            HitscanIntentComponent intent;
            intent.origin = in.origin; intent.delta = in.delta;
            intent.maximumFraction = fxClamp(in.maximumFraction, Real{}, 1_fx);
            intent.shotId = event.shotId; intent.requested = true;
            if (auto* existing = world.tryGet<HitscanIntentComponent>(firer)) *existing = intent;
            else world.add<HitscanIntentComponent>(firer, intent);
        }
    });
    sim.addSystem(SystemAccess::named(prefix + ".candidates")
        .read<ReactiveTargetComponent>().writeResource<ReactiveTargetCandidates>(), [](Simulation& current) {
        World& world = current.world();
        auto* cache = world.resource<ReactiveTargetCandidates>();
        if (!cache) return;
        cache->items.clear();
        world.eachExistingConst<ReactiveTargetComponent>([&](Entity e, const ReactiveTargetComponent& t) {
            if (world.alive(e) && reactiveTargetHittable(t)) cache->items.push_back({e, reactiveTargetBounds(t)});
        });
    });
    addHitscanResolutionSystem(sim, prefix + ".hitscan",
        [](Simulation& current, Entity, const HitscanIntentComponent&) -> const std::vector<ReactiveTargetCandidate>& {
            return current.world().resourceConst<ReactiveTargetCandidates>()->items;
        },
        [](Simulation&, Entity, const ReactiveTargetCandidate&) { return true; },
        [](Simulation&, const ReactiveTargetCandidate& c) { return c.box; },
        [](Simulation&, const ReactiveTargetCandidate& c) { return c.entity; },
        [](Simulation& current, const HitscanResolvedEvent& hit) {
            World& world = current.world();
            auto* target = world.tryGet<ReactiveTargetComponent>(hit.target);
            auto* session = world.resource<ReactiveRangeSession>();
            if (!target || !session) return;
            const Real localX = hit.point.x - target->base.x, localY = hit.point.y - target->base.y;
            const int32_t score = reactiveTargetScore(*target, localX, localY);
            const auto reaction = applyReactiveHit(*target, localX, localY, current.tick());
            ++session->hits;
            session->score += score; session->lastScore = score;
            if (reaction == ReactiveTargetReaction::KnockDown) ++session->knockdowns;
            for (auto& e : session->events)
                if (e.shotId == hit.shotId) {
                    e.hit = true; e.target = hit.target; e.point = hit.point;
                    e.localX = localX; e.localY = localY; e.score = score; e.reaction = reaction;
                }
        }, SystemAccess{}.readResource<ReactiveTargetCandidates>()
            .write<ReactiveTargetComponent>().writeResource<ReactiveRangeSession>());
    sim.addSystem(SystemAccess::named(prefix + ".targets").write<ReactiveTargetComponent>(), [](Simulation& current) {
        World& world = current.world();
        auto* targets = world.prepareExistingWrite<ReactiveTargetComponent>();
        if (!targets) return;
        const Real dt = Real::fromRatio(1, int64_t(std::max<uint32_t>(1, current.config().tickRate)));
        for (size_t i = 0; i < targets->size(); ++i)
            if (world.alive(targets->entityAt(i))) stepReactiveTarget(targets->dataAt(i), current.tick(), dt);
    });
}

Vec2 reactiveShotSpread(uint32_t shotId, uint64_t seed) {
    const uint64_t x = nemi_fdg_plate_stray(shotId, seed);
    const auto unit = [](uint32_t v) { return Real::fromRatio(int64_t(v % 131073u) - 65536, 65536); };
    return {unit(uint32_t(x)), unit(uint32_t(x >> 32))};
}

} // namespace nemi::lib::mechanics

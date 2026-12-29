// Gameplay actions shared by the Lua bindings (ScriptApi.cpp game.*) and project C++ modules (Native.h).
// One implementation per action: the Lua functions parse their arguments and call these, so a game
// ported from Lua to a native module keeps the same simulation results (docs/native-modules.md).
#include "GameCore.h"
#include "engine/game/fledge/MatchSession.h"
#include <algorithm>
#include <memory>
#include "Internal.h"

namespace nemi::game {
namespace detail { void changeUnitType(GameCore& m, Simulation& sim, Entity e, uint16_t type); }   // Effects.cpp

std::vector<Entity> GameCore::unitsOf(Simulation& sim, int owner, int type) const {
    World& w = sim.world();
    std::vector<Entity> out;
    w.each<Unit>([&](Entity e, Unit& u) {
        if (u.hp <= Real{} || (u.flags & kUnitOffMap)) return;
        if (type >= 0 && u.type != type) return;
        const Owner* o = w.tryGet<Owner>(e);
        if (!o || !w.has<Transform>(e)) return;
        if (owner >= 0 && o->player != owner) return;
        out.push_back(e);
    });
    std::sort(out.begin(), out.end(), [](Entity a, Entity b) { return a.index < b.index; });
    return out;
}

void GameCore::orderUnits(Simulation& sim, std::vector<Entity> us, uint16_t type, Vec3 point, Entity target) {
    MatchArgs args;
    args.add(int64_t(type)).add(point).add(target);
    for (const Entity e : us) args.add(e);
    callMatch(sim, MatchCall::OrderUnits, args);
}

void GameCore::declareVictory(Simulation& sim, uint8_t player) { state(sim).winnerTeam = teamOf(sim, player); }

void GameCore::setVar(Simulation& sim, const std::string& name, Real value) { triggerState(sim.world()).vars[name] = value; }

bool GameCore::addBuff(Simulation& sim, Entity e, Stat st, Real add, Real mul, Real dur) {
    World& w = sim.world();
    if (!w.alive(e)) return false;
    const uint32_t until = dur > Real{} ? sim.tick() + uint32_t((dur * int64_t(sim.tickRate())).toInt()) : UINT32_MAX;
    auto* b = w.tryGet<Buffs>(e);
    if (!b) return false;
    b->list.push_back({st, add, mul, until, kNoType});
    return true;
}

bool GameCore::transformUnit(Simulation& sim, Entity e, uint16_t type) {
    World& w = sim.world();
    if (type >= rules_->types.size() || !w.alive(e) || !w.has<Unit>(e)) return false;
    if (rules_->types[type].structure != rules_->types[w.get<Unit>(e).type].structure) return false;
    detail::changeUnitType(*this, sim, e, type);
    return true;
}

void GameCore::setUnitOwner(Simulation& sim, Entity e, uint8_t p) {
    World& w = sim.world();
    Owner& o = w.get<Owner>(e);
    const uint8_t old = o.player;
    if (old == p) return;
    const uint16_t ty = w.get<Unit>(e).type;
    if (old < sideEconomySlots(w) && !sideEconomy(w, old).typeCountAll.empty() && sideEconomy(w, old).typeCountAll[ty] > 0) sideEconomy(w, old).typeCountAll[ty]--;
    if (p < sideEconomySlots(w) && !sideEconomy(w, p).typeCountAll.empty()) sideEconomy(w, p).typeCountAll[ty]++;
    o.player = p;
    if (auto* pr = w.tryGet<Production>(e)) pr->queue.clear();   // the old owner's queue (paid by them)
    if (auto* ord = w.tryGet<Orders>(e)) ord->queue.clear();
    if (auto* c = w.tryGet<Combat>(e)) c->target = kNullEntity;
    stopMoving(sim, e);
    sim.emit({kEvCaptured, p, e, kNullEntity, old, w.get<Transform>(e).pos});
}

void GameCore::postMessage(Simulation& sim, uint8_t player, const std::string& text, Vec3 at, float seconds, const std::string& style) {
    auto message = std::make_shared<MatchMessage>();
    message->text = text;
    if (seconds >= 0.f) message->duration = seconds;   // presentation only (not hashed)
    if (!style.empty()) message->style = style;
    auto it = std::find(triggerState(sim.world()).messages.begin(), triggerState(sim.world()).messages.end(), text);
    const int64_t idx = it - triggerState(sim.world()).messages.begin();
    if (it == triggerState(sim.world()).messages.end()) triggerState(sim.world()).messages.push_back(text);
    SimEvent event{kEvMessage, player, kNullEntity, kNullEntity, idx, at};
    event.message = std::move(message);
    sim.emit(event);
}

} // namespace nemi::game

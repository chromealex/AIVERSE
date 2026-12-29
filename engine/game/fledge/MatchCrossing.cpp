// A match as whole numbers, for the game layer in Fledge (engine/fledge/game): what crosses the border when Fledge gets it and when C++ gets it
// back. Made from the C++ structs by the translator (docs/fledge/world.md); it goes when the last reader of these structs in C++ does.
#include "engine/game/fledge/MatchCrossing.h"
#include "engine/game/GameCore.h"   // GameData.h before AbilityData.h
#include "engine/bots/RaceBot.h"
#include "engine/core/ECS.h"
#include "engine/fledge/MapWays.h"
#include "engine/fledge/NavPath.h"
#include "engine/game/AIControllers.h"
#include "engine/game/AbilityData.h"
#include "engine/game/Arsenal.h"
#include "engine/game/CampaignFight.h"
#include "engine/game/Career.h"
#include "engine/game/Colliders.h"
#include "engine/game/Commerce.h"
#include "engine/game/Components.h"
#include "engine/game/ComputerPlayer.h"
#include "engine/game/ComputerPlayerTerrain.h"
#include "engine/game/DeformationCollision.h"
#include "engine/game/DirectControl.h"
#include "engine/game/Driving.h"
#include "engine/game/Encounters.h"
#include "engine/game/Environment.h"
#include "engine/game/FieldOps.h"
#include "engine/game/GameData.h"
#include "engine/game/GameState.h"
#include "engine/game/GridFieldData.h"
#include "engine/game/GridFields.h"
#include "engine/game/MapZone.h"
#include "engine/game/Mech.h"
#include "engine/game/MechData.h"
#include "engine/game/ModesData.h"
#include "engine/game/ObjectDeformation.h"
#include "engine/game/PlanetSeaVolume.h"
#include "engine/game/Progression.h"
#include "engine/game/ProgressionData.h"
#include "engine/game/Prompts.h"
#include "engine/game/Raid.h"
#include "engine/game/RaidData.h"
#include "engine/game/Routes.h"
#include "engine/game/RoutesData.h"
#include "engine/game/Script.h"
#include "engine/game/Sensors.h"
#include "engine/game/ServiceState.h"
#include "engine/game/Stats.h"
#include "engine/game/Traffic.h"
#include "engine/game/Triggers.h"
#include "engine/game/fledge/TrafficWays.h"
#include "engine/mechanics/AttackTiming.h"
#include "engine/mechanics/BattleDeck.h"
#include "engine/mechanics/BossEncounter.h"
#include "engine/mechanics/BossSchedule.h"
#include "engine/mechanics/EcsTransmute.h"
#include "engine/mechanics/EcsTransmuteBody.h"
#include "engine/mechanics/EncounterPacing.h"
#include "engine/mechanics/MatchObjectives.h"
#include "engine/mechanics/MobBehaviour.h"
#include "engine/mechanics/Perks.h"
#include "engine/mechanics/RaceCourse.h"
#include "engine/mechanics/RaceSession.h"
#include "engine/mechanics/Senses.h"
#include "engine/mechanics/Summons.h"
#include "engine/mechanics/Telegraphs.h"
#include "engine/mechanics/Traffic.h"
#include "engine/mechanics/VehicleControllers.h"
#include "engine/mechanics/VehicleSeats.h"
#include "engine/mechanics/VehicleSurfaces.h"
#include "engine/mechanics/WoundsDisease.h"
#include "engine/mechanics/XpPickups.h"
#include "engine/nav/CompositePlanner.h"
#include "engine/nav/MapGrid.h"
#include "engine/nav/NavMesh.h"
#include "engine/nav/PathRequestQueue.h"
#include "engine/net/HeroInput.h"
#include "engine/sim/CommonComponents.h"
#include "engine/sim/HostSystems.h"
#include "engine/sim/LocalInputHistory.h"
#include "engine/sim/ProjectileData.h"
#include "engine/sim/ProjectileProgram.h"
#include "engine/sim/Simulation.h"
#include "engine/spatial/CubeSphere.h"
#include "engine/spatial/Surface.h"
#include "engine/toolkit/Curves.h"
#include "engine/vehicles/VehicleRace.h"
#include "engine/vehicles/Vehicles.h"
#include "engine/world/heat/HeatEcs.h"
#include "engine/world/heat/HeatField.h"
#include "engine/world/nereid/NereidSphereWater.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <bitset>
#include <cstring>
#include <deque>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <ranges>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace transmute = nemi::lib::mechanics::transmute;
namespace units = nemi::units;
namespace nemi::game {
using Out = MatchWords;
using In = MatchReader;
namespace {
struct Step {
    Out& o;
    template <class F> Step(Out& o, F&& name) : o(o) { if (o.find >= 0) o.path.push_back(name()); }
    ~Step() { if (o.find >= 0) o.path.pop_back(); }
};
template <class K> auto keyOf(const K& k) { if constexpr (requires { k.packed(); }) return k.packed(); else return k; }
template <class T> T blank() { return T{}; }
template <> inline nemi::game::ComputerPlayerState blank<nemi::game::ComputerPlayerState>() { return {0, 0, nemi::game::AIConfig{}}; }
template <> inline nemi::game::DeformationContacts blank<nemi::game::DeformationContacts>() { return nemi::game::DeformationContacts(nemi::game::Rules{}); }
} // namespace
}
namespace nemi {
using namespace game;
struct MatchCrossing {
template <class T> requires std::is_arithmetic_v<T> || std::is_enum_v<T> static void give(Out& o, const T& v) {
    if constexpr (std::is_floating_point_v<T>) o.put(std::bit_cast<int64_t>(double(v))); else o.put(int64_t(v));
}
static void give(Out& o, const nemi::Fixed& v) { o.put(v.raw); }
static void give(Out& o, const nemi::FloatReal& v) { o.put(std::bit_cast<int64_t>(v.v)); }
static void give(Out& o, const nemi::Json& j) { o.put(int64_t(reinterpret_cast<intptr_t>(&j))); } // it stays where it is
static void give(Out& o, const nemi::Vec2& v) { give(o, v.x); give(o, v.y); }
static void give(Out& o, const nemi::Vec3& v) { give(o, v.x); give(o, v.y); give(o, v.z); }
static void give(Out& o, const nemi::Entity& e) { o.put(int64_t(e.packed())); }
static void give(Out& o, const nemi::Random& r) { o.put(int64_t(r.state())); o.put(int64_t(r.inc())); }
static void give(Out& o, std::string_view s) {
    o.put(int64_t(s.size()));
    for (size_t i = 0; i < s.size(); i += 8) { uint64_t v = 0; for (size_t k = 0; k < 8 && i + k < s.size(); ++k) v |= uint64_t(uint8_t(s[i + k])) << (8 * k); o.put(int64_t(v)); }
}
static void give(Out& o, const std::string& s) { give(o, std::string_view(s)); }
static void give(Out& o, const char* s) { give(o, std::string_view(s ? s : "")); }
template <class T> static void give(Out& o, const std::atomic<T>& v) { give(o, v.load()); }
template <class T, class A> static void give(Out& o, const std::vector<T, A>& l) { giveList(o, l, l.size()); }
template <class T> static void give(Out& o, const std::deque<T>& l) { giveList(o, l, l.size()); }
template <class T, size_t N> static void give(Out& o, const std::array<T, N>& l) { giveList(o, l, N); }
template <class T, size_t N> static void give(Out& o, const std::span<T, N>& l) { giveList(o, l, l.size()); }
template <class T, size_t N> static void give(Out& o, const T (&l)[N]) { giveList(o, l, N); }
template <class K, class V, class C, class A> static void give(Out& o, const std::map<K, V, C, A>& m) { giveMap(o, m); }
template <class K, class V, class C, class E, class A> static void give(Out& o, const std::unordered_map<K, V, C, E, A>& m) { giveMap(o, m); }
template <class K, class C, class A> static void give(Out& o, const std::set<K, C, A>& m) { giveSet(o, m); }
template <class K, class C, class E, class A> static void give(Out& o, const std::unordered_set<K, C, E, A>& m) { giveSet(o, m); }
template <class T> static void field(Out& o, const char* name, const T& v) { Step s(o, [&] { return std::string(".") + name; }); give(o, v); }
template <class L> static void giveList(Out& o, const L& l, size_t n) {
    o.put(int64_t(n));
    for (size_t i = 0; i < n; ++i) {
        Step s(o, [&] { return "[" + std::to_string(i) + "]"; });
        if constexpr (std::is_same_v<std::ranges::range_value_t<L>, bool>) give(o, bool(l[i]));
        else give(o, l[i]);
    }
}
template <class A, class B> static void give(Out& o, const std::pair<A, B>& p) { field(o, "first", p.first); field(o, "second", p.second); }
template <class A, class B, class C> static void give(Out& o, const std::tuple<A, B, C>& p) { give(o, std::get<0>(p)); give(o, std::get<1>(p)); give(o, std::get<2>(p)); }
template <class P> static void giveMaybe(Out& o, const P* p) { o.put(p != nullptr); if (p) give(o, *p); }
template <class T> static void give(Out& o, const std::optional<T>& p) { giveMaybe(o, p ? &*p : nullptr); }
template <class T, class D> static void give(Out& o, const std::unique_ptr<T, D>& p) { giveMaybe(o, p.get()); }
template <class T> static void give(Out& o, const std::shared_ptr<T>& p) { giveMaybe(o, p.get()); }
template <class T> static void give(Out& o, T* const& p) { giveMaybe(o, p); }
template <class M> static void giveMap(Out& o, const M& m) {
    std::vector<const typename M::value_type*> all;
    for (auto& x : m) all.push_back(&x);
    std::sort(all.begin(), all.end(), [](auto* a, auto* b) { return keyOf(a->first) < keyOf(b->first); });
    o.put(int64_t(all.size()));
    for (auto* x : all) { give(o, x->first); Step s(o, [] { return std::string("{}"); }); give(o, x->second); }
}
template <class M> static void giveSet(Out& o, const M& m) {
    std::vector<typename M::value_type> all(m.begin(), m.end());
    std::sort(all.begin(), all.end(), [](auto& a, auto& b) { return keyOf(a) < keyOf(b); });
    giveList(o, all, all.size());
}
static void living(Out& o, const nemi::World& w) { field(o, "gens", w.gens_); field(o, "alive", w.alive_); field(o, "free", w.free_); field(o, "later", w.pendingDestroy_); }
static void head(Out& o, nemi::Simulation& sim) {
    field(o, "tick", int64_t(sim.tick_));
    field(o, "tickRate", int64_t(sim.tickRate_));
    field(o, "restored", int64_t(sim.stateRestoreSerial_));
    field(o, "dt", sim.dt_);
    field(o, "rng", sim.rng_);
    field(o, "events", sim.events_);
    const auto* r = sim.world().resourceConst<nemi::SideRoster>();
    field(o, "sides", r ? r->bySlot : std::vector<nemi::Entity>());
}
template <class T> static const T* neutralOf(const nemi::World& w) {
    if constexpr (std::is_same_v<T, nemi::game::PlayerEconomy>) { const auto* n = w.resourceConst<nemi::NeutralSide>(); return n ? &n->economy : nullptr; }
    else { const auto* n = w.resourceConst<nemi::NeutralSideOf<T>>(); return n ? &n->value : nullptr; }
}
template <class T> static void pool(Out& o, const char* name, const nemi::World& w) {
    Step s(o, [&] { return std::string(name); });
    const uint32_t id = nemi::detail::componentTypeId<T>();
    const auto* p = id < w.pools_.size() && w.pools_[id] ? static_cast<const nemi::Pool<T>*>(w.pools_[id].get()) : nullptr;
    o.put(p ? int64_t(p->size()) : 0);
    for (size_t i = 0; p && i < p->size(); ++i) {
        Step s(o, [&] { return "[" + std::to_string(p->entityAt(i).index) + "]"; });
        give(o, p->entityAt(i));
        give(o, p->dataAt(i));
    }
    const T* n = neutralOf<T>(w);
    o.put(n != nullptr);
    if (n) { Step s(o, [] { return std::string("[neutral]"); }); give(o, *n); }
}
template <class T> static void single(Out& o, const char* name, const nemi::World& w) { Step s(o, [&] { return std::string(name); }); giveMaybe(o, w.resourceConst<T>()); }
static void none(Out& o, int n) { while (n-- > 0) o.put(0); }
static const nemi::game::GameCore& coreOf(nemi::Simulation& sim) { return sim.module().as<nemi::game::GameCore>(); }
#define CORE(name, x) static void core_##name(Out& o, nemi::Simulation& sim) { field(o, "core." #name, x); }
CORE(ai_kind, coreOf(sim).aiKind_)
CORE(avoidance_job_seq, coreOf(sim).avoidanceJobSeq_)
CORE(gameplay_run, coreOf(sim).gameplayRun_)
CORE(generic_separation, coreOf(sim).genericSeparation)
CORE(grid, coreOf(sim).grid_)
CORE(modes, coreOf(sim).modes_)
CORE(native_filtering, coreOf(sim).nativeFiltering_)
CORE(rules, coreOf(sim).rules_)
CORE(triggers, coreOf(sim).triggers_)
CORE(vision_ref, coreOf(sim).visionRef_)
template <class T> static void give(Out& o, const nemi::Pool<T>& p) { o.put(int64_t(p.size())); for (size_t i = 0; i < p.size(); ++i) { Step s(o, [&] { return "[" + std::to_string(i) + "]"; }); give(o, p.dataAt(i)); } }
template <size_t N> static void give(Out& o, const std::bitset<N>& b) { o.put(int64_t(N)); for (size_t i = 0; i < N; ++i) o.put(b[i]); }
template <class T> requires std::is_arithmetic_v<T> || std::is_enum_v<T> static void take(In& i, T& v) {
    if constexpr (std::is_floating_point_v<T>) v = T(std::bit_cast<double>(i.next())); else v = T(i.next());
}
static void take(In& i, nemi::Fixed& v) { v = nemi::Fixed::fromRaw(i.next()); }
static void take(In& i, nemi::FloatReal& v) { v.v = std::bit_cast<double>(i.next()); }
static void take(In& i, nemi::Json&) { i.next(); }
static void take(In& i, nemi::Vec2& v) { take(i, v.x); take(i, v.y); }
static void take(In& i, nemi::Vec3& v) { take(i, v.x); take(i, v.y); take(i, v.z); }
static void take(In& i, nemi::Entity& e) { e = nemi::Entity::fromPacked(uint64_t(i.next())); }
static void take(In& i, nemi::Random& r) { const uint64_t a = uint64_t(i.next()), b = uint64_t(i.next()); r.restore(a, b); }
static void take(In& i, std::string& s) {
    s.resize(size_t(i.next()));
    for (size_t at = 0; at < s.size(); at += 8) { const uint64_t v = uint64_t(i.next()); for (size_t k = 0; k < 8 && at + k < s.size(); ++k) s[at + k] = char(v >> (8 * k)); }
}
// A text that nobody owns is kept for good.
static std::string_view keptText(In& i) { static std::mutex m; static std::set<std::string> all; std::string s; take(i, s); std::lock_guard l(m); return *all.insert(std::move(s)).first; }
static void take(In& i, std::string_view& s) { const auto t = keptText(i); if (t != s) s = t; }
static void take(In& i, const char*& s) { const auto t = keptText(i); if (t != std::string_view(s ? s : "")) s = t.data(); }
template <class T> static void take(In& i, std::atomic<T>& v) { T x{}; take(i, x); v.store(x); }
template <class T, class A> static void take(In& i, std::vector<T, A>& l) {
    const size_t n = size_t(i.next());
    if constexpr (std::is_same_v<T, bool>) { l.resize(n); for (size_t k = 0; k < n; ++k) l[k] = i.next() != 0; }
    else { if constexpr (std::is_default_constructible_v<T>) l.resize(n); else { while (l.size() > n) l.pop_back(); } takeItems(i, l, n); }
}
template <class T> static void take(In& i, std::deque<T>& l) { const size_t n = size_t(i.next()); l.resize(n); takeItems(i, l, n); }
template <class T, size_t N> static void take(In& i, std::array<T, N>& l) { takeItems(i, l, size_t(i.next())); }
template <class T, size_t N> static void take(In& i, std::span<T, N>& l) { takeItems(i, l, size_t(i.next())); }
template <class T, size_t N> static void take(In& i, T (&l)[N]) { takeItems(i, l, size_t(i.next())); }
template <size_t N> static void take(In& i, std::bitset<N>& b) { i.next(); for (size_t k = 0; k < N; ++k) b[k] = i.next() != 0; }
template <class K, class V, class C, class A> static void take(In& i, std::map<K, V, C, A>& m) { takeMap(i, m); }
template <class K, class V, class C, class E, class A> static void take(In& i, std::unordered_map<K, V, C, E, A>& m) { takeMap(i, m); }
template <class K, class C, class A> static void take(In& i, std::set<K, C, A>& m) { takeSet(i, m); }
template <class K, class C, class E, class A> static void take(In& i, std::unordered_set<K, C, E, A>& m) { takeSet(i, m); }
template <class T> static void get(In& i, const T& v) { take(i, const_cast<T&>(v)); }
template <class L> static void takeItems(In& i, L& l, size_t n) { for (size_t k = 0; k < n; ++k) get(i, l[k]); }
template <class A, class B> static void take(In& i, std::pair<A, B>& p) { get(i, p.first); get(i, p.second); }
template <class A, class B, class C> static void take(In& i, std::tuple<A, B, C>& p) { get(i, std::get<0>(p)); get(i, std::get<1>(p)); get(i, std::get<2>(p)); }
template <class T> static void take(In& i, std::optional<T>& p) { if (!i.next()) { p.reset(); return; } if (!p) p.emplace(); get(i, *p); }
template <class T, class D> static void take(In& i, std::unique_ptr<T, D>& p) { if (!i.next()) { p.reset(); return; } if (!p) p = std::make_unique<std::remove_const_t<T>>(); get(i, *p); }
// Others may hold the same object (snapshots): it stays as it is, and only what is different gets an object of its own.
template <class T> static void take(In& i, std::shared_ptr<T>& p) {
    if (!i.next()) { p.reset(); return; }
    using U = std::remove_const_t<T>;
    if (p) {
        Out now; give(now, *p);
        if (std::memcmp(now.w.data(), i.w + i.at, now.w.size() * 8) == 0) { i.at += now.w.size(); return; }
    }
    if constexpr (std::is_copy_constructible_v<U>) { auto own = p ? std::make_shared<U>(*p) : std::make_shared<U>(); take(i, *own); p = std::move(own); }
    else { if (!p) p = std::make_shared<U>(); get(i, *p); }
}
template <class T> static void take(In& i, T*& p) { if (!i.next()) { p = nullptr; return; } if (!p) throw std::logic_error("an object of nobody came back from Fledge"); get(i, *p); }
template <class M> static void takeMap(In& i, M& m) {
    M had; std::swap(had, m);
    for (int64_t n = i.next(); n > 0; --n) {
        typename M::key_type k{}; take(i, k);
        auto old = had.extract(k);
        auto at = old ? m.insert(std::move(old)).position : m.try_emplace(k).first;
        get(i, at->second);
    }
}
template <class M> static void takeSet(In& i, M& m) { m.clear(); for (int64_t n = i.next(); n > 0; --n) { typename M::value_type k{}; take(i, k); m.insert(k); } }
static void takeLiving(In& i, nemi::World& w) {
    const auto gens = w.gens_; const auto alive = w.alive_;
    take(i, w.gens_); take(i, w.alive_); take(i, w.free_); take(i, w.pendingDestroy_);
    // Who is gone leaves the components that Fledge does not know too, in the order of World::destroy.
    std::vector<uint32_t> gone(w.free_.begin(), w.free_.end());
    for (size_t k = 0; k < alive.size(); ++k) if (w.alive_[k]) gone.push_back(uint32_t(k));
    for (const uint32_t k : gone) {
        if (k >= alive.size() || !alive[k] || w.gens_[k] == gens[k]) continue;
        for (size_t id = 0; id < w.pools_.size(); ++id) if (auto& p = w.pools_[id]; p && p->has(k)) {
            w.recordComponentChange(uint32_t(id), nemi::Entity{k, gens[k]});
            nemi::World::ownPool(p); p->remove(k);
        }
    }
}
static void takeHead(In& i, nemi::Simulation& sim) {
    sim.tick_ = uint32_t(i.next()); sim.tickRate_ = uint32_t(i.next()); sim.stateRestoreSerial_ = decltype(sim.stateRestoreSerial_)(i.next());
    get(i, sim.dt_); take(i, sim.rng_); take(i, sim.events_);
    std::vector<nemi::Entity> sides; take(i, sides);
    auto* r = sim.world().resource<nemi::SideRoster>();
    if (r) r->bySlot = sides; else if (!sides.empty()) sim.world().setResource<nemi::SideRoster>().bySlot = sides;
}
template <class T> static void takeRows(In& i, nemi::Pool<T>& p) {
    const size_t n = size_t(i.next());
    std::map<uint64_t, T> moved; // rows that change their place
    size_t k = 0;
    for (; k < n; ++k) {
        nemi::Entity e; take(i, e);
        if (moved.empty() && k < p.size() && p.entityAt(k) == e) { get(i, p.dataAt(k)); continue; }
        if (k < p.size()) while (p.size() > k) { const auto last = p.entityAt(p.size() - 1); moved.emplace(last.packed(), std::move(p.dataAt(p.size() - 1))); p.remove(last.index); }
        const auto at = moved.find(e.packed());
        T& x = at != moved.end() ? p.emplace(e, std::move(at->second)) : p.emplace(e, blank<T>());
        take(i, x);
    }
    while (p.size() > n) p.remove(p.entityAt(p.size() - 1).index);
}
// Without a note for the audit: taking away what is not there would count as a write that the system never declared.
template <class T> static bool hasResource(const nemi::World& w) {
    const uint32_t id = nemi::detail::componentTypeId<T>();
    return id < w.resources_.size() && w.resources_[id];
}
template <class T> static void takePool(In& i, nemi::World& w) {
    const bool there = nemi::detail::componentTypeId<T>() < w.pools_.size() && w.pools_[nemi::detail::componentTypeId<T>()];
    if (there || i.w[i.at] > 0) {
        auto& p = w.pool<T>();
        p.prepareParallelWrite();
        if (w.componentChangesTracked<T>()) for (size_t k = 0; k < p.size(); ++k) w.notifyComponentChange<T>(p.entityAt(k));
        takeRows(i, p);
        if (w.componentChangesTracked<T>()) for (size_t k = 0; k < p.size(); ++k) w.notifyComponentChange<T>(p.entityAt(k));
    } else i.next();
    const bool has = i.next() != 0;
    if constexpr (std::is_same_v<T, nemi::game::PlayerEconomy>) {
        if (!has) { if (hasResource<nemi::NeutralSide>(w)) w.eraseResource<nemi::NeutralSide>(); } else { auto* n = w.resource<nemi::NeutralSide>(); if (!n) n = &w.setResource<nemi::NeutralSide>(); take(i, n->economy); }
    } else {
        if (!has) { if (hasResource<nemi::NeutralSideOf<T>>(w)) w.eraseResource<nemi::NeutralSideOf<T>>(); } else { auto* n = w.resource<nemi::NeutralSideOf<T>>(); if (!n) n = &w.setResource<nemi::NeutralSideOf<T>>(nemi::NeutralSideOf<T>{blank<T>()}); take(i, n->value); }
    }
}
template <class T> static void takeSingle(In& i, nemi::World& w) {
    if (!i.next()) { w.eraseResource<T>(); return; }
    T* p = w.resource<T>();
    if (!p) p = &w.setResource<T>(blank<T>());
    take(i, *p);
}
// Rows of a list that is a pool in C++ (handlers of triggers): entity k of generation 1 is row k.
template <class T> static void take(In& i, nemi::Pool<T>& p) {
    const size_t n = size_t(i.next());
    while (p.size() > n) p.remove(p.entityAt(p.size() - 1).index);
    for (size_t k = 0; k < n; ++k) { if (k == p.size()) p.emplace(nemi::Entity{uint32_t(k), 1}); take(i, p.dataAt(k)); }
}
#define TAKE_CORE(name, x) static void takeCore_##name(In& i, nemi::Simulation& sim) { get(i, x); }
TAKE_CORE(ai_kind, coreOf(sim).aiKind_)
TAKE_CORE(avoidance_job_seq, coreOf(sim).avoidanceJobSeq_)
TAKE_CORE(gameplay_run, coreOf(sim).gameplayRun_)
TAKE_CORE(generic_separation, coreOf(sim).genericSeparation)
TAKE_CORE(grid, coreOf(sim).grid_)
TAKE_CORE(modes, coreOf(sim).modes_)
TAKE_CORE(native_filtering, coreOf(sim).nativeFiltering_)
TAKE_CORE(rules, coreOf(sim).rules_)
TAKE_CORE(triggers, coreOf(sim).triggers_)
TAKE_CORE(vision_ref, coreOf(sim).visionRef_)
static void give(Out& o, const nemi::game::AbilityState& x) {
    field(o, "readyAt", x.readyAt);
    field(o, "charges", x.charges);
    field(o, "chargeAt", x.chargeAt);
    field(o, "init", x.init);
    field(o, "busyUntil", x.busyUntil);
}
static void give(Out& o, const nemi::game::Advancer& x) {
    field(o, "unused", x.unused);
}
static void give(Out& o, const nemi::game::Altitude& x) {
    field(o, "target", x.target);
    field(o, "y", x.y);
}
static void give(Out& o, const nemi::game::Ammo& x) {
    field(o, "left", x.left);
    field(o, "init", x.init);
}
static void give(Out& o, const nemi::game::Area& x) {
    field(o, "caster", x.caster);
    field(o, "sourceType", x.sourceType);
    field(o, "effList", x.effList);
    field(o, "effIndex", x.effIndex);
    field(o, "fireAt", x.fireAt);
    field(o, "nextAt", x.nextAt);
    field(o, "endAt", x.endAt);
    field(o, "radius", x.radius);
    field(o, "triggers", x.triggers);
    field(o, "touched", x.touched);
    field(o, "dir", x.dir);
    field(o, "dest", x.dest);
    field(o, "lane", x.lane);
    field(o, "lanePos", x.lanePos);
    field(o, "laneReverse", x.laneReverse);
    field(o, "follow", x.follow);
    field(o, "scale", x.scale);
    field(o, "goal", x.goal);
    field(o, "arrived", x.arrived);
    field(o, "deaths", x.deaths);
    field(o, "spent", x.spent);
}
static void give(Out& o, const nemi::game::ArsenalCrate& x) {
    field(o, "kind", x.kind);
    field(o, "respawnAt", x.respawnAt);
}
static void give(Out& o, const nemi::game::AuthoredPose& x) {
    field(o, "hasY", x.hasY);
    field(o, "y", x.y);
    field(o, "rotX", x.rotX);
    field(o, "rotZ", x.rotZ);
    field(o, "scale", x.scale);
}
static void give(Out& o, const nemi::game::AutoTrainState& x) {
    field(o, "timer", x.timer);
}
static void give(Out& o, const nemi::game::Belt& x) {
    field(o, "dir", x.dir);
}
static void give(Out& o, const nemi::game::Boarded& x) {
    field(o, "carrier", x.carrier);
    field(o, "fires", x.fires);
}
static void give(Out& o, const nemi::game::BridgeLaid& x) {
    field(o, "laid", x.laid);
    field(o, "cells", x.cells);
}
static void give(Out& o, const nemi::game::Buffs& x) {
    field(o, "list", x.list);
    field(o, "stunUntil", x.stunUntil);
}
static void give(Out& o, const nemi::game::CampaignFight& x) {
    field(o, "senses", x.senses);
    field(o, "health", x.health);
    field(o, "lastHp", x.lastHp);
    field(o, "penaltyMilli", x.penaltyMilli);
    field(o, "crouching", x.crouching);
    field(o, "aimYaw", x.aimYaw);
    field(o, "previousPosition", x.previousPosition);
    field(o, "shotNoisePending", x.shotNoisePending);
}
static void give(Out& o, const nemi::game::Capture& x) {
    field(o, "progress", x.progress);
    field(o, "team", x.team);
}
static void give(Out& o, const nemi::game::Cargo& x) {
    field(o, "res", x.res);
    field(o, "amount", x.amount);
    field(o, "lastNode", x.lastNode);
    field(o, "lastPos", x.lastPos);
    field(o, "field", x.field);
}
static void give(Out& o, const nemi::game::Carrier& x) {
    field(o, "from", x.from);
    field(o, "to", x.to);
    field(o, "res", x.res);
    field(o, "amount", x.amount);
    field(o, "loaded", x.loaded);
}
static void give(Out& o, const nemi::game::CarryCar& x) {
    field(o, "patient", x.patient);
    field(o, "owned", x.owned);
    field(o, "phase", x.phase);
    field(o, "since", x.since);
    field(o, "carriedX", x.carriedX);
    field(o, "carriedZ", x.carriedZ);
    field(o, "facingX", x.facingX);
    field(o, "facingZ", x.facingZ);
    field(o, "entranceX", x.entranceX);
    field(o, "entranceZ", x.entranceZ);
    field(o, "destinationX", x.destinationX);
    field(o, "destinationZ", x.destinationZ);
    field(o, "wardFound", x.wardFound);
}
static void give(Out& o, const nemi::game::Channel& x) {
    field(o, "payload", x.payload);
    field(o, "target", x.target);
    field(o, "point", x.point);
    field(o, "startPos", x.startPos);
    field(o, "nextAt", x.nextAt);
    field(o, "endAt", x.endAt);
    field(o, "ability", x.ability);
    field(o, "interval", x.interval);
}
static void give(Out& o, const nemi::game::CharacterUnit& x) {
    field(o, "slot", x.slot);
}
static void give(Out& o, const nemi::game::ClaimState& x) {
    field(o, "acc", x.acc);
}
static void give(Out& o, const nemi::game::Combat& x) {
    field(o, "cooldown", x.cooldown);
    field(o, "target", x.target);
    field(o, "acquireTimer", x.acquireTimer);
    field(o, "autoTarget", x.autoTarget);
    field(o, "chargeTarget", x.chargeTarget);
    field(o, "chargeStart", x.chargeStart);
    field(o, "slotTarget", x.slotTarget);
    field(o, "slot", x.slot);
    field(o, "slotTick", x.slotTick);
    field(o, "slotPos", x.slotPos);
    field(o, "attackTiming", x.attackTiming);
}
static void give(Out& o, const nemi::game::ComputerPlayerState& x) {
    field(o, "rng", x.rng);
    field(o, "cfg", x.cfg);
    field(o, "next", x.next);
    field(o, "wave", x.wave);
    field(o, "lastBuildTick", x.lastBuildTick);
    field(o, "lastTechTick", x.lastTechTick);
    field(o, "saveForWorkers", x.saveForWorkers);
    field(o, "saveForSiege", x.saveForSiege);
    field(o, "lastDungeonTick", x.lastDungeonTick);
    field(o, "lastSkillTick", x.lastSkillTick);
    field(o, "savingFor", x.savingFor);
    field(o, "savingUntil", x.savingUntil);
    field(o, "lastSettlersTick", x.lastSettlersTick);
    field(o, "lastMechTick", x.lastMechTick);
    field(o, "turnActed", x.turnActed);
    field(o, "configured", x.configured);
    field(o, "retreatPct", x.retreatPct);
    field(o, "holdSec", x.holdSec);
    field(o, "crowdFree", x.crowdFree);
    field(o, "crowdCost", x.crowdCost);
    field(o, "rallyTick", x.rallyTick);
    field(o, "lastSiteTick", x.lastSiteTick);
    field(o, "allInTick", x.allInTick);
    field(o, "spotRetryTick", x.spotRetryTick);
    field(o, "expandTick", x.expandTick);
    field(o, "rebalanceTick", x.rebalanceTick);
    field(o, "raided", x.raided);
    field(o, "enemyDefenceless", x.enemyDefenceless);
    field(o, "hadStructure", x.hadStructure);
    field(o, "terr", x.terr);
    field(o, "savedPass", x.savedPass);
    field(o, "home", x.home);
    field(o, "enemyHome", x.enemyHome);
    field(o, "hasHome", x.hasHome);
    field(o, "hasEnemy", x.hasEnemy);
    field(o, "homeCell", x.homeCell);
    field(o, "enemyCell", x.enemyCell);
    field(o, "mainRoute", x.mainRoute);
    field(o, "altRoute", x.altRoute);
    field(o, "routeTick", x.routeTick);
    field(o, "routeEnemyCell", x.routeEnemyCell);
    field(o, "rally", x.rally);
    field(o, "hasRally", x.hasRally);
    field(o, "chokeCell", x.chokeCell);
    field(o, "watchCell", x.watchCell);
    field(o, "wave_units", x.wave_units);
    field(o, "scouts", x.scouts);
    field(o, "waypoints", x.waypoints);
    field(o, "wp", x.wp);
    field(o, "wpTick", x.wpTick);
    field(o, "waveTick", x.waveTick);
    field(o, "holdUntil", x.holdUntil);
    field(o, "waveMoveTick", x.waveMoveTick);
    field(o, "waveCentre", x.waveCentre);
    field(o, "waveStart", x.waveStart);
    field(o, "waveEnemyStructs", x.waveEnemyStructs);
    field(o, "waveTarget", x.waveTarget);
    field(o, "escalation", x.escalation);
    field(o, "failedWaves", x.failedWaves);
    field(o, "lastKillTick", x.lastKillTick);
    field(o, "lastEscalateTick", x.lastEscalateTick);
    field(o, "scoutTick", x.scoutTick);
    field(o, "enemyStructsSeen", x.enemyStructsSeen);
    field(o, "buildWatch", x.buildWatch);
    field(o, "badSpots", x.badSpots);
    field(o, "noSpot", x.noSpot);
    field(o, "invaders", x.invaders);
    field(o, "invadeBody", x.invadeBody);
    field(o, "invasions", x.invasions);
    field(o, "invadeTick", x.invadeTick);
    field(o, "enemyOffBody", x.enemyOffBody);
    field(o, "ctlKind", x.ctlKind);
}
static void give(Out& o, const nemi::game::Construction& x) {
    field(o, "progress", x.progress);
    field(o, "paid", x.paid);
    field(o, "builder", x.builder);
    field(o, "selfBuild", x.selfBuild);
}
static void give(Out& o, const nemi::game::Crafter& x) {
    field(o, "in", x.in);
    field(o, "out", x.out);
    field(o, "timer", x.timer);
    field(o, "outTimer", x.outTimer);
}
static void give(Out& o, const nemi::game::CrossingWait& x) {
    field(o, "reason", x.reason);
    field(o, "peeked", x.peeked);
    field(o, "clearUntil", x.clearUntil);
    field(o, "peekUntil", x.peekUntil);
}
static void give(Out& o, const nemi::game::CustodyCar& x) {
    field(o, "prisoner", x.prisoner);
    field(o, "owned", x.owned);
    field(o, "phase", x.phase);
    field(o, "since", x.since);
    field(o, "wasDisabled", x.wasDisabled);
    field(o, "wasPossessed", x.wasPossessed);
    field(o, "doorOpen", x.doorOpen);
    field(o, "doorX", x.doorX);
    field(o, "doorZ", x.doorZ);
    field(o, "entryX", x.entryX);
    field(o, "entryZ", x.entryZ);
    field(o, "crewHeld", x.crewHeld);
}
static void give(Out& o, const nemi::game::CustodyPlayer& x) {
    field(o, "phase", x.phase);
    field(o, "car", x.car);
    field(o, "deliveries", x.deliveries);
}
static void give(Out& o, const nemi::game::DamageTaken& x) {
    field(o, "mul", x.mul);
}
static void give(Out& o, const nemi::game::DefeatGuard& x) {
    field(o, "on", x.on);
}
static void give(Out& o, const nemi::game::DirectControlPilot& x) {
    field(o, "hero", x.hero);
    field(o, "heroType", x.heroType);
    field(o, "home", x.home);
    field(o, "respawnAt", x.respawnAt);
    field(o, "input", x.input);
    field(o, "inputTick", x.inputTick);
    field(o, "controlHeld", x.controlHeld);
    field(o, "vel", x.vel);
    field(o, "target", x.target);
    field(o, "retargetAt", x.retargetAt);
    field(o, "held", x.held);
    field(o, "heldAngle", x.heldAngle);
    field(o, "heldDir", x.heldDir);
    field(o, "casting", x.casting);
    field(o, "castAt", x.castAt);
    field(o, "castTarget", x.castTarget);
    field(o, "castPoint", x.castPoint);
    field(o, "escapeReadyAt", x.escapeReadyAt);
    field(o, "squad", x.squad);
}
static void give(Out& o, const nemi::game::Eater& x) {
    field(o, "kills", x.kills);
}
static void give(Out& o, const nemi::game::EncAdd& x) {
    field(o, "boss", x.boss);
    field(o, "phase", x.phase);
    field(o, "wave", x.wave);
}
static void give(Out& o, const nemi::game::EncBossState& x) {
    field(o, "brain", x.brain);
    field(o, "target", x.target);
    field(o, "participant", x.participant);
    field(o, "window", x.window);
    field(o, "engaged", x.engaged);
    field(o, "defeated", x.defeated);
    field(o, "damageMilli", x.damageMilli);
    field(o, "speedMilli", x.speedMilli);
    field(o, "goal", x.goal);
}
static void give(Out& o, const nemi::game::EncCast& x) {
    field(o, "t", x.t);
    field(o, "caster", x.caster);
    field(o, "owner", x.owner);
    field(o, "attack", x.attack);
    field(o, "damageMilli", x.damageMilli);
}
static void give(Out& o, const nemi::game::EncMobState& x) {
    field(o, "brain", x.brain);
    field(o, "priority", x.priority);
    field(o, "home", x.home);
    field(o, "goal", x.goal);
    field(o, "order", x.order);
    field(o, "readyAt", x.readyAt);
}
static void give(Out& o, const nemi::game::EnvBlizzard& x) {
    field(o, "blizzard", x.blizzard);
    field(o, "resist", x.resist);
}
static void give(Out& o, const nemi::game::Extractor& x) {
    field(o, "nodeType", x.nodeType);
    field(o, "remaining", x.remaining);
}
static void give(Out& o, const nemi::game::FieldAttackRun& x) {
    field(o, "target", x.target);
    field(o, "goal", x.goal);
    field(o, "dir", x.dir);
}
static void give(Out& o, const nemi::game::FieldSelfDestruct& x) {
    field(o, "at", x.at);
}
static void give(Out& o, const nemi::game::FieldStockpile& x) {
    field(o, "count", x.count);
    field(o, "progress", x.progress);
}
static void give(Out& o, const nemi::game::Footprint& x) {
    field(o, "x", x.x);
    field(o, "y", x.y);
    field(o, "w", x.w);
    field(o, "h", x.h);
}
static void give(Out& o, const nemi::game::Formation& x) {
    field(o, "group", x.group);
    field(o, "shape", x.shape);
    field(o, "offset", x.offset);
}
static void give(Out& o, const nemi::game::Garrison& x) {
    field(o, "count", x.count);
    field(o, "growth", x.growth);
    field(o, "damageAcc", x.damageAcc);
    field(o, "pendingOut", x.pendingOut);
    field(o, "lost", x.lost);
    field(o, "pendingGroup", x.pendingGroup);
    field(o, "pendingTarget", x.pendingTarget);
}
static void give(Out& o, const nemi::game::GarrisonGrowthMod& x) {
    field(o, "rate", x.rate);
    field(o, "cap", x.cap);
}
static void give(Out& o, const nemi::GridBody& x) {
    field(o, "team", x.team);
    field(o, "structure", x.structure);
    field(o, "radius", x.radius);
    field(o, "min", x.min);
    field(o, "max", x.max);
}
static void give(Out& o, const nemi::game::GroupTag& x) {
    field(o, "id", x.id);
    field(o, "from", x.from);
    field(o, "to", x.to);
}
static void give(Out& o, const nemi::game::GrowState& x) {
    field(o, "timer", x.timer);
}
static void give(Out& o, const nemi::game::Guard& x) {
    field(o, "home", x.home);
    field(o, "leash", x.leash);
    field(o, "returning", x.returning);
    field(o, "nextWander", x.nextWander);
}
static void give(Out& o, const nemi::heat::HeatVolume& x) {
    field(o, "field", x.field);
    field(o, "origin", x.origin);
    field(o, "climate", x.climate);
    field(o, "walls", x.walls);
    field(o, "stopped", x.stopped);
    field(o, "seen", x.seen);
    field(o, "melted", x.melted);
    field(o, "frozen", x.frozen);
    field(o, "boiled", x.boiled);
}
static void give(Out& o, const nemi::game::Hero& x) {
    field(o, "level", x.level);
    field(o, "xp", x.xp);
    field(o, "skill", x.skill);
    field(o, "points", x.points);
}
static void give(Out& o, const nemi::game::InCustody& x) {
    field(o, "car", x.car);
}
static void give(Out& o, const nemi::game::Inventory& x) {
    field(o, "have", x.have);
    field(o, "incoming", x.incoming);
    field(o, "reserved", x.reserved);
}
static void give(Out& o, const nemi::game::ItemBag& x) {
    field(o, "items", x.items);
    field(o, "charges", x.charges);
}
static void give(Out& o, const nemi::lib::mechanics::transmute::TransferAccess<transmute::Rule<transmute::BodyProperties, &transmute::BodyProperties::massKg, units::Unit::Kilogram>>& x) {
    field(o, "send", x.send);
    field(o, "receive", x.receive);
    field(o, "lastSent", x.lastSent);
    field(o, "allowCopy", x.allowCopy);
}
static void give(Out& o, const nemi::game::LaneWalker& x) {
    field(o, "lane", x.lane);
    field(o, "pos", x.pos);
    field(o, "reverse", x.reverse);
}
static void give(Out& o, const nemi::game::MapRegion& x) {
    field(o, "slot", x.slot);
    field(o, "owner", x.owner);
    field(o, "name", x.name);
    field(o, "adjacent", x.adjacent);
    field(o, "center", x.center);
}
static void give(Out& o, const nemi::game::MapWave& x) {
    field(o, "slot", x.slot);
    field(o, "definition", x.definition);
}
static void give(Out& o, const nemi::game::MapZone& x) {
    field(o, "slot", x.slot);
    field(o, "name", x.name);
    field(o, "bounds", x.bounds);
}
static void give(Out& o, const nemi::game::Merging& x) {
    field(o, "partner", x.partner);
}
static void give(Out& o, const nemi::game::Mobile& x) {
    field(o, "path", x.path);
    field(o, "pathPos", x.pathPos);
    field(o, "goal", x.goal);
    field(o, "moving", x.moving);
    field(o, "goalRadius", x.goalRadius);
    field(o, "stuck", x.stuck);
    field(o, "roadPath", x.roadPath);
    field(o, "vel", x.vel);
    field(o, "yieldHome", x.yieldHome);
    field(o, "yieldUntil", x.yieldUntil);
    field(o, "yielded", x.yielded);
    field(o, "flow", x.flow);
    field(o, "flowRadius", x.flowRadius);
    field(o, "flowStuck", x.flowStuck);
    field(o, "flowGoalCell", x.flowGoalCell);
    field(o, "flowArea", x.flowArea);
    field(o, "flowNear", x.flowNear);
    field(o, "flowArrived", x.flowArrived);
    field(o, "pathWait", x.pathWait);
    field(o, "pathWaitTick", x.pathWaitTick);
    field(o, "pathWaitNodes", x.pathWaitNodes);
    field(o, "pathWaitPriority", x.pathWaitPriority);
    field(o, "pathWaitSoft", x.pathWaitSoft);
    field(o, "pathWaitClear", x.pathWaitClear);
    field(o, "plan", x.plan);
    field(o, "planTick", x.planTick);
}
static void give(Out& o, const nemi::game::ModePointStats& x) {
    field(o, "produced", x.produced);
    field(o, "kills", x.kills);
}
static void give(Out& o, const nemi::game::Morale& x) {
    field(o, "value", x.value);
    field(o, "fatigue", x.fatigue);
    field(o, "run", x.run);
    field(o, "lastPos", x.lastPos);
    field(o, "chargeTick", x.chargeTick);
    field(o, "lastCharge", x.lastCharge);
    field(o, "lastFire", x.lastFire);
    field(o, "state", x.state);
    field(o, "init", x.init);
    field(o, "outOfSupply", x.outOfSupply);
}
static void give(Out& o, const nemi::game::Needs& x) {
    field(o, "hunger", x.hunger);
    field(o, "sleep", x.sleep);
    field(o, "happiness", x.happiness);
    field(o, "payTimer", x.payTimer);
    field(o, "unhappyTime", x.unhappyTime);
    field(o, "leaving", x.leaving);
}
static void give(Out& o, const nemi::game::ObjectDeformation& x) {
    field(o, "shape", x.shape);
}
static void give(Out& o, const nemi::game::Orders& x) {
    field(o, "queue", x.queue);
}
static void give(Out& o, const nemi::Owner& x) {
    field(o, "player", x.player);
}
static void give(Out& o, const nemi::game::PlanetSeaVolumeComponent& x) {
    field(o, "targetCm3", x.targetCm3);
    field(o, "unresolvedCm3", x.unresolvedCm3);
}
static void give(Out& o, const nemi::game::PlayerEconomy& x) {
    field(o, "stock", x.stock);
    field(o, "cap", x.cap);
    field(o, "income", x.income);
    field(o, "capProvided", x.capProvided);
    field(o, "capUsed", x.capUsed);
    field(o, "disabledTags", x.disabledTags);
    field(o, "productionMult", x.productionMult);
    field(o, "supplyUsed", x.supplyUsed);
    field(o, "supplyCap", x.supplyCap);
    field(o, "typeCount", x.typeCount);
    field(o, "typeCountAll", x.typeCountAll);
    field(o, "researched", x.researched);
    field(o, "researching", x.researching);
    field(o, "mods", x.mods);
    field(o, "gatherMult", x.gatherMult);
    field(o, "regions", x.regions);
    field(o, "faction", x.faction);
    field(o, "typeDisabled", x.typeDisabled);
    field(o, "statuses", x.statuses);
    field(o, "statusFlags", x.statusFlags);
    field(o, "gatherMultRes", x.gatherMultRes);
    field(o, "heroesMade", x.heroesMade);
    field(o, "deadHeroes", x.deadHeroes);
    field(o, "fieldCells", x.fieldCells);
    field(o, "point2", x.point2);
}
static void give(Out& o, const nemi::PlayerInfo& x) {
    field(o, "slot", x.slot);
    field(o, "name", x.name);
    field(o, "team", x.team);
    field(o, "alive", x.alive);
    field(o, "controller", x.controller);
}
static void give(Out& o, const nemi::game::PortalState& x) {
    field(o, "timer", x.timer);
}
static void give(Out& o, const nemi::game::Possessed& x) {
    field(o, "dir", x.dir);
    field(o, "target", x.target);
    field(o, "fire", x.fire);
    field(o, "lastTick", x.lastTick);
}
static void give(Out& o, const nemi::game::Production& x) {
    field(o, "queue", x.queue);
    field(o, "rally", x.rally);
    field(o, "hasRally", x.hasRally);
    field(o, "rallyTarget", x.rallyTarget);
    field(o, "ready", x.ready);
    field(o, "charges", x.charges);
    field(o, "chargeTimer", x.chargeTimer);
}
static void give(Out& o, const nemi::game::ProgUnit& x) {
    field(o, "player", x.player);
    field(o, "slot", x.slot);
    field(o, "bearer", x.bearer);
    field(o, "shots", x.shots);
}
static void give(Out& o, const nemi::game::Projectile& x) {
    field(o, "target", x.target);
    field(o, "source", x.source);
    field(o, "aim", x.aim);
    field(o, "speed", x.speed);
    field(o, "damage", x.damage);
    field(o, "splash", x.splash);
    field(o, "damageType", x.damageType);
    field(o, "owner", x.owner);
    field(o, "layers", x.layers);
    field(o, "effList", x.effList);
    field(o, "effIndex", x.effIndex);
    field(o, "onHit", x.onHit);
    field(o, "onHitChance", x.onHitChance);
    field(o, "sourceType", x.sourceType);
    field(o, "start", x.start);
    field(o, "travel", x.travel);
    field(o, "total", x.total);
    field(o, "scale", x.scale);
    field(o, "program", x.program);
    field(o, "weapon", x.weapon);
}
static void give(Out& o, const nemi::game::Pulled& x) {
    field(o, "target", x.target);
    field(o, "start", x.start);
    field(o, "dist", x.dist);
    field(o, "way", x.way);
    field(o, "vel", x.vel);
    field(o, "accel", x.accel);
    field(o, "minVel", x.minVel);
    field(o, "maxVel", x.maxVel);
    field(o, "done", x.done);
}
static void give(Out& o, const nemi::game::RaidPlayer& x) {
    field(o, "slot", x.slot);
    field(o, "team", x.team);
    field(o, "status", x.status);
    field(o, "endTick", x.endTick);
    field(o, "point", x.point);
    field(o, "killer", x.killer);
    field(o, "kills", x.kills);
    field(o, "hadRaider", x.hadRaider);
    field(o, "secured", x.secured);
    field(o, "lost", x.lost);
    field(o, "carriedRes", x.carriedRes);
    field(o, "securedRes", x.securedRes);
    field(o, "objProgress", x.objProgress);
    field(o, "objDone", x.objDone);
    field(o, "hpSum", x.hpSum);
    field(o, "hit", x.hit);
    field(o, "receipt", x.receipt);
}
static void give(Out& o, const nemi::game::RaidUse& x) {
    field(o, "user", x.user);
    field(o, "progress", x.progress);
    field(o, "done", x.done);
    field(o, "readyAt", x.readyAt);
}
static void give(Out& o, const nemi::game::RallyPath& x) {
    field(o, "points", x.points);
}
static void give(Out& o, const nemi::lib::mechanics::transmute::TransferAccess<transmute::Rule<transmute::BodyProperties, &transmute::BodyProperties::restitution, units::Unit::Ratio, true>>& x) {
    field(o, "send", x.send);
    field(o, "receive", x.receive);
    field(o, "lastSent", x.lastSent);
    field(o, "allowCopy", x.allowCopy);
}
static void give(Out& o, const nemi::game::ResourceStock& x) {
    field(o, "res", x.res);
    field(o, "amount", x.amount);
    field(o, "infinite", x.infinite);
}
static void give(Out& o, const nemi::game::Retreating& x) {
    field(o, "to", x.to);
    field(o, "point", x.point);
}
static void give(Out&, const nemi::game::ScriptCooldowns&) {
}
static void give(Out& o, const nemi::game::ScriptStats& x) {
    field(o, "list", x.list);
}
static void give(Out& o, const nemi::game::SendGate& x) {
    field(o, "refuseIncoming", x.refuseIncoming);
    field(o, "refuseOutgoing", x.refuseOutgoing);
}
static void give(Out& o, const nemi::game::ServiceCrew& x) {
    field(o, "car", x.car);
    field(o, "since", x.since);
}
static void give(Out& o, const nemi::game::ServiceHold& x) {
    field(o, "by", x.by);
}
static void give(Out& o, const nemi::game::ServicePassenger& x) {
    field(o, "claim", x.claim);
    field(o, "aboard", x.aboard);
    field(o, "seen", x.seen);
    field(o, "walkRequest", x.walkRequest);
    field(o, "walkResult", x.walkResult);
    field(o, "walkDone", x.walkDone);
    field(o, "walkX", x.walkX);
    field(o, "walkZ", x.walkZ);
}
static void give(Out& o, const nemi::game::Shield& x) {
    field(o, "value", x.value);
    field(o, "lastHit", x.lastHit);
}
static void give(Out& o, const nemi::game::SideAbilities& x) {
    field(o, "list", x.list);
}
static void give(Out& o, const nemi::game::SideAllyRequests& x) {
    field(o, "to", x.to);
}
static void give(Out& o, const nemi::game::SideAutoBuilt& x) {
    field(o, "count", x.count);
}
static void give(Out& o, const nemi::game::SideCareer& x) {
    field(o, "careers", x.careers);
}
static void give(Out& o, const nemi::game::SideDeck& x) {
    field(o, "abilities", x.abilities);
}
static void give(Out& o, const nemi::game::SideFogMemory& x) {
    field(o, "records", x.records);
}
static void give(Out& o, const nemi::game::SideFogSeen& x) {
    field(o, "cells", x.cells);
}
static void give(Out& o, const nemi::game::SideHand& x) {
    field(o, "units", x.units);
}
static void give(Out& o, const nemi::game::SideMatch& x) {
    field(o, "zone", x.zone);
    field(o, "ruleOn", x.ruleOn);
    field(o, "level", x.level);
    field(o, "decayTimer", x.decayTimer);
    field(o, "lastStock", x.lastStock);
    field(o, "lastGain", x.lastGain);
    field(o, "stats", x.stats);
    field(o, "abilityUses", x.abilityUses);
    field(o, "outcome", x.outcome);
}
static void give(Out& o, const nemi::game::SidePossessed& x) {
    field(o, "unit", x.unit);
}
static void give(Out& o, const nemi::game::SideProgression& x) {
    field(o, "magnet", x.magnet);
    field(o, "kills", x.kills);
}
static void give(Out& o, const nemi::game::SidePrompt& x) {
    field(o, "prompt", x.prompt);
}
static void give(Out& o, const nemi::game::SideRoomCells& x) {
    field(o, "perRoom", x.perRoom);
}
static void give(Out& o, const nemi::game::SideTerritory& x) {
    field(o, "cells", x.cells);
}
static void give(Out& o, const nemi::game::SideVisibleCells& x) {
    field(o, "cells", x.cells);
}
static void give(Out& o, const nemi::game::SideVision& x) {
    field(o, "cells", x.cells);
}
static void give(Out& o, const nemi::game::SpeedModifier& x) {
    field(o, "add", x.add);
    field(o, "mul", x.mul);
}
static void give(Out& o, const nemi::game::Squad& x) {
    field(o, "reinforceTimer", x.reinforceTimer);
    field(o, "reinforcing", x.reinforcing);
}
static void give(Out& o, const nemi::game::Stance& x) {
    field(o, "mode", x.mode);
    field(o, "home", x.home);
    field(o, "homeSet", x.homeSet);
}
static void give(Out& o, const nemi::game::StandIn& x) {
    field(o, "victim", x.victim);
    field(o, "original", x.original);
}
static void give(Out& o, const nemi::game::Statuses& x) {
    field(o, "list", x.list);
    field(o, "flags", x.flags);
}
static void give(Out& o, const nemi::game::Summon& x) {
    field(o, "expire", x.expire);
    field(o, "summonerType", x.summonerType);
    field(o, "summoner", x.summoner);
}
static void give(Out& o, const nemi::game::Suppression& x) {
    field(o, "value", x.value);
}
static void give(Out& o, const nemi::game::TeleportBack& x) {
    field(o, "home", x.home);
    field(o, "at", x.at);
    field(o, "caster", x.caster);
}
static void give(Out& o, const nemi::game::Trader& x) {
    field(o, "home", x.home);
    field(o, "dest", x.dest);
    field(o, "loaded", x.loaded);
}
static void give(Out& o, const nemi::game::TrafficCar& x) {
    field(o, "e", x.e);
    field(o, "kind", x.kind);
    field(o, "lastStop", x.lastStop);
    field(o, "dwellUntil", x.dwellUntil);
    field(o, "line", x.line);
    field(o, "lineLeg", x.lineLeg);
    field(o, "service", x.service);
    field(o, "task", x.task);
    field(o, "call", x.call);
    field(o, "taskUntil", x.taskUntil);
    field(o, "destPiece", x.destPiece);
    field(o, "homePiece", x.homePiece);
    field(o, "destAlong", x.destAlong);
    field(o, "homeAlong", x.homeAlong);
    field(o, "citizen", x.citizen);
    field(o, "crew", x.crew);
    field(o, "route", x.route);
    field(o, "wp", x.wp);
    field(o, "tailPiece", x.tailPiece);
    field(o, "tailDir", x.tailDir);
    field(o, "tailLane", x.tailLane);
    field(o, "cruise", x.cruise);
    field(o, "stopped", x.stopped);
    field(o, "blocker", x.blocker);
    field(o, "ignore", x.ignore);
    field(o, "reverseUntil", x.reverseUntil);
    field(o, "ignoreUntil", x.ignoreUntil);
    field(o, "lostSince", x.lostSince);
    field(o, "anchor", x.anchor);
    field(o, "anchorTick", x.anchorTick);
    field(o, "input", x.input);
}
static void give(Out& o, const nemi::game::TrafficPerson& x) {
    field(o, "e", x.e);
    field(o, "state", x.state);
    field(o, "path", x.path);
    field(o, "idx", x.idx);
    field(o, "legEnd", x.legEnd);
    field(o, "leg", x.leg);
    field(o, "legPt", x.legPt);
    field(o, "until", x.until);
    field(o, "moved", x.moved);
    field(o, "side", x.side);
    field(o, "hp", x.hp);
    field(o, "lastPos", x.lastPos);
    field(o, "panic", x.panic);
    field(o, "citizen", x.citizen);
    field(o, "goal", x.goal);
}
static void give(Out& o, const nemi::game::TrafficUsedCar& x) {
    field(o, "since", x.since);
}
static void give(Out& o, const nemi::game::Transfer& x) {
    field(o, "from", x.from);
    field(o, "to", x.to);
    field(o, "owner", x.owner);
    field(o, "toGrab", x.toGrab);
    field(o, "collected", x.collected);
    field(o, "acc", x.acc);
    field(o, "grabLeft", x.grabLeft);
    field(o, "grabVel", x.grabVel);
    field(o, "wait", x.wait);
    field(o, "fillLeft", x.fillLeft);
    field(o, "fillVel", x.fillVel);
}
static void give(Out& o, const nemi::Transform& x) {
    field(o, "pos", x.pos);
    field(o, "prevPos", x.prevPos);
    field(o, "yaw", x.yaw);
}
static void give(Out& o, const nemi::game::Transit& x) {
    field(o, "from", x.from);
    field(o, "to", x.to);
    field(o, "depart", x.depart);
    field(o, "arrive", x.arrive);
    field(o, "fromWorld", x.fromWorld);
    field(o, "toWorld", x.toWorld);
    field(o, "arrival", x.arrival);
}
static void give(Out& o, const nemi::game::Transport& x) {
    field(o, "cargo", x.cargo);
    field(o, "used", x.used);
    field(o, "unloadAt", x.unloadAt);
    field(o, "unloading", x.unloading);
    field(o, "unloadAtPoint", x.unloadAtPoint);
    field(o, "nextUnload", x.nextUnload);
}
static void give(Out& o, const nemi::game::TrapState& x) {
    field(o, "charges", x.charges);
    field(o, "readyAt", x.readyAt);
}
static void give(Out& o, const nemi::game::TurnBudget& x) {
    field(o, "move", x.move);
    field(o, "shots", x.shots);
    field(o, "lastPos", x.lastPos);
    field(o, "turn", x.turn);
}
static void give(Out& o, const nemi::game::Turret& x) {
    field(o, "dir", x.dir);
    field(o, "init", x.init);
}
static void give(Out& o, const nemi::game::Unit& x) {
    field(o, "type", x.type);
    field(o, "hp", x.hp);
    field(o, "flags", x.flags);
    field(o, "lastAttacker", x.lastAttacker);
    field(o, "facing", x.facing);
    field(o, "energy", x.energy);
    field(o, "lastHitBy", x.lastHitBy);
}
static void give(Out& o, const nemi::game::UpgradeModifier& x) {
    field(o, "cost", x.cost);
    field(o, "time", x.time);
    field(o, "replaceType", x.replaceType);
    field(o, "refuse", x.refuse);
}
static void give(Out& o, const nemi::game::VehicleDoor& x) {
    field(o, "open", x.open);
}
static void give(Out& o, const nemi::vehicles::VehicleDrive& x) {
    field(o, "type", x.type);
    field(o, "controller", x.controller);
    field(o, "driver", x.driver);
    field(o, "player", x.player);
    field(o, "doorUntil", x.doorUntil);
    field(o, "locked", x.locked);
    field(o, "deck", x.deck);
    field(o, "autopilot", x.autopilot);
    field(o, "pilot", x.pilot);
    field(o, "seats", x.seats);
    field(o, "requests", x.requests);
}
static void give(Out& o, const nemi::vehicles::VehicleOccupant& x) {
    field(o, "vehicle", x.vehicle);
    field(o, "type", x.type);
    field(o, "position", x.position);
    field(o, "yaw", x.yaw);
    field(o, "speed", x.speed);
    field(o, "deck", x.deck);
}
static void give(Out& o, const nemi::game::VehicleSignals& x) {
    field(o, "beacon", x.beacon);
    field(o, "siren", x.siren);
}
static void give(Out& o, const nemi::game::Veteran& x) {
    field(o, "level", x.level);
    field(o, "xp", x.xp);
    field(o, "lastHit", x.lastHit);
}
static void give(Out& o, const nemi::lib::nereid::WaterSphereComponent& x) {
    field(o, "kind", x.kind);
    field(o, "center", x.center);
    field(o, "surfaceRadius", x.surfaceRadius);
    field(o, "floorRadius", x.floorRadius);
    field(o, "axis", x.axis);
    field(o, "currentSpeed", x.currentSpeed);
    field(o, "priority", x.priority);
    field(o, "enabled", x.enabled);
}
static void give(Out& o, const nemi::lib::nereid::WaterSphereWavesComponent& x) {
    field(o, "amplitude", x.amplitude);
    field(o, "period", x.period);
    field(o, "cycles", x.cycles);
    field(o, "direction", x.direction);
}
static void give(Out& o, const nemi::game::Weathering& x) {
    field(o, "bare", x.bare);
}
static void give(Out& o, const nemi::game::Workshop& x) {
    field(o, "progress", x.progress);
    field(o, "running", x.running);
}
static void give(Out& o, const nemi::SimEvent& x) {
    field(o, "type", x.type);
    field(o, "player", x.player);
    field(o, "a", x.a);
    field(o, "b", x.b);
    field(o, "value", x.value);
    field(o, "pos", x.pos);
    field(o, "flags", x.flags);
    field(o, "resource", x.resource);
    field(o, "subjectType", x.subjectType);
    field(o, "subjectOwner", x.subjectOwner);
    field(o, "subjectKey", x.subjectKey);
    field(o, "message", x.message);
    field(o, "chain", x.chain);
    field(o, "presentation", x.presentation);
    field(o, "motion", x.motion);
}
static void give(Out& o, const nemi::lib::mechanics::SensesState& x) {
    field(o, "observers", x.observers);
    field(o, "markers", x.markers);
    field(o, "nextMarker", x.nextMarker);
    field(o, "alerts", x.alerts);
    field(o, "disguises", x.disguises);
    field(o, "hiding", x.hiding);
    field(o, "lastTick", x.lastTick);
    field(o, "initialized", x.initialized);
}
static void give(Out& o, const nemi::lib::mechanics::HealthState& x) {
    field(o, "bodies", x.bodies);
    field(o, "lastTick", x.lastTick);
    field(o, "initialized", x.initialized);
}
static void give(Out& o, const nemi::game::AIConfig& x) {
    field(o, "thinkTicks", x.thinkTicks);
    field(o, "workersPerBase", x.workersPerBase);
    field(o, "firstAttackArmy", x.firstAttackArmy);
    field(o, "armyGrowth", x.armyGrowth);
    field(o, "maxAttackArmy", x.maxAttackArmy);
    field(o, "aggression", x.aggression);
    field(o, "terrain", x.terrain);
    field(o, "climbWeight", x.climbWeight);
    field(o, "exposureWeight", x.exposureWeight);
    field(o, "towers", x.towers);
    field(o, "scouts", x.scouts);
    field(o, "escalateSeconds", x.escalateSeconds);
    field(o, "invasionSize", x.invasionSize);
}
static void give(Out& o, const nemi::direct_control::Input& x) {
    field(o, "moveAngle", x.moveAngle);
    field(o, "moveMag", x.moveMag);
    field(o, "aimAngle", x.aimAngle);
    field(o, "aim", x.aim);
    field(o, "fire", x.fire);
}
static void give(Out& o, const nemi::lib::mechanics::BossState& x) {
    field(o, "boss", x.boss);
    field(o, "phase", x.phase);
    field(o, "started", x.started);
    field(o, "phaseStarted", x.phaseStarted);
    field(o, "readyAt", x.readyAt);
    field(o, "lastTick", x.lastTick);
    field(o, "cursor", x.cursor);
    field(o, "attackReady", x.attackReady);
    field(o, "uses", x.uses);
    field(o, "addNext", x.addNext);
    field(o, "pendingAttack", x.pendingAttack);
    field(o, "pendingKey", x.pendingKey);
    field(o, "busy", x.busy);
    field(o, "enraged", x.enraged);
    field(o, "defeated", x.defeated);
    field(o, "initialized", x.initialized);
}
static void give(Out& o, const nemi::lib::mechanics::TelegraphInstance& x) {
    field(o, "id", x.id);
    field(o, "attack", x.attack);
    field(o, "source", x.source);
    field(o, "team", x.team);
    field(o, "target", x.target);
    field(o, "started", x.started);
    field(o, "lastTick", x.lastTick);
    field(o, "lastStrike", x.lastStrike);
    field(o, "pose", x.pose);
    field(o, "caster", x.caster);
    field(o, "live", x.live);
    field(o, "stepped", x.stepped);
    field(o, "released", x.released);
    field(o, "struck", x.struck);
    field(o, "hit", x.hit);
}
static void give(Out& o, const nemi::lib::mechanics::MobState& x) {
    field(o, "mode", x.mode);
    field(o, "target", x.target);
    field(o, "goal", x.goal);
    field(o, "legFrom", x.legFrom);
    field(o, "until", x.until);
    field(o, "lastTick", x.lastTick);
    field(o, "initialized", x.initialized);
}
static void give(Out& o, const nemi::heat::HeatField& x) {
    field(o, "config_", x.config_);
    field(o, "laws_", x.laws_);
    field(o, "matter_", x.matter_);
    field(o, "was_", x.was_);
    field(o, "energy_", x.energy_);
    field(o, "airT_", x.airT_);
    field(o, "airG_", x.airG_);
    field(o, "passes_", x.passes_);
    field(o, "used_", x.used_);
    field(o, "stillFlow_", x.stillFlow_);
    field(o, "tick_", x.tick_);
    field(o, "version_", x.version_);
}
static void give(Out& o, const nemi::game::WaveDef& x) {
    field(o, "tick", x.tick);
    field(o, "player", x.player);
    field(o, "spawn", x.spawn);
    field(o, "at", x.at);
    field(o, "spread", x.spread);
    field(o, "every", x.every);
    field(o, "growth", x.growth);
    field(o, "repeats", x.repeats);
    field(o, "done", x.done);
    field(o, "route", x.route);
}
static void give(Out& o, const nemi::game::TrigArea& x) {
    field(o, "x", x.x);
    field(o, "z", x.z);
    field(o, "w", x.w);
    field(o, "h", x.h);
}
static void give(Out& o, const nemi::projectile::State& x) {
    field(o, "origin", x.origin);
    field(o, "enabled", x.enabled);
    field(o, "direction", x.direction);
    field(o, "distanceLeft", x.distanceLeft);
    field(o, "lifetimeLeft", x.lifetimeLeft);
    field(o, "age", x.age);
    field(o, "radius", x.radius);
    field(o, "damageScale", x.damageScale);
    field(o, "cursor", x.cursor);
    field(o, "consumed", x.consumed);
    field(o, "splitBudget", x.splitBudget);
    field(o, "remaining", x.remaining);
    field(o, "hit", x.hit);
    field(o, "gravity", x.gravity);
    field(o, "verticalSpeed", x.verticalSpeed);
    field(o, "ballistic", x.ballistic);
}
static void give(Out& o, const nemi::game::ZoneState& x) {
    field(o, "start", x.start);
    field(o, "cur", x.cur);
    field(o, "rect", x.rect);
    field(o, "on", x.on);
}
static void give(Out& o, const nemi::game::Prompt& x) {
    field(o, "id", x.id);
    field(o, "title", x.title);
    field(o, "lines", x.lines);
    field(o, "options", x.options);
}
static void give(Out& o, const nemi::lib::mechanics::VehicleInput& x) {
    field(o, "throttle", x.throttle);
    field(o, "brake", x.brake);
    field(o, "steer", x.steer);
    field(o, "pitch", x.pitch);
    field(o, "roll", x.roll);
    field(o, "yaw", x.yaw);
    field(o, "handbrake", x.handbrake);
    field(o, "shiftUp", x.shiftUp);
    field(o, "shiftDown", x.shiftDown);
}
static void give(Out& o, const nemi::lib::mechanics::VehicleState& x) {
    field(o, "position", x.position);
    field(o, "velocity", x.velocity);
    field(o, "yaw", x.yaw);
    field(o, "yawRate", x.yawRate);
    field(o, "pitch", x.pitch);
    field(o, "roll", x.roll);
    field(o, "steer", x.steer);
    field(o, "rpm", x.rpm);
    field(o, "airspeed", x.airspeed);
    field(o, "sink", x.sink);
    field(o, "longAccel", x.longAccel);
    field(o, "trackLeft", x.trackLeft);
    field(o, "trackRight", x.trackRight);
    field(o, "gear", x.gear);
    field(o, "shiftUntil", x.shiftUntil);
    field(o, "slipMask", x.slipMask);
    field(o, "lastTick", x.lastTick);
    field(o, "grounded", x.grounded);
    field(o, "drifting", x.drifting);
    field(o, "stalled", x.stalled);
    field(o, "initialized", x.initialized);
}
static void give(Out& o, const nemi::lib::mechanics::VehicleSeatState& x) {
    field(o, "occupants", x.occupants);
    field(o, "team", x.team);
    field(o, "lastRequest", x.lastRequest);
    field(o, "lastTick", x.lastTick);
    field(o, "locked", x.locked);
    field(o, "initialized", x.initialized);
}
static void give(Out& o, const nemi::game::AIPlayersConfig& x) {
    field(o, "bySlot", x.bySlot);
}
static void give(Out& o, const nemi::game::ArsenalRules& x) {
    field(o, "enabled", x.enabled);
    field(o, "weapons", x.weapons);
    field(o, "pickups", x.pickups);
    field(o, "money", x.money);
    field(o, "loseOnDeath", x.loseOnDeath);
    field(o, "hitsNeutral", x.hitsNeutral);
    field(o, "payNeutral", x.payNeutral);
    field(o, "deathFine", x.deathFine);
    field(o, "pickupReach", x.pickupReach);
    field(o, "aimWindup", x.aimWindup);
    field(o, "preciseCadence", x.preciseCadence);
}
static void give(Out& o, const nemi::game::ArsenalStore& x) {
    field(o, "hands", x.hands);
}
static void give(Out& o, const nemi::game::CareerRules& x) {
    field(o, "enabled", x.enabled);
    field(o, "careers", x.careers);
}
static void give(Out& o, const nemi::game::CommerceRules& x) {
    field(o, "enabled", x.enabled);
    field(o, "currency", x.currency);
    field(o, "dayTicks", x.dayTicks);
    field(o, "weekDays", x.weekDays);
    field(o, "dayMinutes", x.dayMinutes);
    field(o, "range", x.range);
    field(o, "sellShare", x.sellShare);
    field(o, "rateWeek", x.rateWeek);
    field(o, "unsecured", x.unsecured);
    field(o, "collateralShare", x.collateralShare);
    field(o, "termWeeks", x.termWeeks);
    field(o, "graceWeeks", x.graceWeeks);
    field(o, "managerWageWeek", x.managerWageWeek);
    field(o, "unmanagedShare", x.unmanagedShare);
    field(o, "externalAccounts", x.externalAccounts);
    field(o, "absentDays", x.absentDays);
    field(o, "storage", x.storage);
    field(o, "businesses", x.businesses);
    field(o, "offers", x.offers);
}
static void give(Out& o, const nemi::game::CommerceStore& x) {
    field(o, "premises", x.premises);
    field(o, "accounts", x.accounts);
    field(o, "slotRec", x.slotRec);
}
static void give(Out& o, const nemi::game::DeformationContacts& x) {
    field(o, "types", x.types);
    field(o, "maxReach", x.maxReach);
}
static void give(Out& o, const nemi::game::DirectControlConfig& x) {
    field(o, "rules", x.rules);
}
static void give(Out& o, const nemi::game::DirectControlStore& x) {
    field(o, "active", x.active);
}
static void give(Out& o, const nemi::game::DrivingConfig& x) {
    field(o, "data", x.data);
}
static void give(Out& o, const nemi::game::DrivingDecks& x) {
    field(o, "decks", x.decks);
}
static void give(Out& o, const nemi::game::DungeonRooms& x) {
    field(o, "roomZones", x.roomZones);
}
static void give(Out& o, const nemi::game::EncPreferred& x) {
    field(o, "list", x.list);
}
static void give(Out& o, const nemi::game::EncounterCasts& x) {
    field(o, "order", x.order);
}
static void give(Out& o, const nemi::game::EncounterConfig& x) {
    field(o, "rules", x.rules);
    field(o, "monsters", x.monsters);
    field(o, "statusKinds", x.statusKinds);
}
static void give(Out& o, const nemi::game::EncounterStore& x) {
    field(o, "nextCast", x.nextCast);
    field(o, "schedule", x.schedule);
}
static void give(Out& o, const nemi::game::EnvState& x) {
    field(o, "puddlesState", x.puddlesState);
    field(o, "snowState", x.snowState);
    field(o, "blizzardState", x.blizzardState);
    field(o, "lightningState", x.lightningState);
    field(o, "puddles", x.puddles);
    field(o, "rainTimer", x.rainTimer);
    field(o, "snowTimer", x.snowTimer);
    field(o, "snowFill", x.snowFill);
    field(o, "blizzardTimer", x.blizzardTimer);
    field(o, "lightningTimer", x.lightningTimer);
    field(o, "lightningKill", x.lightningKill);
    field(o, "lightningPos", x.lightningPos);
    field(o, "windForce", x.windForce);
    field(o, "windBlow", x.windBlow);
    field(o, "windIdle", x.windIdle);
    field(o, "windDir", x.windDir);
    field(o, "windVisual", x.windVisual);
    field(o, "autos", x.autos);
    field(o, "weatherKilled", x.weatherKilled);
}
static void give(Out& o, const nemi::game::EnvironmentConfig& x) {
    field(o, "def", x.def);
}
static void give(Out& o, const nemi::game::FieldOpsRules& x) {
    field(o, "enabled", x.enabled);
    field(o, "anyStock", x.anyStock);
    field(o, "anyIntercept", x.anyIntercept);
    field(o, "anyRun", x.anyRun);
    field(o, "anyPad", x.anyPad);
    field(o, "anyPatrol", x.anyPatrol);
    field(o, "anyAssist", x.anyAssist);
    field(o, "selfDestructOn", x.selfDestructOn);
    field(o, "reclaimUnits", x.reclaimUnits);
    field(o, "repairUnits", x.repairUnits);
    field(o, "selfDestructTime", x.selfDestructTime);
    field(o, "repairCost", x.repairCost);
    field(o, "reclaimRefund", x.reclaimRefund);
    field(o, "ambient", x.ambient);
    field(o, "types", x.types);
}
static void give(Out& o, const nemi::game::FieldOpsStore& x) {
    field(o, "wind", x.wind);
    field(o, "nextWind", x.nextWind);
}
static void give(Out& o, const nemi::game::GridFieldStore& x) {
    field(o, "fields", x.fields);
    field(o, "crossings", x.crossings);
    field(o, "crossTick", x.crossTick);
}
static void give(Out& o, const nemi::game::GridFieldsConfig& x) {
    field(o, "data", x.data);
    field(o, "scratch", x.scratch);
}
static void give(Out& o, const nemi::GridHits& x) {
    field(o, "queue", x.queue);
}
static void give(Out& o, const nemi::game::LaneNetwork& x) {
    field(o, "lanes", x.lanes);
    field(o, "lanesDirty", x.lanesDirty);
    field(o, "laneSignature", x.laneSignature);
    field(o, "laneRoundRobin", x.laneRoundRobin);
}
static void give(Out&, const nemi::LocalInputHistory&) {
}
static void give(Out& o, const nemi::game::MapZoneIndex& x) {
    field(o, "bySlot", x.bySlot);
}
static void give(Out& o, const nemi::game::MatchOutcome& x) {
    field(o, "result", x.result);
    field(o, "tick", x.tick);
    field(o, "blob", x.blob);
}
static void give(Out& o, const nemi::game::ModesConfig& x) {
    field(o, "rules", x.rules);
}
static void give(Out& o, const nemi::game::PlanetSurfaceState& x) {
    field(o, "surface", x.surface);
    field(o, "authoredSurface", x.authoredSurface);
    field(o, "revision", x.revision);
}
static void give(Out& o, const nemi::PlayerRoster& x) {
    field(o, "bySlot", x.bySlot);
}
static void give(Out& o, const nemi::game::ProgressionConfig& x) {
    field(o, "rules", x.rules);
    field(o, "pickup", x.pickup);
    field(o, "summon", x.summon);
    field(o, "points", x.points);
    field(o, "allyLifetime", x.allyLifetime);
}
static void give(Out& o, const nemi::game::ProgressionStore& x) {
    field(o, "perks", x.perks);
    field(o, "pickups", x.pickups);
    field(o, "summons", x.summons);
    field(o, "orbQueue", x.orbQueue);
}
static void give(Out& o, const nemi::game::PromptStore& x) {
    field(o, "picks", x.picks);
}
static void give(Out& o, const nemi::vehicles::RaceState& x) {
    field(o, "started", x.started);
    field(o, "racers", x.racers);
    field(o, "grid", x.grid);
    field(o, "session", x.session);
    field(o, "winnerTeam", x.winnerTeam);
}
static void give(Out& o, const nemi::game::RaidRules& x) {
    field(o, "enabled", x.enabled);
    field(o, "pvp", x.pvp);
    field(o, "duration", x.duration);
    field(o, "startDelay", x.startDelay);
    field(o, "raiderTypes", x.raiderTypes);
    field(o, "raiderTags", x.raiderTags);
    field(o, "loss", x.loss);
    field(o, "pickupRadius", x.pickupRadius);
    field(o, "removeAll", x.removeAll);
    field(o, "endOnFirstExtract", x.endOnFirstExtract);
    field(o, "itemValue", x.itemValue);
    field(o, "itemAsset", x.itemAsset);
    field(o, "loot", x.loot);
    field(o, "interact", x.interact);
    field(o, "anyInteract", x.anyInteract);
    field(o, "pointDefaults", x.pointDefaults);
    field(o, "points", x.points);
    field(o, "objectives", x.objectives);
}
static void give(Out& o, const nemi::game::RaidStore& x) {
    field(o, "phase", x.phase);
    field(o, "phaseTick", x.phaseTick);
    field(o, "endTick", x.endTick);
    field(o, "winnerTeam", x.winnerTeam);
    field(o, "points", x.points);
    field(o, "channels", x.channels);
    field(o, "matchId", x.matchId);
}
static void give(Out& o, const nemi::game::ResurfaceQueue& x) {
    field(o, "resurface", x.resurface);
}
static void give(Out& o, const nemi::game::RoutesConfig& x) {
    field(o, "data", x.data);
}
static void give(Out&, const nemi::game::ScriptStore&) {
}
static void give(Out& o, const nemi::game::SensorContacts& x) {
    field(o, "radars", x.radars);
    field(o, "sonars", x.sonars);
    field(o, "jammers", x.jammers);
}
static void give(Out& o, const nemi::game::SensorRules& x) {
    field(o, "enabled", x.enabled);
    field(o, "targeting", x.targeting);
    field(o, "types", x.types);
}
static void give(Out& o, const nemi::game::ServiceLedger& x) {
    field(o, "custodyDelivered", x.custodyDelivered);
    field(o, "carryDelivered", x.carryDelivered);
    field(o, "dispatchReused", x.dispatchReused);
    field(o, "carried", x.carried);
}
static void give(Out& o, const nemi::game::SettlerRoads& x) {
    field(o, "roads", x.roads);
    field(o, "roadComp", x.roadComp);
    field(o, "roadsDirty", x.roadsDirty);
}
static void give(Out& o, const nemi::SharedMatch& x) {
    field(o, "gridVehicles", x.gridVehicles);
    field(o, "damageTypes", x.damageTypes);
}
static void give(Out& o, const nemi::game::GameState& x) {
    field(o, "mech", x.mech);
    field(o, "mechActive", x.mechActive);
    field(o, "grid", x.grid);
    field(o, "hash", x.hash);
    field(o, "colliders", x.colliders);
    field(o, "roadsOnly", x.roadsOnly);
    field(o, "fogMode", x.fogMode);
    field(o, "visionBase", x.visionBase);
    field(o, "visionOcc", x.visionOcc);
    field(o, "regions", x.regions);
    field(o, "victory", x.victory);
    field(o, "tickets", x.tickets);
    field(o, "wavePlayers", x.wavePlayers);
    field(o, "waves", x.waves);
    field(o, "fieldsDirty", x.fieldsDirty);
    field(o, "nextWaveTick", x.nextWaveTick);
    field(o, "score", x.score);
    field(o, "winnerTeam", x.winnerTeam);
    field(o, "territoryTotal", x.territoryTotal);
    field(o, "territoryDirty", x.territoryDirty);
    field(o, "roomsDirty", x.roomsDirty);
    field(o, "nextGroupId", x.nextGroupId);
    field(o, "pathSeq", x.pathSeq);
    field(o, "routes", x.routes);
    field(o, "modes", x.modes);
}
static void give(Out& o, const nemi::game::TrafficConfig& x) {
    field(o, "data", x.data);
    field(o, "scratch", x.scratch);
}
static void give(Out& o, const nemi::game::TrafficStore& x) {
    field(o, "gone", x.gone);
    field(o, "lights", x.lights);
    field(o, "citizens", x.citizens);
    field(o, "gang", x.gang);
    field(o, "exempt", x.exempt);
    field(o, "nextGang", x.nextGang);
    field(o, "gangLoot", x.gangLoot);
    field(o, "gangRobberies", x.gangRobberies);
    field(o, "gangCaught", x.gangCaught);
    field(o, "citizenCursor", x.citizenCursor);
    field(o, "busDrivers", x.busDrivers);
    field(o, "buses", x.buses);
    field(o, "incidents", x.incidents);
    field(o, "nextIncident", x.nextIncident);
    field(o, "happened", x.happened);
    field(o, "blows", x.blows);
    field(o, "patients", x.patients);
    field(o, "towed", x.towed);
    field(o, "lit", x.lit);
    field(o, "placed", x.placed);
    field(o, "nextAdopt", x.nextAdopt);
    field(o, "nextEmergency", x.nextEmergency);
}
static void give(Out& o, const nemi::game::TriggerState& x) {
    field(o, "handlers", x.handlers);
    field(o, "vars", x.vars);
    field(o, "messages", x.messages);
    field(o, "started", x.started);
}
static void give(Out& o, const nemi::game::TriggersConfig& x) {
    field(o, "set", x.set);
}
static void give(Out&, const nemi::game::VisionScratch&) {
}
static void give(Out& o, const nemi::lib::mechanics::WavePacingState& x) {
    field(o, "maxRestTicks", x.maxRestTicks);
    field(o, "rests", x.rests);
}
static void give(Out& o, const nemi::game::AIControllerKind& x) {
    field(o, "name", x.name);
    field(o, "pointStats", x.pointStats);
}
static void give(Out& o, const nemi::game::ModesRules& x) {
    field(o, "any", x.any);
    field(o, "stats", x.stats);
    field(o, "garrisonPoints", x.garrisonPoints);
    field(o, "domination", x.domination);
    field(o, "domHold", x.domHold);
    field(o, "domRule", x.domRule);
    field(o, "domType", x.domType);
    field(o, "domGarrison", x.domGarrison);
    field(o, "koh", x.koh);
    field(o, "kohScore", x.kohScore);
    field(o, "kohTeamScore", x.kohTeamScore);
    field(o, "kohRate", x.kohRate);
    field(o, "kohAlarm", x.kohAlarm);
    field(o, "kohType", x.kohType);
    field(o, "kohGarrison", x.kohGarrison);
    field(o, "timeLimit", x.timeLimit);
    field(o, "timeSeconds", x.timeSeconds);
    field(o, "timeWin", x.timeWin);
    field(o, "timeCoef", x.timeCoef);
    field(o, "timeSpeed", x.timeSpeed);
    field(o, "suddenDeath", x.suddenDeath);
    field(o, "sdAt", x.sdAt);
    field(o, "sdPreview", x.sdPreview);
    field(o, "sdPreviewSpeed", x.sdPreviewSpeed);
    field(o, "sdEnd", x.sdEnd);
    field(o, "sdCounter", x.sdCounter);
    field(o, "sdStatus", x.sdStatus);
    field(o, "sdRuleSets", x.sdRuleSets);
    field(o, "zones", x.zones);
    field(o, "zoneStart", x.zoneStart);
    field(o, "zoneSteps", x.zoneSteps);
    field(o, "zoneNeutralType", x.zoneNeutralType);
    field(o, "zoneSdDelay", x.zoneSdDelay);
    field(o, "conquestTeam", x.conquestTeam);
    field(o, "timedRules", x.timedRules);
    field(o, "levels", x.levels);
}
static void give(Out& o, const nemi::game::Rules& x) {
    field(o, "acquisitionOrder", x.acquisitionOrder);
    field(o, "modifierGroups", x.modifierGroups);
    field(o, "hasMinUnitSpeed", x.hasMinUnitSpeed);
    field(o, "hasMaxUnitSpeed", x.hasMaxUnitSpeed);
    field(o, "minUnitSpeed", x.minUnitSpeed);
    field(o, "maxUnitSpeed", x.maxUnitSpeed);
    field(o, "scriptedAI", x.scriptedAI);
    field(o, "aiController", x.aiController);
    field(o, "mech", x.mech);
    field(o, "overkill", x.overkill);
    field(o, "resources", x.resources);
    field(o, "tagNames", x.tagNames);
    field(o, "armorTypes", x.armorTypes);
    field(o, "damageTypes", x.damageTypes);
    field(o, "damageTable", x.damageTable);
    field(o, "types", x.types);
    field(o, "techs", x.techs);
    field(o, "factions", x.factions);
    field(o, "upkeep", x.upkeep);
    field(o, "supplyCap", x.supplyCap);
    field(o, "maxQueue", x.maxQueue);
    field(o, "costModel", x.costModel);
    field(o, "sellRefund", x.sellRefund);
    field(o, "buildRadius", x.buildRadius);
    field(o, "levelHeight", x.levelHeight);
    field(o, "waveClock", x.waveClock);
    field(o, "autoBuildPool", x.autoBuildPool);
    field(o, "autoBuildCost", x.autoBuildCost);
    field(o, "autoBuildGrowth", x.autoBuildGrowth);
    field(o, "victory", x.victory);
    field(o, "heights", x.heights);
    field(o, "ai", x.ai);
    field(o, "fog", x.fog);
    field(o, "terrain", x.terrain);
    field(o, "regions", x.regions);
    field(o, "diggables", x.diggables);
    field(o, "rooms", x.rooms);
    field(o, "territory", x.territory);
    field(o, "hand", x.hand);
    field(o, "possession", x.possession);
    field(o, "playerAbilities", x.playerAbilities);
    field(o, "payloads", x.payloads);
    field(o, "statuses", x.statuses);
    field(o, "statusTagNames", x.statusTagNames);
    field(o, "stTemp", x.stTemp);
    field(o, "stLink", x.stLink);
    field(o, "stRedirect", x.stRedirect);
    field(o, "stFake", x.stFake);
    field(o, "anyCollect", x.anyCollect);
    field(o, "anyHitCap", x.anyHitCap);
    field(o, "anyDeathGain", x.anyDeathGain);
    field(o, "userStatuses", x.userStatuses);
    field(o, "loadoutSlots", x.loadoutSlots);
    field(o, "buildingStorage", x.buildingStorage);
    field(o, "roadNetwork", x.roadNetwork);
    field(o, "lanes", x.lanes);
    field(o, "routes", x.routes);
    field(o, "movement", x.movement);
    field(o, "settlers", x.settlers);
    field(o, "advancedEffects", x.advancedEffects);
    field(o, "dungeon", x.dungeon);
    field(o, "armor", x.armor);
    field(o, "heroes", x.heroes);
    field(o, "originals", x.originals);
    field(o, "playerModTypes", x.playerModTypes);
    field(o, "perUnitResources", x.perUnitResources);
    field(o, "foundation", x.foundation);
    field(o, "traps", x.traps);
    field(o, "fidelity", x.fidelity);
    field(o, "stTrapHidden", x.stTrapHidden);
    field(o, "stTrapSeen", x.stTrapSeen);
    field(o, "gridFields", x.gridFields);
    field(o, "raid", x.raid);
    field(o, "progression", x.progression);
    field(o, "perkHits", x.perkHits);
    field(o, "modes", x.modes);
}
static void give(Out& o, const nemi::game::TriggerSet& x) {
    field(o, "defs", x.defs);
    field(o, "areaNames", x.areaNames);
    field(o, "areas", x.areas);
}
static void give(Out& o, const nemi::game::Buff& x) {
    field(o, "stat", x.stat);
    field(o, "add", x.add);
    field(o, "mul", x.mul);
    field(o, "until", x.until);
    field(o, "sourceType", x.sourceType);
    field(o, "stackingGroup", x.stackingGroup);
}
static void give(Out& o, const nemi::lib::mechanics::AttackTimingState& x) {
    field(o, "phase", x.phase);
    field(o, "target", x.target);
    field(o, "remaining", x.remaining);
}
static void give(Out& o, const nemi::game::AITerrain& x) {
    field(o, "cells", x.cells);
    field(o, "w", x.w);
    field(o, "sphere", x.sphere);
    field(o, "relief", x.relief);
    field(o, "elev", x.elev);
    field(o, "pass", x.pass);
    field(o, "clear", x.clear);
    field(o, "over", x.over);
    field(o, "crest", x.crest);
}
static void give(Out& o, const nemi::game::ComputerPlayerState::StuckBuild& x) {
    field(o, "entity", x.entity);
    field(o, "since", x.since);
    field(o, "point", x.point);
    field(o, "progress", x.progress);
}
static void give(Out& o, const nemi::lib::mechanics::AreaPose& x) {
    field(o, "origin", x.origin);
    field(o, "yaw", x.yaw);
}
static void give(Out& o, const nemi::heat::HeatConfig& x) {
    field(o, "size", x.size);
    field(o, "cell", x.cell);
    field(o, "seconds", x.seconds);
    field(o, "speed", x.speed);
    field(o, "ambient", x.ambient);
    field(o, "airExchange", x.airExchange);
    field(o, "warmGround", x.warmGround);
    field(o, "drains", x.drains);
}
static void give(Out& o, const nemi::game::DeformationShape& x) {
    field(o, "columns", x.columns);
    field(o, "rows", x.rows);
    field(o, "byHealth", x.byHealth);
    field(o, "points", x.points);
}
static void give(Out& o, const nemi::game::Order& x) {
    field(o, "type", x.type);
    field(o, "target", x.target);
    field(o, "point", x.point);
    field(o, "point2", x.point2);
    field(o, "param", x.param);
    field(o, "state", x.state);
    field(o, "timer", x.timer);
    field(o, "flow", x.flow);
    field(o, "remembered", x.remembered);
}
static void give(Out& o, const nemi::game::TypeMods& x) {
    field(o, "add", x.add);
    field(o, "mul", x.mul);
}
static void give(Out& o, const nemi::game::StatusInst& x) {
    field(o, "def", x.def);
    field(o, "owner", x.owner);
    field(o, "source", x.source);
    field(o, "sourceType", x.sourceType);
    field(o, "until", x.until);
    field(o, "nextTick", x.nextTick);
    field(o, "stacks", x.stacks);
    field(o, "shield", x.shield);
    field(o, "acc", x.acc);
    field(o, "link", x.link);
    field(o, "revertType", x.revertType);
    field(o, "revertOwner", x.revertOwner);
    field(o, "revertsOwner", x.revertsOwner);
    field(o, "capturedBy", x.capturedBy);
    field(o, "spent", x.spent);
    field(o, "group", x.group);
}
static void give(Out& o, const nemi::game::PlayerEconomy::DeadHero& x) {
    field(o, "type", x.type);
    field(o, "level", x.level);
    field(o, "xp", x.xp);
    field(o, "skill", x.skill);
}
static void give(Out& o, const nemi::game::ProdItem& x) {
    field(o, "item", x.item);
    field(o, "progress", x.progress);
    field(o, "paid", x.paid);
    field(o, "upgrade", x.upgrade);
    field(o, "timeMult", x.timeMult);
}
static void give(Out& o, const nemi::game::ScriptStats::Entry& x) {
    field(o, "stat", x.stat);
    field(o, "base", x.base);
}
static void give(Out& o, const nemi::game::PlayerAbilityState& x) {
    field(o, "readyAt", x.readyAt);
    field(o, "charges", x.charges);
    field(o, "rearm", x.rearm);
    field(o, "owned", x.owned);
    field(o, "level", x.level);
    field(o, "stolenUntil", x.stolenUntil);
    field(o, "pendingAt", x.pendingAt);
    field(o, "pendingPoint", x.pendingPoint);
    field(o, "pendingTarget", x.pendingTarget);
    field(o, "nextAuto", x.nextAuto);
    field(o, "slot", x.slot);
}
static void give(Out& o, const nemi::game::CareerProgress& x) {
    field(o, "joined", x.joined);
    field(o, "points", x.points);
}
static void give(Out& o, const nemi::game::FogMemoryRecord& x) {
    field(o, "entity", x.entity);
    field(o, "type", x.type);
    field(o, "owner", x.owner);
    field(o, "flags", x.flags);
    field(o, "cell", x.cell);
    field(o, "pos", x.pos);
    field(o, "facing", x.facing);
    field(o, "hp", x.hp);
    field(o, "build", x.build);
    field(o, "tick", x.tick);
}
static void give(Out& o, const nemi::game::ModeRect& x) {
    field(o, "x", x.x);
    field(o, "z", x.z);
    field(o, "w", x.w);
    field(o, "h", x.h);
}
static void give(Out& o, const nemi::game::TrafficWaypoint& x) {
    field(o, "p", x.p);
    field(o, "junction", x.junction);
    field(o, "axis", x.axis);
    field(o, "turn", x.turn);
}
static void give(Out& o, const nemi::lib::mechanics::VehicleSeatRequest& x) {
    field(o, "id", x.id);
    field(o, "actor", x.actor);
    field(o, "action", x.action);
    field(o, "seat", x.seat);
    field(o, "preferred", x.preferred);
    field(o, "actorPosition", x.actorPosition);
    field(o, "team", x.team);
}
static void give(Out& o, const nemi::game::DirectControlRules& x) {
    field(o, "enabled", x.enabled);
    field(o, "heroTypes", x.heroTypes);
    field(o, "respawn", x.respawn);
    field(o, "accel", x.accel);
    field(o, "decel", x.decel);
    field(o, "turnRate", x.turnRate);
    field(o, "collideUnits", x.collideUnits);
    field(o, "sectors", x.sectors);
    field(o, "magnitudeSteps", x.magnitudeSteps);
    field(o, "deadzone", x.deadzone);
    field(o, "snapCos", x.snapCos);
    field(o, "snapOn", x.snapOn);
    field(o, "aimFires", x.aimFires);
    field(o, "faceTarget", x.faceTarget);
    field(o, "aimRange", x.aimRange);
    field(o, "autoFire", x.autoFire);
    field(o, "fireWhileMoving", x.fireWhileMoving);
    field(o, "lineOfFire", x.lineOfFire);
    field(o, "preferArmed", x.preferArmed);
    field(o, "autoCos", x.autoCos);
    field(o, "autoRange", x.autoRange);
    field(o, "retarget", x.retarget);
    field(o, "retargetSeconds", x.retargetSeconds);
    field(o, "retargetTicks", x.retargetTicks);
    field(o, "switchMargin", x.switchMargin);
    field(o, "priority", x.priority);
    field(o, "movingSpeed", x.movingSpeed);
    field(o, "freeFire", x.freeFire);
    field(o, "holdIds", x.holdIds);
    field(o, "rootWhileCasting", x.rootWhileCasting);
    field(o, "squad", x.squad);
    field(o, "escape", x.escape);
    field(o, "botProgression", x.botProgression);
    field(o, "bot", x.bot);
    field(o, "extended", x.extended);
}
static void give(Out& o, const nemi::game::EncounterRules& x) {
    field(o, "enabled", x.enabled);
    field(o, "maxWaveRestTicks", x.maxWaveRestTicks);
    field(o, "attacks", x.attacks);
    field(o, "telegraphs", x.telegraphs);
    field(o, "bosses", x.bosses);
    field(o, "bossSet", x.bossSet);
    field(o, "mobs", x.mobs);
    field(o, "schedule", x.schedule);
    field(o, "spawnMin", x.spawnMin);
    field(o, "spawnMax", x.spawnMax);
    field(o, "bossOfType", x.bossOfType);
    field(o, "mobOfType", x.mobOfType);
    field(o, "speedMods", x.speedMods);
    field(o, "damageMods", x.damageMods);
    field(o, "preferAny", x.preferAny);
}
static void give(Out& o, const nemi::lib::mechanics::ScheduleState& x) {
    field(o, "next", x.next);
    field(o, "lastTick", x.lastTick);
    field(o, "selected", x.selected);
    field(o, "requests", x.requests);
    field(o, "rotation", x.rotation);
    field(o, "initialized", x.initialized);
}
static void give(Out& o, const nemi::game::AmbientDef& x) {
    field(o, "wind", x.wind);
    field(o, "windMin", x.windMin);
    field(o, "windMax", x.windMax);
    field(o, "everyMin", x.everyMin);
    field(o, "everyMax", x.everyMax);
    field(o, "tidal", x.tidal);
}
static void give(Out& o, const nemi::lib::mechanics::PickupConfig& x) {
    field(o, "collectRadius", x.collectRadius);
    field(o, "magnetRadius", x.magnetRadius);
    field(o, "grabRadius", x.grabRadius);
    field(o, "attractSpeed", x.attractSpeed);
    field(o, "attractAccel", x.attractAccel);
    field(o, "maxSpeed", x.maxSpeed);
    field(o, "lifetime", x.lifetime);
    field(o, "landing", x.landing);
    field(o, "maxOrbs", x.maxOrbs);
}
static void give(Out& o, const nemi::lib::mechanics::SummonConfig& x) {
    field(o, "progressTicks", x.progressTicks);
    field(o, "cooldownTicks", x.cooldownTicks);
    field(o, "maxAllies", x.maxAllies);
    field(o, "charges", x.charges);
    field(o, "chargeRecharge", x.chargeRecharge);
    field(o, "resetOnExit", x.resetOnExit);
}
static void give(Out& o, const nemi::lib::mechanics::PerkState& x) {
    field(o, "players", x.players);
    field(o, "rngState", x.rngState);
    field(o, "rngInc", x.rngInc);
    field(o, "seeded", x.seeded);
}
static void give(Out& o, const nemi::lib::mechanics::PickupState& x) {
    field(o, "orbs", x.orbs);
    field(o, "nextId", x.nextId);
    field(o, "lastTick", x.lastTick);
    field(o, "initialized", x.initialized);
}
static void give(Out& o, const nemi::lib::mechanics::SummonState& x) {
    field(o, "points", x.points);
    field(o, "allies", x.allies);
    field(o, "players", x.players);
    field(o, "lastTick", x.lastTick);
    field(o, "initialized", x.initialized);
}
static void give(Out& o, const nemi::lib::mechanics::RaceSessionState& x) {
    field(o, "phase", x.phase);
    field(o, "goTick", x.goTick);
    field(o, "firstFinishTick", x.firstFinishTick);
    field(o, "endTick", x.endTick);
    field(o, "lastInputTick", x.lastInputTick);
    field(o, "lastTick", x.lastTick);
    field(o, "race", x.race);
    field(o, "bots", x.bots);
    field(o, "standings", x.standings);
    field(o, "firstFinished", x.firstFinished);
    field(o, "inputsInitialized", x.inputsInitialized);
    field(o, "initialized", x.initialized);
}
static void give(Out& o, const nemi::game::RaidPointDef& x) {
    field(o, "id", x.id);
    field(o, "x", x.x);
    field(o, "z", x.z);
    field(o, "radius", x.radius);
    field(o, "channel", x.channel);
    field(o, "opensAt", x.opensAt);
    field(o, "open", x.open);
    field(o, "sleep", x.sleep);
    field(o, "arrival", x.arrival);
    field(o, "departure", x.departure);
    field(o, "requires_", x.requires_);
    field(o, "scope", x.scope);
    field(o, "contest", x.contest);
    field(o, "leave", x.leave);
    field(o, "interruptOnDamage", x.interruptOnDamage);
    field(o, "capacity", x.capacity);
    field(o, "call", x.call);
    field(o, "follow", x.follow);
    field(o, "team", x.team);
    field(o, "fn", x.fn);
}
static void give(Out& o, const nemi::game::RoadGraph& x) {
    field(o, "nodes", x.nodes);
    field(o, "adj", x.adj);
}
static void give(Out& o, const nemi::game::MechState& x) {
    field(o, "prices", x.prices);
    field(o, "groundItems", x.groundItems);
    field(o, "cyclePhase", x.cyclePhase);
    field(o, "nextGroup", x.nextGroup);
    field(o, "objectives", x.objectives);
    field(o, "dialogs", x.dialogs);
    field(o, "nextMission", x.nextMission);
    field(o, "missionResult", x.missionResult);
    field(o, "cover", x.cover);
    field(o, "bounties", x.bounties);
    field(o, "roundPhase", x.roundPhase);
    field(o, "roundIndex", x.roundIndex);
    field(o, "phaseEnd", x.phaseEnd);
    field(o, "roundSnapshot", x.roundSnapshot);
    field(o, "groupSpeed", x.groupSpeed);
    field(o, "beltRes", x.beltRes);
    field(o, "beltAmt", x.beltAmt);
    field(o, "beltProg", x.beltProg);
    field(o, "beltPlan", x.beltPlan);
    field(o, "turnPlayer", x.turnPlayer);
    field(o, "turnIndex", x.turnIndex);
    field(o, "turnStart", x.turnStart);
}
static void give(Out& o, const nemi::game::MapGrid& x) {
    field(o, "w", x.w);
    field(o, "h", x.h);
    field(o, "surf", x.surf);
    field(o, "planetSeaRadii", x.planetSeaRadii);
    field(o, "flags", x.flags);
    field(o, "level", x.level);
    field(o, "height", x.height);
    field(o, "corner", x.corner);
    field(o, "hf", x.hf);
    field(o, "slope", x.slope);
    field(o, "slopeLimit", x.slopeLimit);
    field(o, "sandLimit", x.sandLimit);
    field(o, "buildLimit", x.buildLimit);
    field(o, "blocked", x.blocked);
    field(o, "creep", x.creep);
    field(o, "fieldRes", x.fieldRes);
    field(o, "fieldAmt", x.fieldAmt);
    field(o, "region", x.region);
    field(o, "dig", x.dig);
    field(o, "digHp", x.digHp);
    field(o, "digMark", x.digMark);
    field(o, "territory", x.territory);
    field(o, "wall", x.wall);
    field(o, "airSolid", x.airSolid);
    field(o, "room", x.room);
    field(o, "foundation", x.foundation);
    field(o, "clearance", x.clearance);
    field(o, "clearanceDirty", x.clearanceDirty);
    field(o, "soft", x.soft);
    field(o, "softCells", x.softCells);
    field(o, "hpaMinCells", x.hpaMinCells);
    field(o, "hpaStats", x.hpaStats);
    field(o, "pathMode", x.pathMode);
    field(o, "hybridMazeRatio", x.hybridMazeRatio);
    field(o, "navStats", x.navStats);
    field(o, "flowBudgetBytes", x.flowBudgetBytes);
    field(o, "blockedGoalNearest", x.blockedGoalNearest);
    field(o, "flowMaxFields", x.flowMaxFields);
    field(o, "pathNs", x.pathNs);
    field(o, "sphereHpaMinCells", x.sphereHpaMinCells);
    field(o, "pathTelemetryEnabled_", x.pathTelemetryEnabled_);
    field(o, "pathTelemetry_", x.pathTelemetry_);
    field(o, "flatTiles_", x.flatTiles_);
    field(o, "flatW_", x.flatW_);
    field(o, "flatH_", x.flatH_);
    field(o, "sphereTiles_", x.sphereTiles_);
    field(o, "hpa_", x.hpa_);
    field(o, "flows_", x.flows_);
    field(o, "flowStamp_", x.flowStamp_);
    field(o, "flowClusterStamp_", x.flowClusterStamp_);
    field(o, "nav_", x.nav_);
    field(o, "hybridNoRoute_", x.hybridNoRoute_);
    field(o, "hybrid_", x.hybrid_);
    field(o, "stepMasks_", x.stepMasks_);
    field(o, "stepMaskKey_", x.stepMaskKey_);
    field(o, "pathRequests_", x.pathRequests_);
    field(o, "pathEpoch_", x.pathEpoch_);
}
static void give(Out& o, const nemi::game::SpatialHash& x) {
    field(o, "cell", x.cell);
    field(o, "w", x.w);
    field(o, "h", x.h);
    field(o, "buckets", x.buckets);
    field(o, "used", x.used);
    field(o, "surf", x.surf);
}
static void give(Out& o, const nemi::game::StaticColliders& x) {
    field(o, "items", x.items);
    field(o, "maxR", x.maxR);
    field(o, "w", x.w);
    field(o, "h", x.h);
    field(o, "head", x.head);
    field(o, "next", x.next);
}
static void give(Out& o, const nemi::game::VictoryRules& x) {
    field(o, "mode", x.mode);
    field(o, "tickets", x.tickets);
    field(o, "ticketDrain", x.ticketDrain);
    field(o, "surviveSeconds", x.surviveSeconds);
    field(o, "keyLoses", x.keyLoses);
    field(o, "share", x.share);
}
static void give(Out& o, const nemi::game::RouteState& x) {
    field(o, "active", x.active);
    field(o, "ends", x.ends);
    field(o, "laneRoute", x.laneRoute);
    field(o, "laneScale", x.laneScale);
    field(o, "laneFlying", x.laneFlying);
    field(o, "routeOpen", x.routeOpen);
    field(o, "walks", x.walks);
    field(o, "groups", x.groups);
    field(o, "signature", x.signature);
    field(o, "screenCenter", x.screenCenter);
}
static void give(Out& o, const nemi::game::ModesState& x) {
    field(o, "realTime", x.realTime);
    field(o, "speed", x.speed);
    field(o, "timeSpeed", x.timeSpeed);
    field(o, "sdSpeed", x.sdSpeed);
    field(o, "timeLeft", x.timeLeft);
    field(o, "timeIndex", x.timeIndex);
    field(o, "sdPhase", x.sdPhase);
    field(o, "sdCounter", x.sdCounter);
    field(o, "sdRuleSet", x.sdRuleSet);
    field(o, "points", x.points);
    field(o, "kohScore", x.kohScore);
    field(o, "kohAlarmed", x.kohAlarmed);
}
static void give(Out& o, const nemi::game::TrafficGang& x) {
    field(o, "state", x.state);
    field(o, "leader", x.leader);
    field(o, "target", x.target);
    field(o, "loot", x.loot);
    field(o, "members", x.members);
    field(o, "car", x.car);
    field(o, "crew", x.crew);
    field(o, "until", x.until);
    field(o, "call", x.call);
    field(o, "held", x.held);
}
static void give(Out& o, const nemi::game::MechRules& x) {
    field(o, "any", x.any);
    field(o, "defendRadius", x.defendRadius);
    field(o, "retreat", x.retreat);
    field(o, "retreatSpeed", x.retreatSpeed);
    field(o, "retreatDamageTaken", x.retreatDamageTaken);
    field(o, "transports", x.transports);
    field(o, "detection", x.detection);
    field(o, "maxDetect", x.maxDetect);
    field(o, "toggles", x.toggles);
    field(o, "veterancy", x.veterancy);
    field(o, "vet", x.vet);
    field(o, "vetHeal", x.vetHeal);
    field(o, "vetFromCost", x.vetFromCost);
    field(o, "walls", x.walls);
    field(o, "gates", x.gates);
    field(o, "bridges", x.bridges);
    field(o, "tunnels", x.tunnels);
    field(o, "ammo", x.ammo);
    field(o, "merge", x.merge);
    field(o, "tunnelNets", x.tunnelNets);
    field(o, "market", x.market);
    field(o, "currency", x.currency);
    field(o, "basePrice", x.basePrice);
    field(o, "marketFee", x.marketFee);
    field(o, "priceStep", x.priceStep);
    field(o, "lot", x.lot);
    field(o, "tributeFee", x.tributeFee);
    field(o, "tribute", x.tribute);
    field(o, "diplomacy", x.diplomacy);
    field(o, "traders", x.traders);
    field(o, "items", x.items);
    field(o, "hasItems", x.hasItems);
    field(o, "cycles", x.cycles);
    field(o, "hazards", x.hazards);
    field(o, "deck", x.deck);
    field(o, "hand", x.hand);
    field(o, "deployNear", x.deployNear);
    field(o, "deployOwnHalf", x.deployOwnHalf);
    field(o, "coverLevels", x.coverLevels);
    field(o, "coverTags", x.coverTags);
    field(o, "suppression", x.suppression);
    field(o, "supDecay", x.supDecay);
    field(o, "supSuppressed", x.supSuppressed);
    field(o, "supPinned", x.supPinned);
    field(o, "supSpeed", x.supSpeed);
    field(o, "supAttack", x.supAttack);
    field(o, "supTags", x.supTags);
    field(o, "combat3", x.combat3);
    field(o, "staffing", x.staffing);
    field(o, "growth", x.growth);
    field(o, "autonomy", x.autonomy);
    field(o, "power", x.power);
    field(o, "infection", x.infection);
    field(o, "ruinsAny", x.ruinsAny);
    field(o, "rounds", x.rounds);
    field(o, "prepareTime", x.prepareTime);
    field(o, "fightTime", x.fightTime);
    field(o, "roundCount", x.roundCount);
    field(o, "roundReset", x.roundReset);
    field(o, "livesRes", x.livesRes);
    field(o, "damagePerUnit", x.damagePerUnit);
    field(o, "roundIncome", x.roundIncome);
    field(o, "morale", x.morale);
    field(o, "moraleMax", x.moraleMax);
    field(o, "moraleRegen", x.moraleRegen);
    field(o, "hitLoss", x.hitLoss);
    field(o, "allyDeath", x.allyDeath);
    field(o, "allyRadius", x.allyRadius);
    field(o, "flankSide", x.flankSide);
    field(o, "flankRear", x.flankRear);
    field(o, "waverAt", x.waverAt);
    field(o, "routAt", x.routAt);
    field(o, "rallyAt", x.rallyAt);
    field(o, "routSpeed", x.routSpeed);
    field(o, "waverAttack", x.waverAttack);
    field(o, "generalRegen", x.generalRegen);
    field(o, "generalRadius", x.generalRadius);
    field(o, "generalDeath", x.generalDeath);
    field(o, "moraleTags", x.moraleTags);
    field(o, "generalTags", x.generalTags);
    field(o, "fatigue", x.fatigue);
    field(o, "fatRun", x.fatRun);
    field(o, "fatFight", x.fatFight);
    field(o, "fatRecover", x.fatRecover);
    field(o, "tiredAt", x.tiredAt);
    field(o, "exhaustedAt", x.exhaustedAt);
    field(o, "tiredMul", x.tiredMul);
    field(o, "exhaustedMul", x.exhaustedMul);
    field(o, "fatigueTags", x.fatigueTags);
    field(o, "charge", x.charge);
    field(o, "supply", x.supply);
    field(o, "supplyTags", x.supplyTags);
    field(o, "supplyAttrition", x.supplyAttrition);
    field(o, "supplySpeed", x.supplySpeed);
    field(o, "supplyAttack", x.supplyAttack);
    field(o, "armyBlock", x.armyBlock);
    field(o, "conveyors", x.conveyors);
    field(o, "altitude", x.altitude);
    field(o, "turns", x.turns);
    field(o, "turnMoveSeconds", x.turnMoveSeconds);
    field(o, "turnAttacks", x.turnAttacks);
    field(o, "turnTimeLimit", x.turnTimeLimit);
}
static void give(Out& o, const nemi::game::HeightRules& x) {
    field(o, "blockVision", x.blockVision);
    field(o, "missUphill", x.missUphill);
    field(o, "rangePerLevel", x.rangePerLevel);
    field(o, "damagePerLevel", x.damagePerLevel);
}
static void give(Out& o, const nemi::game::AIRules& x) {
    field(o, "workersPerBase", x.workersPerBase);
    field(o, "firstAttackArmy", x.firstAttackArmy);
    field(o, "armyGrowth", x.armyGrowth);
    field(o, "maxAttackArmy", x.maxAttackArmy);
    field(o, "towers", x.towers);
    field(o, "scouts", x.scouts);
    field(o, "invasionSize", x.invasionSize);
    field(o, "climbWeight", x.climbWeight);
    field(o, "exposureWeight", x.exposureWeight);
    field(o, "escalateSeconds", x.escalateSeconds);
    field(o, "terrain", x.terrain);
}
static void give(Out& o, const nemi::game::FogRules& x) {
    field(o, "mode", x.mode);
    field(o, "shareAllies", x.shareAllies);
    field(o, "lineOfSight", x.lineOfSight);
    field(o, "rockHeight", x.rockHeight);
    field(o, "ellipse", x.ellipse);
    field(o, "memory", x.memory);
}
static void give(Out& o, const nemi::game::TerrainRules& x) {
    field(o, "model", x.model);
    field(o, "maxSlopeGround", x.maxSlopeGround);
    field(o, "maxSlopeSand", x.maxSlopeSand);
    field(o, "buildSlope", x.buildSlope);
    field(o, "uphillSpeed", x.uphillSpeed);
    field(o, "downhillSpeed", x.downhillSpeed);
    field(o, "eyeHeight", x.eyeHeight);
    field(o, "targetHeight", x.targetHeight);
    field(o, "slopeClasses", x.slopeClasses);
}
static void give(Out& o, const nemi::game::RegionRules& x) {
    field(o, "enabled", x.enabled);
    field(o, "claimCost", x.claimCost);
    field(o, "claimCostGrowth", x.claimCostGrowth);
    field(o, "buildOnlyOwned", x.buildOnlyOwned);
    field(o, "productionPerRegion", x.productionPerRegion);
    field(o, "requireExplored", x.requireExplored);
    field(o, "supplyLines", x.supplyLines);
    field(o, "clearFirst", x.clearFirst);
}
static void give(Out& o, const nemi::game::TerritoryRules& x) {
    field(o, "enabled", x.enabled);
    field(o, "claimBy", x.claimBy);
    field(o, "startFromRegions", x.startFromRegions);
    field(o, "startRadius", x.startRadius);
    field(o, "buildOnlyOwned", x.buildOnlyOwned);
    field(o, "incomePerCell", x.incomePerCell);
    field(o, "fortifyTime", x.fortifyTime);
}
static void give(Out& o, const nemi::game::HandRules& x) {
    field(o, "max", x.max);
    field(o, "ownTerritoryOnly", x.ownTerritoryOnly);
    field(o, "slapDamage", x.slapDamage);
    field(o, "slapDuration", x.slapDuration);
    field(o, "slapSpeed", x.slapSpeed);
    field(o, "slapWork", x.slapWork);
}
static void give(Out& o, const nemi::game::PossessionRules& x) {
    field(o, "enabled", x.enabled);
    field(o, "firstPerson", x.firstPerson);
    field(o, "cost", x.cost);
    field(o, "drain", x.drain);
}
static void give(Out& o, const nemi::game::RoadNetworkRules& x) {
    field(o, "enabled", x.enabled);
    field(o, "cost", x.cost);
    field(o, "speed", x.speed);
    field(o, "required", x.required);
}
static void give(Out& o, const nemi::game::LaneRules& x) {
    field(o, "enabled", x.enabled);
    field(o, "left", x.left);
    field(o, "right", x.right);
    field(o, "spacing", x.spacing);
}
static void give(Out& o, const nemi::game::RouteRules& x) {
    field(o, "lines", x.lines);
    field(o, "columnPadding", x.columnPadding);
    field(o, "flyColumnPadding", x.flyColumnPadding);
    field(o, "trim", x.trim);
    field(o, "smooth", x.smooth);
    field(o, "inOut", x.inOut);
    field(o, "jitter", x.jitter);
    field(o, "fade", x.fade);
    field(o, "coverageStep", x.coverageStep);
    field(o, "groups", x.groups);
    field(o, "rowSpacing", x.rowSpacing);
    field(o, "flyRowSpacing", x.flyRowSpacing);
    field(o, "flyAll", x.flyAll);
    field(o, "flySingle", x.flySingle);
}
static void give(Out& o, const nemi::game::MovementRules& x) {
    field(o, "rvo", x.rvo);
    field(o, "separation", x.separation);
    field(o, "neighbors", x.neighbors);
    field(o, "timeHorizon", x.timeHorizon);
    field(o, "flow", x.flow);
    field(o, "blockedGoalNearest", x.blockedGoalNearest);
    field(o, "pathMode", x.pathMode);
    field(o, "hybridMazeRatio", x.hybridMazeRatio);
    field(o, "airOverRock", x.airOverRock);
    field(o, "planetHpaCells", x.planetHpaCells);
    field(o, "asyncPaths", x.asyncPaths);
    field(o, "pipelinedAvoidance", x.pipelinedAvoidance);
    field(o, "pathBudget", x.pathBudget);
    field(o, "pathAging", x.pathAging);
    field(o, "magicBox", x.magicBox);
}
static void give(Out& o, const nemi::game::ArmorRules& x) {
    field(o, "model", x.model);
    field(o, "negativeExp", x.negativeExp);
    field(o, "plainFloor", x.plainFloor);
    field(o, "classes", x.classes);
    field(o, "baseClasses", x.baseClasses);
    field(o, "perPoint", x.perPoint);
    field(o, "minDamage", x.minDamage);
    field(o, "minShare", x.minShare);
}
static void give(Out& o, const nemi::game::HeroRules& x) {
    field(o, "skills", x.skills);
    field(o, "max", x.max);
    field(o, "freeFirst", x.freeFirst);
    field(o, "tiers", x.tiers);
    field(o, "revive", x.revive);
    field(o, "reviveShare", x.reviveShare);
    field(o, "revivePerLevel", x.revivePerLevel);
    field(o, "reviveTimeShare", x.reviveTimeShare);
    field(o, "reviveMaxTime", x.reviveMaxTime);
    field(o, "reviveMaxCost", x.reviveMaxCost);
}
static void give(Out& o, const nemi::game::FoundationRules& x) {
    field(o, "enabled", x.enabled);
    field(o, "startHp", x.startHp);
    field(o, "decay", x.decay);
    field(o, "floor", x.floor);
    field(o, "lostWithBuilding", x.lostWithBuilding);
}
static void give(Out& o, const nemi::MatchMessage& x) {
    field(o, "text", x.text);
    field(o, "style", x.style);
    field(o, "duration", x.duration);
}
static void give(Out& o, const nemi::ChainJumpPresentation& x) {
    field(o, "origin", x.origin);
    field(o, "payload", x.payload);
}
static void give(Out& o, const nemi::MotionPathPresentation& x) {
    field(o, "start", x.start);
    field(o, "sourceAnchored", x.sourceAnchored);
}
static void give(Out& o, const nemi::lib::mechanics::ObserverState& x) {
    field(o, "targets", x.targets);
    field(o, "search", x.search);
}
static void give(Out& o, const nemi::lib::mechanics::TrailMarker& x) {
    field(o, "id", x.id);
    field(o, "owner", x.owner);
    field(o, "team", x.team);
    field(o, "position", x.position);
    field(o, "placedAt", x.placedAt);
    field(o, "strengthMilli", x.strengthMilli);
}
static void give(Out& o, const nemi::lib::mechanics::PendingAlert& x) {
    field(o, "deliverAt", x.deliverAt);
    field(o, "sentAt", x.sentAt);
    field(o, "to", x.to);
    field(o, "from", x.from);
    field(o, "target", x.target);
    field(o, "position", x.position);
}
static void give(Out& o, const nemi::lib::mechanics::DisguiseState& x) {
    field(o, "disguise", x.disguise);
    field(o, "since", x.since);
    field(o, "blown", x.blown);
}
static void give(Out& o, const nemi::lib::mechanics::HidingState& x) {
    field(o, "spot", x.spot);
    field(o, "enteredAt", x.enteredAt);
    field(o, "revealedTo", x.revealedTo);
}
static void give(Out& o, const nemi::lib::mechanics::BodyHealth& x) {
    field(o, "wounds", x.wounds);
    field(o, "diseases", x.diseases);
    field(o, "immuneUntil", x.immuneUntil);
    field(o, "bloodMilli", x.bloodMilli);
    field(o, "nextWound", x.nextWound);
    field(o, "dead", x.dead);
}
static void give(Out& o, const nemi::heat::HeatLaw& x) {
    field(o, "solidRate", x.solidRate);
    field(o, "liquidRate", x.liquidRate);
    field(o, "melts", x.melts);
    field(o, "meltFrom", x.meltFrom);
    field(o, "meltTo", x.meltTo);
    field(o, "boils", x.boils);
    field(o, "boilFrom", x.boilFrom);
    field(o, "boilTo", x.boilTo);
    field(o, "solidFlow", x.solidFlow);
    field(o, "liquidFlow", x.liquidFlow);
}
static void give(Out& o, const nemi::game::AIPlayerRules& x) {
    field(o, "set", x.set);
    field(o, "preset", x.preset);
    field(o, "knobs", x.knobs);
    field(o, "thinkTicks", x.thinkTicks);
    field(o, "aggressionMilli", x.aggressionMilli);
}
static void give(Out& o, const nemi::game::ArsenalWeapon& x) {
    field(o, "weapon", x.weapon);
    field(o, "name", x.name);
    field(o, "icon", x.icon);
    field(o, "start", x.start);
    field(o, "max", x.max);
    field(o, "pellets", x.pellets);
    field(o, "spread", x.spread);
    field(o, "windup", x.windup);
    field(o, "index", x.index);
}
static void give(Out& o, const nemi::game::ArsenalPickupType& x) {
    field(o, "type", x.type);
    field(o, "weapon", x.weapon);
    field(o, "ammo", x.ammo);
    field(o, "money", x.money);
    field(o, "heal", x.heal);
    field(o, "price", x.price);
    field(o, "respawnSeconds", x.respawnSeconds);
    field(o, "respawnTicks", x.respawnTicks);
}
static void give(Out& o, const nemi::game::ArsenalHand& x) {
    field(o, "hero", x.hero);
    field(o, "current", x.current);
    field(o, "readyAt", x.readyAt);
    field(o, "ammo", x.ammo);
    field(o, "aimActive", x.aimActive);
    field(o, "aimTrigger", x.aimTrigger);
    field(o, "aimPending", x.aimPending);
    field(o, "aimSlot", x.aimSlot);
    field(o, "aimUntil", x.aimUntil);
    field(o, "preciseRemaining", x.preciseRemaining);
}
static void give(Out& o, const nemi::game::CareerType& x) {
    field(o, "id", x.id);
    field(o, "name", x.name);
    field(o, "open", x.open);
    field(o, "office", x.office);
    field(o, "ranks", x.ranks);
}
static void give(Out& o, const nemi::game::BusinessType& x) {
    field(o, "id", x.id);
    field(o, "name", x.name);
    field(o, "kinds", x.kinds);
    field(o, "setup", x.setup);
    field(o, "incomeDay", x.incomeDay);
    field(o, "costDay", x.costDay);
    field(o, "staff", x.staff);
    field(o, "wageWeek", x.wageWeek);
    field(o, "ticket", x.ticket);
}
static void give(Out& o, const nemi::game::CommerceOffer& x) {
    field(o, "id", x.id);
    field(o, "name", x.name);
    field(o, "kinds", x.kinds);
    field(o, "price", x.price);
    field(o, "weapon", x.weapon);
    field(o, "ammo", x.ammo);
    field(o, "vehicle", x.vehicle);
}
static void give(Out& o, const nemi::game::Premise& x) {
    field(o, "id", x.id);
    field(o, "kind", x.kind);
    field(o, "at", x.at);
    field(o, "price", x.price);
    field(o, "rentWeek", x.rentWeek);
    field(o, "traffic", x.traffic);
    field(o, "owner", x.owner);
    field(o, "tenant", x.tenant);
    field(o, "business", x.business);
    field(o, "lastNet", x.lastNet);
    field(o, "total", x.total);
    field(o, "isPublic", x.isPublic);
    field(o, "staff", x.staff);
    field(o, "attendance", x.attendance);
    field(o, "manager", x.manager);
    field(o, "visited", x.visited);
    field(o, "served", x.served);
    field(o, "stashCash", x.stashCash);
    field(o, "stashAmmo", x.stashAmmo);
}
static void give(Out& o, const nemi::game::CommerceAccount& x) {
    field(o, "id", x.id);
    field(o, "slot", x.slot);
    field(o, "wallet", x.wallet);
    field(o, "lastSeenDay", x.lastSeenDay);
    field(o, "debt", x.debt);
    field(o, "missed", x.missed);
    field(o, "dayNet", x.dayNet);
    field(o, "weekNet", x.weekNet);
    field(o, "lastWeekNet", x.lastWeekNet);
    field(o, "lastRent", x.lastRent);
    field(o, "lastLoanPayment", x.lastLoanPayment);
    field(o, "lastWages", x.lastWages);
    field(o, "cars", x.cars);
}
static void give(Out& o, const nemi::game::DeformationContacts::Body& x) {
    field(o, "enabled", x.enabled);
    field(o, "sprite", x.sprite);
    field(o, "scale", x.scale);
    field(o, "defaults", x.defaults);
}
static void give(Out& o, const nemi::game::DirectControlRules::Squad& x) {
    field(o, "enabled", x.enabled);
    field(o, "types", x.types);
    field(o, "size", x.size);
    field(o, "radius", x.radius);
    field(o, "tolerance", x.tolerance);
    field(o, "rotate", x.rotate);
    field(o, "fireWhileMoving", x.fireWhileMoving);
    field(o, "repathTicks", x.repathTicks);
    field(o, "repathSeconds", x.repathSeconds);
}
static void give(Out& o, const nemi::game::DirectControlRules::Escape& x) {
    field(o, "enabled", x.enabled);
    field(o, "duration", x.duration);
    field(o, "cooldown", x.cooldown);
    field(o, "pause", x.pause);
}
static void give(Out& o, const nemi::game::DirectControlRules::Bot& x) {
    field(o, "orbRange", x.orbRange);
    field(o, "orbWeapon", x.orbWeapon);
    field(o, "swarmHealthMilli", x.swarmHealthMilli);
    field(o, "swarmCount", x.swarmCount);
    field(o, "hitShareMilli", x.hitShareMilli);
    field(o, "margin", x.margin);
    field(o, "pickups", x.pickups);
    field(o, "pathCheck", x.pathCheck);
}
static void give(Out& o, const nemi::game::DrivingData& x) {
    field(o, "rules", x.rules);
    field(o, "surfaceZones", x.surfaceZones);
    field(o, "reach", x.reach);
    field(o, "race", x.race);
}
static void give(Out& o, const nemi::game::DrivingDeck& x) {
    field(o, "id", x.id);
    field(o, "width", x.width);
    field(o, "pts", x.pts);
    field(o, "at", x.at);
}
static void give(Out& o, const nemi::game::RoomZone& x) {
    field(o, "type", x.type);
    field(o, "owner", x.owner);
    field(o, "cells", x.cells);
    field(o, "center", x.center);
}
static void give(Out& o, const nemi::lib::mechanics::ScheduleDef& x) {
    field(o, "windows", x.windows);
    field(o, "personal", x.personal);
    field(o, "rotation", x.rotation);
    field(o, "archetypes", x.archetypes);
}
static void give(Out& o, const nemi::lib::mechanics::BossRotation& x) {
    field(o, "seenMask", x.seenMask);
    field(o, "last", x.last);
}
static void give(Out& o, const nemi::game::EnvAuto& x) {
    field(o, "timer", x.timer);
    field(o, "late", x.late);
    field(o, "moving", x.moving);
}
static void give(Out& o, const nemi::game::EnvDef& x) {
    field(o, "active", x.active);
    field(o, "scale", x.scale);
    field(o, "weather", x.weather);
    field(o, "wind", x.wind);
    field(o, "zones", x.zones);
    field(o, "splines", x.splines);
    field(o, "trample", x.trample);
    field(o, "fog", x.fog);
}
static void give(Out& o, const nemi::game::FieldOpsTypeDef& x) {
    field(o, "assist", x.assist);
    field(o, "patrolWork", x.patrolWork);
    field(o, "stockpile", x.stockpile);
    field(o, "intercept", x.intercept);
    field(o, "ambient", x.ambient);
    field(o, "overshoot", x.overshoot);
    field(o, "padHeal", x.padHeal);
    field(o, "padRadius", x.padRadius);
    field(o, "seekRepair", x.seekRepair);
}
static void give(Out& o, const nemi::game::GridFieldStore::Field& x) {
    field(o, "w", x.w);
    field(o, "h", x.h);
    field(o, "layers", x.layers);
    field(o, "cw", x.cw);
    field(o, "ch", x.ch);
    field(o, "v", x.v);
    field(o, "live", x.live);
    field(o, "blockOn", x.blockOn);
    field(o, "chunkHash", x.chunkHash);
    field(o, "hashDirty", x.hashDirty);
    field(o, "version", x.version);
}
static void give(Out& o, const nemi::game::GridFieldStore::Crossing& x) {
    field(o, "hook", x.hook);
    field(o, "layer", x.layer);
    field(o, "cell", x.cell);
    field(o, "value", x.value);
}
static void give(Out& o, const nemi::game::GridFieldsData& x) {
    field(o, "defs", x.defs);
    field(o, "emitters", x.emitters);
    field(o, "emitPeriods", x.emitPeriods);
    field(o, "fuelMask", x.fuelMask);
    field(o, "ground", x.ground);
    field(o, "layerCount", x.layerCount);
    field(o, "blockEffect", x.blockEffect);
    field(o, "hooks", x.hooks);
    field(o, "spreadScale", x.spreadScale);
    field(o, "hooksOf", x.hooksOf);
    field(o, "blocksVision", x.blocksVision);
    field(o, "hasSpeed", x.hasSpeed);
    field(o, "mapW", x.mapW);
    field(o, "mapH", x.mapH);
}
static void give(Out& o, const nemi::game::GridFieldsScratch& x) {
    field(o, "tagMask", x.tagMask);
    field(o, "change", x.change);
    field(o, "cellsVisited", x.cellsVisited);
}
static void give(Out& o, const nemi::GridHit& x) {
    field(o, "target", x.target);
    field(o, "slot", x.slot);
    field(o, "amount", x.amount);
    field(o, "damageType", x.damageType);
}
static void give(Out& o, const nemi::game::Lane& x) {
    field(o, "a", x.a);
    field(o, "b", x.b);
    field(o, "offset", x.offset);
    field(o, "points", x.points);
}
static void give(Out& o, const nemi::game::Surface& x) {
    field(o, "bodies", x.bodies);
    field(o, "startBody", x.startBody);
    field(o, "W", x.W);
    field(o, "H", x.H);
    field(o, "corners", x.corners);
    field(o, "tab", x.tab);
}
static void give(Out& o, const nemi::game::ProgressionRules& x) {
    field(o, "enabled", x.enabled);
    field(o, "defs", x.defs);
    field(o, "perk", x.perk);
    field(o, "pickup", x.pickup);
    field(o, "summon", x.summon);
    field(o, "points", x.points);
    field(o, "unitType", x.unitType);
    field(o, "typeUnit", x.typeUnit);
    field(o, "players", x.players);
    field(o, "killXp", x.killXp);
    field(o, "orbs", x.orbs);
    field(o, "orbsForKiller", x.orbsForKiller);
    field(o, "autoOpen", x.autoOpen);
    field(o, "offerAtCircles", x.offerAtCircles);
    field(o, "allyFollow", x.allyFollow);
    field(o, "allyLifetime", x.allyLifetime);
    field(o, "allyLifetimeSeconds", x.allyLifetimeSeconds);
    field(o, "critDamageMilli", x.critDamageMilli);
    field(o, "bulletPerks", x.bulletPerks);
    field(o, "ext", x.ext);
    field(o, "variants", x.variants);
    field(o, "bulletMaskOf", x.bulletMaskOf);
    field(o, "restrictedVariants", x.restrictedVariants);
    field(o, "anyNth", x.anyNth);
    field(o, "pauseOnOffer", x.pauseOnOffer);
    field(o, "variantOf", x.variantOf);
    field(o, "decks", x.decks);
    field(o, "defaultDeck", x.defaultDeck);
    field(o, "defsHash", x.defsHash);
    field(o, "configHash", x.configHash);
}
static void give(Out& o, const nemi::lib::mechanics::SummonPointDef& x) {
    field(o, "id", x.id);
    field(o, "team", x.team);
    field(o, "position", x.position);
    field(o, "radius", x.radius);
    field(o, "progressTicks", x.progressTicks);
    field(o, "cooldownTicks", x.cooldownTicks);
    field(o, "singleUse", x.singleUse);
    field(o, "action", x.action);
}
static void give(Out& o, const nemi::lib::mechanics::OrbSpawn& x) {
    field(o, "owner", x.owner);
    field(o, "value", x.value);
    field(o, "position", x.position);
}
static void give(Out& o, const nemi::game::PromptPick& x) {
    field(o, "tick", x.tick);
    field(o, "player", x.player);
    field(o, "id", x.id);
    field(o, "option", x.option);
}
static void give(Out& o, const nemi::lib::mechanics::RaceGridSlot& x) {
    field(o, "position", x.position);
    field(o, "yaw", x.yaw);
}
static void give(Out& o, const nemi::lib::mechanics::RaceState& x) {
    field(o, "route", x.route);
    field(o, "racers", x.racers);
    field(o, "lastTick", x.lastTick);
    field(o, "initialized", x.initialized);
}
static void give(Out& o, const nemi::game::RaidLootTable& x) {
    field(o, "id", x.id);
    field(o, "rollsMin", x.rollsMin);
    field(o, "rollsMax", x.rollsMax);
    field(o, "entries", x.entries);
    field(o, "total", x.total);
}
static void give(Out& o, const nemi::game::RaidInteractDef& x) {
    field(o, "on", x.on);
    field(o, "hold", x.hold);
    field(o, "range", x.range);
    field(o, "loot", x.loot);
    field(o, "objective", x.objective);
    field(o, "fn", x.fn);
    field(o, "uses", x.uses);
    field(o, "cooldown", x.cooldown);
    field(o, "consume", x.consume);
    field(o, "single", x.single);
    field(o, "interruptOnDamage", x.interruptOnDamage);
    field(o, "leave", x.leave);
}
static void give(Out& o, const nemi::game::RaidObjectiveDef& x) {
    field(o, "id", x.id);
    field(o, "text", x.text);
    field(o, "kind", x.kind);
    field(o, "item", x.item);
    field(o, "type", x.type);
    field(o, "x", x.x);
    field(o, "z", x.z);
    field(o, "radius", x.radius);
    field(o, "count", x.count);
    field(o, "shared", x.shared);
    field(o, "required", x.required);
    field(o, "reward", x.reward);
}
static void give(Out& o, const nemi::game::RaidPointState& x) {
    field(o, "phase", x.phase);
    field(o, "until", x.until);
    field(o, "fill", x.fill);
    field(o, "used", x.used);
    field(o, "caller", x.caller);
    field(o, "x", x.x);
    field(o, "z", x.z);
}
static void give(Out& o, const nemi::game::RaidChannel& x) {
    field(o, "player", x.player);
    field(o, "point", x.point);
    field(o, "progress", x.progress);
}
static void give(Out& o, const nemi::game::ResurfaceQueue::Entry& x) {
    field(o, "type", x.type);
    field(o, "owner", x.owner);
    field(o, "at", x.at);
}
static void give(Out& o, const nemi::game::RoutesData& x) {
    field(o, "defs", x.defs);
    field(o, "lines", x.lines);
    field(o, "anchors", x.anchors);
    field(o, "blockers", x.blockers);
    field(o, "coverage", x.coverage);
    field(o, "screen", x.screen);
}
static void give(Out& o, const nemi::game::SensorSource& x) {
    field(o, "pos", x.pos);
    field(o, "radius", x.radius);
    field(o, "owner", x.owner);
}
static void give(Out& o, const nemi::game::SensorTypeDef& x) {
    field(o, "radar", x.radar);
    field(o, "sonar", x.sonar);
    field(o, "jammer", x.jammer);
    field(o, "stealth", x.stealth);
    field(o, "underwater", x.underwater);
    field(o, "underwaterWeapons", x.underwaterWeapons);
}
static void give(Out& o, const nemi::game::CarryResult& x) {
    field(o, "car", x.car);
    field(o, "patient", x.patient);
    field(o, "delivered", x.delivered);
    field(o, "exitX", x.exitX);
    field(o, "exitZ", x.exitZ);
    field(o, "tick", x.tick);
}
static void give(Out& o, const nemi::game::MapPathTelemetry& x) {
    field(o, "cellInvalidations", x.cellInvalidations);
    field(o, "flatHpa", x.flatHpa);
    field(o, "flowFull", x.flowFull);
    field(o, "flowCluster", x.flowCluster);
    field(o, "recentCellIds", x.recentCellIds);
    field(o, "lastHpaClusterIds", x.lastHpaClusterIds);
    field(o, "lastHpaLayer", x.lastHpaLayer);
}
static void give(Out& o, const nemi::fledge::MapTiles& x) {
    field(o, "of", x.of);
    field(o, "parts", x.parts);
    field(o, "first", x.first);
}
static void give(Out& o, const nemi::game::MapGrid::StepMaskKey& x) {
    field(o, "epoch", x.epoch);
    field(o, "w", x.w);
    field(o, "h", x.h);
    field(o, "hf", x.hf);
    field(o, "airSolid", x.airSolid);
    field(o, "valid", x.valid);
}
static void give(Out& o, const nemi::nav::PathRequestQueue<nemi::game::MapPathKey, std::vector<BasicVec3<Fixed>>, nemi::game::MapPathJob>& x) {
    field(o, "hits", x.hits);
    field(o, "misses", x.misses);
    field(o, "evictions", x.evictions);
    field(o, "stale", x.stale);
    field(o, "cfg_", x.cfg_);
    field(o, "pending_", x.pending_);
    field(o, "active_", x.active_);
    field(o, "nextId_", x.nextId_);
    field(o, "clock_", x.clock_);
}
static void give(Out& o, const nemi::game::TrafficData& x) {
    field(o, "rules", x.rules);
    field(o, "coldTripCatchUp", x.coldTripCatchUp);
    field(o, "base", x.base);
    field(o, "baseLimits", x.baseLimits);
    field(o, "net", x.net);
    field(o, "rows", x.rows);
    field(o, "noParking", x.noParking);
    field(o, "offset", x.offset);
    field(o, "walk", x.walk);
    field(o, "stripAt", x.stripAt);
    field(o, "strips", x.strips);
    field(o, "side", x.side);
    field(o, "stops", x.stops);
    field(o, "jbucket", x.jbucket);
    field(o, "bw", x.bw);
    field(o, "bh", x.bh);
    field(o, "places", x.places);
    field(o, "stations", x.stations);
    field(o, "lots", x.lots);
    field(o, "ring", x.ring);
    field(o, "deadEnd", x.deadEnd);
    field(o, "mpc", x.mpc);
    field(o, "mainIsland", x.mainIsland);
    field(o, "island", x.island);
    field(o, "lines", x.lines);
    field(o, "gangTargets", x.gangTargets);
    field(o, "stopCell", x.stopCell);
}
static void give(Out& o, const nemi::game::TrafficScratch& x) {
    field(o, "occupied", x.occupied);
    field(o, "sirens", x.sirens);
    field(o, "search", x.search);
}
static void give(Out& o, const nemi::game::TrafficLightProp& x) {
    field(o, "e", x.e);
    field(o, "junction", x.junction);
    field(o, "axis", x.axis);
    field(o, "shown", x.shown);
}
static void give(Out& o, const nemi::game::TrafficCitizen& x) {
    field(o, "type", x.type);
    field(o, "home", x.home);
    field(o, "work", x.work);
    field(o, "shift", x.shift);
    field(o, "state", x.state);
    field(o, "e", x.e);
    field(o, "from", x.from);
    field(o, "left", x.left);
    field(o, "eta", x.eta);
    field(o, "commute", x.commute);
    field(o, "leg", x.leg);
    field(o, "carType", x.carType);
    field(o, "car", x.car);
    field(o, "stopA", x.stopA);
    field(o, "stopB", x.stopB);
    field(o, "line", x.line);
    field(o, "school", x.school);
    field(o, "via", x.via);
    field(o, "held", x.held);
    field(o, "off", x.off);
    field(o, "journey", x.journey);
}
static void give(Out& o, const nemi::game::TrafficIncident& x) {
    field(o, "id", x.id);
    field(o, "kind", x.kind);
    field(o, "state", x.state);
    field(o, "pos", x.pos);
    field(o, "subject", x.subject);
    field(o, "offender", x.offender);
    field(o, "born", x.born);
    field(o, "assigned", x.assigned);
    field(o, "responder", x.responder);
    field(o, "victim", x.victim);
    field(o, "citizen", x.citizen);
    field(o, "fatal", x.fatal);
}
static void give(Out& o, const nemi::game::TrafficEvent& x) {
    field(o, "type", x.type);
    field(o, "unitType", x.unitType);
    field(o, "pos", x.pos);
    field(o, "a", x.a);
    field(o, "b", x.b);
    field(o, "blow", x.blow);
}
static void give(Out& o, const nemi::game::TrafficBlow& x) {
    field(o, "e", x.e);
    field(o, "damage", x.damage);
    field(o, "tick", x.tick);
}
static void give(Out& o, const nemi::game::TrafficPatient& x) {
    field(o, "type", x.type);
    field(o, "at", x.at);
    field(o, "release", x.release);
    field(o, "citizen", x.citizen);
}
static void give(Out& o, const nemi::game::TriggerRuntime& x) {
    field(o, "enabled", x.enabled);
    field(o, "fired", x.fired);
    field(o, "edge", x.edge);
    field(o, "inside", x.inside);
}
static void give(Out& o, const nemi::lib::mechanics::WaveRestWindow& x) {
    field(o, "start", x.start);
    field(o, "until", x.until);
}
static void give(Out& o, const nemi::game::ZoneStep& x) {
    field(o, "rect", x.rect);
    field(o, "stay", x.stay);
    field(o, "move", x.move);
    field(o, "next", x.next);
}
static void give(Out& o, const nemi::game::TimedRule& x) {
    field(o, "status", x.status);
    field(o, "slots", x.slots);
    field(o, "levelRes", x.levelRes);
}
static void give(Out& o, const nemi::game::ResourceLevels& x) {
    field(o, "res", x.res);
    field(o, "levels", x.levels);
}
static void give(Out& o, const nemi::game::VeterancyTable& x) {
    field(o, "xp", x.xp);
    field(o, "perLevel", x.perLevel);
    field(o, "set", x.set);
}
static void give(Out& o, const nemi::game::ResourceDef& x) {
    field(o, "id", x.id);
    field(o, "name", x.name);
    field(o, "kind", x.kind);
    field(o, "start", x.start);
    field(o, "storage", x.storage);
    field(o, "capped", x.capped);
    field(o, "field", x.field);
    field(o, "fieldRegrow", x.fieldRegrow);
    field(o, "fieldCellMax", x.fieldCellMax);
    field(o, "deficitProductionMult", x.deficitProductionMult);
    field(o, "deficitDisableTags", x.deficitDisableTags);
    field(o, "global", x.global);
    field(o, "convertTo", x.convertTo);
    field(o, "regen", x.regen);
    field(o, "convertRate", x.convertRate);
    field(o, "gainKill", x.gainKill);
    field(o, "gainCapture", x.gainCapture);
    field(o, "gainCaptured", x.gainCaptured);
    field(o, "gainUpgrade", x.gainUpgrade);
    field(o, "gainLost", x.gainLost);
    field(o, "gainDefended", x.gainDefended);
    field(o, "min", x.min);
    field(o, "hudLabelFormat", x.hudLabelFormat);
    field(o, "perUnitMods", x.perUnitMods);
}
static void give(Out& o, const nemi::game::UnitType& x) {
    field(o, "mech", x.mech);
    field(o, "id", x.id);
    field(o, "name", x.name);
    field(o, "tags", x.tags);
    field(o, "structure", x.structure);
    field(o, "walls", x.walls);
    field(o, "collider", x.collider);
    field(o, "maxHp", x.maxHp);
    field(o, "armor", x.armor);
    field(o, "armorType", x.armorType);
    field(o, "regen", x.regen);
    field(o, "invulnerable", x.invulnerable);
    field(o, "selectable", x.selectable);
    field(o, "radius", x.radius);
    field(o, "visionBlock", x.visionBlock);
    field(o, "eyeHeight", x.eyeHeight);
    field(o, "seesOver", x.seesOver);
    field(o, "mass", x.mass);
    field(o, "layer", x.layer);
    field(o, "pathLayer", x.pathLayer);
    field(o, "maxSlope", x.maxSlope);
    field(o, "speed", x.speed);
    field(o, "transitSpeed", x.transitSpeed);
    field(o, "footprintW", x.footprintW);
    field(o, "footprintH", x.footprintH);
    field(o, "bodyHeight", x.bodyHeight);
    field(o, "sight", x.sight);
    field(o, "weapons", x.weapons);
    field(o, "maxEnergy", x.maxEnergy);
    field(o, "energyRegen", x.energyRegen);
    field(o, "startEnergy", x.startEnergy);
    field(o, "abilities", x.abilities);
    field(o, "statuses", x.statuses);
    field(o, "level", x.level);
    field(o, "blocksLanes", x.blocksLanes);
    field(o, "hero", x.hero);
    field(o, "xpLevels", x.xpLevels);
    field(o, "perLevel", x.perLevel);
    field(o, "xpValue", x.xpValue);
    field(o, "bounty", x.bounty);
    field(o, "unique", x.unique);
    field(o, "members", x.members);
    field(o, "reinforceCost", x.reinforceCost);
    field(o, "reinforceTime", x.reinforceTime);
    field(o, "cost", x.cost);
    field(o, "buildTime", x.buildTime);
    field(o, "supplyUsed", x.supplyUsed);
    field(o, "supplyProvided", x.supplyProvided);
    field(o, "income", x.income);
    field(o, "storage", x.storage);
    field(o, "provides", x.provides);
    field(o, "consumes", x.consumes);
    field(o, "produces", x.produces);
    field(o, "researches", x.researches);
    field(o, "builds", x.builds);
    field(o, "buildMode", x.buildMode);
    field(o, "buildPower", x.buildPower);
    field(o, "gathers", x.gathers);
    field(o, "resourceNode", x.resourceNode);
    field(o, "resourceAmount", x.resourceAmount);
    field(o, "ownerOnly", x.ownerOnly);
    field(o, "dropoffMask", x.dropoffMask);
    field(o, "requires_", x.requires_);
    field(o, "chargesMax", x.chargesMax);
    field(o, "chargeInterval", x.chargeInterval);
    field(o, "warpField", x.warpField);
    field(o, "warpTime", x.warpTime);
    field(o, "placeOn", x.placeOn);
    field(o, "takesOverNode", x.takesOverNode);
    field(o, "terrainReq", x.terrainReq);
    field(o, "extendsBase", x.extendsBase);
    field(o, "creepRadius", x.creepRadius);
    field(o, "fieldSpawnRate", x.fieldSpawnRate);
    field(o, "fieldSpawnRes", x.fieldSpawnRes);
    field(o, "fieldSpawnRadius", x.fieldSpawnRadius);
    field(o, "deploysTo", x.deploysTo);
    field(o, "wreck", x.wreck);
    field(o, "sellable", x.sellable);
    field(o, "garrisonMax", x.garrisonMax);
    field(o, "spawnUnit", x.spawnUnit);
    field(o, "spawnInterval", x.spawnInterval);
    field(o, "capturable", x.capturable);
    field(o, "garrisonDefense", x.garrisonDefense);
    field(o, "garrisonDecay", x.garrisonDecay);
    field(o, "entersGarrison", x.entersGarrison);
    field(o, "captureTime", x.captureTime);
    field(o, "captureRadius", x.captureRadius);
    field(o, "victoryPoint", x.victoryPoint);
    field(o, "capturesRegion", x.capturesRegion);
    field(o, "leash", x.leash);
    field(o, "wanders", x.wanders);
    field(o, "wanderRadius", x.wanderRadius);
    field(o, "worker", x.worker);
    field(o, "countsForVictory", x.countsForVictory);
    field(o, "key", x.key);
    field(o, "waveUnit", x.waveUnit);
    field(o, "waveCount", x.waveCount);
    field(o, "upgrades", x.upgrades);
    field(o, "score", x.score);
    field(o, "digRate", x.digRate);
    field(o, "claimerTime", x.claimerTime);
    field(o, "claimRadius", x.claimRadius);
    field(o, "claimRate", x.claimRate);
    field(o, "claimedByTerritory", x.claimedByTerritory);
    field(o, "hasNeeds", x.hasNeeds);
    field(o, "needs", x.needs);
    field(o, "attractable", x.attractable);
    field(o, "attract", x.attract);
    field(o, "portalInterval", x.portalInterval);
    field(o, "portalPool", x.portalPool);
    field(o, "storeCapacity", x.storeCapacity);
    field(o, "recipe", x.recipe);
    field(o, "carrierCapacity", x.carrierCapacity);
    field(o, "trainFrom", x.trainFrom);
    field(o, "autoTrainUnit", x.autoTrainUnit);
    field(o, "autoTrainInterval", x.autoTrainInterval);
    field(o, "armor2", x.armor2);
    field(o, "classArmors", x.classArmors);
    field(o, "classMask", x.classMask);
    field(o, "shieldMax", x.shieldMax);
    field(o, "shieldRegen", x.shieldRegen);
    field(o, "shieldDelay", x.shieldDelay);
    field(o, "shieldArmor", x.shieldArmor);
    field(o, "maxGatherers", x.maxGatherers);
    field(o, "fieldId", x.fieldId);
    field(o, "fieldRadius", x.fieldRadius);
    field(o, "needsField", x.needsField);
    field(o, "queueSlots", x.queueSlots);
    field(o, "crewed", x.crewed);
    field(o, "crew", x.crew);
    field(o, "crewOpen", x.crewOpen);
    field(o, "crewAccepts", x.crewAccepts);
    field(o, "crews", x.crews);
    field(o, "infectBy", x.infectBy);
    field(o, "infectSpawn", x.infectSpawn);
    field(o, "infectCount", x.infectCount);
    field(o, "eats", x.eats);
    field(o, "resurface", x.resurface);
    field(o, "onDeath", x.onDeath);
    field(o, "upgradeGarrison", x.upgradeGarrison);
    field(o, "captureAs", x.captureAs);
    field(o, "garrisonKeep", x.garrisonKeep);
    field(o, "clash", x.clash);
    field(o, "playerMods", x.playerMods);
    field(o, "playerModsMax", x.playerModsMax);
    field(o, "playerModsByCount", x.playerModsByCount);
    field(o, "learnAt", x.learnAt);
    field(o, "costGrowth", x.costGrowth);
    field(o, "crushTags", x.crushTags);
    field(o, "factionMask", x.factionMask);
    field(o, "autoTrainAdvance", x.autoTrainAdvance);
    field(o, "requiresRegions", x.requiresRegions);
    field(o, "ownsRegion", x.ownsRegion);
    field(o, "deathFieldRes", x.deathFieldRes);
    field(o, "deathFieldRadius", x.deathFieldRadius);
    field(o, "deathFieldAmount", x.deathFieldAmount);
    field(o, "foundation", x.foundation);
    field(o, "weathers", x.weathers);
    field(o, "trap", x.trap);
    field(o, "fieldEmit", x.fieldEmit);
    field(o, "view", x.view);
    field(o, "cardSlot", x.cardSlot);
    field(o, "hotkey", x.hotkey);
}
static void give(Out& o, const nemi::game::TechDef& x) {
    field(o, "id", x.id);
    field(o, "name", x.name);
    field(o, "cost", x.cost);
    field(o, "levels", x.levels);
    field(o, "costGrowth", x.costGrowth);
    field(o, "time", x.time);
    field(o, "requires_", x.requires_);
    field(o, "effects", x.effects);
    field(o, "requiresAnyCount", x.requiresAnyCount);
    field(o, "requiresAny", x.requiresAny);
    field(o, "cardSlot", x.cardSlot);
    field(o, "hotkey", x.hotkey);
}
static void give(Out& o, const nemi::game::FactionDef& x) {
    field(o, "id", x.id);
    field(o, "name", x.name);
    field(o, "start", x.start);
}
static void give(Out& o, const nemi::game::UpkeepTier& x) {
    field(o, "supply", x.supply);
    field(o, "gatherMult", x.gatherMult);
    field(o, "resMask", x.resMask);
    field(o, "incomeMult", x.incomeMult);
}
static void give(Out& o, const nemi::game::Amount& x) {
    field(o, "res", x.res);
    field(o, "value", x.value);
}
static void give(Out& o, const nemi::game::DiggableDef& x) {
    field(o, "ch", x.ch);
    field(o, "hardness", x.hardness);
    field(o, "yields", x.yields);
    field(o, "infinite", x.infinite);
    field(o, "fortifiable", x.fortifiable);
}
static void give(Out& o, const nemi::game::RoomDef& x) {
    field(o, "id", x.id);
    field(o, "name", x.name);
    field(o, "cost", x.cost);
    field(o, "supply", x.supply);
    field(o, "income", x.income);
    field(o, "storage", x.storage);
    field(o, "provides", x.provides);
    field(o, "workYield", x.workYield);
    field(o, "workCost", x.workCost);
    field(o, "workXp", x.workXp);
    field(o, "view", x.view);
}
static void give(Out& o, const nemi::game::PlayerAbilityDef& x) {
    field(o, "id", x.id);
    field(o, "name", x.name);
    field(o, "cost", x.cost);
    field(o, "cooldown", x.cooldown);
    field(o, "initialCooldown", x.initialCooldown);
    field(o, "chargesMax", x.chargesMax);
    field(o, "rearmCost", x.rearmCost);
    field(o, "rearmTime", x.rearmTime);
    field(o, "target", x.target);
    field(o, "effects", x.effects);
    field(o, "payload", x.payload);
    field(o, "castTime", x.castTime);
    field(o, "requires_", x.requires_);
    field(o, "passive", x.passive);
    field(o, "status", x.status);
    field(o, "autoEvery", x.autoEvery);
    field(o, "smart", x.smart);
    field(o, "levels", x.levels);
}
static void give(Out& o, const nemi::game::StatusDef& x) {
    field(o, "id", x.id);
    field(o, "name", x.name);
    field(o, "tags", x.tags);
    field(o, "flags", x.flags);
    field(o, "mods", x.mods);
    field(o, "tickAmount", x.tickAmount);
    field(o, "tickDamageType", x.tickDamageType);
    field(o, "tickInterval", x.tickInterval);
    field(o, "tickPayload", x.tickPayload);
    field(o, "shield", x.shield);
    field(o, "stacking", x.stacking);
    field(o, "maxStacks", x.maxStacks);
    field(o, "onExpire", x.onExpire);
    field(o, "onCaptured", x.onCaptured);
    field(o, "onHit", x.onHit);
    field(o, "incomeMult", x.incomeMult);
    field(o, "garrisonPerSecond", x.garrisonPerSecond);
    field(o, "sendShare", x.sendShare);
    field(o, "captureSent", x.captureSent);
    field(o, "view", x.view);
    field(o, "spreadChance", x.spreadChance);
    field(o, "slots", x.slots);
    field(o, "onSpawn", x.onSpawn);
    field(o, "endOnCapture", x.endOnCapture);
    field(o, "commandable", x.commandable);
    field(o, "commandCapture", x.commandCapture);
    field(o, "commandPercent", x.commandPercent);
    field(o, "transfer", x.transfer);
    field(o, "transferGrab", x.transferGrab);
    field(o, "transferFill", x.transferFill);
    field(o, "transferSpeed", x.transferSpeed);
    field(o, "transferPercent", x.transferPercent);
    field(o, "collect", x.collect);
    field(o, "collectAdd", x.collectAdd);
    field(o, "hitCap", x.hitCap);
    field(o, "endWhenEmpty", x.endWhenEmpty);
    field(o, "deathGain", x.deathGain);
}
static void give(Out& o, const nemi::game::FlowFieldRules& x) {
    field(o, "minGroup", x.minGroup);
    field(o, "minCells", x.minCells);
    field(o, "waves", x.waves);
    field(o, "spread", x.spread);
    field(o, "maxFields", x.maxFields);
    field(o, "budgetMB", x.budgetMB);
}
static void give(Out& o, const nemi::game::TrapDef& x) {
    field(o, "radius", x.radius);
    field(o, "filter", x.filter);
    field(o, "payload", x.payload);
    field(o, "charges", x.charges);
    field(o, "rearm", x.rearm);
    field(o, "armTime", x.armTime);
    field(o, "hidden", x.hidden);
    field(o, "revealFor", x.revealFor);
    field(o, "removeWhenEmpty", x.removeWhenEmpty);
}
static void give(Out& o, const nemi::game::GridFieldDef& x) {
    field(o, "id", x.id);
    field(o, "fixed", x.fixed);
    field(o, "resolution", x.resolution);
    field(o, "def", x.def);
    field(o, "min", x.min);
    field(o, "max", x.max);
    field(o, "perPlayer", x.perPlayer);
    field(o, "kernels", x.kernels);
    field(o, "effects", x.effects);
    field(o, "view", x.view);
    field(o, "initial", x.initial);
}
static void give(Out& o, const nemi::game::TriggerDef& x) {
    field(o, "id", x.id);
    field(o, "once", x.once);
    field(o, "enabled", x.enabled);
    field(o, "forEachPlayer", x.forEachPlayer);
    field(o, "event", x.event);
    field(o, "seconds", x.seconds);
    field(o, "area", x.area);
    field(o, "filter", x.filter);
    field(o, "player", x.player);
    field(o, "index", x.index);
    field(o, "name", x.name);
    field(o, "cmp", x.cmp);
    field(o, "value", x.value);
    field(o, "conditions", x.conditions);
    field(o, "actions", x.actions);
}
static void give(Out& o, const nemi::lib::mechanics::SearchState& x) {
    field(o, "active", x.active);
    field(o, "target", x.target);
    field(o, "lastKnown", x.lastKnown);
    field(o, "points", x.points);
    field(o, "next", x.next);
    field(o, "startedAt", x.startedAt);
    field(o, "deadline", x.deadline);
}
static void give(Out& o, const nemi::game::DeformationPoint& x) {
    field(o, "x", x.x);
    field(o, "y", x.y);
    field(o, "z", x.z);
    field(o, "radius", x.radius);
    field(o, "dx", x.dx);
    field(o, "dy", x.dy);
    field(o, "dz", x.dz);
    field(o, "strength", x.strength);
}
static void give(Out& o, const nemi::vehicles::DriveRules& x) {
    field(o, "enabled", x.enabled);
    field(o, "metersPerCell", x.metersPerCell);
    field(o, "enterRange", x.enterRange);
    field(o, "exitSpeed", x.exitSpeed);
    field(o, "controls", x.controls);
    field(o, "crashMinSpeed", x.crashMinSpeed);
    field(o, "crashDamage", x.crashDamage);
    field(o, "restitution", x.restitution);
    field(o, "runOverMinSpeed", x.runOverMinSpeed);
    field(o, "runOverDamage", x.runOverDamage);
    field(o, "wreckDamage", x.wreckDamage);
    field(o, "doorTicks", x.doorTicks);
    field(o, "doorSeconds", x.doorSeconds);
    field(o, "surfaces", x.surfaces);
    field(o, "vehicles", x.vehicles);
}
static void give(Out& o, const nemi::game::EncAttack& x) {
    field(o, "id", x.id);
    field(o, "statuses", x.statuses);
    field(o, "damageType", x.damageType);
    field(o, "ability", x.ability);
    field(o, "reach", x.reach);
    field(o, "decal", x.decal);
}
static void give(Out& o, const nemi::lib::mechanics::TelegraphDef& x) {
    field(o, "id", x.id);
    field(o, "area", x.area);
    field(o, "anchor", x.anchor);
    field(o, "offset", x.offset);
    field(o, "windup", x.windup);
    field(o, "active", x.active);
    field(o, "recovery", x.recovery);
    field(o, "interval", x.interval);
    field(o, "cooldown", x.cooldown);
    field(o, "damage", x.damage);
    field(o, "damageMin", x.damageMin);
    field(o, "falloff", x.falloff);
    field(o, "oncePerTarget", x.oncePerTarget);
    field(o, "trackAim", x.trackAim);
    field(o, "sweep", x.sweep);
    field(o, "cancelOnSourceDeath", x.cancelOnSourceDeath);
    field(o, "friendlyFire", x.friendlyFire);
    field(o, "minRange", x.minRange);
    field(o, "maxRange", x.maxRange);
    field(o, "statuses", x.statuses);
}
static void give(Out& o, const nemi::game::EncBossDef& x) {
    field(o, "type", x.type);
    field(o, "engage", x.engage);
    field(o, "lose", x.lose);
    field(o, "approach", x.approach);
    field(o, "immune", x.immune);
    field(o, "weaponDamage", x.weaponDamage);
}
static void give(Out& o, const nemi::lib::mechanics::BossDef& x) {
    field(o, "id", x.id);
    field(o, "archetype", x.archetype);
    field(o, "phases", x.phases);
    field(o, "enrage", x.enrage);
}
static void give(Out& o, const nemi::game::EncMobDef& x) {
    field(o, "type", x.type);
    field(o, "cfg", x.cfg);
    field(o, "attack", x.attack);
    field(o, "think", x.think);
    field(o, "flowDistance", x.flowDistance);
    field(o, "preferTags", x.preferTags);
    field(o, "preferRange", x.preferRange);
}
static void give(Out& o, const nemi::lib::mechanics::EncounterRequest& x) {
    field(o, "window", x.window);
    field(o, "participant", x.participant);
    field(o, "boss", x.boss);
    field(o, "entity", x.entity);
    field(o, "spawnedAt", x.spawnedAt);
    field(o, "breatherUntil", x.breatherUntil);
    field(o, "spawned", x.spawned);
    field(o, "defeated", x.defeated);
    field(o, "cancelled", x.cancelled);
}
static void give(Out& o, const nemi::game::EnvWeatherDef& x) {
    field(o, "rain", x.rain);
    field(o, "snow", x.snow);
    field(o, "lightning", x.lightning);
    field(o, "blizzard", x.blizzard);
    field(o, "winter", x.winter);
    field(o, "puddlesFill", x.puddlesFill);
    field(o, "puddlesDry", x.puddlesDry);
    field(o, "rainWait", x.rainWait);
    field(o, "noRainWait", x.noRainWait);
    field(o, "snowRestore", x.snowRestore);
    field(o, "snowWait", x.snowWait);
    field(o, "snowFillChance", x.snowFillChance);
    field(o, "snowFillMin", x.snowFillMin);
    field(o, "snowFillMax", x.snowFillMax);
    field(o, "blizzardWait", x.blizzardWait);
    field(o, "blizzardFill", x.blizzardFill);
    field(o, "blizzardKillSpeed", x.blizzardKillSpeed);
    field(o, "blizzardSpeed", x.blizzardSpeed);
    field(o, "blizzardResistMin", x.blizzardResistMin);
    field(o, "blizzardResistMax", x.blizzardResistMax);
    field(o, "lightningKillTime", x.lightningKillTime);
    field(o, "lightningRange", x.lightningRange);
    field(o, "lightningTime", x.lightningTime);
    field(o, "lightningWait", x.lightningWait);
    field(o, "lightningKillChance", x.lightningKillChance);
    field(o, "lightningStructureKill", x.lightningStructureKill);
    field(o, "burnId", x.burnId);
    field(o, "rainSpread", x.rainSpread);
    field(o, "blizzardVar", x.blizzardVar);
    field(o, "burnField", x.burnField);
    field(o, "burnValue", x.burnValue);
    field(o, "burnRadius", x.burnRadius);
}
static void give(Out& o, const nemi::game::EnvWindDef& x) {
    field(o, "enabled", x.enabled);
    field(o, "idleMin", x.idleMin);
    field(o, "idleMax", x.idleMax);
    field(o, "blowMin", x.blowMin);
    field(o, "blowMax", x.blowMax);
    field(o, "forceMin", x.forceMin);
    field(o, "forceMax", x.forceMax);
}
static void give(Out& o, const nemi::game::EnvFogDef& x) {
    field(o, "memory", x.memory);
    field(o, "startSize", x.startSize);
    field(o, "startTime", x.startTime);
}
static void give(Out& o, const nemi::game::StockpileDef& x) {
    field(o, "max", x.max);
    field(o, "time", x.time);
    field(o, "cost", x.cost);
    field(o, "abilities", x.abilities);
}
static void give(Out& o, const nemi::game::InterceptDef& x) {
    field(o, "radius", x.radius);
    field(o, "tags", x.tags);
}
static void give(Out& o, const nemi::lib::mechanics::PerkDefinitions& x) {
    field(o, "stats", x.stats);
    field(o, "perks", x.perks);
    field(o, "units", x.units);
    field(o, "deck", x.deck);
    field(o, "xpToNext", x.xpToNext);
    field(o, "xpCurve", x.xpCurve);
    field(o, "defaultVariants", x.defaultVariants);
    field(o, "levels", x.levels);
    field(o, "killXp", x.killXp);
    field(o, "preferNewRecruitAtLevel", x.preferNewRecruitAtLevel);
    field(o, "recruitWeight", x.recruitWeight);
    field(o, "recruitAiPriority", x.recruitAiPriority);
}
static void give(Out& o, const nemi::lib::mechanics::PerkConfig& x) {
    field(o, "choices", x.choices);
    field(o, "rerolls", x.rerolls);
    field(o, "maxLevel", x.maxLevel);
    field(o, "maxRecruitsPerSlot", x.maxRecruitsPerSlot);
    field(o, "maxSquad", x.maxSquad);
    field(o, "rerollAvoidsRepeat", x.rerollAvoidsRepeat);
    field(o, "xpGrowth", x.xpGrowth);
}
static void give(Out& o, const nemi::lib::mechanics::PlayerProgress& x) {
    field(o, "deck", x.deck);
    field(o, "xp", x.xp);
    field(o, "xpRemainderMilli", x.xpRemainderMilli);
    field(o, "level", x.level);
    field(o, "offer", x.offer);
    field(o, "mods", x.mods);
    field(o, "nextOccurrence", x.nextOccurrence);
    field(o, "recruits", x.recruits);
}
static void give(Out& o, const nemi::lib::mechanics::XpOrb& x) {
    field(o, "id", x.id);
    field(o, "owner", x.owner);
    field(o, "value", x.value);
    field(o, "position", x.position);
    field(o, "spawnedAt", x.spawnedAt);
    field(o, "readyAt", x.readyAt);
    field(o, "target", x.target);
    field(o, "speed", x.speed);
}
static void give(Out& o, const nemi::lib::mechanics::SummonPointState& x) {
    field(o, "occupant", x.occupant);
    field(o, "progress", x.progress);
    field(o, "readyAt", x.readyAt);
    field(o, "used", x.used);
    field(o, "pending", x.pending);
}
static void give(Out& o, const nemi::lib::mechanics::AllyRecord& x) {
    field(o, "entity", x.entity);
    field(o, "owner", x.owner);
    field(o, "unit", x.unit);
    field(o, "slot", x.slot);
    field(o, "spawnedAt", x.spawnedAt);
    field(o, "expiresAt", x.expiresAt);
    field(o, "alive", x.alive);
    field(o, "acquired", x.acquired);
}
static void give(Out& o, const nemi::lib::mechanics::PlayerSummons& x) {
    field(o, "charges", x.charges);
    field(o, "nextChargeAt", x.nextChargeAt);
}
static void give(Out& o, const nemi::lib::mechanics::RouteState& x) {
    field(o, "racers", x.racers);
    field(o, "finishers", x.finishers);
    field(o, "lastTick", x.lastTick);
    field(o, "initialized", x.initialized);
}
static void give(Out& o, const nemi::lib::bots::RaceBotState& x) {
    field(o, "segment", x.segment);
    field(o, "lastTick", x.lastTick);
    field(o, "lane", x.lane);
    field(o, "laneTarget", x.laneTarget);
    field(o, "overtaking", x.overtaking);
    field(o, "initialized", x.initialized);
}
static void give(Out& o, const nemi::lib::mechanics::RaceStanding& x) {
    field(o, "racer", x.racer);
    field(o, "place", x.place);
    field(o, "lap", x.lap);
    field(o, "nextCheckpoint", x.nextCheckpoint);
    field(o, "distanceToNext", x.distanceToNext);
    field(o, "finished", x.finished);
    field(o, "wrongWay", x.wrongWay);
}
static void give(Out& o, const nemi::game::ScreenDef& x) {
    field(o, "enabled", x.enabled);
    field(o, "size", x.size);
    field(o, "center", x.center);
    field(o, "left", x.left);
    field(o, "right", x.right);
    field(o, "top", x.top);
    field(o, "bottom", x.bottom);
    field(o, "smooth", x.smooth);
}
static void give(Out& o, const nemi::game::GroundItem& x) {
    field(o, "pos", x.pos);
    field(o, "item", x.item);
    field(o, "charges", x.charges);
}
static void give(Out& o, const nemi::game::MechState::Objective& x) {
    field(o, "id", x.id);
    field(o, "text", x.text);
    field(o, "state", x.state);
    field(o, "player", x.player);
    field(o, "primary", x.primary);
}
static void give(Out& o, const nemi::game::MechState::Dialog& x) {
    field(o, "speaker", x.speaker);
    field(o, "portrait", x.portrait);
    field(o, "voice", x.voice);
    field(o, "text", x.text);
    field(o, "duration", x.duration);
}
static void give(Out& o, const nemi::game::Bounty& x) {
    field(o, "pos", x.pos);
    field(o, "target", x.target);
    field(o, "player", x.player);
    field(o, "res", x.res);
    field(o, "reward", x.reward);
}
static void give(Out& o, const nemi::game::RoundUnit& x) {
    field(o, "owner", x.owner);
    field(o, "type", x.type);
    field(o, "pos", x.pos);
}
static void give(Out& o, const nemi::game::MapPathWorkCounter& x) {
    field(o, "calls", x.calls);
    field(o, "items", x.items);
    field(o, "lastNs", x.lastNs);
    field(o, "totalNs", x.totalNs);
}
static void give(Out& o, const nemi::game::TileDoors& x) {
    field(o, "layer", x.layer);
    field(o, "doors", x.doors);
}
static void give(Out& o, const nemi::game::FlowField& x) {
    field(o, "goal", x.goal);
    field(o, "radius", x.radius);
    field(o, "layer", x.layer);
    field(o, "clear", x.clear);
    field(o, "hier", x.hier);
    field(o, "stamp", x.stamp);
    field(o, "lastUse", x.lastUse);
    field(o, "refs", x.refs);
    field(o, "seeds", x.seeds);
    field(o, "built", x.built);
    field(o, "value", x.value);
    field(o, "dir", x.dir);
    field(o, "started", x.started);
    field(o, "doors", x.doors);
    field(o, "blockOf", x.blockOf);
    field(o, "blockVal", x.blockVal);
    field(o, "blockDir", x.blockDir);
    field(o, "blockSeedHash", x.blockSeedHash);
    field(o, "blockStamp", x.blockStamp);
    field(o, "blockBuilt", x.blockBuilt);
}
static void give(Out& o, const nemi::game::MapGrid::NavLayer& x) {
    field(o, "layer", x.layer);
    field(o, "mesh", x.mesh);
}
static void give(Out& o, const nemi::game::MapGrid::HybridLayer& x) {
    field(o, "layer", x.layer);
    field(o, "clear", x.clear);
    field(o, "legs", x.legs);
}
static void give(Out& o, const nemi::game::MapGrid::StepMaskCache& x) {
    field(o, "layer", x.layer);
    field(o, "slopeLimit", x.slopeLimit);
    field(o, "dx0", x.dx0);
    field(o, "dy0", x.dy0);
    field(o, "dx1", x.dx1);
    field(o, "dy1", x.dy1);
    field(o, "dirtyCells", x.dirtyCells);
    field(o, "full", x.full);
    field(o, "pass", x.pass);
    field(o, "ramp", x.ramp);
    field(o, "mask", x.mask);
}
static void give(Out& o, const nemi::nav::PathQueueConfig& x) {
    field(o, "budgetPerTick", x.budgetPerTick);
    field(o, "agingTicks", x.agingTicks);
    field(o, "cacheEntries", x.cacheEntries);
    field(o, "maxActive", x.maxActive);
}
static void give(Out& o, const nemi::game::StaticColliders::Item& x) {
    field(o, "p", x.p);
    field(o, "r", x.r);
    field(o, "layer", x.layer);
}
static void give(Out& o, const nemi::game::RouteWalk& x) {
    field(o, "base", x.base);
    field(o, "jitter", x.jitter);
    field(o, "alpha", x.alpha);
}
static void give(Out& o, const nemi::game::SendGroup& x) {
    field(o, "id", x.id);
    field(o, "from", x.from);
    field(o, "to", x.to);
    field(o, "owner", x.owner);
    field(o, "need", x.need);
    field(o, "spawned", x.spawned);
    field(o, "rowDist", x.rowDist);
    field(o, "flying", x.flying);
    field(o, "payer", x.payer);
}
static void give(Out& o, const nemi::game::ModePoint& x) {
    field(o, "e", x.e);
    field(o, "kind", x.kind);
    field(o, "lastOwner", x.lastOwner);
    field(o, "hold", x.hold);
}
static void give(Out& o, const nemi::game::TrafficRules& x) {
    field(o, "enabled", x.enabled);
    field(o, "roadTiles", x.roadTiles);
    field(o, "roadNetwork", x.roadNetwork);
    field(o, "net", x.net);
    field(o, "cars", x.cars);
    field(o, "maxCars", x.maxCars);
    field(o, "carOwner", x.carOwner);
    field(o, "spawnMin", x.spawnMin);
    field(o, "spawnMax", x.spawnMax);
    field(o, "despawn", x.despawn);
    field(o, "speedMin", x.speedMin);
    field(o, "speedMax", x.speedMax);
    field(o, "turnSpeed", x.turnSpeed);
    field(o, "decel", x.decel);
    field(o, "gap", x.gap);
    field(o, "straight", x.straight);
    field(o, "turn", x.turn);
    field(o, "driver", x.driver);
    field(o, "buses", x.buses);
    field(o, "maxBuses", x.maxBuses);
    field(o, "stopTypes", x.stopTypes);
    field(o, "autoStops", x.autoStops);
    field(o, "busMin", x.busMin);
    field(o, "busMax", x.busMax);
    field(o, "dwellMin", x.dwellMin);
    field(o, "dwellMax", x.dwellMax);
    field(o, "passengers", x.passengers);
    field(o, "lineDefs", x.lineDefs);
    field(o, "autoLines", x.autoLines);
    field(o, "busDepot", x.busDepot);
    field(o, "busDepots", x.busDepots);
    field(o, "busCrew", x.busCrew);
    field(o, "emergency", x.emergency);
    field(o, "wideRoadTypes", x.wideRoadTypes);
    field(o, "maxEmergency", x.maxEmergency);
    field(o, "emMin", x.emMin);
    field(o, "emMax", x.emMax);
    field(o, "emIntervalMin", x.emIntervalMin);
    field(o, "emIntervalMax", x.emIntervalMax);
    field(o, "yieldRadius", x.yieldRadius);
    field(o, "signals", x.signals);
    field(o, "timing", x.timing);
    field(o, "greenS", x.greenS);
    field(o, "yellowS", x.yellowS);
    field(o, "allRedS", x.allRedS);
    field(o, "walkS", x.walkS);
    field(o, "offsetMode", x.offsetMode);
    field(o, "light", x.light);
    field(o, "placeLights", x.placeLights);
    field(o, "lightRadius", x.lightRadius);
    field(o, "walkTiles", x.walkTiles);
    field(o, "people", x.people);
    field(o, "maxPeople", x.maxPeople);
    field(o, "peopleOwner", x.peopleOwner);
    field(o, "peopleMin", x.peopleMin);
    field(o, "peopleMax", x.peopleMax);
    field(o, "peopleDespawn", x.peopleDespawn);
    field(o, "peopleGrace", x.peopleGrace);
    field(o, "routeMin", x.routeMin);
    field(o, "routeMax", x.routeMax);
    field(o, "pauseMin", x.pauseMin);
    field(o, "pauseMax", x.pauseMax);
    field(o, "side", x.side);
    field(o, "panicRadius", x.panicRadius);
    field(o, "panicSeconds", x.panicSeconds);
    field(o, "panicSpeed", x.panicSpeed);
    field(o, "population", x.population);
    field(o, "gangs", x.gangs);
    field(o, "services", x.services);
    field(o, "incidents", x.incidents);
    field(o, "driverPerson", x.driverPerson);
}
static void give(Out& o, const nemi::lib::mechanics::TrafficNet& x) {
    field(o, "w", x.w);
    field(o, "h", x.h);
    field(o, "cfg", x.cfg);
    field(o, "pieces", x.pieces);
    field(o, "junctions", x.junctions);
    field(o, "pieceAt", x.pieceAt);
    field(o, "junctionAt", x.junctionAt);
}
static void give(Out& o, const nemi::fledge::StreetRows& x) {
    field(o, "roads", x.roads);
    field(o, "junctions", x.junctions);
    field(o, "links", x.links);
    field(o, "ends", x.ends);
    field(o, "rings", x.rings);
    field(o, "points", x.points);
    field(o, "at", x.at);
    field(o, "shape", x.shape);
}
static void give(Out& o, const nemi::lib::mechanics::TrafficWalkSearch& x) {
    field(o, "seen", x.seen);
    field(o, "g", x.g);
    field(o, "parent", x.parent);
    field(o, "stamp", x.stamp);
}
static void give(Out& o, const nemi::game::ItemDef& x) {
    field(o, "id", x.id);
    field(o, "name", x.name);
    field(o, "cost", x.cost);
    field(o, "mods", x.mods);
    field(o, "heal", x.heal);
    field(o, "energy", x.energy);
    field(o, "status", x.status);
    field(o, "statusDuration", x.statusDuration);
    field(o, "charges", x.charges);
    field(o, "consumable", x.consumable);
}
static void give(Out& o, const nemi::game::CycleDef& x) {
    field(o, "id", x.id);
    field(o, "length", x.length);
    field(o, "offset", x.offset);
    field(o, "phases", x.phases);
}
static void give(Out& o, const nemi::game::HazardDef& x) {
    field(o, "field", x.field);
    field(o, "area", x.area);
    field(o, "status", x.status);
    field(o, "damage", x.damage);
    field(o, "tags", x.tags);
    field(o, "layers", x.layers);
}
static void give(Out& o, const nemi::game::MechType& x) {
    field(o, "stance", x.stance);
    field(o, "stanceSet", x.stanceSet);
    field(o, "retreatPoint", x.retreatPoint);
    field(o, "cargoSize", x.cargoSize);
    field(o, "transport", x.transport);
    field(o, "detects", x.detects);
    field(o, "toggles", x.toggles);
    field(o, "veterancy", x.veterancy);
    field(o, "vetTable", x.vetTable);
    field(o, "killXp", x.killXp);
    field(o, "wall", x.wall);
    field(o, "gate", x.gate);
    field(o, "bridge", x.bridge);
    field(o, "tunnel", x.tunnel);
    field(o, "ammo", x.ammo);
    field(o, "dockSlots", x.dockSlots);
    field(o, "rearmTime", x.rearmTime);
    field(o, "mergeWith", x.mergeWith);
    field(o, "mergeResult", x.mergeResult);
    field(o, "splitType", x.splitType);
    field(o, "splitCount", x.splitCount);
    field(o, "market", x.market);
    field(o, "tradeRate", x.tradeRate);
    field(o, "inventorySlots", x.inventorySlots);
    field(o, "shopItems", x.shopItems);
    field(o, "shopRadius", x.shopRadius);
    field(o, "drops", x.drops);
    field(o, "givesCover", x.givesCover);
    field(o, "arcs", x.arcs);
    field(o, "arcSide", x.arcSide);
    field(o, "arcRear", x.arcRear);
    field(o, "suppress", x.suppress);
    field(o, "turretRate", x.turretRate);
    field(o, "crater", x.crater);
    field(o, "infect", x.infect);
    field(o, "ruins", x.ruins);
    field(o, "crushDamage", x.crushDamage);
    field(o, "crushTags", x.crushTags);
    field(o, "staff", x.staff);
    field(o, "growUnit", x.growUnit);
    field(o, "growInterval", x.growInterval);
    field(o, "growCost", x.growCost);
    field(o, "autonomous", x.autonomous);
    field(o, "powerField", x.powerField);
    field(o, "needsPower", x.needsPower);
    field(o, "infectSpawn", x.infectSpawn);
    field(o, "infectCount", x.infectCount);
    field(o, "moraleMax", x.moraleMax);
    field(o, "chargeBonus", x.chargeBonus);
    field(o, "chargeRun", x.chargeRun);
    field(o, "chargeShock", x.chargeShock);
    field(o, "chargeCooldown", x.chargeCooldown);
    field(o, "supplyRadius", x.supplyRadius);
    field(o, "beltSpeed", x.beltSpeed);
    field(o, "beltAccepts", x.beltAccepts);
    field(o, "outRes", x.outRes);
    field(o, "outAmount", x.outAmount);
    field(o, "outInterval", x.outInterval);
    field(o, "craftIn", x.craftIn);
    field(o, "craftOut", x.craftOut);
    field(o, "craftTime", x.craftTime);
    field(o, "altMin", x.altMin);
    field(o, "altMax", x.altMax);
    field(o, "altClimb", x.altClimb);
    field(o, "altStart", x.altStart);
}
static void give(Out& o, const nemi::game::NeedsDef& x) {
    field(o, "hunger", x.hunger);
    field(o, "sleep", x.sleep);
    field(o, "payInterval", x.payInterval);
    field(o, "pay", x.pay);
    field(o, "works", x.works);
    field(o, "workTime", x.workTime);
    field(o, "happyStart", x.happyStart);
    field(o, "unmetRate", x.unmetRate);
    field(o, "recovery", x.recovery);
    field(o, "slapLoss", x.slapLoss);
    field(o, "unpaidLoss", x.unpaidLoss);
    field(o, "leaveBelow", x.leaveBelow);
    field(o, "leaveAfter", x.leaveAfter);
}
static void give(Out& o, const nemi::game::AttractDef& x) {
    field(o, "rooms", x.rooms);
    field(o, "resources", x.resources);
    field(o, "weight", x.weight);
}
static void give(Out& o, const nemi::game::RecipeDef& x) {
    field(o, "enabled", x.enabled);
    field(o, "in", x.in);
    field(o, "out", x.out);
    field(o, "time", x.time);
    field(o, "fromRes", x.fromRes);
    field(o, "radius", x.radius);
    field(o, "buffer", x.buffer);
}
static void give(Out& o, const nemi::game::EffectDef& x) {
    field(o, "kind", x.kind);
    field(o, "amount", x.amount);
    field(o, "amountMax", x.amountMax);
    field(o, "randomAmount", x.randomAmount);
    field(o, "chainFx", x.chainFx);
    field(o, "useWeaponDamage", x.useWeaponDamage);
    field(o, "weaponDamage", x.weaponDamage);
    field(o, "weaponIndex", x.weaponIndex);
    field(o, "percent", x.percent);
    field(o, "radius", x.radius);
    field(o, "duration", x.duration);
    field(o, "chance", x.chance);
    field(o, "damageType", x.damageType);
    field(o, "mod", x.mod);
    field(o, "spawnType", x.spawnType);
    field(o, "count", x.count);
    field(o, "limit", x.limit);
    field(o, "enemies", x.enemies);
    field(o, "allies", x.allies);
    field(o, "filter", x.filter);
    field(o, "status", x.status);
    field(o, "payload", x.payload);
    field(o, "delivery", x.delivery);
    field(o, "resource", x.resource);
    field(o, "transfer", x.transfer);
    field(o, "gain", x.gain);
    field(o, "toType", x.toType);
    field(o, "keepChance", x.keepChance);
    field(o, "levelDelta", x.levelDelta);
    field(o, "dispelTags", x.dispelTags);
    field(o, "dispelFrom", x.dispelFrom);
    field(o, "mode", x.mode);
    field(o, "fake", x.fake);
    field(o, "ofLost", x.ofLost);
    field(o, "fromCaster", x.fromCaster);
    field(o, "killTags", x.killTags);
    field(o, "tpFrom", x.tpFrom);
    field(o, "tpTo", x.tpTo);
    field(o, "scriptFn", x.scriptFn);
    field(o, "scriptArgs", x.scriptArgs);
    field(o, "fieldName", x.fieldName);
    field(o, "field", x.field);
    field(o, "fieldOp", x.fieldOp);
    field(o, "fieldAmount", x.fieldAmount);
    field(o, "fieldValue", x.fieldValue);
    field(o, "budget", x.budget);
    field(o, "areaRadius", x.areaRadius);
    field(o, "levels", x.levels);
    field(o, "levelsMax", x.levelsMax);
    field(o, "slotMask", x.slotMask);
    field(o, "durationMax", x.durationMax);
    field(o, "every", x.every);
    field(o, "runTo", x.runTo);
    field(o, "maxPoints", x.maxPoints);
    field(o, "targetChance", x.targetChance);
    field(o, "swapType", x.swapType);
}
static void give(Out& o, const nemi::game::TargetFilter& x) {
    field(o, "shape", x.shape);
    field(o, "width", x.width);
    field(o, "angle", x.angle);
    field(o, "ring", x.ring);
    field(o, "enemies", x.enemies);
    field(o, "allies", x.allies);
    field(o, "self", x.self);
    field(o, "neutral", x.neutral);
    field(o, "layers", x.layers);
    field(o, "units", x.units);
    field(o, "structures", x.structures);
    field(o, "garrisons", x.garrisons);
    field(o, "inTransit", x.inTransit);
    field(o, "tags", x.tags);
    field(o, "ignoreTags", x.ignoreTags);
    field(o, "type", x.type);
    field(o, "minLevel", x.minLevel);
    field(o, "maxLevel", x.maxLevel);
    field(o, "maxTargets", x.maxTargets);
    field(o, "sort", x.sort);
    field(o, "ownFirst", x.ownFirst);
    field(o, "area", x.area);
    field(o, "explicitShape", x.explicitShape);
    field(o, "route", x.route);
    field(o, "aspect", x.aspect);
}
static void give(Out& o, const nemi::game::TrigFilter& x) {
    field(o, "type", x.type);
    field(o, "tags", x.tags);
    field(o, "structures", x.structures);
    field(o, "units", x.units);
}
static void give(Out& o, const nemi::game::TrigPlayer& x) {
    field(o, "slot", x.slot);
    field(o, "rel", x.rel);
}
static void give(Out& o, const nemi::lib::mechanics::AwarenessRecord& x) {
    field(o, "meter", x.meter);
    field(o, "level", x.level);
    field(o, "lastKnown", x.lastKnown);
    field(o, "lastKnownTick", x.lastKnownTick);
    field(o, "lastStimulus", x.lastStimulus);
    field(o, "lastSense", x.lastSense);
}
static void give(Out& o, const nemi::lib::mechanics::Wound& x) {
    field(o, "type", x.type);
    field(o, "part", x.part);
    field(o, "severity", x.severity);
    field(o, "treated", x.treated);
    field(o, "since", x.since);
    field(o, "bleeding", x.bleeding);
    field(o, "infected", x.infected);
}
static void give(Out& o, const nemi::lib::mechanics::DiseaseCase& x) {
    field(o, "phase", x.phase);
    field(o, "since", x.since);
}
static void give(Out& o, const nemi::game::CareerRank& x) {
    field(o, "name", x.name);
    field(o, "points", x.points);
    field(o, "perks", x.perks);
}
static void give(Out& o, const nemi::game::DirectControlRules::BotPickup& x) {
    field(o, "type", x.type);
    field(o, "hurtBelowMilli", x.hurtBelowMilli);
    field(o, "range", x.range);
}
static void give(Out& o, const nemi::lib::mechanics::VehicleSurfaceTable& x) {
    field(o, "surfaces", x.surfaces);
}
static void give(Out& o, const nemi::lib::mechanics::VehicleSurfaceZone& x) {
    field(o, "minX", x.minX);
    field(o, "minZ", x.minZ);
    field(o, "maxX", x.maxX);
    field(o, "maxZ", x.maxZ);
    field(o, "surface", x.surface);
}
static void give(Out& o, const nemi::vehicles::VehicleRace& x) {
    field(o, "config", x.config);
    field(o, "course", x.course);
    field(o, "line", x.line);
    field(o, "mapGrid", x.mapGrid);
    field(o, "crashDamage", x.crashDamage);
    field(o, "bots", x.bots);
}
static void give(Out& o, const nemi::lib::mechanics::AreaDef& x) {
    field(o, "shape", x.shape);
    field(o, "radius", x.radius);
    field(o, "inner", x.inner);
    field(o, "halfAngle", x.halfAngle);
    field(o, "length", x.length);
    field(o, "halfWidth", x.halfWidth);
}
static void give(Out& o, const nemi::lib::mechanics::EnrageDef& x) {
    field(o, "afterTicks", x.afterTicks);
    field(o, "hpBelowMilli", x.hpBelowMilli);
    field(o, "damageMilli", x.damageMilli);
    field(o, "speedMilli", x.speedMilli);
    field(o, "cooldownMilli", x.cooldownMilli);
}
static void give(Out& o, const nemi::lib::mechanics::MobBehaviourConfig& x) {
    field(o, "aggroRange", x.aggroRange);
    field(o, "loseRange", x.loseRange);
    field(o, "stopDistance", x.stopDistance);
    field(o, "switchMargin", x.switchMargin);
    field(o, "wanderMin", x.wanderMin);
    field(o, "wanderMax", x.wanderMax);
    field(o, "arriveRadius", x.arriveRadius);
    field(o, "leashRadius", x.leashRadius);
    field(o, "wanderDelay", x.wanderDelay);
    field(o, "wanderLegTicks", x.wanderLegTicks);
    field(o, "wanderAttempts", x.wanderAttempts);
    field(o, "fleeBelowMilli", x.fleeBelowMilli);
    field(o, "fleeRecoverMilli", x.fleeRecoverMilli);
    field(o, "fleeRange", x.fleeRange);
    field(o, "fleeTicks", x.fleeTicks);
    field(o, "wander", x.wander);
    field(o, "spacingMilli", x.spacingMilli);
    field(o, "correctionMilli", x.correctionMilli);
    field(o, "lookAhead", x.lookAhead);
    field(o, "maxNeighbours", x.maxNeighbours);
}
static void give(Out& o, const nemi::lib::mechanics::EncounterWindowDef& x) {
    field(o, "id", x.id);
    field(o, "start", x.start);
    field(o, "end", x.end);
    field(o, "breather", x.breather);
    field(o, "variants", x.variants);
    field(o, "excludePrevious", x.excludePrevious);
    field(o, "pauseWaves", x.pauseWaves);
}
static void give(Out& o, const nemi::game::EnvAuto::Moving& x) {
    field(o, "area", x.area);
    field(o, "dist", x.dist);
}
static void give(Out& o, const nemi::game::EnvZone& x) {
    field(o, "id", x.id);
    field(o, "tag", x.tag);
    field(o, "kind", x.kind);
    field(o, "poly", x.poly);
    field(o, "center", x.center);
    field(o, "radius", x.radius);
    field(o, "slowdown", x.slowdown);
}
static void give(Out& o, const nemi::game::EnvSpline& x) {
    field(o, "id", x.id);
    field(o, "points", x.points);
    field(o, "nodes", x.nodes);
    field(o, "cum", x.cum);
    field(o, "length", x.length);
    field(o, "loop", x.loop);
    field(o, "skill", x.skill);
    field(o, "velocity", x.velocity);
    field(o, "emitPeriod", x.emitPeriod);
    field(o, "firstEmission", x.firstEmission);
    field(o, "enabled", x.enabled);
}
static void give(Out& o, const nemi::game::EnvTrampleDef& x) {
    field(o, "fieldId", x.fieldId);
    field(o, "killId", x.killId);
    field(o, "field", x.field);
    field(o, "perSecond", x.perSecond);
    field(o, "speed", x.speed);
    field(o, "lerpSpeed", x.lerpSpeed);
    field(o, "restore", x.restore);
    field(o, "snowRestore", x.snowRestore);
    field(o, "killField", x.killField);
    field(o, "killAbove", x.killAbove);
    field(o, "hideStatus", x.hideStatus);
    field(o, "hideAbove", x.hideAbove);
    field(o, "skipRoads", x.skipRoads);
}
static void give(Out& o, const nemi::game::AmbientIncome& x) {
    field(o, "source", x.source);
    field(o, "res", x.res);
    field(o, "amount", x.amount);
}
static void give(Out& o, const nemi::game::GridFieldHook& x) {
    field(o, "field", x.field);
    field(o, "value", x.value);
    field(o, "fall", x.fall);
}
static void give(Out& o, const nemi::game::BodyDef& x) {
    field(o, "id", x.id);
    field(o, "kind", x.kind);
    field(o, "radius", x.radius);
    field(o, "faceSize", x.faceSize);
    field(o, "seaLevel", x.seaLevel);
    field(o, "orbitAltitude", x.orbitAltitude);
    field(o, "parent", x.parent);
    field(o, "orbitRadius", x.orbitRadius);
    field(o, "orbitPeriod", x.orbitPeriod);
    field(o, "orbitPhase", x.orbitPhase);
    field(o, "pos", x.pos);
    field(o, "rowBase", x.rowBase);
    field(o, "cornerBase", x.cornerBase);
}
static void give(Out& o, const nemi::game::SphereTables& x) {
    field(o, "dir", x.dir);
    field(o, "nb", x.nb);
    field(o, "bodyOfRow", x.bodyOfRow);
    field(o, "cs", x.cs);
    field(o, "cellSize", x.cellSize);
    field(o, "coarse", x.coarse);
    field(o, "coarseBase", x.coarseBase);
    field(o, "coarseSize", x.coarseSize);
}
static void give(Out& o, const nemi::lib::mechanics::DeckRules& x) {
    field(o, "maxSlots", x.maxSlots);
    field(o, "maxSameUnit", x.maxSameUnit);
    field(o, "budget", x.budget);
    field(o, "heroSlot0", x.heroSlot0);
    field(o, "choices", x.choices);
}
static void give(Out& o, const nemi::game::ProgPerkExt& x) {
    field(o, "bullets", x.bullets);
    field(o, "onHit", x.onHit);
    field(o, "onHitChance", x.onHitChance);
    field(o, "everyNth", x.everyNth);
}
static void give(Out& o, const nemi::game::ProgFlightVariant& x) {
    field(o, "type", x.type);
    field(o, "weapon", x.weapon);
    field(o, "mask", x.mask);
    field(o, "flight", x.flight);
    field(o, "perkOf", x.perkOf);
    field(o, "baseCount", x.baseCount);
}
static void give(Out& o, const nemi::lib::mechanics::BattleDeck& x) {
    field(o, "player", x.player);
    field(o, "techLevel", x.techLevel);
    field(o, "choiceCount", x.choiceCount);
    field(o, "enforceUnlocks", x.enforceUnlocks);
    field(o, "slots", x.slots);
}
static void give(Out& o, const nemi::lib::mechanics::Offer& x) {
    field(o, "open", x.open);
    field(o, "revision", x.revision);
    field(o, "level", x.level);
    field(o, "rerollsLeft", x.rerollsLeft);
    field(o, "items", x.items);
}
static void give(Out& o, const nemi::lib::mechanics::RaceRacerState& x) {
    field(o, "last", x.last);
    field(o, "wrongWayFor", x.wrongWayFor);
    field(o, "slowFor", x.slowFor);
    field(o, "respawns", x.respawns);
    field(o, "finishTick", x.finishTick);
    field(o, "wrongWay", x.wrongWay);
    field(o, "seen", x.seen);
}
static void give(Out& o, const nemi::game::RaidLootEntry& x) {
    field(o, "item", x.item);
    field(o, "res", x.res);
    field(o, "countMin", x.countMin);
    field(o, "countMax", x.countMax);
    field(o, "amount", x.amount);
    field(o, "weight", x.weight);
}
static void give(Out& o, const nemi::game::RouteDef& x) {
    field(o, "from", x.from);
    field(o, "to", x.to);
    field(o, "points", x.points);
    field(o, "offsets", x.offsets);
    field(o, "lines", x.lines);
    field(o, "zones", x.zones);
    field(o, "slowdown", x.slowdown);
    field(o, "blockers", x.blockers);
    field(o, "coverage", x.coverage);
    field(o, "flying", x.flying);
}
static void give(Out& o, const nemi::fledge::MapDoors& x) {
    field(o, "dirty", x.dirty);
    field(o, "anyDirty", x.anyDirty);
    field(o, "at", x.at);
    field(o, "data", x.data);
    field(o, "live_", x.live_);
}
static void give(Out& o, const nemi::fledge::MapField& x) {
    field(o, "goals", x.goals);
    field(o, "base", x.base);
    field(o, "cost", x.cost);
    field(o, "done", x.done);
    field(o, "open", x.open);
}
static void give(Out& o, const nemi::nav::Mesh& x) {
    field(o, "cfg_", x.cfg_);
    field(o, "tw_", x.tw_);
    field(o, "td_", x.td_);
    field(o, "built_", x.built_);
    field(o, "anyDirty_", x.anyDirty_);
    field(o, "revision_", x.revision_);
    field(o, "telemetryEnabled_", x.telemetryEnabled_);
    field(o, "lastRefresh_", x.lastRefresh_);
    field(o, "tiles_", x.tiles_);
    field(o, "base_", x.base_);
    field(o, "rooms_", x.rooms_);
    field(o, "doors_", x.doors_);
    field(o, "links_", x.links_);
    field(o, "search_", x.search_);
    field(o, "lastVisits_", x.lastVisits_);
}
static void give(Out&, const nemi::nav::CompositeLegCache&) {
}
static void give(Out& o, const nemi::nav::PathRequestQueue<nemi::game::MapPathKey, std::vector<BasicVec3<Fixed>>, nemi::game::MapPathJob>::Request& x) {
    field(o, "id", x.id);
    field(o, "key", x.key);
    field(o, "priority", x.priority);
    field(o, "submitTick", x.submitTick);
    field(o, "cacheable", x.cacheable);
}
static void give(Out& o, const nemi::nav::PathRequestQueue<nemi::game::MapPathKey, std::vector<BasicVec3<Fixed>>, nemi::game::MapPathJob>::Active& x) {
    field(o, "req", x.req);
    field(o, "job", x.job);
    field(o, "version", x.version);
    field(o, "work", x.work);
}
static void give(Out& o, const nemi::lib::mechanics::TrafficNetConfig& x) {
    field(o, "laneWidth", x.laneWidth);
    field(o, "parkingLanes", x.parkingLanes);
    field(o, "maxRoadWidth", x.maxRoadWidth);
    field(o, "leftHand", x.leftHand);
}
static void give(Out& o, const nemi::lib::mechanics::TrafficDriverParams& x) {
    field(o, "steerGain", x.steerGain);
    field(o, "throttleGain", x.throttleGain);
    field(o, "brakeGain", x.brakeGain);
    field(o, "deadband", x.deadband);
}
static void give(Out& o, const nemi::lib::mechanics::TrafficSignalTiming& x) {
    field(o, "green", x.green);
    field(o, "yellow", x.yellow);
    field(o, "allRed", x.allRed);
    field(o, "walk", x.walk);
}
static void give(Out& o, const nemi::game::TrafficPopulationRules& x) {
    field(o, "count", x.count);
    field(o, "dayTicks", x.dayTicks);
    field(o, "startMinute", x.startMinute);
    field(o, "kinds", x.kinds);
    field(o, "objects", x.objects);
    field(o, "types", x.types);
    field(o, "walk", x.walk);
    field(o, "updatePeriodTicks", x.updatePeriodTicks);
    field(o, "maxUpdatesPerTick", x.maxUpdatesPerTick);
    field(o, "live", x.live);
    field(o, "carShare", x.carShare);
    field(o, "busShare", x.busShare);
    field(o, "parents", x.parents);
    field(o, "carTypes", x.carTypes);
    field(o, "drive", x.drive);
    field(o, "ride", x.ride);
    field(o, "parked", x.parked);
    field(o, "stopRange", x.stopRange);
}
static void give(Out& o, const nemi::game::TrafficGangRules& x) {
    field(o, "on", x.on);
    field(o, "everyMin", x.everyMin);
    field(o, "everyMax", x.everyMax);
    field(o, "sizeMin", x.sizeMin);
    field(o, "sizeMax", x.sizeMax);
    field(o, "targets", x.targets);
    field(o, "robTicks", x.robTicks);
    field(o, "jailTicks", x.jailTicks);
    field(o, "catchChance", x.catchChance);
    field(o, "crew", x.crew);
    field(o, "owner", x.owner);
}
static void give(Out& o, const nemi::game::TrafficIncidentRules& x) {
    field(o, "body", x.body);
    field(o, "wreck", x.wreck);
    field(o, "fire", x.fire);
    field(o, "bodyTicks", x.bodyTicks);
    field(o, "wreckTicks", x.wreckTicks);
    field(o, "burnTicks", x.burnTicks);
    field(o, "crimeTicks", x.crimeTicks);
    field(o, "timeoutTicks", x.timeoutTicks);
    field(o, "fireDamage", x.fireDamage);
    field(o, "fireRadius", x.fireRadius);
    field(o, "lethal", x.lethal);
    field(o, "treatTicks", x.treatTicks);
    field(o, "abandonTicks", x.abandonTicks);
    field(o, "witness", x.witness);
    field(o, "bodies", x.bodies);
    field(o, "patient", x.patient);
    field(o, "unarmed", x.unarmed);
    field(o, "lots", x.lots);
}
static void give(Out& o, const nemi::game::TrafficStrip& x) {
    field(o, "piece", x.piece);
    field(o, "junction", x.junction);
    field(o, "axis", x.axis);
}
static void give(Out& o, const nemi::game::TrafficBusStop& x) {
    field(o, "piece", x.piece);
    field(o, "dir", x.dir);
    field(o, "along", x.along);
    field(o, "kerb", x.kerb);
}
static void give(Out& o, const nemi::game::TrafficPlace& x) {
    field(o, "kind", x.kind);
    field(o, "pos", x.pos);
    field(o, "cell", x.cell);
    field(o, "object", x.object);
    field(o, "stop", x.stop);
    field(o, "piece", x.piece);
    field(o, "dir", x.dir);
    field(o, "along", x.along);
}
static void give(Out& o, const nemi::game::TrafficRing& x) {
    field(o, "on", x.on);
    field(o, "x0", x.x0);
    field(o, "z0", x.z0);
    field(o, "x1", x.x1);
    field(o, "z1", x.z1);
}
static void give(Out& o, const nemi::game::TrafficBusLine& x) {
    field(o, "id", x.id);
    field(o, "via", x.via);
    field(o, "path", x.path);
    field(o, "stops", x.stops);
}
static void give(Out& o, const nemi::game::TrafficOccupied& x) {
    field(o, "junction", x.junction);
    field(o, "count", x.count);
    field(o, "longOne", x.longOne);
}
static void give(Out& o, const nemi::game::TrafficSiren& x) {
    field(o, "pos", x.pos);
    field(o, "fwd", x.fwd);
}
static void give(Out& o, const nemi::game::TimeSlot& x) {
    field(o, "checkTime", x.checkTime);
    field(o, "inverse", x.inverse);
    field(o, "from", x.from);
    field(o, "to", x.to);
    field(o, "iterate", x.iterate);
    field(o, "every", x.every);
    field(o, "duration", x.duration);
    field(o, "levelBehind", x.levelBehind);
    field(o, "behind", x.behind);
    field(o, "everyAbilities", x.everyAbilities);
}
static void give(Out& o, const nemi::game::LevelDef& x) {
    field(o, "at", x.at);
    field(o, "modTags", x.modTags);
    field(o, "modStat", x.modStat);
    field(o, "modAdd", x.modAdd);
    field(o, "modMul", x.modMul);
    field(o, "decayEvery", x.decayEvery);
    field(o, "decayAmount", x.decayAmount);
    field(o, "decayAfter", x.decayAfter);
}
static void give(Out& o, const nemi::game::StatMod& x) {
    field(o, "stat", x.stat);
    field(o, "add", x.add);
    field(o, "mul", x.mul);
    field(o, "lerp", x.lerp);
    field(o, "floor", x.floor);
    field(o, "stackingGroup", x.stackingGroup);
}
static void give(Out& o, const nemi::game::TransportDef& x) {
    field(o, "slots", x.slots);
    field(o, "acceptTags", x.acceptTags);
    field(o, "acceptLayers", x.acceptLayers);
    field(o, "fireFrom", x.fireFrom);
    field(o, "loadRange", x.loadRange);
    field(o, "unloadInterval", x.unloadInterval);
    field(o, "killOnDeath", x.killOnDeath);
    field(o, "killOnDeathSet", x.killOnDeathSet);
    field(o, "heal", x.heal);
    field(o, "damagePerCargo", x.damagePerCargo);
    field(o, "weaponFromCargo", x.weaponFromCargo);
}
static void give(Out& o, const nemi::game::WeaponDef& x) {
    field(o, "flight", x.flight);
    field(o, "id", x.id);
    field(o, "range", x.range);
    field(o, "minRange", x.minRange);
    field(o, "damage", x.damage);
    field(o, "cooldown", x.cooldown);
    field(o, "preciseCooldown", x.preciseCooldown);
    field(o, "windup", x.windup);
    field(o, "backswing", x.backswing);
    field(o, "targets", x.targets);
    field(o, "targetTags", x.targetTags);
    field(o, "ignoreTags", x.ignoreTags);
    field(o, "extraTargets", x.extraTargets);
    field(o, "extraTargetTags", x.extraTargetTags);
    field(o, "extraIgnoreTags", x.extraIgnoreTags);
    field(o, "projectileSpeed", x.projectileSpeed);
    field(o, "splash", x.splash);
    field(o, "damageType", x.damageType);
    field(o, "onHit", x.onHit);
    field(o, "onHitChance", x.onHitChance);
    field(o, "chargeTime", x.chargeTime);
    field(o, "rangeAspect", x.rangeAspect);
    field(o, "armorClass", x.armorClass);
    field(o, "attackLight", x.attackLight);
    field(o, "hitsWalls", x.hitsWalls);
    field(o, "wrecksTag", x.wrecksTag);
    field(o, "bonus", x.bonus);
    field(o, "killsCrew", x.killsCrew);
    field(o, "attacks", x.attacks);
}
static void give(Out& o, const nemi::game::AbilityDef& x) {
    field(o, "id", x.id);
    field(o, "name", x.name);
    field(o, "target", x.target);
    field(o, "range", x.range);
    field(o, "cooldown", x.cooldown);
    field(o, "initialCooldown", x.initialCooldown);
    field(o, "energyCost", x.energyCost);
    field(o, "cost", x.cost);
    field(o, "requiredLevel", x.requiredLevel);
    field(o, "requires_", x.requires_);
    field(o, "autocast", x.autocast);
    field(o, "effects", x.effects);
    field(o, "payload", x.payload);
    field(o, "aura", x.aura);
    field(o, "auraRadius", x.auraRadius);
    field(o, "castTime", x.castTime);
    field(o, "backswing", x.backswing);
    field(o, "channel", x.channel);
    field(o, "channelTime", x.channelTime);
    field(o, "channelInterval", x.channelInterval);
    field(o, "chargesMax", x.chargesMax);
    field(o, "smart", x.smart);
    field(o, "levels", x.levels);
    field(o, "cardSlot", x.cardSlot);
}
static void give(Out& o, const nemi::game::GatherDef& x) {
    field(o, "res", x.res);
    field(o, "carry", x.carry);
    field(o, "time", x.time);
}
static void give(Out& o, const nemi::game::Requirement& x) {
    field(o, "tech", x.tech);
    field(o, "index", x.index);
}
static void give(Out& o, const nemi::game::NeedDef& x) {
    field(o, "enabled", x.enabled);
    field(o, "interval", x.interval);
    field(o, "room", x.room);
    field(o, "structure", x.structure);
    field(o, "starve", x.starve);
    field(o, "time", x.time);
    field(o, "cost", x.cost);
}
static void give(Out& o, const nemi::game::FieldEmitDef& x) {
    field(o, "field", x.field);
    field(o, "amount", x.amount);
    field(o, "radius", x.radius);
    field(o, "mode", x.mode);
    field(o, "period", x.period);
    field(o, "whileBuilding", x.whileBuilding);
}
static void give(Out& o, const nemi::game::FactionStart& x) {
    field(o, "type", x.type);
    field(o, "dx", x.dx);
    field(o, "dz", x.dz);
    field(o, "count", x.count);
}
static void give(Out& o, const nemi::game::DeliveryDef& x) {
    field(o, "flight", x.flight);
    field(o, "speed", x.speed);
    field(o, "homing", x.homing);
    field(o, "arc", x.arc);
    field(o, "collide", x.collide);
    field(o, "arcHeight", x.arcHeight);
    field(o, "scatter", x.scatter);
    field(o, "falloff", x.falloff);
    field(o, "delay", x.delay);
    field(o, "lifetime", x.lifetime);
    field(o, "interval", x.interval);
    field(o, "trigger", x.trigger);
    field(o, "motion", x.motion);
    field(o, "maxTriggers", x.maxTriggers);
    field(o, "sight", x.sight);
    field(o, "blocksVision", x.blocksVision);
    field(o, "teleport", x.teleport);
    field(o, "teleportOffset", x.teleportOffset);
    field(o, "deathSpawn", x.deathSpawn);
    field(o, "jumps", x.jumps);
    field(o, "jumpRadius", x.jumpRadius);
    field(o, "jumpFalloff", x.jumpFalloff);
    field(o, "origins", x.origins);
    field(o, "consume", x.consume);
    field(o, "goal", x.goal);
    field(o, "onArrive", x.onArrive);
    field(o, "onExpire", x.onExpire);
    field(o, "onDeath", x.onDeath);
    field(o, "lifetimeMax", x.lifetimeMax);
    field(o, "accel", x.accel);
    field(o, "minSpeed", x.minSpeed);
    field(o, "maxSpeed", x.maxSpeed);
    field(o, "fromPoint", x.fromPoint);
    field(o, "grow", x.grow);
    field(o, "orbitA", x.orbitA);
    field(o, "orbitB", x.orbitB);
    field(o, "orbitSpeed", x.orbitSpeed);
    field(o, "orbitExpand", x.orbitExpand);
    field(o, "stagger", x.stagger);
    field(o, "offsets", x.offsets);
    field(o, "shuffle", x.shuffle);
    field(o, "shots", x.shots);
}
static void give(Out& o, const nemi::game::FieldKernelDef& x) {
    field(o, "kind", x.kind);
    field(o, "period", x.period);
    field(o, "phase", x.phase);
    field(o, "amount", x.amount);
    field(o, "percent", x.percent);
    field(o, "rate", x.rate);
    field(o, "eight", x.eight);
    field(o, "above", x.above);
    field(o, "below", x.below);
    field(o, "set", x.set);
    field(o, "chance", x.chance);
    field(o, "fuelChance", x.fuelChance);
    field(o, "fuel", x.fuel);
    field(o, "unitsPerHeight", x.unitsPerHeight);
    field(o, "minDepth", x.minDepth);
    field(o, "fuelField", x.fuelField);
    field(o, "out", x.out);
}
static void give(Out& o, const nemi::game::FieldEffectDef& x) {
    field(o, "kind", x.kind);
    field(o, "above", x.above);
    field(o, "period", x.period);
    field(o, "perSecond", x.perSecond);
    field(o, "damageType", x.damageType);
    field(o, "mul", x.mul);
    field(o, "height", x.height);
    field(o, "status", x.status);
    field(o, "seconds", x.seconds);
    field(o, "resource", x.resource);
    field(o, "scaled", x.scaled);
    field(o, "who", x.who);
    field(o, "tags", x.tags);
    field(o, "notTags", x.notTags);
    field(o, "units", x.units);
    field(o, "structures", x.structures);
    field(o, "all", x.all);
}
static void give(Out& o, const nemi::game::TrigCondition& x) {
    field(o, "kind", x.kind);
    field(o, "player", x.player);
    field(o, "filter", x.filter);
    field(o, "area", x.area);
    field(o, "index", x.index);
    field(o, "name", x.name);
    field(o, "cmp", x.cmp);
    field(o, "value", x.value);
    field(o, "negate", x.negate);
    field(o, "args", x.args);
}
static void give(Out& o, const nemi::game::TrigAction& x) {
    field(o, "kind", x.kind);
    field(o, "player", x.player);
    field(o, "filter", x.filter);
    field(o, "area", x.area);
    field(o, "triggeringUnit", x.triggeringUnit);
    field(o, "type", x.type);
    field(o, "count", x.count);
    field(o, "index", x.index);
    field(o, "amount", x.amount);
    field(o, "duration", x.duration);
    field(o, "mod", x.mod);
    field(o, "at", x.at);
    field(o, "hasAt", x.hasAt);
    field(o, "attackMove", x.attackMove);
    field(o, "text", x.text);
    field(o, "name", x.name);
    field(o, "op", x.op);
    field(o, "speaker", x.speaker);
    field(o, "portrait", x.portrait);
    field(o, "voice", x.voice);
    field(o, "flag", x.flag);
    field(o, "args", x.args);
}
static void give(Out& o, const nemi::lib::mechanics::SearchPoint& x) {
    field(o, "candidate", x.candidate);
    field(o, "spot", x.spot);
    field(o, "position", x.position);
}
static void give(Out& o, const nemi::vehicles::VehicleType& x) {
    field(o, "type", x.type);
    field(o, "length", x.length);
    field(o, "width", x.width);
    field(o, "def", x.def);
    field(o, "seats", x.seats);
}
static void give(Out& o, const nemi::lib::mechanics::RaceSessionConfig& x) {
    field(o, "countdownTicks", x.countdownTicks);
    field(o, "finishGraceTicks", x.finishGraceTicks);
    field(o, "timeoutTicks", x.timeoutTicks);
    field(o, "race", x.race);
    field(o, "bot", x.bot);
}
static void give(Out& o, const nemi::lib::mechanics::RaceCourse& x) {
    field(o, "checkpoints", x.checkpoints);
    field(o, "laps", x.laps);
    field(o, "grid", x.grid);
}
static void give(Out& o, const nemi::game::EncStatusHit& x) {
    field(o, "status", x.status);
    field(o, "duration", x.duration);
}
static void give(Out& o, const nemi::lib::mechanics::BossPhaseDef& x) {
    field(o, "id", x.id);
    field(o, "hpBelowMilli", x.hpBelowMilli);
    field(o, "damageMilli", x.damageMilli);
    field(o, "speedMilli", x.speedMilli);
    field(o, "cooldownMilli", x.cooldownMilli);
    field(o, "afterTicks", x.afterTicks);
    field(o, "globalCooldown", x.globalCooldown);
    field(o, "transitionTicks", x.transitionTicks);
    field(o, "mode", x.mode);
    field(o, "pattern", x.pattern);
    field(o, "adds", x.adds);
}
static void give(Out& o, const nemi::game::GridFieldEmitter& x) {
    field(o, "def", x.def);
}
static void give(Out& o, const nemi::lib::mechanics::StatDef& x) {
    field(o, "id", x.id);
    field(o, "name", x.name);
    field(o, "minimum", x.minimum);
    field(o, "maximum", x.maximum);
}
static void give(Out& o, const nemi::lib::mechanics::PerkDef& x) {
    field(o, "id", x.id);
    field(o, "key", x.key);
    field(o, "hook", x.hook);
    field(o, "scope", x.scope);
    field(o, "bearer", x.bearer);
    field(o, "effects", x.effects);
    field(o, "maxSelections", x.maxSelections);
    field(o, "minLevel", x.minLevel);
    field(o, "weight", x.weight);
    field(o, "upgrades", x.upgrades);
    field(o, "needs", x.needs);
    field(o, "excludes", x.excludes);
    field(o, "units", x.units);
    field(o, "tags", x.tags);
    field(o, "offerable", x.offerable);
    field(o, "aiPriority", x.aiPriority);
    field(o, "aiPriorityLowHealth", x.aiPriorityLowHealth);
}
static void give(Out& o, const nemi::lib::mechanics::DeckUnitDef& x) {
    field(o, "id", x.id);
    field(o, "cost", x.cost);
    field(o, "hero", x.hero);
    field(o, "perks", x.perks);
}
static void give(Out& o, const nemi::lib::systems::CurvePoint& x) {
    field(o, "x", x.x);
    field(o, "y", x.y);
}
static void give(Out& o, const nemi::lib::mechanics::VariantDef& x) {
    field(o, "type", x.type);
    field(o, "perk", x.perk);
}
static void give(Out& o, const nemi::projectile::ProjectileFlight& x) {
    field(o, "enabled", x.enabled);
    field(o, "homing", x.homing);
    field(o, "blockTerrain", x.blockTerrain);
    field(o, "radius", x.radius);
    field(o, "maxDistance", x.maxDistance);
    field(o, "lifetime", x.lifetime);
    field(o, "gravity", x.gravity);
    field(o, "verticalSpeed", x.verticalSpeed);
    field(o, "splitBudget", x.splitBudget);
    field(o, "modifiers", x.modifiers);
    field(o, "arc", x.arc);
    field(o, "arcHeight", x.arcHeight);
    field(o, "arcHeightPerDistance", x.arcHeightPerDistance);
}
static void give(Out& o, const nemi::lib::mechanics::ModOccurrence& x) {
    field(o, "id", x.id);
    field(o, "perk", x.perk);
    field(o, "scope", x.scope);
    field(o, "slot", x.slot);
    field(o, "tick", x.tick);
    field(o, "initial", x.initial);
}
static void give(Out& o, const nemi::lib::mechanics::RacerProgress& x) {
    field(o, "team", x.team);
    field(o, "lap", x.lap);
    field(o, "nextGate", x.nextGate);
    field(o, "lastGateTick", x.lastGateTick);
    field(o, "place", x.place);
    field(o, "finished", x.finished);
}
static void give(Out& o, const nemi::nav::Config& x) {
    field(o, "width", x.width);
    field(o, "depth", x.depth);
    field(o, "originX", x.originX);
    field(o, "originZ", x.originZ);
    field(o, "cell", x.cell);
    field(o, "tile", x.tile);
    field(o, "flat", x.flat);
    field(o, "maxSpans", x.maxSpans);
    field(o, "maxRectRatio", x.maxRectRatio);
}
static void give(Out& o, const nemi::fledge::NavSearch<Fixed>& x) {
    field(o, "marks", x.marks);
    field(o, "state", x.state);
    field(o, "turn", x.turn);
    field(o, "row", x.row);
    field(o, "ways", x.ways);
    field(o, "stops", x.stops);
}
static void give(Out& o, const nemi::game::MapPathKey& x) {
    field(o, "from", x.from);
    field(o, "to", x.to);
    field(o, "maxNodes", x.maxNodes);
    field(o, "layer", x.layer);
    field(o, "clearance", x.clearance);
    field(o, "soft", x.soft);
}
static void give(Out& o, const nemi::game::TrafficWeighted& x) {
    field(o, "type", x.type);
    field(o, "weight", x.weight);
}
static void give(Out& o, const nemi::game::TrafficRules::LineDef& x) {
    field(o, "id", x.id);
    field(o, "via", x.via);
}
static void give(Out& o, const nemi::game::TrafficService& x) {
    field(o, "id", x.id);
    field(o, "answers", x.answers);
    field(o, "types", x.types);
    field(o, "stations", x.stations);
    field(o, "range", x.range);
    field(o, "crew", x.crew);
    field(o, "crewCount", x.crewCount);
    field(o, "custody", x.custody);
    field(o, "officers", x.officers);
    field(o, "wards", x.wards);
    field(o, "carry", x.carry);
    field(o, "workTicks", x.workTicks);
    field(o, "maxWorkTicks", x.maxWorkTicks);
    field(o, "max", x.max);
    field(o, "speedMin", x.speedMin);
    field(o, "speedMax", x.speedMax);
    field(o, "siren", x.siren);
    field(o, "owner", x.owner);
}
static void give(Out& o, const nemi::lib::mechanics::TrafficPiece& x) {
    field(o, "axis", x.axis);
    field(o, "along0", x.along0);
    field(o, "along1", x.along1);
    field(o, "across0", x.across0);
    field(o, "across1", x.across1);
    field(o, "lanes", x.lanes);
    field(o, "junction", x.junction);
    field(o, "line", x.line);
    field(o, "at", x.at);
    field(o, "len", x.len);
    field(o, "laneW", x.laneW);
    field(o, "median", x.median);
    field(o, "side", x.side);
    field(o, "dirLanes", x.dirLanes);
}
static void give(Out& o, const nemi::lib::mechanics::TrafficJunction& x) {
    field(o, "x0", x.x0);
    field(o, "z0", x.z0);
    field(o, "x1", x.x1);
    field(o, "z1", x.z1);
    field(o, "piece", x.piece);
    field(o, "signal", x.signal);
}
static void give(Out& o, const nemi::game::TrafficStation& x) {
    field(o, "piece", x.piece);
    field(o, "dir", x.dir);
    field(o, "along", x.along);
    field(o, "pos", x.pos);
}
static void give(Out& o, const nemi::game::CyclePhase& x) {
    field(o, "id", x.id);
    field(o, "until", x.until);
    field(o, "status", x.status);
}
static void give(Out& o, const nemi::game::ToggleDef& x) {
    field(o, "ability", x.ability);
    field(o, "status", x.status);
    field(o, "drain", x.drain);
}
static void give(Out& o, const nemi::game::ItemDrop& x) {
    field(o, "item", x.item);
    field(o, "chance", x.chance);
}
static void give(Out& o, const nemi::game::ModTarget& x) {
    field(o, "tags", x.tags);
    field(o, "type", x.type);
    field(o, "all", x.all);
}
static void give(Out& o, const nemi::game::FieldFuelDef& x) {
    field(o, "field", x.field);
    field(o, "fieldMin", x.fieldMin);
    field(o, "materials", x.materials);
    field(o, "terrain", x.terrain);
    field(o, "tags", x.tags);
}
static void give(Out& o, const nemi::lib::mechanics::VehicleSurfaceDef& x) {
    field(o, "id", x.id);
    field(o, "name", x.name);
    field(o, "grip", x.grip);
    field(o, "rolling", x.rolling);
}
static void give(Out& o, const nemi::lib::mechanics::VehicleControllerDef& x) {
    field(o, "kind", x.kind);
    field(o, "wheeled", x.wheeled);
    field(o, "tracked", x.tracked);
    field(o, "hover", x.hover);
    field(o, "flight", x.flight);
}
static void give(Out& o, const nemi::lib::mechanics::VehicleSeatsDef& x) {
    field(o, "seats", x.seats);
    field(o, "maxEnterSpeed", x.maxEnterSpeed);
    field(o, "maxExitSpeed", x.maxExitSpeed);
}
static void give(Out& o, const nemi::lib::mechanics::RaceConfig& x) {
    field(o, "wrongWayTicks", x.wrongWayTicks);
    field(o, "wrongWaySpeed", x.wrongWaySpeed);
    field(o, "respawnWrongWayTicks", x.respawnWrongWayTicks);
    field(o, "stuckSpeed", x.stuckSpeed);
    field(o, "stuckTicks", x.stuckTicks);
}
static void give(Out& o, const nemi::lib::bots::RaceBotConfig& x) {
    field(o, "lookahead", x.lookahead);
    field(o, "lookaheadTime", x.lookaheadTime);
    field(o, "maxSpeed", x.maxSpeed);
    field(o, "cornerAccel", x.cornerAccel);
    field(o, "brakeDecel", x.brakeDecel);
    field(o, "brakeHorizon", x.brakeHorizon);
    field(o, "speedMargin", x.speedMargin);
    field(o, "steerGain", x.steerGain);
    field(o, "maxSteer", x.maxSteer);
    field(o, "laneOffset", x.laneOffset);
    field(o, "laneStep", x.laneStep);
    field(o, "overtakeDistance", x.overtakeDistance);
    field(o, "laneWidth", x.laneWidth);
    field(o, "carLength", x.carLength);
    field(o, "carWidth", x.carWidth);
    field(o, "followDistance", x.followDistance);
    field(o, "handbrakeAngle", x.handbrakeAngle);
    field(o, "handbrakeSpeed", x.handbrakeSpeed);
    field(o, "skillMilli", x.skillMilli);
    field(o, "rubberBandMilli", x.rubberBandMilli);
}
static void give(Out& o, const nemi::lib::bots::RaceLine& x) {
    field(o, "points", x.points);
    field(o, "distance", x.distance);
    field(o, "curvature", x.curvature);
    field(o, "length", x.length);
}
static void give(Out& o, const nemi::lib::mechanics::BossVariant& x) {
    field(o, "boss", x.boss);
    field(o, "weight", x.weight);
    field(o, "archetype", x.archetype);
}
static void give(Out& o, const nemi::spatial::CubeSphere& x) {
    field(o, "n_", x.n_);
    field(o, "warp_", x.warp_);
}
static void give(Out& o, const nemi::lib::mechanics::DeckChoiceRule& x) {
    field(o, "minTech", x.minTech);
    field(o, "count", x.count);
}
static void give(Out& o, const nemi::projectile::ProjectileModifier& x) {
    field(o, "kind", x.kind);
    field(o, "factor", x.factor);
    field(o, "radius", x.radius);
    field(o, "angle", x.angle);
    field(o, "after", x.after);
    field(o, "count", x.count);
    field(o, "timed", x.timed);
}
static void give(Out& o, const nemi::lib::mechanics::DeckSlot& x) {
    field(o, "slot", x.slot);
    field(o, "unit", x.unit);
    field(o, "level", x.level);
    field(o, "opened", x.opened);
    field(o, "inTeam", x.inTeam);
    field(o, "perks", x.perks);
}
static void give(Out& o, const nemi::lib::mechanics::OfferItem& x) {
    field(o, "type", x.type);
    field(o, "perk", x.perk);
    field(o, "slot", x.slot);
}
static void give(Out& o, const nemi::nav::RefreshTelemetry& x) {
    field(o, "revision", x.revision);
    field(o, "elapsedNs", x.elapsedNs);
    field(o, "rebuiltTiles", x.rebuiltTiles);
    field(o, "portalTiles", x.portalTiles);
    field(o, "rectangles", x.rectangles);
    field(o, "tileIds", x.tileIds);
}
static void give(Out& o, const nemi::nav::Mesh::Tile& x) {
    field(o, "x0", x.x0);
    field(o, "z0", x.z0);
    field(o, "w", x.w);
    field(o, "d", x.d);
    field(o, "dirty", x.dirty);
    field(o, "coarse", x.coarse);
    field(o, "merged", x.merged);
    field(o, "colFirst", x.colFirst);
    field(o, "y", x.y);
    field(o, "spanRect", x.spanRect);
    field(o, "rects", x.rects);
    field(o, "portals", x.portals);
}
static void give(Out& o, const nemi::fledge::NavRoom& x) {
    field(o, "x0", x.x0);
    field(o, "z0", x.z0);
    field(o, "x1", x.x1);
    field(o, "z1", x.z1);
    field(o, "area", x.area);
    field(o, "first", x.first);
}
static void give(Out& o, const nemi::fledge::NavDoor<Fixed>& x) {
    field(o, "line", x.line);
    field(o, "low", x.low);
    field(o, "high", x.high);
    field(o, "y", x.y);
    field(o, "owner", x.owner);
    field(o, "to", x.to);
    field(o, "marks", x.marks);
    field(o, "pushLow", x.pushLow);
    field(o, "pushHigh", x.pushHigh);
}
static void give(Out& o, const nemi::nav::MeshLink& x) {
    field(o, "from", x.from);
    field(o, "to", x.to);
    field(o, "cost", x.cost);
    field(o, "bidirectional", x.bidirectional);
    field(o, "enabled", x.enabled);
    field(o, "area", x.area);
    field(o, "user", x.user);
}
static void give(Out& o, const nemi::game::MapPathJob& x) {
    field(o, "from", x.from);
    field(o, "to", x.to);
    field(o, "layer", x.layer);
    field(o, "maxNodes", x.maxNodes);
    field(o, "clear", x.clear);
    field(o, "soft", x.soft);
    field(o, "sx", x.sx);
    field(o, "sy", x.sy);
    field(o, "gx", x.gx);
    field(o, "gy", x.gy);
    field(o, "pathClear", x.pathClear);
    field(o, "endA", x.endA);
    field(o, "endB", x.endB);
    field(o, "goalOk", x.goalOk);
    field(o, "pathSoft", x.pathSoft);
    field(o, "aside", x.aside);
    field(o, "stage", x.stage);
    field(o, "route", x.route);
    field(o, "routeHpa", x.routeHpa);
    field(o, "hpa", x.hpa);
    field(o, "ownRows", x.ownRows);
    field(o, "rows", x.rows);
    field(o, "q", x.q);
    field(o, "out", x.out);
    field(o, "found", x.found);
}
static void give(Out& o, const nemi::game::TrafficPlaceKind& x) {
    field(o, "id", x.id);
    field(o, "lives", x.lives);
    field(o, "jobs", x.jobs);
    field(o, "children", x.children);
    field(o, "liveWithin", x.liveWithin);
    field(o, "shifts", x.shifts);
}
static void give(Out& o, const nemi::game::TrafficBusLine::Step& x) {
    field(o, "piece", x.piece);
    field(o, "dir", x.dir);
    field(o, "leg", x.leg);
}
static void give(Out& o, const nemi::game::ClassAttack& x) {
    field(o, "cls", x.cls);
    field(o, "amount", x.amount);
}
static void give(Out& o, const nemi::lib::mechanics::VehicleWheeledConfig& x) {
    field(o, "mass", x.mass);
    field(o, "gravity", x.gravity);
    field(o, "cgHeight", x.cgHeight);
    field(o, "torque", x.torque);
    field(o, "idleRpm", x.idleRpm);
    field(o, "redlineRpm", x.redlineRpm);
    field(o, "shiftUpRpm", x.shiftUpRpm);
    field(o, "shiftDownRpm", x.shiftDownRpm);
    field(o, "gears", x.gears);
    field(o, "reverseGear", x.reverseGear);
    field(o, "finalDrive", x.finalDrive);
    field(o, "efficiency", x.efficiency);
    field(o, "shiftTicks", x.shiftTicks);
    field(o, "automatic", x.automatic);
    field(o, "brakeForce", x.brakeForce);
    field(o, "handbrakeForce", x.handbrakeForce);
    field(o, "handbrakeGrip", x.handbrakeGrip);
    field(o, "maxSteer", x.maxSteer);
    field(o, "steerRate", x.steerRate);
    field(o, "steerFalloffSpeed", x.steerFalloffSpeed);
    field(o, "friction", x.friction);
    field(o, "longitudinalGrip", x.longitudinalGrip);
    field(o, "lateralGrip", x.lateralGrip);
    field(o, "drag", x.drag);
    field(o, "rolling", x.rolling);
    field(o, "driftEnter", x.driftEnter);
    field(o, "driftExit", x.driftExit);
    field(o, "driftMinSpeed", x.driftMinSpeed);
    field(o, "wheels", x.wheels);
    field(o, "suspension", x.suspension);
}
static void give(Out& o, const nemi::lib::mechanics::VehicleTrackedConfig& x) {
    field(o, "mass", x.mass);
    field(o, "gravity", x.gravity);
    field(o, "maxSpeed", x.maxSpeed);
    field(o, "reverseSpeed", x.reverseSpeed);
    field(o, "acceleration", x.acceleration);
    field(o, "braking", x.braking);
    field(o, "trackWidth", x.trackWidth);
    field(o, "lateralGrip", x.lateralGrip);
    field(o, "drag", x.drag);
    field(o, "pivotSpeed", x.pivotSpeed);
}
static void give(Out& o, const nemi::lib::mechanics::VehicleHoverConfig& x) {
    field(o, "mass", x.mass);
    field(o, "gravity", x.gravity);
    field(o, "height", x.height);
    field(o, "stiffness", x.stiffness);
    field(o, "damping", x.damping);
    field(o, "thrust", x.thrust);
    field(o, "reverseThrust", x.reverseThrust);
    field(o, "drag", x.drag);
    field(o, "lateralDamping", x.lateralDamping);
    field(o, "turnRate", x.turnRate);
    field(o, "yawResponse", x.yawResponse);
}
static void give(Out& o, const nemi::lib::mechanics::VehicleFlightConfig& x) {
    field(o, "mass", x.mass);
    field(o, "gravity", x.gravity);
    field(o, "thrust", x.thrust);
    field(o, "drag", x.drag);
    field(o, "stallSpeed", x.stallSpeed);
    field(o, "recoverSpeed", x.recoverSpeed);
    field(o, "pitchRate", x.pitchRate);
    field(o, "rollRate", x.rollRate);
    field(o, "yawRate", x.yawRate);
    field(o, "maxPitch", x.maxPitch);
    field(o, "maxRoll", x.maxRoll);
    field(o, "bankTurnRate", x.bankTurnRate);
    field(o, "levelRate", x.levelRate);
    field(o, "stallAuthority", x.stallAuthority);
    field(o, "stallPitchDrop", x.stallPitchDrop);
    field(o, "sinkRecovery", x.sinkRecovery);
    field(o, "groundFriction", x.groundFriction);
}
static void give(Out& o, const nemi::lib::mechanics::RaceCheckpoint& x) {
    field(o, "gate", x.gate);
    field(o, "respawn", x.respawn);
    field(o, "respawnYaw", x.respawnYaw);
}
static void give(Out& o, const nemi::lib::mechanics::BossPatternEntry& x) {
    field(o, "attack", x.attack);
    field(o, "alternate", x.alternate);
    field(o, "minRange", x.minRange);
    field(o, "maxRange", x.maxRange);
    field(o, "weight", x.weight);
}
static void give(Out& o, const nemi::lib::mechanics::AddWaveDef& x) {
    field(o, "unit", x.unit);
    field(o, "count", x.count);
    field(o, "maxAlive", x.maxAlive);
    field(o, "every", x.every);
    field(o, "minRadius", x.minRadius);
    field(o, "maxRadius", x.maxRadius);
}
static void give(Out& o, const nemi::lib::mechanics::ModEffect& x) {
    field(o, "stat", x.stat);
    field(o, "op", x.op);
    field(o, "value", x.value);
    field(o, "stage", x.stage);
    field(o, "bearer", x.bearer);
}
static void give(Out& o, const nemi::fledge::NavSearch<Fixed>::Mark& x) {
    field(o, "cost", x.cost);
    field(o, "at", x.at);
    field(o, "from", x.from);
    field(o, "by", x.by);
}
static void give(Out& o, const nemi::fledge::NavStop<Fixed>& x) {
    field(o, "at", x.at);
    field(o, "part", x.part);
}
static void give(Out& o, const nemi::fledge::MapRows& x) {
    field(o, "cost", x.cost);
    field(o, "round", x.round);
    field(o, "before", x.before);
    field(o, "now", x.now);
}
static void give(Out& o, const nemi::fledge::MapSearch& x) {
    field(o, "rows_", x.rows_);
    field(o, "state_", x.state_);
    field(o, "looked_", x.looked_);
}
static void give(Out& o, const nemi::lib::mechanics::VehicleSuspensionConfig& x) {
    field(o, "stiffness", x.stiffness);
    field(o, "damping", x.damping);
    field(o, "travel", x.travel);
    field(o, "bumpStop", x.bumpStop);
    field(o, "antiRoll", x.antiRoll);
}
static void give(Out& o, const nemi::lib::mechanics::VehicleSeatDef& x) {
    field(o, "id", x.id);
    field(o, "role", x.role);
    field(o, "entry", x.entry);
    field(o, "enterRadius", x.enterRadius);
    field(o, "exits", x.exits);
}
static void give(Out& o, const nemi::lib::mechanics::RouteGate& x) {
    field(o, "id", x.id);
    field(o, "center", x.center);
    field(o, "normal", x.normal);
    field(o, "radius", x.radius);
}
static void give(Out& o, const nemi::nav::Rect& x) {
    field(o, "x0", x.x0);
    field(o, "z0", x.z0);
    field(o, "x1", x.x1);
    field(o, "z1", x.z1);
    field(o, "y", x.y);
    field(o, "area", x.area);
}
static void give(Out& o, const nemi::lib::mechanics::VehicleCurvePoint& x) {
    field(o, "x", x.x);
    field(o, "y", x.y);
}
static void give(Out& o, const nemi::lib::mechanics::VehicleWheelDef& x) {
    field(o, "offset", x.offset);
    field(o, "radius", x.radius);
    field(o, "driven", x.driven);
    field(o, "steered", x.steered);
    field(o, "braked", x.braked);
    field(o, "handbrake", x.handbrake);
}
static void give(Out& o, const nemi::nav::Portal& x) {
    field(o, "tile", x.tile);
    field(o, "rect", x.rect);
    field(o, "side", x.side);
    field(o, "solid", x.solid);
    field(o, "pushLo", x.pushLo);
    field(o, "pushHi", x.pushHi);
    field(o, "fixed", x.fixed);
    field(o, "lo", x.lo);
    field(o, "hi", x.hi);
    field(o, "y", x.y);
}
static void state(Out& o, nemi::Simulation& sim) {
    nemi::World& w = sim.world();
    o.cut(); living(o, w);
    nemi::World none_cast; const auto* casts_ = w.resourceConst<nemi::game::EncounterCasts>();
    const nemi::World& cw = casts_ ? casts_->world : none_cast;
    o.cut(); living(o, cw);
    o.cut(); head(o, sim);
    o.cut(); pool<nemi::game::AbilityState>(o, "ability_state", w);
    o.cut(); pool<nemi::game::Advancer>(o, "advancer", w);
    o.cut(); pool<nemi::game::Altitude>(o, "altitude", w);
    o.cut(); pool<nemi::game::Ammo>(o, "ammo", w);
    o.cut(); pool<nemi::game::Area>(o, "area", w);
    o.cut(); pool<nemi::game::ArsenalCrate>(o, "arsenal_crate", w);
    o.cut(); pool<nemi::game::AuthoredPose>(o, "authored_pose", w);
    o.cut(); pool<nemi::game::AutoTrainState>(o, "auto_train_state", w);
    o.cut(); pool<nemi::game::Belt>(o, "belt", w);
    o.cut(); pool<nemi::game::Boarded>(o, "boarded", w);
    o.cut(); pool<nemi::game::BridgeLaid>(o, "bridge_laid", w);
    o.cut(); pool<nemi::game::Buffs>(o, "buffs", w);
    o.cut(); pool<nemi::game::CampaignFight>(o, "campaign_fight", w);
    o.cut(); pool<nemi::game::Capture>(o, "capture", w);
    o.cut(); pool<nemi::game::Cargo>(o, "cargo", w);
    o.cut(); pool<nemi::game::Carrier>(o, "carrier", w);
    o.cut(); pool<nemi::game::CarryCar>(o, "carry_car", w);
    o.cut(); pool<nemi::game::Channel>(o, "channel", w);
    o.cut(); pool<nemi::game::CharacterUnit>(o, "character_unit", w);
    o.cut(); pool<nemi::game::ClaimState>(o, "claim_state", w);
    o.cut(); pool<nemi::game::Combat>(o, "combat", w);
    o.cut(); pool<nemi::game::ComputerPlayerState>(o, "computer_player_state", w);
    o.cut(); pool<nemi::game::Construction>(o, "construction", w);
    o.cut(); pool<nemi::game::Crafter>(o, "crafter", w);
    o.cut(); pool<nemi::game::CrossingWait>(o, "crossing_wait", w);
    o.cut(); pool<nemi::game::CustodyCar>(o, "custody_car", w);
    o.cut(); pool<nemi::game::CustodyPlayer>(o, "custody_player", w);
    o.cut(); pool<nemi::game::DamageTaken>(o, "damage_taken", w);
    o.cut(); pool<nemi::game::DefeatGuard>(o, "defeat_guard", w);
    o.cut(); pool<nemi::game::DirectControlPilot>(o, "direct_control_pilot", w);
    o.cut(); pool<nemi::game::Eater>(o, "eater", w);
    o.cut(); pool<nemi::game::EncAdd>(o, "enc_add", w);
    o.cut(); pool<nemi::game::EncBossState>(o, "enc_boss_state", w);
    o.cut(); pool<nemi::game::EncCast>(o, "enc_cast", cw);
    o.cut(); pool<nemi::game::EncMobState>(o, "enc_mob_state", w);
    o.cut(); pool<nemi::game::EnvBlizzard>(o, "env_blizzard", w);
    o.cut(); pool<nemi::game::Extractor>(o, "extractor", w);
    o.cut(); pool<nemi::game::FieldAttackRun>(o, "field_attack_run", w);
    o.cut(); pool<nemi::game::FieldSelfDestruct>(o, "field_self_destruct", w);
    o.cut(); pool<nemi::game::FieldStockpile>(o, "field_stockpile", w);
    o.cut(); pool<nemi::game::Footprint>(o, "footprint", w);
    o.cut(); pool<nemi::game::Formation>(o, "formation", w);
    o.cut(); pool<nemi::game::Garrison>(o, "garrison", w);
    o.cut(); pool<nemi::game::GarrisonGrowthMod>(o, "garrison_growth_mod", w);
    o.cut(); pool<nemi::GridBody>(o, "grid_body", w);
    o.cut(); pool<nemi::game::GroupTag>(o, "group_tag", w);
    o.cut(); pool<nemi::game::GrowState>(o, "grow_state", w);
    o.cut(); pool<nemi::game::Guard>(o, "guard", w);
    o.cut(); pool<nemi::heat::HeatVolume>(o, "heat_volume", w);
    o.cut(); pool<nemi::game::Hero>(o, "hero", w);
    o.cut(); pool<nemi::game::InCustody>(o, "in_custody", w);
    o.cut(); pool<nemi::game::Inventory>(o, "inventory", w);
    o.cut(); pool<nemi::game::ItemBag>(o, "item_bag", w);
    o.cut(); pool<nemi::lib::mechanics::transmute::TransferAccess<transmute::Rule<transmute::BodyProperties, &transmute::BodyProperties::massKg, units::Unit::Kilogram>>>(o, "kilogram", w);
    o.cut(); pool<nemi::game::LaneWalker>(o, "lane_walker", w);
    o.cut(); pool<nemi::game::MapRegion>(o, "map_region", w);
    o.cut(); pool<nemi::game::MapWave>(o, "map_wave", w);
    o.cut(); pool<nemi::game::MapZone>(o, "map_zone", w);
    o.cut(); pool<nemi::game::Merging>(o, "merging", w);
    o.cut(); pool<nemi::game::Mobile>(o, "mobile", w);
    o.cut(); pool<nemi::game::ModePointStats>(o, "mode_point_stats", w);
    o.cut(); pool<nemi::game::Morale>(o, "morale", w);
    o.cut(); pool<nemi::game::Needs>(o, "needs", w);
    o.cut(); pool<nemi::game::ObjectDeformation>(o, "object_deformation", w);
    o.cut(); pool<nemi::game::Orders>(o, "orders", w);
    o.cut(); pool<nemi::Owner>(o, "owner", w);
    o.cut(); pool<nemi::game::PlanetSeaVolumeComponent>(o, "planet_sea_volume_component", w);
    o.cut(); pool<nemi::game::PlayerEconomy>(o, "player_economy", w);
    o.cut(); pool<nemi::PlayerInfo>(o, "player_info", w);
    o.cut(); pool<nemi::game::PortalState>(o, "portal_state", w);
    o.cut(); pool<nemi::game::Possessed>(o, "possessed", w);
    o.cut(); pool<nemi::game::Production>(o, "production", w);
    o.cut(); pool<nemi::game::ProgUnit>(o, "prog_unit", w);
    o.cut(); pool<nemi::game::Projectile>(o, "projectile", w);
    o.cut(); pool<nemi::game::Pulled>(o, "pulled", w);
    o.cut(); pool<nemi::game::RaidPlayer>(o, "raid_player", w);
    o.cut(); pool<nemi::game::RaidUse>(o, "raid_use", w);
    o.cut(); pool<nemi::game::RallyPath>(o, "rally_path", w);
    o.cut(); pool<nemi::lib::mechanics::transmute::TransferAccess<transmute::Rule<transmute::BodyProperties, &transmute::BodyProperties::restitution, units::Unit::Ratio, true>>>(o, "ratiotrue", w);
    o.cut(); pool<nemi::game::ResourceStock>(o, "resource_stock", w);
    o.cut(); pool<nemi::game::Retreating>(o, "retreating", w);
    o.cut(); pool<nemi::game::ScriptCooldowns>(o, "script_cooldowns", w);
    o.cut(); pool<nemi::game::ScriptStats>(o, "script_stats", w);
    o.cut(); pool<nemi::game::SendGate>(o, "send_gate", w);
    o.cut(); pool<nemi::game::ServiceCrew>(o, "service_crew", w);
    o.cut(); pool<nemi::game::ServiceHold>(o, "service_hold", w);
    o.cut(); pool<nemi::game::ServicePassenger>(o, "service_passenger", w);
    o.cut(); pool<nemi::game::Shield>(o, "shield", w);
    o.cut(); pool<nemi::game::SideAbilities>(o, "side_abilities", w);
    o.cut(); pool<nemi::game::SideAllyRequests>(o, "side_ally_requests", w);
    o.cut(); pool<nemi::game::SideAutoBuilt>(o, "side_auto_built", w);
    o.cut(); pool<nemi::game::SideCareer>(o, "side_career", w);
    o.cut(); pool<nemi::game::SideDeck>(o, "side_deck", w);
    o.cut(); pool<nemi::game::SideFogMemory>(o, "side_fog_memory", w);
    o.cut(); pool<nemi::game::SideFogSeen>(o, "side_fog_seen", w);
    o.cut(); pool<nemi::game::SideHand>(o, "side_hand", w);
    o.cut(); pool<nemi::game::SideMatch>(o, "side_match", w);
    o.cut(); pool<nemi::game::SidePossessed>(o, "side_possessed", w);
    o.cut(); pool<nemi::game::SideProgression>(o, "side_progression", w);
    o.cut(); pool<nemi::game::SidePrompt>(o, "side_prompt", w);
    o.cut(); pool<nemi::game::SideRoomCells>(o, "side_room_cells", w);
    o.cut(); pool<nemi::game::SideTerritory>(o, "side_territory", w);
    o.cut(); pool<nemi::game::SideVisibleCells>(o, "side_visible_cells", w);
    o.cut(); pool<nemi::game::SideVision>(o, "side_vision", w);
    o.cut(); pool<nemi::game::SpeedModifier>(o, "speed_modifier", w);
    o.cut(); pool<nemi::game::Squad>(o, "squad", w);
    o.cut(); pool<nemi::game::Stance>(o, "stance", w);
    o.cut(); pool<nemi::game::StandIn>(o, "stand_in", w);
    o.cut(); pool<nemi::game::Statuses>(o, "statuses", w);
    o.cut(); pool<nemi::game::Summon>(o, "summon", w);
    o.cut(); pool<nemi::game::Suppression>(o, "suppression", w);
    o.cut(); pool<nemi::game::TeleportBack>(o, "teleport_back", w);
    o.cut(); pool<nemi::game::Trader>(o, "trader", w);
    o.cut(); pool<nemi::game::TrafficCar>(o, "traffic_car", w);
    o.cut(); pool<nemi::game::TrafficPerson>(o, "traffic_person", w);
    o.cut(); pool<nemi::game::TrafficUsedCar>(o, "traffic_used_car", w);
    o.cut(); pool<nemi::game::Transfer>(o, "transfer", w);
    o.cut(); pool<nemi::Transform>(o, "transform", w);
    o.cut(); pool<nemi::game::Transit>(o, "transit", w);
    o.cut(); pool<nemi::game::Transport>(o, "transport", w);
    o.cut(); pool<nemi::game::TrapState>(o, "trap_state", w);
    o.cut(); pool<nemi::game::TurnBudget>(o, "turn_budget", w);
    o.cut(); pool<nemi::game::Turret>(o, "turret", w);
    o.cut(); pool<nemi::game::Unit>(o, "unit", w);
    o.cut(); pool<nemi::game::UpgradeModifier>(o, "upgrade_modifier", w);
    o.cut(); pool<nemi::game::VehicleDoor>(o, "vehicle_door", w);
    o.cut(); pool<nemi::vehicles::VehicleDrive>(o, "vehicle_drive", w);
    o.cut(); pool<nemi::vehicles::VehicleOccupant>(o, "vehicle_occupant", w);
    o.cut(); pool<nemi::game::VehicleSignals>(o, "vehicle_signals", w);
    o.cut(); pool<nemi::game::Veteran>(o, "veteran", w);
    o.cut(); pool<nemi::lib::nereid::WaterSphereComponent>(o, "water_sphere_component", w);
    o.cut(); pool<nemi::lib::nereid::WaterSphereWavesComponent>(o, "water_sphere_waves_component", w);
    o.cut(); pool<nemi::game::Weathering>(o, "weathering", w);
    o.cut(); pool<nemi::game::Workshop>(o, "workshop", w);
    o.cut(); single<nemi::game::AIPlayersConfig>(o, "ai_players_config", w);
    o.cut(); single<nemi::game::ArsenalRules>(o, "arsenal_rules", w);
    o.cut(); single<nemi::game::ArsenalStore>(o, "arsenal_store", w);
    o.cut(); single<nemi::game::CareerRules>(o, "career_rules", w);
    o.cut(); single<nemi::game::CommerceRules>(o, "commerce_rules", w);
    o.cut(); single<nemi::game::CommerceStore>(o, "commerce_store", w);
    o.cut(); single<nemi::game::DeformationContacts>(o, "deformation_contacts", w);
    o.cut(); single<nemi::game::DirectControlConfig>(o, "direct_control_config", w);
    o.cut(); single<nemi::game::DirectControlStore>(o, "direct_control_store", w);
    o.cut(); single<nemi::game::DrivingConfig>(o, "driving_config", w);
    o.cut(); single<nemi::game::DrivingDecks>(o, "driving_decks", w);
    o.cut(); single<nemi::game::DungeonRooms>(o, "dungeon_rooms", w);
    o.cut(); single<nemi::game::EncPreferred>(o, "enc_preferred", w);
    o.cut(); single<nemi::game::EncounterCasts>(o, "encounter_casts", w);
    o.cut(); single<nemi::game::EncounterConfig>(o, "encounter_config", w);
    o.cut(); single<nemi::game::EncounterStore>(o, "encounter_store", w);
    o.cut(); single<nemi::game::EnvState>(o, "env_state", w);
    o.cut(); single<nemi::game::EnvironmentConfig>(o, "environment_config", w);
    o.cut(); single<nemi::game::FieldOpsRules>(o, "field_ops_rules", w);
    o.cut(); single<nemi::game::FieldOpsStore>(o, "field_ops_store", w);
    o.cut(); single<nemi::game::GridFieldStore>(o, "grid_field_store", w);
    o.cut(); single<nemi::game::GridFieldsConfig>(o, "grid_fields_config", w);
    o.cut(); single<nemi::GridHits>(o, "grid_hits", w);
    o.cut(); single<nemi::game::LaneNetwork>(o, "lane_network", w);
    o.cut(); single<nemi::LocalInputHistory>(o, "local_input_history", w);
    o.cut(); single<nemi::game::MapZoneIndex>(o, "map_zone_index", w);
    o.cut(); single<nemi::game::MatchOutcome>(o, "match_outcome", w);
    o.cut(); single<nemi::game::ModesConfig>(o, "modes_config", w);
    o.cut(); single<nemi::game::PlanetSurfaceState>(o, "planet_surface_state", w);
    o.cut(); single<nemi::PlayerRoster>(o, "player_roster", w);
    o.cut(); single<nemi::game::ProgressionConfig>(o, "progression_config", w);
    o.cut(); single<nemi::game::ProgressionStore>(o, "progression_store", w);
    o.cut(); single<nemi::game::PromptStore>(o, "prompt_store", w);
    o.cut(); single<nemi::vehicles::RaceState>(o, "race_state", w);
    o.cut(); single<nemi::game::RaidRules>(o, "raid_rules", w);
    o.cut(); single<nemi::game::RaidStore>(o, "raid_store", w);
    o.cut(); single<nemi::game::ResurfaceQueue>(o, "resurface_queue", w);
    o.cut(); single<nemi::game::RoutesConfig>(o, "routes_config", w);
    o.cut(); single<nemi::game::ScriptStore>(o, "script_store", w);
    o.cut(); single<nemi::game::SensorContacts>(o, "sensor_contacts", w);
    o.cut(); single<nemi::game::SensorRules>(o, "sensor_rules", w);
    o.cut(); single<nemi::game::ServiceLedger>(o, "service_ledger", w);
    o.cut(); single<nemi::game::SettlerRoads>(o, "settler_roads", w);
    o.cut(); single<nemi::SharedMatch>(o, "shared_match", w);
    o.cut(); single<nemi::game::GameState>(o, "state", w);
    o.cut(); single<nemi::game::TrafficConfig>(o, "traffic_config", w);
    o.cut(); single<nemi::game::TrafficStore>(o, "traffic_store", w);
    o.cut(); single<nemi::game::TriggerState>(o, "trigger_state", w);
    o.cut(); single<nemi::game::TriggersConfig>(o, "triggers_config", w);
    o.cut(); single<nemi::game::VisionScratch>(o, "vision_scratch", w);
    o.cut(); single<nemi::lib::mechanics::WavePacingState>(o, "wave_pacing_state", w);
    o.cut(); core_ai_kind(o, sim);
    o.cut(); core_avoidance_job_seq(o, sim);
    o.cut(); core_gameplay_run(o, sim);
    o.cut(); core_generic_separation(o, sim);
    o.cut(); core_grid(o, sim);
    o.cut(); core_modes(o, sim);
    o.cut(); core_native_filtering(o, sim);
    o.cut(); core_rules(o, sim);
    o.cut(); core_triggers(o, sim);
    o.cut(); core_vision_ref(o, sim);
}
static void take(In& i, nemi::game::AbilityState& x) {
    get(i, x.readyAt);
    get(i, x.charges);
    get(i, x.chargeAt);
    get(i, x.init);
    get(i, x.busyUntil);
}
static void take(In& i, nemi::game::Advancer& x) {
    get(i, x.unused);
}
static void take(In& i, nemi::game::Altitude& x) {
    get(i, x.target);
    get(i, x.y);
}
static void take(In& i, nemi::game::Ammo& x) {
    get(i, x.left);
    get(i, x.init);
}
static void take(In& i, nemi::game::Area& x) {
    get(i, x.caster);
    get(i, x.sourceType);
    get(i, x.effList);
    get(i, x.effIndex);
    get(i, x.fireAt);
    get(i, x.nextAt);
    get(i, x.endAt);
    get(i, x.radius);
    get(i, x.triggers);
    get(i, x.touched);
    get(i, x.dir);
    get(i, x.dest);
    get(i, x.lane);
    get(i, x.lanePos);
    get(i, x.laneReverse);
    get(i, x.follow);
    get(i, x.scale);
    get(i, x.goal);
    get(i, x.arrived);
    get(i, x.deaths);
    get(i, x.spent);
}
static void take(In& i, nemi::game::ArsenalCrate& x) {
    get(i, x.kind);
    get(i, x.respawnAt);
}
static void take(In& i, nemi::game::AuthoredPose& x) {
    get(i, x.hasY);
    get(i, x.y);
    get(i, x.rotX);
    get(i, x.rotZ);
    get(i, x.scale);
}
static void take(In& i, nemi::game::AutoTrainState& x) {
    get(i, x.timer);
}
static void take(In& i, nemi::game::Belt& x) {
    get(i, x.dir);
}
static void take(In& i, nemi::game::Boarded& x) {
    get(i, x.carrier);
    get(i, x.fires);
}
static void take(In& i, nemi::game::BridgeLaid& x) {
    get(i, x.laid);
    get(i, x.cells);
}
static void take(In& i, nemi::game::Buffs& x) {
    get(i, x.list);
    get(i, x.stunUntil);
}
static void take(In& i, nemi::game::CampaignFight& x) {
    get(i, x.senses);
    get(i, x.health);
    get(i, x.lastHp);
    get(i, x.penaltyMilli);
    get(i, x.crouching);
    get(i, x.aimYaw);
    get(i, x.previousPosition);
    get(i, x.shotNoisePending);
}
static void take(In& i, nemi::game::Capture& x) {
    get(i, x.progress);
    get(i, x.team);
}
static void take(In& i, nemi::game::Cargo& x) {
    get(i, x.res);
    get(i, x.amount);
    get(i, x.lastNode);
    get(i, x.lastPos);
    get(i, x.field);
}
static void take(In& i, nemi::game::Carrier& x) {
    get(i, x.from);
    get(i, x.to);
    get(i, x.res);
    get(i, x.amount);
    get(i, x.loaded);
}
static void take(In& i, nemi::game::CarryCar& x) {
    get(i, x.patient);
    get(i, x.owned);
    get(i, x.phase);
    get(i, x.since);
    get(i, x.carriedX);
    get(i, x.carriedZ);
    get(i, x.facingX);
    get(i, x.facingZ);
    get(i, x.entranceX);
    get(i, x.entranceZ);
    get(i, x.destinationX);
    get(i, x.destinationZ);
    get(i, x.wardFound);
}
static void take(In& i, nemi::game::Channel& x) {
    get(i, x.payload);
    get(i, x.target);
    get(i, x.point);
    get(i, x.startPos);
    get(i, x.nextAt);
    get(i, x.endAt);
    get(i, x.ability);
    get(i, x.interval);
}
static void take(In& i, nemi::game::CharacterUnit& x) {
    get(i, x.slot);
}
static void take(In& i, nemi::game::ClaimState& x) {
    get(i, x.acc);
}
static void take(In& i, nemi::game::Combat& x) {
    get(i, x.cooldown);
    get(i, x.target);
    get(i, x.acquireTimer);
    get(i, x.autoTarget);
    get(i, x.chargeTarget);
    get(i, x.chargeStart);
    get(i, x.slotTarget);
    get(i, x.slot);
    get(i, x.slotTick);
    get(i, x.slotPos);
    get(i, x.attackTiming);
}
static void take(In& i, nemi::game::ComputerPlayerState& x) {
    get(i, x.rng);
    get(i, x.cfg);
    get(i, x.next);
    get(i, x.wave);
    get(i, x.lastBuildTick);
    get(i, x.lastTechTick);
    get(i, x.saveForWorkers);
    get(i, x.saveForSiege);
    get(i, x.lastDungeonTick);
    get(i, x.lastSkillTick);
    get(i, x.savingFor);
    get(i, x.savingUntil);
    get(i, x.lastSettlersTick);
    get(i, x.lastMechTick);
    get(i, x.turnActed);
    get(i, x.configured);
    get(i, x.retreatPct);
    get(i, x.holdSec);
    get(i, x.crowdFree);
    get(i, x.crowdCost);
    get(i, x.rallyTick);
    get(i, x.lastSiteTick);
    get(i, x.allInTick);
    get(i, x.spotRetryTick);
    get(i, x.expandTick);
    get(i, x.rebalanceTick);
    get(i, x.raided);
    get(i, x.enemyDefenceless);
    get(i, x.hadStructure);
    get(i, x.terr);
    get(i, x.savedPass);
    get(i, x.home);
    get(i, x.enemyHome);
    get(i, x.hasHome);
    get(i, x.hasEnemy);
    get(i, x.homeCell);
    get(i, x.enemyCell);
    get(i, x.mainRoute);
    get(i, x.altRoute);
    get(i, x.routeTick);
    get(i, x.routeEnemyCell);
    get(i, x.rally);
    get(i, x.hasRally);
    get(i, x.chokeCell);
    get(i, x.watchCell);
    get(i, x.wave_units);
    get(i, x.scouts);
    get(i, x.waypoints);
    get(i, x.wp);
    get(i, x.wpTick);
    get(i, x.waveTick);
    get(i, x.holdUntil);
    get(i, x.waveMoveTick);
    get(i, x.waveCentre);
    get(i, x.waveStart);
    get(i, x.waveEnemyStructs);
    get(i, x.waveTarget);
    get(i, x.escalation);
    get(i, x.failedWaves);
    get(i, x.lastKillTick);
    get(i, x.lastEscalateTick);
    get(i, x.scoutTick);
    get(i, x.enemyStructsSeen);
    get(i, x.buildWatch);
    get(i, x.badSpots);
    get(i, x.noSpot);
    get(i, x.invaders);
    get(i, x.invadeBody);
    get(i, x.invasions);
    get(i, x.invadeTick);
    get(i, x.enemyOffBody);
    get(i, x.ctlKind);
}
static void take(In& i, nemi::game::Construction& x) {
    get(i, x.progress);
    get(i, x.paid);
    get(i, x.builder);
    get(i, x.selfBuild);
}
static void take(In& i, nemi::game::Crafter& x) {
    get(i, x.in);
    get(i, x.out);
    get(i, x.timer);
    get(i, x.outTimer);
}
static void take(In& i, nemi::game::CrossingWait& x) {
    get(i, x.reason);
    get(i, x.peeked);
    get(i, x.clearUntil);
    get(i, x.peekUntil);
}
static void take(In& i, nemi::game::CustodyCar& x) {
    get(i, x.prisoner);
    get(i, x.owned);
    get(i, x.phase);
    get(i, x.since);
    get(i, x.wasDisabled);
    get(i, x.wasPossessed);
    get(i, x.doorOpen);
    get(i, x.doorX);
    get(i, x.doorZ);
    get(i, x.entryX);
    get(i, x.entryZ);
    get(i, x.crewHeld);
}
static void take(In& i, nemi::game::CustodyPlayer& x) {
    get(i, x.phase);
    get(i, x.car);
    get(i, x.deliveries);
}
static void take(In& i, nemi::game::DamageTaken& x) {
    get(i, x.mul);
}
static void take(In& i, nemi::game::DefeatGuard& x) {
    get(i, x.on);
}
static void take(In& i, nemi::game::DirectControlPilot& x) {
    get(i, x.hero);
    get(i, x.heroType);
    get(i, x.home);
    get(i, x.respawnAt);
    get(i, x.input);
    get(i, x.inputTick);
    get(i, x.controlHeld);
    get(i, x.vel);
    get(i, x.target);
    get(i, x.retargetAt);
    get(i, x.held);
    get(i, x.heldAngle);
    get(i, x.heldDir);
    get(i, x.casting);
    get(i, x.castAt);
    get(i, x.castTarget);
    get(i, x.castPoint);
    get(i, x.escapeReadyAt);
    get(i, x.squad);
}
static void take(In& i, nemi::game::Eater& x) {
    get(i, x.kills);
}
static void take(In& i, nemi::game::EncAdd& x) {
    get(i, x.boss);
    get(i, x.phase);
    get(i, x.wave);
}
static void take(In& i, nemi::game::EncBossState& x) {
    get(i, x.brain);
    get(i, x.target);
    get(i, x.participant);
    get(i, x.window);
    get(i, x.engaged);
    get(i, x.defeated);
    get(i, x.damageMilli);
    get(i, x.speedMilli);
    get(i, x.goal);
}
static void take(In& i, nemi::game::EncCast& x) {
    get(i, x.t);
    get(i, x.caster);
    get(i, x.owner);
    get(i, x.attack);
    get(i, x.damageMilli);
}
static void take(In& i, nemi::game::EncMobState& x) {
    get(i, x.brain);
    get(i, x.priority);
    get(i, x.home);
    get(i, x.goal);
    get(i, x.order);
    get(i, x.readyAt);
}
static void take(In& i, nemi::game::EnvBlizzard& x) {
    get(i, x.blizzard);
    get(i, x.resist);
}
static void take(In& i, nemi::game::Extractor& x) {
    get(i, x.nodeType);
    get(i, x.remaining);
}
static void take(In& i, nemi::game::FieldAttackRun& x) {
    get(i, x.target);
    get(i, x.goal);
    get(i, x.dir);
}
static void take(In& i, nemi::game::FieldSelfDestruct& x) {
    get(i, x.at);
}
static void take(In& i, nemi::game::FieldStockpile& x) {
    get(i, x.count);
    get(i, x.progress);
}
static void take(In& i, nemi::game::Footprint& x) {
    get(i, x.x);
    get(i, x.y);
    get(i, x.w);
    get(i, x.h);
}
static void take(In& i, nemi::game::Formation& x) {
    get(i, x.group);
    get(i, x.shape);
    get(i, x.offset);
}
static void take(In& i, nemi::game::Garrison& x) {
    get(i, x.count);
    get(i, x.growth);
    get(i, x.damageAcc);
    get(i, x.pendingOut);
    get(i, x.lost);
    get(i, x.pendingGroup);
    get(i, x.pendingTarget);
}
static void take(In& i, nemi::game::GarrisonGrowthMod& x) {
    get(i, x.rate);
    get(i, x.cap);
}
static void take(In& i, nemi::GridBody& x) {
    get(i, x.team);
    get(i, x.structure);
    get(i, x.radius);
    get(i, x.min);
    get(i, x.max);
}
static void take(In& i, nemi::game::GroupTag& x) {
    get(i, x.id);
    get(i, x.from);
    get(i, x.to);
}
static void take(In& i, nemi::game::GrowState& x) {
    get(i, x.timer);
}
static void take(In& i, nemi::game::Guard& x) {
    get(i, x.home);
    get(i, x.leash);
    get(i, x.returning);
    get(i, x.nextWander);
}
static void take(In& i, nemi::heat::HeatVolume& x) {
    get(i, x.field);
    get(i, x.origin);
    get(i, x.climate);
    get(i, x.walls);
    get(i, x.stopped);
    get(i, x.seen);
    get(i, x.melted);
    get(i, x.frozen);
    get(i, x.boiled);
}
static void take(In& i, nemi::game::Hero& x) {
    get(i, x.level);
    get(i, x.xp);
    get(i, x.skill);
    get(i, x.points);
}
static void take(In& i, nemi::game::InCustody& x) {
    get(i, x.car);
}
static void take(In& i, nemi::game::Inventory& x) {
    get(i, x.have);
    get(i, x.incoming);
    get(i, x.reserved);
}
static void take(In& i, nemi::game::ItemBag& x) {
    get(i, x.items);
    get(i, x.charges);
}
static void take(In& i, nemi::lib::mechanics::transmute::TransferAccess<transmute::Rule<transmute::BodyProperties, &transmute::BodyProperties::massKg, units::Unit::Kilogram>>& x) {
    get(i, x.send);
    get(i, x.receive);
    get(i, x.lastSent);
    get(i, x.allowCopy);
}
static void take(In& i, nemi::game::LaneWalker& x) {
    get(i, x.lane);
    get(i, x.pos);
    get(i, x.reverse);
}
static void take(In& i, nemi::game::MapRegion& x) {
    get(i, x.slot);
    get(i, x.owner);
    get(i, x.name);
    get(i, x.adjacent);
    get(i, x.center);
}
static void take(In& i, nemi::game::MapWave& x) {
    get(i, x.slot);
    get(i, x.definition);
}
static void take(In& i, nemi::game::MapZone& x) {
    get(i, x.slot);
    get(i, x.name);
    get(i, x.bounds);
}
static void take(In& i, nemi::game::Merging& x) {
    get(i, x.partner);
}
static void take(In& i, nemi::game::Mobile& x) {
    get(i, x.path);
    get(i, x.pathPos);
    get(i, x.goal);
    get(i, x.moving);
    get(i, x.goalRadius);
    get(i, x.stuck);
    get(i, x.roadPath);
    get(i, x.vel);
    get(i, x.yieldHome);
    get(i, x.yieldUntil);
    get(i, x.yielded);
    get(i, x.flow);
    get(i, x.flowRadius);
    get(i, x.flowStuck);
    get(i, x.flowGoalCell);
    get(i, x.flowArea);
    get(i, x.flowNear);
    get(i, x.flowArrived);
    get(i, x.pathWait);
    get(i, x.pathWaitTick);
    get(i, x.pathWaitNodes);
    get(i, x.pathWaitPriority);
    get(i, x.pathWaitSoft);
    get(i, x.pathWaitClear);
    get(i, x.plan);
    get(i, x.planTick);
}
static void take(In& i, nemi::game::ModePointStats& x) {
    get(i, x.produced);
    get(i, x.kills);
}
static void take(In& i, nemi::game::Morale& x) {
    get(i, x.value);
    get(i, x.fatigue);
    get(i, x.run);
    get(i, x.lastPos);
    get(i, x.chargeTick);
    get(i, x.lastCharge);
    get(i, x.lastFire);
    get(i, x.state);
    get(i, x.init);
    get(i, x.outOfSupply);
}
static void take(In& i, nemi::game::Needs& x) {
    get(i, x.hunger);
    get(i, x.sleep);
    get(i, x.happiness);
    get(i, x.payTimer);
    get(i, x.unhappyTime);
    get(i, x.leaving);
}
static void take(In& i, nemi::game::ObjectDeformation& x) {
    get(i, x.shape);
}
static void take(In& i, nemi::game::Orders& x) {
    get(i, x.queue);
}
static void take(In& i, nemi::Owner& x) {
    get(i, x.player);
}
static void take(In& i, nemi::game::PlanetSeaVolumeComponent& x) {
    get(i, x.targetCm3);
    get(i, x.unresolvedCm3);
}
static void take(In& i, nemi::game::PlayerEconomy& x) {
    get(i, x.stock);
    get(i, x.cap);
    get(i, x.income);
    get(i, x.capProvided);
    get(i, x.capUsed);
    get(i, x.disabledTags);
    get(i, x.productionMult);
    get(i, x.supplyUsed);
    get(i, x.supplyCap);
    get(i, x.typeCount);
    get(i, x.typeCountAll);
    get(i, x.researched);
    get(i, x.researching);
    get(i, x.mods);
    get(i, x.gatherMult);
    get(i, x.regions);
    get(i, x.faction);
    get(i, x.typeDisabled);
    get(i, x.statuses);
    get(i, x.statusFlags);
    get(i, x.gatherMultRes);
    get(i, x.heroesMade);
    get(i, x.deadHeroes);
    get(i, x.fieldCells);
    get(i, x.point2);
}
static void take(In& i, nemi::PlayerInfo& x) {
    get(i, x.slot);
    get(i, x.name);
    get(i, x.team);
    get(i, x.alive);
    get(i, x.controller);
}
static void take(In& i, nemi::game::PortalState& x) {
    get(i, x.timer);
}
static void take(In& i, nemi::game::Possessed& x) {
    get(i, x.dir);
    get(i, x.target);
    get(i, x.fire);
    get(i, x.lastTick);
}
static void take(In& i, nemi::game::Production& x) {
    get(i, x.queue);
    get(i, x.rally);
    get(i, x.hasRally);
    get(i, x.rallyTarget);
    get(i, x.ready);
    get(i, x.charges);
    get(i, x.chargeTimer);
}
static void take(In& i, nemi::game::ProgUnit& x) {
    get(i, x.player);
    get(i, x.slot);
    get(i, x.bearer);
    get(i, x.shots);
}
static void take(In& i, nemi::game::Projectile& x) {
    get(i, x.target);
    get(i, x.source);
    get(i, x.aim);
    get(i, x.speed);
    get(i, x.damage);
    get(i, x.splash);
    get(i, x.damageType);
    get(i, x.owner);
    get(i, x.layers);
    get(i, x.effList);
    get(i, x.effIndex);
    get(i, x.onHit);
    get(i, x.onHitChance);
    get(i, x.sourceType);
    get(i, x.start);
    get(i, x.travel);
    get(i, x.total);
    get(i, x.scale);
    get(i, x.program);
    get(i, x.weapon);
}
static void take(In& i, nemi::game::Pulled& x) {
    get(i, x.target);
    get(i, x.start);
    get(i, x.dist);
    get(i, x.way);
    get(i, x.vel);
    get(i, x.accel);
    get(i, x.minVel);
    get(i, x.maxVel);
    get(i, x.done);
}
static void take(In& i, nemi::game::RaidPlayer& x) {
    get(i, x.slot);
    get(i, x.team);
    get(i, x.status);
    get(i, x.endTick);
    get(i, x.point);
    get(i, x.killer);
    get(i, x.kills);
    get(i, x.hadRaider);
    get(i, x.secured);
    get(i, x.lost);
    get(i, x.carriedRes);
    get(i, x.securedRes);
    get(i, x.objProgress);
    get(i, x.objDone);
    get(i, x.hpSum);
    get(i, x.hit);
    get(i, x.receipt);
}
static void take(In& i, nemi::game::RaidUse& x) {
    get(i, x.user);
    get(i, x.progress);
    get(i, x.done);
    get(i, x.readyAt);
}
static void take(In& i, nemi::game::RallyPath& x) {
    get(i, x.points);
}
static void take(In& i, nemi::lib::mechanics::transmute::TransferAccess<transmute::Rule<transmute::BodyProperties, &transmute::BodyProperties::restitution, units::Unit::Ratio, true>>& x) {
    get(i, x.send);
    get(i, x.receive);
    get(i, x.lastSent);
    get(i, x.allowCopy);
}
static void take(In& i, nemi::game::ResourceStock& x) {
    get(i, x.res);
    get(i, x.amount);
    get(i, x.infinite);
}
static void take(In& i, nemi::game::Retreating& x) {
    get(i, x.to);
    get(i, x.point);
}
static void take(In&, nemi::game::ScriptCooldowns&) {
}
static void take(In& i, nemi::game::ScriptStats& x) {
    get(i, x.list);
}
static void take(In& i, nemi::game::SendGate& x) {
    get(i, x.refuseIncoming);
    get(i, x.refuseOutgoing);
}
static void take(In& i, nemi::game::ServiceCrew& x) {
    get(i, x.car);
    get(i, x.since);
}
static void take(In& i, nemi::game::ServiceHold& x) {
    get(i, x.by);
}
static void take(In& i, nemi::game::ServicePassenger& x) {
    get(i, x.claim);
    get(i, x.aboard);
    get(i, x.seen);
    get(i, x.walkRequest);
    get(i, x.walkResult);
    get(i, x.walkDone);
    get(i, x.walkX);
    get(i, x.walkZ);
}
static void take(In& i, nemi::game::Shield& x) {
    get(i, x.value);
    get(i, x.lastHit);
}
static void take(In& i, nemi::game::SideAbilities& x) {
    get(i, x.list);
}
static void take(In& i, nemi::game::SideAllyRequests& x) {
    get(i, x.to);
}
static void take(In& i, nemi::game::SideAutoBuilt& x) {
    get(i, x.count);
}
static void take(In& i, nemi::game::SideCareer& x) {
    get(i, x.careers);
}
static void take(In& i, nemi::game::SideDeck& x) {
    get(i, x.abilities);
}
static void take(In& i, nemi::game::SideFogMemory& x) {
    get(i, x.records);
}
static void take(In& i, nemi::game::SideFogSeen& x) {
    get(i, x.cells);
}
static void take(In& i, nemi::game::SideHand& x) {
    get(i, x.units);
}
static void take(In& i, nemi::game::SideMatch& x) {
    get(i, x.zone);
    get(i, x.ruleOn);
    get(i, x.level);
    get(i, x.decayTimer);
    get(i, x.lastStock);
    get(i, x.lastGain);
    get(i, x.stats);
    get(i, x.abilityUses);
    get(i, x.outcome);
}
static void take(In& i, nemi::game::SidePossessed& x) {
    get(i, x.unit);
}
static void take(In& i, nemi::game::SideProgression& x) {
    get(i, x.magnet);
    get(i, x.kills);
}
static void take(In& i, nemi::game::SidePrompt& x) {
    get(i, x.prompt);
}
static void take(In& i, nemi::game::SideRoomCells& x) {
    get(i, x.perRoom);
}
static void take(In& i, nemi::game::SideTerritory& x) {
    get(i, x.cells);
}
static void take(In& i, nemi::game::SideVisibleCells& x) {
    get(i, x.cells);
}
static void take(In& i, nemi::game::SideVision& x) {
    get(i, x.cells);
}
static void take(In& i, nemi::game::SpeedModifier& x) {
    get(i, x.add);
    get(i, x.mul);
}
static void take(In& i, nemi::game::Squad& x) {
    get(i, x.reinforceTimer);
    get(i, x.reinforcing);
}
static void take(In& i, nemi::game::Stance& x) {
    get(i, x.mode);
    get(i, x.home);
    get(i, x.homeSet);
}
static void take(In& i, nemi::game::StandIn& x) {
    get(i, x.victim);
    get(i, x.original);
}
static void take(In& i, nemi::game::Statuses& x) {
    get(i, x.list);
    get(i, x.flags);
}
static void take(In& i, nemi::game::Summon& x) {
    get(i, x.expire);
    get(i, x.summonerType);
    get(i, x.summoner);
}
static void take(In& i, nemi::game::Suppression& x) {
    get(i, x.value);
}
static void take(In& i, nemi::game::TeleportBack& x) {
    get(i, x.home);
    get(i, x.at);
    get(i, x.caster);
}
static void take(In& i, nemi::game::Trader& x) {
    get(i, x.home);
    get(i, x.dest);
    get(i, x.loaded);
}
static void take(In& i, nemi::game::TrafficCar& x) {
    get(i, x.e);
    get(i, x.kind);
    get(i, x.lastStop);
    get(i, x.dwellUntil);
    get(i, x.line);
    get(i, x.lineLeg);
    get(i, x.service);
    get(i, x.task);
    get(i, x.call);
    get(i, x.taskUntil);
    get(i, x.destPiece);
    get(i, x.homePiece);
    get(i, x.destAlong);
    get(i, x.homeAlong);
    get(i, x.citizen);
    get(i, x.crew);
    get(i, x.route);
    get(i, x.wp);
    get(i, x.tailPiece);
    get(i, x.tailDir);
    get(i, x.tailLane);
    get(i, x.cruise);
    get(i, x.stopped);
    get(i, x.blocker);
    get(i, x.ignore);
    get(i, x.reverseUntil);
    get(i, x.ignoreUntil);
    get(i, x.lostSince);
    get(i, x.anchor);
    get(i, x.anchorTick);
    get(i, x.input);
}
static void take(In& i, nemi::game::TrafficPerson& x) {
    get(i, x.e);
    get(i, x.state);
    get(i, x.path);
    get(i, x.idx);
    get(i, x.legEnd);
    get(i, x.leg);
    get(i, x.legPt);
    get(i, x.until);
    get(i, x.moved);
    get(i, x.side);
    get(i, x.hp);
    get(i, x.lastPos);
    get(i, x.panic);
    get(i, x.citizen);
    get(i, x.goal);
}
static void take(In& i, nemi::game::TrafficUsedCar& x) {
    get(i, x.since);
}
static void take(In& i, nemi::game::Transfer& x) {
    get(i, x.from);
    get(i, x.to);
    get(i, x.owner);
    get(i, x.toGrab);
    get(i, x.collected);
    get(i, x.acc);
    get(i, x.grabLeft);
    get(i, x.grabVel);
    get(i, x.wait);
    get(i, x.fillLeft);
    get(i, x.fillVel);
}
static void take(In& i, nemi::Transform& x) {
    get(i, x.pos);
    get(i, x.prevPos);
    get(i, x.yaw);
}
static void take(In& i, nemi::game::Transit& x) {
    get(i, x.from);
    get(i, x.to);
    get(i, x.depart);
    get(i, x.arrive);
    get(i, x.fromWorld);
    get(i, x.toWorld);
    get(i, x.arrival);
}
static void take(In& i, nemi::game::Transport& x) {
    get(i, x.cargo);
    get(i, x.used);
    get(i, x.unloadAt);
    get(i, x.unloading);
    get(i, x.unloadAtPoint);
    get(i, x.nextUnload);
}
static void take(In& i, nemi::game::TrapState& x) {
    get(i, x.charges);
    get(i, x.readyAt);
}
static void take(In& i, nemi::game::TurnBudget& x) {
    get(i, x.move);
    get(i, x.shots);
    get(i, x.lastPos);
    get(i, x.turn);
}
static void take(In& i, nemi::game::Turret& x) {
    get(i, x.dir);
    get(i, x.init);
}
static void take(In& i, nemi::game::Unit& x) {
    get(i, x.type);
    get(i, x.hp);
    get(i, x.flags);
    get(i, x.lastAttacker);
    get(i, x.facing);
    get(i, x.energy);
    get(i, x.lastHitBy);
}
static void take(In& i, nemi::game::UpgradeModifier& x) {
    get(i, x.cost);
    get(i, x.time);
    get(i, x.replaceType);
    get(i, x.refuse);
}
static void take(In& i, nemi::game::VehicleDoor& x) {
    get(i, x.open);
}
static void take(In& i, nemi::vehicles::VehicleDrive& x) {
    get(i, x.type);
    get(i, x.controller);
    get(i, x.driver);
    get(i, x.player);
    get(i, x.doorUntil);
    get(i, x.locked);
    get(i, x.deck);
    get(i, x.autopilot);
    get(i, x.pilot);
    get(i, x.seats);
    get(i, x.requests);
}
static void take(In& i, nemi::vehicles::VehicleOccupant& x) {
    get(i, x.vehicle);
    get(i, x.type);
    get(i, x.position);
    get(i, x.yaw);
    get(i, x.speed);
    get(i, x.deck);
}
static void take(In& i, nemi::game::VehicleSignals& x) {
    get(i, x.beacon);
    get(i, x.siren);
}
static void take(In& i, nemi::game::Veteran& x) {
    get(i, x.level);
    get(i, x.xp);
    get(i, x.lastHit);
}
static void take(In& i, nemi::lib::nereid::WaterSphereComponent& x) {
    get(i, x.kind);
    get(i, x.center);
    get(i, x.surfaceRadius);
    get(i, x.floorRadius);
    get(i, x.axis);
    get(i, x.currentSpeed);
    get(i, x.priority);
    get(i, x.enabled);
}
static void take(In& i, nemi::lib::nereid::WaterSphereWavesComponent& x) {
    get(i, x.amplitude);
    get(i, x.period);
    get(i, x.cycles);
    get(i, x.direction);
}
static void take(In& i, nemi::game::Weathering& x) {
    get(i, x.bare);
}
static void take(In& i, nemi::game::Workshop& x) {
    get(i, x.progress);
    get(i, x.running);
}
static void take(In& i, nemi::SimEvent& x) {
    get(i, x.type);
    get(i, x.player);
    get(i, x.a);
    get(i, x.b);
    get(i, x.value);
    get(i, x.pos);
    get(i, x.flags);
    get(i, x.resource);
    get(i, x.subjectType);
    get(i, x.subjectOwner);
    get(i, x.subjectKey);
    get(i, x.message);
    get(i, x.chain);
    get(i, x.presentation);
    get(i, x.motion);
}
static void take(In& i, nemi::lib::mechanics::SensesState& x) {
    get(i, x.observers);
    get(i, x.markers);
    get(i, x.nextMarker);
    get(i, x.alerts);
    get(i, x.disguises);
    get(i, x.hiding);
    get(i, x.lastTick);
    get(i, x.initialized);
}
static void take(In& i, nemi::lib::mechanics::HealthState& x) {
    get(i, x.bodies);
    get(i, x.lastTick);
    get(i, x.initialized);
}
static void take(In& i, nemi::game::AIConfig& x) {
    get(i, x.thinkTicks);
    get(i, x.workersPerBase);
    get(i, x.firstAttackArmy);
    get(i, x.armyGrowth);
    get(i, x.maxAttackArmy);
    get(i, x.aggression);
    get(i, x.terrain);
    get(i, x.climbWeight);
    get(i, x.exposureWeight);
    get(i, x.towers);
    get(i, x.scouts);
    get(i, x.escalateSeconds);
    get(i, x.invasionSize);
}
static void take(In& i, nemi::direct_control::Input& x) {
    get(i, x.moveAngle);
    get(i, x.moveMag);
    get(i, x.aimAngle);
    get(i, x.aim);
    get(i, x.fire);
}
static void take(In& i, nemi::lib::mechanics::BossState& x) {
    get(i, x.boss);
    get(i, x.phase);
    get(i, x.started);
    get(i, x.phaseStarted);
    get(i, x.readyAt);
    get(i, x.lastTick);
    get(i, x.cursor);
    get(i, x.attackReady);
    get(i, x.uses);
    get(i, x.addNext);
    get(i, x.pendingAttack);
    get(i, x.pendingKey);
    get(i, x.busy);
    get(i, x.enraged);
    get(i, x.defeated);
    get(i, x.initialized);
}
static void take(In& i, nemi::lib::mechanics::TelegraphInstance& x) {
    get(i, x.id);
    get(i, x.attack);
    get(i, x.source);
    get(i, x.team);
    get(i, x.target);
    get(i, x.started);
    get(i, x.lastTick);
    get(i, x.lastStrike);
    get(i, x.pose);
    get(i, x.caster);
    get(i, x.live);
    get(i, x.stepped);
    get(i, x.released);
    get(i, x.struck);
    get(i, x.hit);
}
static void take(In& i, nemi::lib::mechanics::MobState& x) {
    get(i, x.mode);
    get(i, x.target);
    get(i, x.goal);
    get(i, x.legFrom);
    get(i, x.until);
    get(i, x.lastTick);
    get(i, x.initialized);
}
static void take(In& i, nemi::heat::HeatField& x) {
    get(i, x.config_);
    get(i, x.laws_);
    get(i, x.matter_);
    get(i, x.was_);
    get(i, x.energy_);
    get(i, x.airT_);
    get(i, x.airG_);
    get(i, x.passes_);
    get(i, x.used_);
    get(i, x.stillFlow_);
    get(i, x.tick_);
    get(i, x.version_);
}
static void take(In& i, nemi::game::WaveDef& x) {
    get(i, x.tick);
    get(i, x.player);
    get(i, x.spawn);
    get(i, x.at);
    get(i, x.spread);
    get(i, x.every);
    get(i, x.growth);
    get(i, x.repeats);
    get(i, x.done);
    get(i, x.route);
}
static void take(In& i, nemi::game::TrigArea& x) {
    get(i, x.x);
    get(i, x.z);
    get(i, x.w);
    get(i, x.h);
}
static void take(In& i, nemi::projectile::State& x) {
    get(i, x.origin);
    get(i, x.enabled);
    get(i, x.direction);
    get(i, x.distanceLeft);
    get(i, x.lifetimeLeft);
    get(i, x.age);
    get(i, x.radius);
    get(i, x.damageScale);
    get(i, x.cursor);
    get(i, x.consumed);
    get(i, x.splitBudget);
    get(i, x.remaining);
    get(i, x.hit);
    get(i, x.gravity);
    get(i, x.verticalSpeed);
    get(i, x.ballistic);
}
static void take(In& i, nemi::game::ZoneState& x) {
    get(i, x.start);
    get(i, x.cur);
    get(i, x.rect);
    get(i, x.on);
}
static void take(In& i, nemi::game::Prompt& x) {
    get(i, x.id);
    get(i, x.title);
    get(i, x.lines);
    get(i, x.options);
}
static void take(In& i, nemi::lib::mechanics::VehicleInput& x) {
    get(i, x.throttle);
    get(i, x.brake);
    get(i, x.steer);
    get(i, x.pitch);
    get(i, x.roll);
    get(i, x.yaw);
    get(i, x.handbrake);
    get(i, x.shiftUp);
    get(i, x.shiftDown);
}
static void take(In& i, nemi::lib::mechanics::VehicleState& x) {
    get(i, x.position);
    get(i, x.velocity);
    get(i, x.yaw);
    get(i, x.yawRate);
    get(i, x.pitch);
    get(i, x.roll);
    get(i, x.steer);
    get(i, x.rpm);
    get(i, x.airspeed);
    get(i, x.sink);
    get(i, x.longAccel);
    get(i, x.trackLeft);
    get(i, x.trackRight);
    get(i, x.gear);
    get(i, x.shiftUntil);
    get(i, x.slipMask);
    get(i, x.lastTick);
    get(i, x.grounded);
    get(i, x.drifting);
    get(i, x.stalled);
    get(i, x.initialized);
}
static void take(In& i, nemi::lib::mechanics::VehicleSeatState& x) {
    get(i, x.occupants);
    get(i, x.team);
    get(i, x.lastRequest);
    get(i, x.lastTick);
    get(i, x.locked);
    get(i, x.initialized);
}
static void take(In& i, nemi::game::AIPlayersConfig& x) {
    get(i, x.bySlot);
}
static void take(In& i, nemi::game::ArsenalRules& x) {
    get(i, x.enabled);
    get(i, x.weapons);
    get(i, x.pickups);
    get(i, x.money);
    get(i, x.loseOnDeath);
    get(i, x.hitsNeutral);
    get(i, x.payNeutral);
    get(i, x.deathFine);
    get(i, x.pickupReach);
    get(i, x.aimWindup);
    get(i, x.preciseCadence);
}
static void take(In& i, nemi::game::ArsenalStore& x) {
    get(i, x.hands);
}
static void take(In& i, nemi::game::CareerRules& x) {
    get(i, x.enabled);
    get(i, x.careers);
}
static void take(In& i, nemi::game::CommerceRules& x) {
    get(i, x.enabled);
    get(i, x.currency);
    get(i, x.dayTicks);
    get(i, x.weekDays);
    get(i, x.dayMinutes);
    get(i, x.range);
    get(i, x.sellShare);
    get(i, x.rateWeek);
    get(i, x.unsecured);
    get(i, x.collateralShare);
    get(i, x.termWeeks);
    get(i, x.graceWeeks);
    get(i, x.managerWageWeek);
    get(i, x.unmanagedShare);
    get(i, x.externalAccounts);
    get(i, x.absentDays);
    get(i, x.storage);
    get(i, x.businesses);
    get(i, x.offers);
}
static void take(In& i, nemi::game::CommerceStore& x) {
    get(i, x.premises);
    get(i, x.accounts);
    get(i, x.slotRec);
}
static void take(In& i, nemi::game::DeformationContacts& x) {
    get(i, x.types);
    get(i, x.maxReach);
}
static void take(In& i, nemi::game::DirectControlConfig& x) {
    get(i, x.rules);
}
static void take(In& i, nemi::game::DirectControlStore& x) {
    get(i, x.active);
}
static void take(In& i, nemi::game::DrivingConfig& x) {
    get(i, x.data);
}
static void take(In& i, nemi::game::DrivingDecks& x) {
    get(i, x.decks);
}
static void take(In& i, nemi::game::DungeonRooms& x) {
    get(i, x.roomZones);
}
static void take(In& i, nemi::game::EncPreferred& x) {
    get(i, x.list);
}
static void take(In& i, nemi::game::EncounterCasts& x) {
    get(i, x.order);
}
static void take(In& i, nemi::game::EncounterConfig& x) {
    get(i, x.rules);
    get(i, x.monsters);
    get(i, x.statusKinds);
}
static void take(In& i, nemi::game::EncounterStore& x) {
    get(i, x.nextCast);
    get(i, x.schedule);
}
static void take(In& i, nemi::game::EnvState& x) {
    get(i, x.puddlesState);
    get(i, x.snowState);
    get(i, x.blizzardState);
    get(i, x.lightningState);
    get(i, x.puddles);
    get(i, x.rainTimer);
    get(i, x.snowTimer);
    get(i, x.snowFill);
    get(i, x.blizzardTimer);
    get(i, x.lightningTimer);
    get(i, x.lightningKill);
    get(i, x.lightningPos);
    get(i, x.windForce);
    get(i, x.windBlow);
    get(i, x.windIdle);
    get(i, x.windDir);
    get(i, x.windVisual);
    get(i, x.autos);
    get(i, x.weatherKilled);
}
static void take(In& i, nemi::game::EnvironmentConfig& x) {
    get(i, x.def);
}
static void take(In& i, nemi::game::FieldOpsRules& x) {
    get(i, x.enabled);
    get(i, x.anyStock);
    get(i, x.anyIntercept);
    get(i, x.anyRun);
    get(i, x.anyPad);
    get(i, x.anyPatrol);
    get(i, x.anyAssist);
    get(i, x.selfDestructOn);
    get(i, x.reclaimUnits);
    get(i, x.repairUnits);
    get(i, x.selfDestructTime);
    get(i, x.repairCost);
    get(i, x.reclaimRefund);
    get(i, x.ambient);
    get(i, x.types);
}
static void take(In& i, nemi::game::FieldOpsStore& x) {
    get(i, x.wind);
    get(i, x.nextWind);
}
static void take(In& i, nemi::game::GridFieldStore& x) {
    get(i, x.fields);
    get(i, x.crossings);
    get(i, x.crossTick);
}
static void take(In& i, nemi::game::GridFieldsConfig& x) {
    get(i, x.data);
    get(i, x.scratch);
}
static void take(In& i, nemi::GridHits& x) {
    get(i, x.queue);
}
static void take(In& i, nemi::game::LaneNetwork& x) {
    get(i, x.lanes);
    get(i, x.lanesDirty);
    get(i, x.laneSignature);
    get(i, x.laneRoundRobin);
}
static void take(In&, nemi::LocalInputHistory&) {
}
static void take(In& i, nemi::game::MapZoneIndex& x) {
    get(i, x.bySlot);
}
static void take(In& i, nemi::game::MatchOutcome& x) {
    get(i, x.result);
    get(i, x.tick);
    get(i, x.blob);
}
static void take(In& i, nemi::game::ModesConfig& x) {
    get(i, x.rules);
}
static void take(In& i, nemi::game::PlanetSurfaceState& x) {
    get(i, x.surface);
    get(i, x.authoredSurface);
    get(i, x.revision);
}
static void take(In& i, nemi::PlayerRoster& x) {
    get(i, x.bySlot);
}
static void take(In& i, nemi::game::ProgressionConfig& x) {
    get(i, x.rules);
    get(i, x.pickup);
    get(i, x.summon);
    get(i, x.points);
    get(i, x.allyLifetime);
}
static void take(In& i, nemi::game::ProgressionStore& x) {
    get(i, x.perks);
    get(i, x.pickups);
    get(i, x.summons);
    get(i, x.orbQueue);
}
static void take(In& i, nemi::game::PromptStore& x) {
    get(i, x.picks);
}
static void take(In& i, nemi::vehicles::RaceState& x) {
    get(i, x.started);
    get(i, x.racers);
    get(i, x.grid);
    get(i, x.session);
    get(i, x.winnerTeam);
}
static void take(In& i, nemi::game::RaidRules& x) {
    get(i, x.enabled);
    get(i, x.pvp);
    get(i, x.duration);
    get(i, x.startDelay);
    get(i, x.raiderTypes);
    get(i, x.raiderTags);
    get(i, x.loss);
    get(i, x.pickupRadius);
    get(i, x.removeAll);
    get(i, x.endOnFirstExtract);
    get(i, x.itemValue);
    get(i, x.itemAsset);
    get(i, x.loot);
    get(i, x.interact);
    get(i, x.anyInteract);
    get(i, x.pointDefaults);
    get(i, x.points);
    get(i, x.objectives);
}
static void take(In& i, nemi::game::RaidStore& x) {
    get(i, x.phase);
    get(i, x.phaseTick);
    get(i, x.endTick);
    get(i, x.winnerTeam);
    get(i, x.points);
    get(i, x.channels);
    get(i, x.matchId);
}
static void take(In& i, nemi::game::ResurfaceQueue& x) {
    get(i, x.resurface);
}
static void take(In& i, nemi::game::RoutesConfig& x) {
    get(i, x.data);
}
static void take(In&, nemi::game::ScriptStore&) {
}
static void take(In& i, nemi::game::SensorContacts& x) {
    get(i, x.radars);
    get(i, x.sonars);
    get(i, x.jammers);
}
static void take(In& i, nemi::game::SensorRules& x) {
    get(i, x.enabled);
    get(i, x.targeting);
    get(i, x.types);
}
static void take(In& i, nemi::game::ServiceLedger& x) {
    get(i, x.custodyDelivered);
    get(i, x.carryDelivered);
    get(i, x.dispatchReused);
    get(i, x.carried);
}
static void take(In& i, nemi::game::SettlerRoads& x) {
    get(i, x.roads);
    get(i, x.roadComp);
    get(i, x.roadsDirty);
}
static void take(In& i, nemi::SharedMatch& x) {
    get(i, x.gridVehicles);
    get(i, x.damageTypes);
}
static void take(In& i, nemi::game::GameState& x) {
    get(i, x.mech);
    get(i, x.mechActive);
    get(i, x.grid);
    get(i, x.hash);
    get(i, x.colliders);
    get(i, x.roadsOnly);
    get(i, x.fogMode);
    get(i, x.visionBase);
    get(i, x.visionOcc);
    get(i, x.regions);
    get(i, x.victory);
    get(i, x.tickets);
    get(i, x.wavePlayers);
    get(i, x.waves);
    get(i, x.fieldsDirty);
    get(i, x.nextWaveTick);
    get(i, x.score);
    get(i, x.winnerTeam);
    get(i, x.territoryTotal);
    get(i, x.territoryDirty);
    get(i, x.roomsDirty);
    get(i, x.nextGroupId);
    get(i, x.pathSeq);
    get(i, x.routes);
    get(i, x.modes);
}
static void take(In& i, nemi::game::TrafficConfig& x) {
    get(i, x.data);
    get(i, x.scratch);
}
static void take(In& i, nemi::game::TrafficStore& x) {
    get(i, x.gone);
    get(i, x.lights);
    get(i, x.citizens);
    get(i, x.gang);
    get(i, x.exempt);
    get(i, x.nextGang);
    get(i, x.gangLoot);
    get(i, x.gangRobberies);
    get(i, x.gangCaught);
    get(i, x.citizenCursor);
    get(i, x.busDrivers);
    get(i, x.buses);
    get(i, x.incidents);
    get(i, x.nextIncident);
    get(i, x.happened);
    get(i, x.blows);
    get(i, x.patients);
    get(i, x.towed);
    get(i, x.lit);
    get(i, x.placed);
    get(i, x.nextAdopt);
    get(i, x.nextEmergency);
}
static void take(In& i, nemi::game::TriggerState& x) {
    get(i, x.handlers);
    get(i, x.vars);
    get(i, x.messages);
    get(i, x.started);
}
static void take(In& i, nemi::game::TriggersConfig& x) {
    get(i, x.set);
}
static void take(In&, nemi::game::VisionScratch&) {
}
static void take(In& i, nemi::lib::mechanics::WavePacingState& x) {
    get(i, x.maxRestTicks);
    get(i, x.rests);
}
static void take(In& i, nemi::game::AIControllerKind& x) {
    get(i, x.name);
    get(i, x.pointStats);
}
static void take(In& i, nemi::game::ModesRules& x) {
    get(i, x.any);
    get(i, x.stats);
    get(i, x.garrisonPoints);
    get(i, x.domination);
    get(i, x.domHold);
    get(i, x.domRule);
    get(i, x.domType);
    get(i, x.domGarrison);
    get(i, x.koh);
    get(i, x.kohScore);
    get(i, x.kohTeamScore);
    get(i, x.kohRate);
    get(i, x.kohAlarm);
    get(i, x.kohType);
    get(i, x.kohGarrison);
    get(i, x.timeLimit);
    get(i, x.timeSeconds);
    get(i, x.timeWin);
    get(i, x.timeCoef);
    get(i, x.timeSpeed);
    get(i, x.suddenDeath);
    get(i, x.sdAt);
    get(i, x.sdPreview);
    get(i, x.sdPreviewSpeed);
    get(i, x.sdEnd);
    get(i, x.sdCounter);
    get(i, x.sdStatus);
    get(i, x.sdRuleSets);
    get(i, x.zones);
    get(i, x.zoneStart);
    get(i, x.zoneSteps);
    get(i, x.zoneNeutralType);
    get(i, x.zoneSdDelay);
    get(i, x.conquestTeam);
    get(i, x.timedRules);
    get(i, x.levels);
}
static void take(In& i, nemi::game::Rules& x) {
    get(i, x.acquisitionOrder);
    get(i, x.modifierGroups);
    get(i, x.hasMinUnitSpeed);
    get(i, x.hasMaxUnitSpeed);
    get(i, x.minUnitSpeed);
    get(i, x.maxUnitSpeed);
    get(i, x.scriptedAI);
    get(i, x.aiController);
    get(i, x.mech);
    get(i, x.overkill);
    get(i, x.resources);
    get(i, x.tagNames);
    get(i, x.armorTypes);
    get(i, x.damageTypes);
    get(i, x.damageTable);
    get(i, x.types);
    get(i, x.techs);
    get(i, x.factions);
    get(i, x.upkeep);
    get(i, x.supplyCap);
    get(i, x.maxQueue);
    get(i, x.costModel);
    get(i, x.sellRefund);
    get(i, x.buildRadius);
    get(i, x.levelHeight);
    get(i, x.waveClock);
    get(i, x.autoBuildPool);
    get(i, x.autoBuildCost);
    get(i, x.autoBuildGrowth);
    get(i, x.victory);
    get(i, x.heights);
    get(i, x.ai);
    get(i, x.fog);
    get(i, x.terrain);
    get(i, x.regions);
    get(i, x.diggables);
    get(i, x.rooms);
    get(i, x.territory);
    get(i, x.hand);
    get(i, x.possession);
    get(i, x.playerAbilities);
    get(i, x.payloads);
    get(i, x.statuses);
    get(i, x.statusTagNames);
    get(i, x.stTemp);
    get(i, x.stLink);
    get(i, x.stRedirect);
    get(i, x.stFake);
    get(i, x.anyCollect);
    get(i, x.anyHitCap);
    get(i, x.anyDeathGain);
    get(i, x.userStatuses);
    get(i, x.loadoutSlots);
    get(i, x.buildingStorage);
    get(i, x.roadNetwork);
    get(i, x.lanes);
    get(i, x.routes);
    get(i, x.movement);
    get(i, x.settlers);
    get(i, x.advancedEffects);
    get(i, x.dungeon);
    get(i, x.armor);
    get(i, x.heroes);
    get(i, x.originals);
    get(i, x.playerModTypes);
    get(i, x.perUnitResources);
    get(i, x.foundation);
    get(i, x.traps);
    get(i, x.fidelity);
    get(i, x.stTrapHidden);
    get(i, x.stTrapSeen);
    get(i, x.gridFields);
    get(i, x.raid);
    get(i, x.progression);
    get(i, x.perkHits);
    get(i, x.modes);
}
static void take(In& i, nemi::game::TriggerSet& x) {
    get(i, x.defs);
    get(i, x.areaNames);
    get(i, x.areas);
}
static void take(In& i, nemi::game::Buff& x) {
    get(i, x.stat);
    get(i, x.add);
    get(i, x.mul);
    get(i, x.until);
    get(i, x.sourceType);
    get(i, x.stackingGroup);
}
static void take(In& i, nemi::lib::mechanics::AttackTimingState& x) {
    get(i, x.phase);
    get(i, x.target);
    get(i, x.remaining);
}
static void take(In& i, nemi::game::AITerrain& x) {
    get(i, x.cells);
    get(i, x.w);
    get(i, x.sphere);
    get(i, x.relief);
    get(i, x.elev);
    get(i, x.pass);
    get(i, x.clear);
    get(i, x.over);
    get(i, x.crest);
}
static void take(In& i, nemi::game::ComputerPlayerState::StuckBuild& x) {
    get(i, x.entity);
    get(i, x.since);
    get(i, x.point);
    get(i, x.progress);
}
static void take(In& i, nemi::lib::mechanics::AreaPose& x) {
    get(i, x.origin);
    get(i, x.yaw);
}
static void take(In& i, nemi::heat::HeatConfig& x) {
    get(i, x.size);
    get(i, x.cell);
    get(i, x.seconds);
    get(i, x.speed);
    get(i, x.ambient);
    get(i, x.airExchange);
    get(i, x.warmGround);
    get(i, x.drains);
}
static void take(In& i, nemi::game::DeformationShape& x) {
    get(i, x.columns);
    get(i, x.rows);
    get(i, x.byHealth);
    get(i, x.points);
}
static void take(In& i, nemi::game::Order& x) {
    get(i, x.type);
    get(i, x.target);
    get(i, x.point);
    get(i, x.point2);
    get(i, x.param);
    get(i, x.state);
    get(i, x.timer);
    get(i, x.flow);
    get(i, x.remembered);
}
static void take(In& i, nemi::game::TypeMods& x) {
    get(i, x.add);
    get(i, x.mul);
}
static void take(In& i, nemi::game::StatusInst& x) {
    get(i, x.def);
    get(i, x.owner);
    get(i, x.source);
    get(i, x.sourceType);
    get(i, x.until);
    get(i, x.nextTick);
    get(i, x.stacks);
    get(i, x.shield);
    get(i, x.acc);
    get(i, x.link);
    get(i, x.revertType);
    get(i, x.revertOwner);
    get(i, x.revertsOwner);
    get(i, x.capturedBy);
    get(i, x.spent);
    get(i, x.group);
}
static void take(In& i, nemi::game::PlayerEconomy::DeadHero& x) {
    get(i, x.type);
    get(i, x.level);
    get(i, x.xp);
    get(i, x.skill);
}
static void take(In& i, nemi::game::ProdItem& x) {
    get(i, x.item);
    get(i, x.progress);
    get(i, x.paid);
    get(i, x.upgrade);
    get(i, x.timeMult);
}
static void take(In& i, nemi::game::ScriptStats::Entry& x) {
    get(i, x.stat);
    get(i, x.base);
}
static void take(In& i, nemi::game::PlayerAbilityState& x) {
    get(i, x.readyAt);
    get(i, x.charges);
    get(i, x.rearm);
    get(i, x.owned);
    get(i, x.level);
    get(i, x.stolenUntil);
    get(i, x.pendingAt);
    get(i, x.pendingPoint);
    get(i, x.pendingTarget);
    get(i, x.nextAuto);
    get(i, x.slot);
}
static void take(In& i, nemi::game::CareerProgress& x) {
    get(i, x.joined);
    get(i, x.points);
}
static void take(In& i, nemi::game::FogMemoryRecord& x) {
    get(i, x.entity);
    get(i, x.type);
    get(i, x.owner);
    get(i, x.flags);
    get(i, x.cell);
    get(i, x.pos);
    get(i, x.facing);
    get(i, x.hp);
    get(i, x.build);
    get(i, x.tick);
}
static void take(In& i, nemi::game::ModeRect& x) {
    get(i, x.x);
    get(i, x.z);
    get(i, x.w);
    get(i, x.h);
}
static void take(In& i, nemi::game::TrafficWaypoint& x) {
    get(i, x.p);
    get(i, x.junction);
    get(i, x.axis);
    get(i, x.turn);
}
static void take(In& i, nemi::lib::mechanics::VehicleSeatRequest& x) {
    get(i, x.id);
    get(i, x.actor);
    get(i, x.action);
    get(i, x.seat);
    get(i, x.preferred);
    get(i, x.actorPosition);
    get(i, x.team);
}
static void take(In& i, nemi::game::DirectControlRules& x) {
    get(i, x.enabled);
    get(i, x.heroTypes);
    get(i, x.respawn);
    get(i, x.accel);
    get(i, x.decel);
    get(i, x.turnRate);
    get(i, x.collideUnits);
    get(i, x.sectors);
    get(i, x.magnitudeSteps);
    get(i, x.deadzone);
    get(i, x.snapCos);
    get(i, x.snapOn);
    get(i, x.aimFires);
    get(i, x.faceTarget);
    get(i, x.aimRange);
    get(i, x.autoFire);
    get(i, x.fireWhileMoving);
    get(i, x.lineOfFire);
    get(i, x.preferArmed);
    get(i, x.autoCos);
    get(i, x.autoRange);
    get(i, x.retarget);
    get(i, x.retargetSeconds);
    get(i, x.retargetTicks);
    get(i, x.switchMargin);
    get(i, x.priority);
    get(i, x.movingSpeed);
    get(i, x.freeFire);
    get(i, x.holdIds);
    get(i, x.rootWhileCasting);
    get(i, x.squad);
    get(i, x.escape);
    get(i, x.botProgression);
    get(i, x.bot);
    get(i, x.extended);
}
static void take(In& i, nemi::game::EncounterRules& x) {
    get(i, x.enabled);
    get(i, x.maxWaveRestTicks);
    get(i, x.attacks);
    get(i, x.telegraphs);
    get(i, x.bosses);
    get(i, x.bossSet);
    get(i, x.mobs);
    get(i, x.schedule);
    get(i, x.spawnMin);
    get(i, x.spawnMax);
    get(i, x.bossOfType);
    get(i, x.mobOfType);
    get(i, x.speedMods);
    get(i, x.damageMods);
    get(i, x.preferAny);
}
static void take(In& i, nemi::lib::mechanics::ScheduleState& x) {
    get(i, x.next);
    get(i, x.lastTick);
    get(i, x.selected);
    get(i, x.requests);
    get(i, x.rotation);
    get(i, x.initialized);
}
static void take(In& i, nemi::game::AmbientDef& x) {
    get(i, x.wind);
    get(i, x.windMin);
    get(i, x.windMax);
    get(i, x.everyMin);
    get(i, x.everyMax);
    get(i, x.tidal);
}
static void take(In& i, nemi::lib::mechanics::PickupConfig& x) {
    get(i, x.collectRadius);
    get(i, x.magnetRadius);
    get(i, x.grabRadius);
    get(i, x.attractSpeed);
    get(i, x.attractAccel);
    get(i, x.maxSpeed);
    get(i, x.lifetime);
    get(i, x.landing);
    get(i, x.maxOrbs);
}
static void take(In& i, nemi::lib::mechanics::SummonConfig& x) {
    get(i, x.progressTicks);
    get(i, x.cooldownTicks);
    get(i, x.maxAllies);
    get(i, x.charges);
    get(i, x.chargeRecharge);
    get(i, x.resetOnExit);
}
static void take(In& i, nemi::lib::mechanics::PerkState& x) {
    get(i, x.players);
    get(i, x.rngState);
    get(i, x.rngInc);
    get(i, x.seeded);
}
static void take(In& i, nemi::lib::mechanics::PickupState& x) {
    get(i, x.orbs);
    get(i, x.nextId);
    get(i, x.lastTick);
    get(i, x.initialized);
}
static void take(In& i, nemi::lib::mechanics::SummonState& x) {
    get(i, x.points);
    get(i, x.allies);
    get(i, x.players);
    get(i, x.lastTick);
    get(i, x.initialized);
}
static void take(In& i, nemi::lib::mechanics::RaceSessionState& x) {
    get(i, x.phase);
    get(i, x.goTick);
    get(i, x.firstFinishTick);
    get(i, x.endTick);
    get(i, x.lastInputTick);
    get(i, x.lastTick);
    get(i, x.race);
    get(i, x.bots);
    get(i, x.standings);
    get(i, x.firstFinished);
    get(i, x.inputsInitialized);
    get(i, x.initialized);
}
static void take(In& i, nemi::game::RaidPointDef& x) {
    get(i, x.id);
    get(i, x.x);
    get(i, x.z);
    get(i, x.radius);
    get(i, x.channel);
    get(i, x.opensAt);
    get(i, x.open);
    get(i, x.sleep);
    get(i, x.arrival);
    get(i, x.departure);
    get(i, x.requires_);
    get(i, x.scope);
    get(i, x.contest);
    get(i, x.leave);
    get(i, x.interruptOnDamage);
    get(i, x.capacity);
    get(i, x.call);
    get(i, x.follow);
    get(i, x.team);
    get(i, x.fn);
}
static void take(In& i, nemi::game::RoadGraph& x) {
    get(i, x.nodes);
    get(i, x.adj);
}
static void take(In& i, nemi::game::MechState& x) {
    get(i, x.prices);
    get(i, x.groundItems);
    get(i, x.cyclePhase);
    get(i, x.nextGroup);
    get(i, x.objectives);
    get(i, x.dialogs);
    get(i, x.nextMission);
    get(i, x.missionResult);
    get(i, x.cover);
    get(i, x.bounties);
    get(i, x.roundPhase);
    get(i, x.roundIndex);
    get(i, x.phaseEnd);
    get(i, x.roundSnapshot);
    get(i, x.groupSpeed);
    get(i, x.beltRes);
    get(i, x.beltAmt);
    get(i, x.beltProg);
    get(i, x.beltPlan);
    get(i, x.turnPlayer);
    get(i, x.turnIndex);
    get(i, x.turnStart);
}
static void take(In& i, nemi::game::MapGrid& x) {
    get(i, x.w);
    get(i, x.h);
    get(i, x.surf);
    get(i, x.planetSeaRadii);
    get(i, x.flags);
    get(i, x.level);
    get(i, x.height);
    get(i, x.corner);
    get(i, x.hf);
    get(i, x.slope);
    get(i, x.slopeLimit);
    get(i, x.sandLimit);
    get(i, x.buildLimit);
    get(i, x.blocked);
    get(i, x.creep);
    get(i, x.fieldRes);
    get(i, x.fieldAmt);
    get(i, x.region);
    get(i, x.dig);
    get(i, x.digHp);
    get(i, x.digMark);
    get(i, x.territory);
    get(i, x.wall);
    get(i, x.airSolid);
    get(i, x.room);
    get(i, x.foundation);
    get(i, x.clearance);
    get(i, x.clearanceDirty);
    get(i, x.soft);
    get(i, x.softCells);
    get(i, x.hpaMinCells);
    get(i, x.hpaStats);
    get(i, x.pathMode);
    get(i, x.hybridMazeRatio);
    get(i, x.navStats);
    get(i, x.flowBudgetBytes);
    get(i, x.blockedGoalNearest);
    get(i, x.flowMaxFields);
    get(i, x.pathNs);
    get(i, x.sphereHpaMinCells);
    get(i, x.pathTelemetryEnabled_);
    get(i, x.pathTelemetry_);
    get(i, x.flatTiles_);
    get(i, x.flatW_);
    get(i, x.flatH_);
    get(i, x.sphereTiles_);
    get(i, x.hpa_);
    get(i, x.flows_);
    get(i, x.flowStamp_);
    get(i, x.flowClusterStamp_);
    get(i, x.nav_);
    get(i, x.hybridNoRoute_);
    get(i, x.hybrid_);
    get(i, x.stepMasks_);
    get(i, x.stepMaskKey_);
    get(i, x.pathRequests_);
    get(i, x.pathEpoch_);
}
static void take(In& i, nemi::game::SpatialHash& x) {
    get(i, x.cell);
    get(i, x.w);
    get(i, x.h);
    get(i, x.buckets);
    get(i, x.used);
    get(i, x.surf);
}
static void take(In& i, nemi::game::StaticColliders& x) {
    get(i, x.items);
    get(i, x.maxR);
    get(i, x.w);
    get(i, x.h);
    get(i, x.head);
    get(i, x.next);
}
static void take(In& i, nemi::game::VictoryRules& x) {
    get(i, x.mode);
    get(i, x.tickets);
    get(i, x.ticketDrain);
    get(i, x.surviveSeconds);
    get(i, x.keyLoses);
    get(i, x.share);
}
static void take(In& i, nemi::game::RouteState& x) {
    get(i, x.active);
    get(i, x.ends);
    get(i, x.laneRoute);
    get(i, x.laneScale);
    get(i, x.laneFlying);
    get(i, x.routeOpen);
    get(i, x.walks);
    get(i, x.groups);
    get(i, x.signature);
    get(i, x.screenCenter);
}
static void take(In& i, nemi::game::ModesState& x) {
    get(i, x.realTime);
    get(i, x.speed);
    get(i, x.timeSpeed);
    get(i, x.sdSpeed);
    get(i, x.timeLeft);
    get(i, x.timeIndex);
    get(i, x.sdPhase);
    get(i, x.sdCounter);
    get(i, x.sdRuleSet);
    get(i, x.points);
    get(i, x.kohScore);
    get(i, x.kohAlarmed);
}
static void take(In& i, nemi::game::TrafficGang& x) {
    get(i, x.state);
    get(i, x.leader);
    get(i, x.target);
    get(i, x.loot);
    get(i, x.members);
    get(i, x.car);
    get(i, x.crew);
    get(i, x.until);
    get(i, x.call);
    get(i, x.held);
}
static void take(In& i, nemi::game::MechRules& x) {
    get(i, x.any);
    get(i, x.defendRadius);
    get(i, x.retreat);
    get(i, x.retreatSpeed);
    get(i, x.retreatDamageTaken);
    get(i, x.transports);
    get(i, x.detection);
    get(i, x.maxDetect);
    get(i, x.toggles);
    get(i, x.veterancy);
    get(i, x.vet);
    get(i, x.vetHeal);
    get(i, x.vetFromCost);
    get(i, x.walls);
    get(i, x.gates);
    get(i, x.bridges);
    get(i, x.tunnels);
    get(i, x.ammo);
    get(i, x.merge);
    get(i, x.tunnelNets);
    get(i, x.market);
    get(i, x.currency);
    get(i, x.basePrice);
    get(i, x.marketFee);
    get(i, x.priceStep);
    get(i, x.lot);
    get(i, x.tributeFee);
    get(i, x.tribute);
    get(i, x.diplomacy);
    get(i, x.traders);
    get(i, x.items);
    get(i, x.hasItems);
    get(i, x.cycles);
    get(i, x.hazards);
    get(i, x.deck);
    get(i, x.hand);
    get(i, x.deployNear);
    get(i, x.deployOwnHalf);
    get(i, x.coverLevels);
    get(i, x.coverTags);
    get(i, x.suppression);
    get(i, x.supDecay);
    get(i, x.supSuppressed);
    get(i, x.supPinned);
    get(i, x.supSpeed);
    get(i, x.supAttack);
    get(i, x.supTags);
    get(i, x.combat3);
    get(i, x.staffing);
    get(i, x.growth);
    get(i, x.autonomy);
    get(i, x.power);
    get(i, x.infection);
    get(i, x.ruinsAny);
    get(i, x.rounds);
    get(i, x.prepareTime);
    get(i, x.fightTime);
    get(i, x.roundCount);
    get(i, x.roundReset);
    get(i, x.livesRes);
    get(i, x.damagePerUnit);
    get(i, x.roundIncome);
    get(i, x.morale);
    get(i, x.moraleMax);
    get(i, x.moraleRegen);
    get(i, x.hitLoss);
    get(i, x.allyDeath);
    get(i, x.allyRadius);
    get(i, x.flankSide);
    get(i, x.flankRear);
    get(i, x.waverAt);
    get(i, x.routAt);
    get(i, x.rallyAt);
    get(i, x.routSpeed);
    get(i, x.waverAttack);
    get(i, x.generalRegen);
    get(i, x.generalRadius);
    get(i, x.generalDeath);
    get(i, x.moraleTags);
    get(i, x.generalTags);
    get(i, x.fatigue);
    get(i, x.fatRun);
    get(i, x.fatFight);
    get(i, x.fatRecover);
    get(i, x.tiredAt);
    get(i, x.exhaustedAt);
    get(i, x.tiredMul);
    get(i, x.exhaustedMul);
    get(i, x.fatigueTags);
    get(i, x.charge);
    get(i, x.supply);
    get(i, x.supplyTags);
    get(i, x.supplyAttrition);
    get(i, x.supplySpeed);
    get(i, x.supplyAttack);
    get(i, x.armyBlock);
    get(i, x.conveyors);
    get(i, x.altitude);
    get(i, x.turns);
    get(i, x.turnMoveSeconds);
    get(i, x.turnAttacks);
    get(i, x.turnTimeLimit);
}
static void take(In& i, nemi::game::HeightRules& x) {
    get(i, x.blockVision);
    get(i, x.missUphill);
    get(i, x.rangePerLevel);
    get(i, x.damagePerLevel);
}
static void take(In& i, nemi::game::AIRules& x) {
    get(i, x.workersPerBase);
    get(i, x.firstAttackArmy);
    get(i, x.armyGrowth);
    get(i, x.maxAttackArmy);
    get(i, x.towers);
    get(i, x.scouts);
    get(i, x.invasionSize);
    get(i, x.climbWeight);
    get(i, x.exposureWeight);
    get(i, x.escalateSeconds);
    get(i, x.terrain);
}
static void take(In& i, nemi::game::FogRules& x) {
    get(i, x.mode);
    get(i, x.shareAllies);
    get(i, x.lineOfSight);
    get(i, x.rockHeight);
    get(i, x.ellipse);
    get(i, x.memory);
}
static void take(In& i, nemi::game::TerrainRules& x) {
    get(i, x.model);
    get(i, x.maxSlopeGround);
    get(i, x.maxSlopeSand);
    get(i, x.buildSlope);
    get(i, x.uphillSpeed);
    get(i, x.downhillSpeed);
    get(i, x.eyeHeight);
    get(i, x.targetHeight);
    get(i, x.slopeClasses);
}
static void take(In& i, nemi::game::RegionRules& x) {
    get(i, x.enabled);
    get(i, x.claimCost);
    get(i, x.claimCostGrowth);
    get(i, x.buildOnlyOwned);
    get(i, x.productionPerRegion);
    get(i, x.requireExplored);
    get(i, x.supplyLines);
    get(i, x.clearFirst);
}
static void take(In& i, nemi::game::TerritoryRules& x) {
    get(i, x.enabled);
    get(i, x.claimBy);
    get(i, x.startFromRegions);
    get(i, x.startRadius);
    get(i, x.buildOnlyOwned);
    get(i, x.incomePerCell);
    get(i, x.fortifyTime);
}
static void take(In& i, nemi::game::HandRules& x) {
    get(i, x.max);
    get(i, x.ownTerritoryOnly);
    get(i, x.slapDamage);
    get(i, x.slapDuration);
    get(i, x.slapSpeed);
    get(i, x.slapWork);
}
static void take(In& i, nemi::game::PossessionRules& x) {
    get(i, x.enabled);
    get(i, x.firstPerson);
    get(i, x.cost);
    get(i, x.drain);
}
static void take(In& i, nemi::game::RoadNetworkRules& x) {
    get(i, x.enabled);
    get(i, x.cost);
    get(i, x.speed);
    get(i, x.required);
}
static void take(In& i, nemi::game::LaneRules& x) {
    get(i, x.enabled);
    get(i, x.left);
    get(i, x.right);
    get(i, x.spacing);
}
static void take(In& i, nemi::game::RouteRules& x) {
    get(i, x.lines);
    get(i, x.columnPadding);
    get(i, x.flyColumnPadding);
    get(i, x.trim);
    get(i, x.smooth);
    get(i, x.inOut);
    get(i, x.jitter);
    get(i, x.fade);
    get(i, x.coverageStep);
    get(i, x.groups);
    get(i, x.rowSpacing);
    get(i, x.flyRowSpacing);
    get(i, x.flyAll);
    get(i, x.flySingle);
}
static void take(In& i, nemi::game::MovementRules& x) {
    get(i, x.rvo);
    get(i, x.separation);
    get(i, x.neighbors);
    get(i, x.timeHorizon);
    get(i, x.flow);
    get(i, x.blockedGoalNearest);
    get(i, x.pathMode);
    get(i, x.hybridMazeRatio);
    get(i, x.airOverRock);
    get(i, x.planetHpaCells);
    get(i, x.asyncPaths);
    get(i, x.pipelinedAvoidance);
    get(i, x.pathBudget);
    get(i, x.pathAging);
    get(i, x.magicBox);
}
static void take(In& i, nemi::game::ArmorRules& x) {
    get(i, x.model);
    get(i, x.negativeExp);
    get(i, x.plainFloor);
    get(i, x.classes);
    get(i, x.baseClasses);
    get(i, x.perPoint);
    get(i, x.minDamage);
    get(i, x.minShare);
}
static void take(In& i, nemi::game::HeroRules& x) {
    get(i, x.skills);
    get(i, x.max);
    get(i, x.freeFirst);
    get(i, x.tiers);
    get(i, x.revive);
    get(i, x.reviveShare);
    get(i, x.revivePerLevel);
    get(i, x.reviveTimeShare);
    get(i, x.reviveMaxTime);
    get(i, x.reviveMaxCost);
}
static void take(In& i, nemi::game::FoundationRules& x) {
    get(i, x.enabled);
    get(i, x.startHp);
    get(i, x.decay);
    get(i, x.floor);
    get(i, x.lostWithBuilding);
}
static void take(In& i, nemi::MatchMessage& x) {
    get(i, x.text);
    get(i, x.style);
    get(i, x.duration);
}
static void take(In& i, nemi::ChainJumpPresentation& x) {
    get(i, x.origin);
    get(i, x.payload);
}
static void take(In& i, nemi::MotionPathPresentation& x) {
    get(i, x.start);
    get(i, x.sourceAnchored);
}
static void take(In& i, nemi::lib::mechanics::ObserverState& x) {
    get(i, x.targets);
    get(i, x.search);
}
static void take(In& i, nemi::lib::mechanics::TrailMarker& x) {
    get(i, x.id);
    get(i, x.owner);
    get(i, x.team);
    get(i, x.position);
    get(i, x.placedAt);
    get(i, x.strengthMilli);
}
static void take(In& i, nemi::lib::mechanics::PendingAlert& x) {
    get(i, x.deliverAt);
    get(i, x.sentAt);
    get(i, x.to);
    get(i, x.from);
    get(i, x.target);
    get(i, x.position);
}
static void take(In& i, nemi::lib::mechanics::DisguiseState& x) {
    get(i, x.disguise);
    get(i, x.since);
    get(i, x.blown);
}
static void take(In& i, nemi::lib::mechanics::HidingState& x) {
    get(i, x.spot);
    get(i, x.enteredAt);
    get(i, x.revealedTo);
}
static void take(In& i, nemi::lib::mechanics::BodyHealth& x) {
    get(i, x.wounds);
    get(i, x.diseases);
    get(i, x.immuneUntil);
    get(i, x.bloodMilli);
    get(i, x.nextWound);
    get(i, x.dead);
}
static void take(In& i, nemi::heat::HeatLaw& x) {
    get(i, x.solidRate);
    get(i, x.liquidRate);
    get(i, x.melts);
    get(i, x.meltFrom);
    get(i, x.meltTo);
    get(i, x.boils);
    get(i, x.boilFrom);
    get(i, x.boilTo);
    get(i, x.solidFlow);
    get(i, x.liquidFlow);
}
static void take(In& i, nemi::game::AIPlayerRules& x) {
    get(i, x.set);
    get(i, x.preset);
    get(i, x.knobs);
    get(i, x.thinkTicks);
    get(i, x.aggressionMilli);
}
static void take(In& i, nemi::game::ArsenalWeapon& x) {
    get(i, x.weapon);
    get(i, x.name);
    get(i, x.icon);
    get(i, x.start);
    get(i, x.max);
    get(i, x.pellets);
    get(i, x.spread);
    get(i, x.windup);
    get(i, x.index);
}
static void take(In& i, nemi::game::ArsenalPickupType& x) {
    get(i, x.type);
    get(i, x.weapon);
    get(i, x.ammo);
    get(i, x.money);
    get(i, x.heal);
    get(i, x.price);
    get(i, x.respawnSeconds);
    get(i, x.respawnTicks);
}
static void take(In& i, nemi::game::ArsenalHand& x) {
    get(i, x.hero);
    get(i, x.current);
    get(i, x.readyAt);
    get(i, x.ammo);
    get(i, x.aimActive);
    get(i, x.aimTrigger);
    get(i, x.aimPending);
    get(i, x.aimSlot);
    get(i, x.aimUntil);
    get(i, x.preciseRemaining);
}
static void take(In& i, nemi::game::CareerType& x) {
    get(i, x.id);
    get(i, x.name);
    get(i, x.open);
    get(i, x.office);
    get(i, x.ranks);
}
static void take(In& i, nemi::game::BusinessType& x) {
    get(i, x.id);
    get(i, x.name);
    get(i, x.kinds);
    get(i, x.setup);
    get(i, x.incomeDay);
    get(i, x.costDay);
    get(i, x.staff);
    get(i, x.wageWeek);
    get(i, x.ticket);
}
static void take(In& i, nemi::game::CommerceOffer& x) {
    get(i, x.id);
    get(i, x.name);
    get(i, x.kinds);
    get(i, x.price);
    get(i, x.weapon);
    get(i, x.ammo);
    get(i, x.vehicle);
}
static void take(In& i, nemi::game::Premise& x) {
    get(i, x.id);
    get(i, x.kind);
    get(i, x.at);
    get(i, x.price);
    get(i, x.rentWeek);
    get(i, x.traffic);
    get(i, x.owner);
    get(i, x.tenant);
    get(i, x.business);
    get(i, x.lastNet);
    get(i, x.total);
    get(i, x.isPublic);
    get(i, x.staff);
    get(i, x.attendance);
    get(i, x.manager);
    get(i, x.visited);
    get(i, x.served);
    get(i, x.stashCash);
    get(i, x.stashAmmo);
}
static void take(In& i, nemi::game::CommerceAccount& x) {
    get(i, x.id);
    get(i, x.slot);
    get(i, x.wallet);
    get(i, x.lastSeenDay);
    get(i, x.debt);
    get(i, x.missed);
    get(i, x.dayNet);
    get(i, x.weekNet);
    get(i, x.lastWeekNet);
    get(i, x.lastRent);
    get(i, x.lastLoanPayment);
    get(i, x.lastWages);
    get(i, x.cars);
}
static void take(In& i, nemi::game::DeformationContacts::Body& x) {
    get(i, x.enabled);
    get(i, x.sprite);
    get(i, x.scale);
    get(i, x.defaults);
}
static void take(In& i, nemi::game::DirectControlRules::Squad& x) {
    get(i, x.enabled);
    get(i, x.types);
    get(i, x.size);
    get(i, x.radius);
    get(i, x.tolerance);
    get(i, x.rotate);
    get(i, x.fireWhileMoving);
    get(i, x.repathTicks);
    get(i, x.repathSeconds);
}
static void take(In& i, nemi::game::DirectControlRules::Escape& x) {
    get(i, x.enabled);
    get(i, x.duration);
    get(i, x.cooldown);
    get(i, x.pause);
}
static void take(In& i, nemi::game::DirectControlRules::Bot& x) {
    get(i, x.orbRange);
    get(i, x.orbWeapon);
    get(i, x.swarmHealthMilli);
    get(i, x.swarmCount);
    get(i, x.hitShareMilli);
    get(i, x.margin);
    get(i, x.pickups);
    get(i, x.pathCheck);
}
static void take(In& i, nemi::game::DrivingData& x) {
    get(i, x.rules);
    get(i, x.surfaceZones);
    get(i, x.reach);
    get(i, x.race);
}
static void take(In& i, nemi::game::DrivingDeck& x) {
    get(i, x.id);
    get(i, x.width);
    get(i, x.pts);
    get(i, x.at);
}
static void take(In& i, nemi::game::RoomZone& x) {
    get(i, x.type);
    get(i, x.owner);
    get(i, x.cells);
    get(i, x.center);
}
static void take(In& i, nemi::lib::mechanics::ScheduleDef& x) {
    get(i, x.windows);
    get(i, x.personal);
    get(i, x.rotation);
    get(i, x.archetypes);
}
static void take(In& i, nemi::lib::mechanics::BossRotation& x) {
    get(i, x.seenMask);
    get(i, x.last);
}
static void take(In& i, nemi::game::EnvAuto& x) {
    get(i, x.timer);
    get(i, x.late);
    get(i, x.moving);
}
static void take(In& i, nemi::game::EnvDef& x) {
    get(i, x.active);
    get(i, x.scale);
    get(i, x.weather);
    get(i, x.wind);
    get(i, x.zones);
    get(i, x.splines);
    get(i, x.trample);
    get(i, x.fog);
}
static void take(In& i, nemi::game::FieldOpsTypeDef& x) {
    get(i, x.assist);
    get(i, x.patrolWork);
    get(i, x.stockpile);
    get(i, x.intercept);
    get(i, x.ambient);
    get(i, x.overshoot);
    get(i, x.padHeal);
    get(i, x.padRadius);
    get(i, x.seekRepair);
}
static void take(In& i, nemi::game::GridFieldStore::Field& x) {
    get(i, x.w);
    get(i, x.h);
    get(i, x.layers);
    get(i, x.cw);
    get(i, x.ch);
    get(i, x.v);
    get(i, x.live);
    get(i, x.blockOn);
    get(i, x.chunkHash);
    get(i, x.hashDirty);
    get(i, x.version);
}
static void take(In& i, nemi::game::GridFieldStore::Crossing& x) {
    get(i, x.hook);
    get(i, x.layer);
    get(i, x.cell);
    get(i, x.value);
}
static void take(In& i, nemi::game::GridFieldsData& x) {
    get(i, x.defs);
    get(i, x.emitters);
    get(i, x.emitPeriods);
    get(i, x.fuelMask);
    get(i, x.ground);
    get(i, x.layerCount);
    get(i, x.blockEffect);
    get(i, x.hooks);
    get(i, x.spreadScale);
    get(i, x.hooksOf);
    get(i, x.blocksVision);
    get(i, x.hasSpeed);
    get(i, x.mapW);
    get(i, x.mapH);
}
static void take(In& i, nemi::game::GridFieldsScratch& x) {
    get(i, x.tagMask);
    get(i, x.change);
    get(i, x.cellsVisited);
}
static void take(In& i, nemi::GridHit& x) {
    get(i, x.target);
    get(i, x.slot);
    get(i, x.amount);
    get(i, x.damageType);
}
static void take(In& i, nemi::game::Lane& x) {
    get(i, x.a);
    get(i, x.b);
    get(i, x.offset);
    get(i, x.points);
}
static void take(In& i, nemi::game::Surface& x) {
    get(i, x.bodies);
    get(i, x.startBody);
    get(i, x.W);
    get(i, x.H);
    get(i, x.corners);
    get(i, x.tab);
}
static void take(In& i, nemi::game::ProgressionRules& x) {
    get(i, x.enabled);
    get(i, x.defs);
    get(i, x.perk);
    get(i, x.pickup);
    get(i, x.summon);
    get(i, x.points);
    get(i, x.unitType);
    get(i, x.typeUnit);
    get(i, x.players);
    get(i, x.killXp);
    get(i, x.orbs);
    get(i, x.orbsForKiller);
    get(i, x.autoOpen);
    get(i, x.offerAtCircles);
    get(i, x.allyFollow);
    get(i, x.allyLifetime);
    get(i, x.allyLifetimeSeconds);
    get(i, x.critDamageMilli);
    get(i, x.bulletPerks);
    get(i, x.ext);
    get(i, x.variants);
    get(i, x.bulletMaskOf);
    get(i, x.restrictedVariants);
    get(i, x.anyNth);
    get(i, x.pauseOnOffer);
    get(i, x.variantOf);
    get(i, x.decks);
    get(i, x.defaultDeck);
    get(i, x.defsHash);
    get(i, x.configHash);
}
static void take(In& i, nemi::lib::mechanics::SummonPointDef& x) {
    get(i, x.id);
    get(i, x.team);
    get(i, x.position);
    get(i, x.radius);
    get(i, x.progressTicks);
    get(i, x.cooldownTicks);
    get(i, x.singleUse);
    get(i, x.action);
}
static void take(In& i, nemi::lib::mechanics::OrbSpawn& x) {
    get(i, x.owner);
    get(i, x.value);
    get(i, x.position);
}
static void take(In& i, nemi::game::PromptPick& x) {
    get(i, x.tick);
    get(i, x.player);
    get(i, x.id);
    get(i, x.option);
}
static void take(In& i, nemi::lib::mechanics::RaceGridSlot& x) {
    get(i, x.position);
    get(i, x.yaw);
}
static void take(In& i, nemi::lib::mechanics::RaceState& x) {
    get(i, x.route);
    get(i, x.racers);
    get(i, x.lastTick);
    get(i, x.initialized);
}
static void take(In& i, nemi::game::RaidLootTable& x) {
    get(i, x.id);
    get(i, x.rollsMin);
    get(i, x.rollsMax);
    get(i, x.entries);
    get(i, x.total);
}
static void take(In& i, nemi::game::RaidInteractDef& x) {
    get(i, x.on);
    get(i, x.hold);
    get(i, x.range);
    get(i, x.loot);
    get(i, x.objective);
    get(i, x.fn);
    get(i, x.uses);
    get(i, x.cooldown);
    get(i, x.consume);
    get(i, x.single);
    get(i, x.interruptOnDamage);
    get(i, x.leave);
}
static void take(In& i, nemi::game::RaidObjectiveDef& x) {
    get(i, x.id);
    get(i, x.text);
    get(i, x.kind);
    get(i, x.item);
    get(i, x.type);
    get(i, x.x);
    get(i, x.z);
    get(i, x.radius);
    get(i, x.count);
    get(i, x.shared);
    get(i, x.required);
    get(i, x.reward);
}
static void take(In& i, nemi::game::RaidPointState& x) {
    get(i, x.phase);
    get(i, x.until);
    get(i, x.fill);
    get(i, x.used);
    get(i, x.caller);
    get(i, x.x);
    get(i, x.z);
}
static void take(In& i, nemi::game::RaidChannel& x) {
    get(i, x.player);
    get(i, x.point);
    get(i, x.progress);
}
static void take(In& i, nemi::game::ResurfaceQueue::Entry& x) {
    get(i, x.type);
    get(i, x.owner);
    get(i, x.at);
}
static void take(In& i, nemi::game::RoutesData& x) {
    get(i, x.defs);
    get(i, x.lines);
    get(i, x.anchors);
    get(i, x.blockers);
    get(i, x.coverage);
    get(i, x.screen);
}
static void take(In& i, nemi::game::SensorSource& x) {
    get(i, x.pos);
    get(i, x.radius);
    get(i, x.owner);
}
static void take(In& i, nemi::game::SensorTypeDef& x) {
    get(i, x.radar);
    get(i, x.sonar);
    get(i, x.jammer);
    get(i, x.stealth);
    get(i, x.underwater);
    get(i, x.underwaterWeapons);
}
static void take(In& i, nemi::game::CarryResult& x) {
    get(i, x.car);
    get(i, x.patient);
    get(i, x.delivered);
    get(i, x.exitX);
    get(i, x.exitZ);
    get(i, x.tick);
}
static void take(In& i, nemi::game::MapPathTelemetry& x) {
    get(i, x.cellInvalidations);
    get(i, x.flatHpa);
    get(i, x.flowFull);
    get(i, x.flowCluster);
    get(i, x.recentCellIds);
    get(i, x.lastHpaClusterIds);
    get(i, x.lastHpaLayer);
}
static void take(In& i, nemi::fledge::MapTiles& x) {
    get(i, x.of);
    get(i, x.parts);
    get(i, x.first);
}
static void take(In& i, nemi::game::MapGrid::StepMaskKey& x) {
    get(i, x.epoch);
    get(i, x.w);
    get(i, x.h);
    get(i, x.hf);
    get(i, x.airSolid);
    get(i, x.valid);
}
static void take(In& i, nemi::nav::PathRequestQueue<nemi::game::MapPathKey, std::vector<BasicVec3<Fixed>>, nemi::game::MapPathJob>& x) {
    get(i, x.hits);
    get(i, x.misses);
    get(i, x.evictions);
    get(i, x.stale);
    get(i, x.cfg_);
    get(i, x.pending_);
    get(i, x.active_);
    get(i, x.nextId_);
    get(i, x.clock_);
}
static void take(In& i, nemi::game::TrafficData& x) {
    get(i, x.rules);
    get(i, x.coldTripCatchUp);
    get(i, x.base);
    get(i, x.baseLimits);
    get(i, x.net);
    get(i, x.rows);
    get(i, x.noParking);
    get(i, x.offset);
    get(i, x.walk);
    get(i, x.stripAt);
    get(i, x.strips);
    get(i, x.side);
    get(i, x.stops);
    get(i, x.jbucket);
    get(i, x.bw);
    get(i, x.bh);
    get(i, x.places);
    get(i, x.stations);
    get(i, x.lots);
    get(i, x.ring);
    get(i, x.deadEnd);
    get(i, x.mpc);
    get(i, x.mainIsland);
    get(i, x.island);
    get(i, x.lines);
    get(i, x.gangTargets);
    get(i, x.stopCell);
}
static void take(In& i, nemi::game::TrafficScratch& x) {
    get(i, x.occupied);
    get(i, x.sirens);
    get(i, x.search);
}
static void take(In& i, nemi::game::TrafficLightProp& x) {
    get(i, x.e);
    get(i, x.junction);
    get(i, x.axis);
    get(i, x.shown);
}
static void take(In& i, nemi::game::TrafficCitizen& x) {
    get(i, x.type);
    get(i, x.home);
    get(i, x.work);
    get(i, x.shift);
    get(i, x.state);
    get(i, x.e);
    get(i, x.from);
    get(i, x.left);
    get(i, x.eta);
    get(i, x.commute);
    get(i, x.leg);
    get(i, x.carType);
    get(i, x.car);
    get(i, x.stopA);
    get(i, x.stopB);
    get(i, x.line);
    get(i, x.school);
    get(i, x.via);
    get(i, x.held);
    get(i, x.off);
    get(i, x.journey);
}
static void take(In& i, nemi::game::TrafficIncident& x) {
    get(i, x.id);
    get(i, x.kind);
    get(i, x.state);
    get(i, x.pos);
    get(i, x.subject);
    get(i, x.offender);
    get(i, x.born);
    get(i, x.assigned);
    get(i, x.responder);
    get(i, x.victim);
    get(i, x.citizen);
    get(i, x.fatal);
}
static void take(In& i, nemi::game::TrafficEvent& x) {
    get(i, x.type);
    get(i, x.unitType);
    get(i, x.pos);
    get(i, x.a);
    get(i, x.b);
    get(i, x.blow);
}
static void take(In& i, nemi::game::TrafficBlow& x) {
    get(i, x.e);
    get(i, x.damage);
    get(i, x.tick);
}
static void take(In& i, nemi::game::TrafficPatient& x) {
    get(i, x.type);
    get(i, x.at);
    get(i, x.release);
    get(i, x.citizen);
}
static void take(In& i, nemi::game::TriggerRuntime& x) {
    get(i, x.enabled);
    get(i, x.fired);
    get(i, x.edge);
    get(i, x.inside);
}
static void take(In& i, nemi::lib::mechanics::WaveRestWindow& x) {
    get(i, x.start);
    get(i, x.until);
}
static void take(In& i, nemi::game::ZoneStep& x) {
    get(i, x.rect);
    get(i, x.stay);
    get(i, x.move);
    get(i, x.next);
}
static void take(In& i, nemi::game::TimedRule& x) {
    get(i, x.status);
    get(i, x.slots);
    get(i, x.levelRes);
}
static void take(In& i, nemi::game::ResourceLevels& x) {
    get(i, x.res);
    get(i, x.levels);
}
static void take(In& i, nemi::game::VeterancyTable& x) {
    get(i, x.xp);
    get(i, x.perLevel);
    get(i, x.set);
}
static void take(In& i, nemi::game::ResourceDef& x) {
    get(i, x.id);
    get(i, x.name);
    get(i, x.kind);
    get(i, x.start);
    get(i, x.storage);
    get(i, x.capped);
    get(i, x.field);
    get(i, x.fieldRegrow);
    get(i, x.fieldCellMax);
    get(i, x.deficitProductionMult);
    get(i, x.deficitDisableTags);
    get(i, x.global);
    get(i, x.convertTo);
    get(i, x.regen);
    get(i, x.convertRate);
    get(i, x.gainKill);
    get(i, x.gainCapture);
    get(i, x.gainCaptured);
    get(i, x.gainUpgrade);
    get(i, x.gainLost);
    get(i, x.gainDefended);
    get(i, x.min);
    get(i, x.hudLabelFormat);
    get(i, x.perUnitMods);
}
static void take(In& i, nemi::game::UnitType& x) {
    get(i, x.mech);
    get(i, x.id);
    get(i, x.name);
    get(i, x.tags);
    get(i, x.structure);
    get(i, x.walls);
    get(i, x.collider);
    get(i, x.maxHp);
    get(i, x.armor);
    get(i, x.armorType);
    get(i, x.regen);
    get(i, x.invulnerable);
    get(i, x.selectable);
    get(i, x.radius);
    get(i, x.visionBlock);
    get(i, x.eyeHeight);
    get(i, x.seesOver);
    get(i, x.mass);
    get(i, x.layer);
    get(i, x.pathLayer);
    get(i, x.maxSlope);
    get(i, x.speed);
    get(i, x.transitSpeed);
    get(i, x.footprintW);
    get(i, x.footprintH);
    get(i, x.bodyHeight);
    get(i, x.sight);
    get(i, x.weapons);
    get(i, x.maxEnergy);
    get(i, x.energyRegen);
    get(i, x.startEnergy);
    get(i, x.abilities);
    get(i, x.statuses);
    get(i, x.level);
    get(i, x.blocksLanes);
    get(i, x.hero);
    get(i, x.xpLevels);
    get(i, x.perLevel);
    get(i, x.xpValue);
    get(i, x.bounty);
    get(i, x.unique);
    get(i, x.members);
    get(i, x.reinforceCost);
    get(i, x.reinforceTime);
    get(i, x.cost);
    get(i, x.buildTime);
    get(i, x.supplyUsed);
    get(i, x.supplyProvided);
    get(i, x.income);
    get(i, x.storage);
    get(i, x.provides);
    get(i, x.consumes);
    get(i, x.produces);
    get(i, x.researches);
    get(i, x.builds);
    get(i, x.buildMode);
    get(i, x.buildPower);
    get(i, x.gathers);
    get(i, x.resourceNode);
    get(i, x.resourceAmount);
    get(i, x.ownerOnly);
    get(i, x.dropoffMask);
    get(i, x.requires_);
    get(i, x.chargesMax);
    get(i, x.chargeInterval);
    get(i, x.warpField);
    get(i, x.warpTime);
    get(i, x.placeOn);
    get(i, x.takesOverNode);
    get(i, x.terrainReq);
    get(i, x.extendsBase);
    get(i, x.creepRadius);
    get(i, x.fieldSpawnRate);
    get(i, x.fieldSpawnRes);
    get(i, x.fieldSpawnRadius);
    get(i, x.deploysTo);
    get(i, x.wreck);
    get(i, x.sellable);
    get(i, x.garrisonMax);
    get(i, x.spawnUnit);
    get(i, x.spawnInterval);
    get(i, x.capturable);
    get(i, x.garrisonDefense);
    get(i, x.garrisonDecay);
    get(i, x.entersGarrison);
    get(i, x.captureTime);
    get(i, x.captureRadius);
    get(i, x.victoryPoint);
    get(i, x.capturesRegion);
    get(i, x.leash);
    get(i, x.wanders);
    get(i, x.wanderRadius);
    get(i, x.worker);
    get(i, x.countsForVictory);
    get(i, x.key);
    get(i, x.waveUnit);
    get(i, x.waveCount);
    get(i, x.upgrades);
    get(i, x.score);
    get(i, x.digRate);
    get(i, x.claimerTime);
    get(i, x.claimRadius);
    get(i, x.claimRate);
    get(i, x.claimedByTerritory);
    get(i, x.hasNeeds);
    get(i, x.needs);
    get(i, x.attractable);
    get(i, x.attract);
    get(i, x.portalInterval);
    get(i, x.portalPool);
    get(i, x.storeCapacity);
    get(i, x.recipe);
    get(i, x.carrierCapacity);
    get(i, x.trainFrom);
    get(i, x.autoTrainUnit);
    get(i, x.autoTrainInterval);
    get(i, x.armor2);
    get(i, x.classArmors);
    get(i, x.classMask);
    get(i, x.shieldMax);
    get(i, x.shieldRegen);
    get(i, x.shieldDelay);
    get(i, x.shieldArmor);
    get(i, x.maxGatherers);
    get(i, x.fieldId);
    get(i, x.fieldRadius);
    get(i, x.needsField);
    get(i, x.queueSlots);
    get(i, x.crewed);
    get(i, x.crew);
    get(i, x.crewOpen);
    get(i, x.crewAccepts);
    get(i, x.crews);
    get(i, x.infectBy);
    get(i, x.infectSpawn);
    get(i, x.infectCount);
    get(i, x.eats);
    get(i, x.resurface);
    get(i, x.onDeath);
    get(i, x.upgradeGarrison);
    get(i, x.captureAs);
    get(i, x.garrisonKeep);
    get(i, x.clash);
    get(i, x.playerMods);
    get(i, x.playerModsMax);
    get(i, x.playerModsByCount);
    get(i, x.learnAt);
    get(i, x.costGrowth);
    get(i, x.crushTags);
    get(i, x.factionMask);
    get(i, x.autoTrainAdvance);
    get(i, x.requiresRegions);
    get(i, x.ownsRegion);
    get(i, x.deathFieldRes);
    get(i, x.deathFieldRadius);
    get(i, x.deathFieldAmount);
    get(i, x.foundation);
    get(i, x.weathers);
    get(i, x.trap);
    get(i, x.fieldEmit);
    get(i, x.view);
    get(i, x.cardSlot);
    get(i, x.hotkey);
}
static void take(In& i, nemi::game::TechDef& x) {
    get(i, x.id);
    get(i, x.name);
    get(i, x.cost);
    get(i, x.levels);
    get(i, x.costGrowth);
    get(i, x.time);
    get(i, x.requires_);
    get(i, x.effects);
    get(i, x.requiresAnyCount);
    get(i, x.requiresAny);
    get(i, x.cardSlot);
    get(i, x.hotkey);
}
static void take(In& i, nemi::game::FactionDef& x) {
    get(i, x.id);
    get(i, x.name);
    get(i, x.start);
}
static void take(In& i, nemi::game::UpkeepTier& x) {
    get(i, x.supply);
    get(i, x.gatherMult);
    get(i, x.resMask);
    get(i, x.incomeMult);
}
static void take(In& i, nemi::game::Amount& x) {
    get(i, x.res);
    get(i, x.value);
}
static void take(In& i, nemi::game::DiggableDef& x) {
    get(i, x.ch);
    get(i, x.hardness);
    get(i, x.yields);
    get(i, x.infinite);
    get(i, x.fortifiable);
}
static void take(In& i, nemi::game::RoomDef& x) {
    get(i, x.id);
    get(i, x.name);
    get(i, x.cost);
    get(i, x.supply);
    get(i, x.income);
    get(i, x.storage);
    get(i, x.provides);
    get(i, x.workYield);
    get(i, x.workCost);
    get(i, x.workXp);
    get(i, x.view);
}
static void take(In& i, nemi::game::PlayerAbilityDef& x) {
    get(i, x.id);
    get(i, x.name);
    get(i, x.cost);
    get(i, x.cooldown);
    get(i, x.initialCooldown);
    get(i, x.chargesMax);
    get(i, x.rearmCost);
    get(i, x.rearmTime);
    get(i, x.target);
    get(i, x.effects);
    get(i, x.payload);
    get(i, x.castTime);
    get(i, x.requires_);
    get(i, x.passive);
    get(i, x.status);
    get(i, x.autoEvery);
    get(i, x.smart);
    get(i, x.levels);
}
static void take(In& i, nemi::game::StatusDef& x) {
    get(i, x.id);
    get(i, x.name);
    get(i, x.tags);
    get(i, x.flags);
    get(i, x.mods);
    get(i, x.tickAmount);
    get(i, x.tickDamageType);
    get(i, x.tickInterval);
    get(i, x.tickPayload);
    get(i, x.shield);
    get(i, x.stacking);
    get(i, x.maxStacks);
    get(i, x.onExpire);
    get(i, x.onCaptured);
    get(i, x.onHit);
    get(i, x.incomeMult);
    get(i, x.garrisonPerSecond);
    get(i, x.sendShare);
    get(i, x.captureSent);
    get(i, x.view);
    get(i, x.spreadChance);
    get(i, x.slots);
    get(i, x.onSpawn);
    get(i, x.endOnCapture);
    get(i, x.commandable);
    get(i, x.commandCapture);
    get(i, x.commandPercent);
    get(i, x.transfer);
    get(i, x.transferGrab);
    get(i, x.transferFill);
    get(i, x.transferSpeed);
    get(i, x.transferPercent);
    get(i, x.collect);
    get(i, x.collectAdd);
    get(i, x.hitCap);
    get(i, x.endWhenEmpty);
    get(i, x.deathGain);
}
static void take(In& i, nemi::game::FlowFieldRules& x) {
    get(i, x.minGroup);
    get(i, x.minCells);
    get(i, x.waves);
    get(i, x.spread);
    get(i, x.maxFields);
    get(i, x.budgetMB);
}
static void take(In& i, nemi::game::TrapDef& x) {
    get(i, x.radius);
    get(i, x.filter);
    get(i, x.payload);
    get(i, x.charges);
    get(i, x.rearm);
    get(i, x.armTime);
    get(i, x.hidden);
    get(i, x.revealFor);
    get(i, x.removeWhenEmpty);
}
static void take(In& i, nemi::game::GridFieldDef& x) {
    get(i, x.id);
    get(i, x.fixed);
    get(i, x.resolution);
    get(i, x.def);
    get(i, x.min);
    get(i, x.max);
    get(i, x.perPlayer);
    get(i, x.kernels);
    get(i, x.effects);
    get(i, x.view);
    get(i, x.initial);
}
static void take(In& i, nemi::game::TriggerDef& x) {
    get(i, x.id);
    get(i, x.once);
    get(i, x.enabled);
    get(i, x.forEachPlayer);
    get(i, x.event);
    get(i, x.seconds);
    get(i, x.area);
    get(i, x.filter);
    get(i, x.player);
    get(i, x.index);
    get(i, x.name);
    get(i, x.cmp);
    get(i, x.value);
    get(i, x.conditions);
    get(i, x.actions);
}
static void take(In& i, nemi::lib::mechanics::SearchState& x) {
    get(i, x.active);
    get(i, x.target);
    get(i, x.lastKnown);
    get(i, x.points);
    get(i, x.next);
    get(i, x.startedAt);
    get(i, x.deadline);
}
static void take(In& i, nemi::game::DeformationPoint& x) {
    get(i, x.x);
    get(i, x.y);
    get(i, x.z);
    get(i, x.radius);
    get(i, x.dx);
    get(i, x.dy);
    get(i, x.dz);
    get(i, x.strength);
}
static void take(In& i, nemi::vehicles::DriveRules& x) {
    get(i, x.enabled);
    get(i, x.metersPerCell);
    get(i, x.enterRange);
    get(i, x.exitSpeed);
    get(i, x.controls);
    get(i, x.crashMinSpeed);
    get(i, x.crashDamage);
    get(i, x.restitution);
    get(i, x.runOverMinSpeed);
    get(i, x.runOverDamage);
    get(i, x.wreckDamage);
    get(i, x.doorTicks);
    get(i, x.doorSeconds);
    get(i, x.surfaces);
    get(i, x.vehicles);
}
static void take(In& i, nemi::game::EncAttack& x) {
    get(i, x.id);
    get(i, x.statuses);
    get(i, x.damageType);
    get(i, x.ability);
    get(i, x.reach);
    get(i, x.decal);
}
static void take(In& i, nemi::lib::mechanics::TelegraphDef& x) {
    get(i, x.id);
    get(i, x.area);
    get(i, x.anchor);
    get(i, x.offset);
    get(i, x.windup);
    get(i, x.active);
    get(i, x.recovery);
    get(i, x.interval);
    get(i, x.cooldown);
    get(i, x.damage);
    get(i, x.damageMin);
    get(i, x.falloff);
    get(i, x.oncePerTarget);
    get(i, x.trackAim);
    get(i, x.sweep);
    get(i, x.cancelOnSourceDeath);
    get(i, x.friendlyFire);
    get(i, x.minRange);
    get(i, x.maxRange);
    get(i, x.statuses);
}
static void take(In& i, nemi::game::EncBossDef& x) {
    get(i, x.type);
    get(i, x.engage);
    get(i, x.lose);
    get(i, x.approach);
    get(i, x.immune);
    get(i, x.weaponDamage);
}
static void take(In& i, nemi::lib::mechanics::BossDef& x) {
    get(i, x.id);
    get(i, x.archetype);
    get(i, x.phases);
    get(i, x.enrage);
}
static void take(In& i, nemi::game::EncMobDef& x) {
    get(i, x.type);
    get(i, x.cfg);
    get(i, x.attack);
    get(i, x.think);
    get(i, x.flowDistance);
    get(i, x.preferTags);
    get(i, x.preferRange);
}
static void take(In& i, nemi::lib::mechanics::EncounterRequest& x) {
    get(i, x.window);
    get(i, x.participant);
    get(i, x.boss);
    get(i, x.entity);
    get(i, x.spawnedAt);
    get(i, x.breatherUntil);
    get(i, x.spawned);
    get(i, x.defeated);
    get(i, x.cancelled);
}
static void take(In& i, nemi::game::EnvWeatherDef& x) {
    get(i, x.rain);
    get(i, x.snow);
    get(i, x.lightning);
    get(i, x.blizzard);
    get(i, x.winter);
    get(i, x.puddlesFill);
    get(i, x.puddlesDry);
    get(i, x.rainWait);
    get(i, x.noRainWait);
    get(i, x.snowRestore);
    get(i, x.snowWait);
    get(i, x.snowFillChance);
    get(i, x.snowFillMin);
    get(i, x.snowFillMax);
    get(i, x.blizzardWait);
    get(i, x.blizzardFill);
    get(i, x.blizzardKillSpeed);
    get(i, x.blizzardSpeed);
    get(i, x.blizzardResistMin);
    get(i, x.blizzardResistMax);
    get(i, x.lightningKillTime);
    get(i, x.lightningRange);
    get(i, x.lightningTime);
    get(i, x.lightningWait);
    get(i, x.lightningKillChance);
    get(i, x.lightningStructureKill);
    get(i, x.burnId);
    get(i, x.rainSpread);
    get(i, x.blizzardVar);
    get(i, x.burnField);
    get(i, x.burnValue);
    get(i, x.burnRadius);
}
static void take(In& i, nemi::game::EnvWindDef& x) {
    get(i, x.enabled);
    get(i, x.idleMin);
    get(i, x.idleMax);
    get(i, x.blowMin);
    get(i, x.blowMax);
    get(i, x.forceMin);
    get(i, x.forceMax);
}
static void take(In& i, nemi::game::EnvFogDef& x) {
    get(i, x.memory);
    get(i, x.startSize);
    get(i, x.startTime);
}
static void take(In& i, nemi::game::StockpileDef& x) {
    get(i, x.max);
    get(i, x.time);
    get(i, x.cost);
    get(i, x.abilities);
}
static void take(In& i, nemi::game::InterceptDef& x) {
    get(i, x.radius);
    get(i, x.tags);
}
static void take(In& i, nemi::lib::mechanics::PerkDefinitions& x) {
    get(i, x.stats);
    get(i, x.perks);
    get(i, x.units);
    get(i, x.deck);
    get(i, x.xpToNext);
    get(i, x.xpCurve);
    get(i, x.defaultVariants);
    get(i, x.levels);
    get(i, x.killXp);
    get(i, x.preferNewRecruitAtLevel);
    get(i, x.recruitWeight);
    get(i, x.recruitAiPriority);
}
static void take(In& i, nemi::lib::mechanics::PerkConfig& x) {
    get(i, x.choices);
    get(i, x.rerolls);
    get(i, x.maxLevel);
    get(i, x.maxRecruitsPerSlot);
    get(i, x.maxSquad);
    get(i, x.rerollAvoidsRepeat);
    get(i, x.xpGrowth);
}
static void take(In& i, nemi::lib::mechanics::PlayerProgress& x) {
    get(i, x.deck);
    get(i, x.xp);
    get(i, x.xpRemainderMilli);
    get(i, x.level);
    get(i, x.offer);
    get(i, x.mods);
    get(i, x.nextOccurrence);
    get(i, x.recruits);
}
static void take(In& i, nemi::lib::mechanics::XpOrb& x) {
    get(i, x.id);
    get(i, x.owner);
    get(i, x.value);
    get(i, x.position);
    get(i, x.spawnedAt);
    get(i, x.readyAt);
    get(i, x.target);
    get(i, x.speed);
}
static void take(In& i, nemi::lib::mechanics::SummonPointState& x) {
    get(i, x.occupant);
    get(i, x.progress);
    get(i, x.readyAt);
    get(i, x.used);
    get(i, x.pending);
}
static void take(In& i, nemi::lib::mechanics::AllyRecord& x) {
    get(i, x.entity);
    get(i, x.owner);
    get(i, x.unit);
    get(i, x.slot);
    get(i, x.spawnedAt);
    get(i, x.expiresAt);
    get(i, x.alive);
    get(i, x.acquired);
}
static void take(In& i, nemi::lib::mechanics::PlayerSummons& x) {
    get(i, x.charges);
    get(i, x.nextChargeAt);
}
static void take(In& i, nemi::lib::mechanics::RouteState& x) {
    get(i, x.racers);
    get(i, x.finishers);
    get(i, x.lastTick);
    get(i, x.initialized);
}
static void take(In& i, nemi::lib::bots::RaceBotState& x) {
    get(i, x.segment);
    get(i, x.lastTick);
    get(i, x.lane);
    get(i, x.laneTarget);
    get(i, x.overtaking);
    get(i, x.initialized);
}
static void take(In& i, nemi::lib::mechanics::RaceStanding& x) {
    get(i, x.racer);
    get(i, x.place);
    get(i, x.lap);
    get(i, x.nextCheckpoint);
    get(i, x.distanceToNext);
    get(i, x.finished);
    get(i, x.wrongWay);
}
static void take(In& i, nemi::game::ScreenDef& x) {
    get(i, x.enabled);
    get(i, x.size);
    get(i, x.center);
    get(i, x.left);
    get(i, x.right);
    get(i, x.top);
    get(i, x.bottom);
    get(i, x.smooth);
}
static void take(In& i, nemi::game::GroundItem& x) {
    get(i, x.pos);
    get(i, x.item);
    get(i, x.charges);
}
static void take(In& i, nemi::game::MechState::Objective& x) {
    get(i, x.id);
    get(i, x.text);
    get(i, x.state);
    get(i, x.player);
    get(i, x.primary);
}
static void take(In& i, nemi::game::MechState::Dialog& x) {
    get(i, x.speaker);
    get(i, x.portrait);
    get(i, x.voice);
    get(i, x.text);
    get(i, x.duration);
}
static void take(In& i, nemi::game::Bounty& x) {
    get(i, x.pos);
    get(i, x.target);
    get(i, x.player);
    get(i, x.res);
    get(i, x.reward);
}
static void take(In& i, nemi::game::RoundUnit& x) {
    get(i, x.owner);
    get(i, x.type);
    get(i, x.pos);
}
static void take(In& i, nemi::game::MapPathWorkCounter& x) {
    get(i, x.calls);
    get(i, x.items);
    get(i, x.lastNs);
    get(i, x.totalNs);
}
static void take(In& i, nemi::game::TileDoors& x) {
    get(i, x.layer);
    get(i, x.doors);
}
static void take(In& i, nemi::game::FlowField& x) {
    get(i, x.goal);
    get(i, x.radius);
    get(i, x.layer);
    get(i, x.clear);
    get(i, x.hier);
    get(i, x.stamp);
    get(i, x.lastUse);
    get(i, x.refs);
    get(i, x.seeds);
    get(i, x.built);
    get(i, x.value);
    get(i, x.dir);
    get(i, x.started);
    get(i, x.doors);
    get(i, x.blockOf);
    get(i, x.blockVal);
    get(i, x.blockDir);
    get(i, x.blockSeedHash);
    get(i, x.blockStamp);
    get(i, x.blockBuilt);
}
static void take(In& i, nemi::game::MapGrid::NavLayer& x) {
    get(i, x.layer);
    get(i, x.mesh);
}
static void take(In& i, nemi::game::MapGrid::HybridLayer& x) {
    get(i, x.layer);
    get(i, x.clear);
    get(i, x.legs);
}
static void take(In& i, nemi::game::MapGrid::StepMaskCache& x) {
    get(i, x.layer);
    get(i, x.slopeLimit);
    get(i, x.dx0);
    get(i, x.dy0);
    get(i, x.dx1);
    get(i, x.dy1);
    get(i, x.dirtyCells);
    get(i, x.full);
    get(i, x.pass);
    get(i, x.ramp);
    get(i, x.mask);
}
static void take(In& i, nemi::nav::PathQueueConfig& x) {
    get(i, x.budgetPerTick);
    get(i, x.agingTicks);
    get(i, x.cacheEntries);
    get(i, x.maxActive);
}
static void take(In& i, nemi::game::StaticColliders::Item& x) {
    get(i, x.p);
    get(i, x.r);
    get(i, x.layer);
}
static void take(In& i, nemi::game::RouteWalk& x) {
    get(i, x.base);
    get(i, x.jitter);
    get(i, x.alpha);
}
static void take(In& i, nemi::game::SendGroup& x) {
    get(i, x.id);
    get(i, x.from);
    get(i, x.to);
    get(i, x.owner);
    get(i, x.need);
    get(i, x.spawned);
    get(i, x.rowDist);
    get(i, x.flying);
    get(i, x.payer);
}
static void take(In& i, nemi::game::ModePoint& x) {
    get(i, x.e);
    get(i, x.kind);
    get(i, x.lastOwner);
    get(i, x.hold);
}
static void take(In& i, nemi::game::TrafficRules& x) {
    get(i, x.enabled);
    get(i, x.roadTiles);
    get(i, x.roadNetwork);
    get(i, x.net);
    get(i, x.cars);
    get(i, x.maxCars);
    get(i, x.carOwner);
    get(i, x.spawnMin);
    get(i, x.spawnMax);
    get(i, x.despawn);
    get(i, x.speedMin);
    get(i, x.speedMax);
    get(i, x.turnSpeed);
    get(i, x.decel);
    get(i, x.gap);
    get(i, x.straight);
    get(i, x.turn);
    get(i, x.driver);
    get(i, x.buses);
    get(i, x.maxBuses);
    get(i, x.stopTypes);
    get(i, x.autoStops);
    get(i, x.busMin);
    get(i, x.busMax);
    get(i, x.dwellMin);
    get(i, x.dwellMax);
    get(i, x.passengers);
    get(i, x.lineDefs);
    get(i, x.autoLines);
    get(i, x.busDepot);
    get(i, x.busDepots);
    get(i, x.busCrew);
    get(i, x.emergency);
    get(i, x.wideRoadTypes);
    get(i, x.maxEmergency);
    get(i, x.emMin);
    get(i, x.emMax);
    get(i, x.emIntervalMin);
    get(i, x.emIntervalMax);
    get(i, x.yieldRadius);
    get(i, x.signals);
    get(i, x.timing);
    get(i, x.greenS);
    get(i, x.yellowS);
    get(i, x.allRedS);
    get(i, x.walkS);
    get(i, x.offsetMode);
    get(i, x.light);
    get(i, x.placeLights);
    get(i, x.lightRadius);
    get(i, x.walkTiles);
    get(i, x.people);
    get(i, x.maxPeople);
    get(i, x.peopleOwner);
    get(i, x.peopleMin);
    get(i, x.peopleMax);
    get(i, x.peopleDespawn);
    get(i, x.peopleGrace);
    get(i, x.routeMin);
    get(i, x.routeMax);
    get(i, x.pauseMin);
    get(i, x.pauseMax);
    get(i, x.side);
    get(i, x.panicRadius);
    get(i, x.panicSeconds);
    get(i, x.panicSpeed);
    get(i, x.population);
    get(i, x.gangs);
    get(i, x.services);
    get(i, x.incidents);
    get(i, x.driverPerson);
}
static void take(In& i, nemi::lib::mechanics::TrafficNet& x) {
    get(i, x.w);
    get(i, x.h);
    get(i, x.cfg);
    get(i, x.pieces);
    get(i, x.junctions);
    get(i, x.pieceAt);
    get(i, x.junctionAt);
}
static void take(In& i, nemi::fledge::StreetRows& x) {
    get(i, x.roads);
    get(i, x.junctions);
    get(i, x.links);
    get(i, x.ends);
    get(i, x.rings);
    get(i, x.points);
    get(i, x.at);
    get(i, x.shape);
}
static void take(In& i, nemi::lib::mechanics::TrafficWalkSearch& x) {
    get(i, x.seen);
    get(i, x.g);
    get(i, x.parent);
    get(i, x.stamp);
}
static void take(In& i, nemi::game::ItemDef& x) {
    get(i, x.id);
    get(i, x.name);
    get(i, x.cost);
    get(i, x.mods);
    get(i, x.heal);
    get(i, x.energy);
    get(i, x.status);
    get(i, x.statusDuration);
    get(i, x.charges);
    get(i, x.consumable);
}
static void take(In& i, nemi::game::CycleDef& x) {
    get(i, x.id);
    get(i, x.length);
    get(i, x.offset);
    get(i, x.phases);
}
static void take(In& i, nemi::game::HazardDef& x) {
    get(i, x.field);
    get(i, x.area);
    get(i, x.status);
    get(i, x.damage);
    get(i, x.tags);
    get(i, x.layers);
}
static void take(In& i, nemi::game::MechType& x) {
    get(i, x.stance);
    get(i, x.stanceSet);
    get(i, x.retreatPoint);
    get(i, x.cargoSize);
    get(i, x.transport);
    get(i, x.detects);
    get(i, x.toggles);
    get(i, x.veterancy);
    get(i, x.vetTable);
    get(i, x.killXp);
    get(i, x.wall);
    get(i, x.gate);
    get(i, x.bridge);
    get(i, x.tunnel);
    get(i, x.ammo);
    get(i, x.dockSlots);
    get(i, x.rearmTime);
    get(i, x.mergeWith);
    get(i, x.mergeResult);
    get(i, x.splitType);
    get(i, x.splitCount);
    get(i, x.market);
    get(i, x.tradeRate);
    get(i, x.inventorySlots);
    get(i, x.shopItems);
    get(i, x.shopRadius);
    get(i, x.drops);
    get(i, x.givesCover);
    get(i, x.arcs);
    get(i, x.arcSide);
    get(i, x.arcRear);
    get(i, x.suppress);
    get(i, x.turretRate);
    get(i, x.crater);
    get(i, x.infect);
    get(i, x.ruins);
    get(i, x.crushDamage);
    get(i, x.crushTags);
    get(i, x.staff);
    get(i, x.growUnit);
    get(i, x.growInterval);
    get(i, x.growCost);
    get(i, x.autonomous);
    get(i, x.powerField);
    get(i, x.needsPower);
    get(i, x.infectSpawn);
    get(i, x.infectCount);
    get(i, x.moraleMax);
    get(i, x.chargeBonus);
    get(i, x.chargeRun);
    get(i, x.chargeShock);
    get(i, x.chargeCooldown);
    get(i, x.supplyRadius);
    get(i, x.beltSpeed);
    get(i, x.beltAccepts);
    get(i, x.outRes);
    get(i, x.outAmount);
    get(i, x.outInterval);
    get(i, x.craftIn);
    get(i, x.craftOut);
    get(i, x.craftTime);
    get(i, x.altMin);
    get(i, x.altMax);
    get(i, x.altClimb);
    get(i, x.altStart);
}
static void take(In& i, nemi::game::NeedsDef& x) {
    get(i, x.hunger);
    get(i, x.sleep);
    get(i, x.payInterval);
    get(i, x.pay);
    get(i, x.works);
    get(i, x.workTime);
    get(i, x.happyStart);
    get(i, x.unmetRate);
    get(i, x.recovery);
    get(i, x.slapLoss);
    get(i, x.unpaidLoss);
    get(i, x.leaveBelow);
    get(i, x.leaveAfter);
}
static void take(In& i, nemi::game::AttractDef& x) {
    get(i, x.rooms);
    get(i, x.resources);
    get(i, x.weight);
}
static void take(In& i, nemi::game::RecipeDef& x) {
    get(i, x.enabled);
    get(i, x.in);
    get(i, x.out);
    get(i, x.time);
    get(i, x.fromRes);
    get(i, x.radius);
    get(i, x.buffer);
}
static void take(In& i, nemi::game::EffectDef& x) {
    get(i, x.kind);
    get(i, x.amount);
    get(i, x.amountMax);
    get(i, x.randomAmount);
    get(i, x.chainFx);
    get(i, x.useWeaponDamage);
    get(i, x.weaponDamage);
    get(i, x.weaponIndex);
    get(i, x.percent);
    get(i, x.radius);
    get(i, x.duration);
    get(i, x.chance);
    get(i, x.damageType);
    get(i, x.mod);
    get(i, x.spawnType);
    get(i, x.count);
    get(i, x.limit);
    get(i, x.enemies);
    get(i, x.allies);
    get(i, x.filter);
    get(i, x.status);
    get(i, x.payload);
    get(i, x.delivery);
    get(i, x.resource);
    get(i, x.transfer);
    get(i, x.gain);
    get(i, x.toType);
    get(i, x.keepChance);
    get(i, x.levelDelta);
    get(i, x.dispelTags);
    get(i, x.dispelFrom);
    get(i, x.mode);
    get(i, x.fake);
    get(i, x.ofLost);
    get(i, x.fromCaster);
    get(i, x.killTags);
    get(i, x.tpFrom);
    get(i, x.tpTo);
    get(i, x.scriptFn);
    get(i, x.scriptArgs);
    get(i, x.fieldName);
    get(i, x.field);
    get(i, x.fieldOp);
    get(i, x.fieldAmount);
    get(i, x.fieldValue);
    get(i, x.budget);
    get(i, x.areaRadius);
    get(i, x.levels);
    get(i, x.levelsMax);
    get(i, x.slotMask);
    get(i, x.durationMax);
    get(i, x.every);
    get(i, x.runTo);
    get(i, x.maxPoints);
    get(i, x.targetChance);
    get(i, x.swapType);
}
static void take(In& i, nemi::game::TargetFilter& x) {
    get(i, x.shape);
    get(i, x.width);
    get(i, x.angle);
    get(i, x.ring);
    get(i, x.enemies);
    get(i, x.allies);
    get(i, x.self);
    get(i, x.neutral);
    get(i, x.layers);
    get(i, x.units);
    get(i, x.structures);
    get(i, x.garrisons);
    get(i, x.inTransit);
    get(i, x.tags);
    get(i, x.ignoreTags);
    get(i, x.type);
    get(i, x.minLevel);
    get(i, x.maxLevel);
    get(i, x.maxTargets);
    get(i, x.sort);
    get(i, x.ownFirst);
    get(i, x.area);
    get(i, x.explicitShape);
    get(i, x.route);
    get(i, x.aspect);
}
static void take(In& i, nemi::game::TrigFilter& x) {
    get(i, x.type);
    get(i, x.tags);
    get(i, x.structures);
    get(i, x.units);
}
static void take(In& i, nemi::game::TrigPlayer& x) {
    get(i, x.slot);
    get(i, x.rel);
}
static void take(In& i, nemi::lib::mechanics::AwarenessRecord& x) {
    get(i, x.meter);
    get(i, x.level);
    get(i, x.lastKnown);
    get(i, x.lastKnownTick);
    get(i, x.lastStimulus);
    get(i, x.lastSense);
}
static void take(In& i, nemi::lib::mechanics::Wound& x) {
    get(i, x.type);
    get(i, x.part);
    get(i, x.severity);
    get(i, x.treated);
    get(i, x.since);
    get(i, x.bleeding);
    get(i, x.infected);
}
static void take(In& i, nemi::lib::mechanics::DiseaseCase& x) {
    get(i, x.phase);
    get(i, x.since);
}
static void take(In& i, nemi::game::CareerRank& x) {
    get(i, x.name);
    get(i, x.points);
    get(i, x.perks);
}
static void take(In& i, nemi::game::DirectControlRules::BotPickup& x) {
    get(i, x.type);
    get(i, x.hurtBelowMilli);
    get(i, x.range);
}
static void take(In& i, nemi::lib::mechanics::VehicleSurfaceTable& x) {
    get(i, x.surfaces);
}
static void take(In& i, nemi::lib::mechanics::VehicleSurfaceZone& x) {
    get(i, x.minX);
    get(i, x.minZ);
    get(i, x.maxX);
    get(i, x.maxZ);
    get(i, x.surface);
}
static void take(In& i, nemi::vehicles::VehicleRace& x) {
    get(i, x.config);
    get(i, x.course);
    get(i, x.line);
    get(i, x.mapGrid);
    get(i, x.crashDamage);
    get(i, x.bots);
}
static void take(In& i, nemi::lib::mechanics::AreaDef& x) {
    get(i, x.shape);
    get(i, x.radius);
    get(i, x.inner);
    get(i, x.halfAngle);
    get(i, x.length);
    get(i, x.halfWidth);
}
static void take(In& i, nemi::lib::mechanics::EnrageDef& x) {
    get(i, x.afterTicks);
    get(i, x.hpBelowMilli);
    get(i, x.damageMilli);
    get(i, x.speedMilli);
    get(i, x.cooldownMilli);
}
static void take(In& i, nemi::lib::mechanics::MobBehaviourConfig& x) {
    get(i, x.aggroRange);
    get(i, x.loseRange);
    get(i, x.stopDistance);
    get(i, x.switchMargin);
    get(i, x.wanderMin);
    get(i, x.wanderMax);
    get(i, x.arriveRadius);
    get(i, x.leashRadius);
    get(i, x.wanderDelay);
    get(i, x.wanderLegTicks);
    get(i, x.wanderAttempts);
    get(i, x.fleeBelowMilli);
    get(i, x.fleeRecoverMilli);
    get(i, x.fleeRange);
    get(i, x.fleeTicks);
    get(i, x.wander);
    get(i, x.spacingMilli);
    get(i, x.correctionMilli);
    get(i, x.lookAhead);
    get(i, x.maxNeighbours);
}
static void take(In& i, nemi::lib::mechanics::EncounterWindowDef& x) {
    get(i, x.id);
    get(i, x.start);
    get(i, x.end);
    get(i, x.breather);
    get(i, x.variants);
    get(i, x.excludePrevious);
    get(i, x.pauseWaves);
}
static void take(In& i, nemi::game::EnvAuto::Moving& x) {
    get(i, x.area);
    get(i, x.dist);
}
static void take(In& i, nemi::game::EnvZone& x) {
    get(i, x.id);
    get(i, x.tag);
    get(i, x.kind);
    get(i, x.poly);
    get(i, x.center);
    get(i, x.radius);
    get(i, x.slowdown);
}
static void take(In& i, nemi::game::EnvSpline& x) {
    get(i, x.id);
    get(i, x.points);
    get(i, x.nodes);
    get(i, x.cum);
    get(i, x.length);
    get(i, x.loop);
    get(i, x.skill);
    get(i, x.velocity);
    get(i, x.emitPeriod);
    get(i, x.firstEmission);
    get(i, x.enabled);
}
static void take(In& i, nemi::game::EnvTrampleDef& x) {
    get(i, x.fieldId);
    get(i, x.killId);
    get(i, x.field);
    get(i, x.perSecond);
    get(i, x.speed);
    get(i, x.lerpSpeed);
    get(i, x.restore);
    get(i, x.snowRestore);
    get(i, x.killField);
    get(i, x.killAbove);
    get(i, x.hideStatus);
    get(i, x.hideAbove);
    get(i, x.skipRoads);
}
static void take(In& i, nemi::game::AmbientIncome& x) {
    get(i, x.source);
    get(i, x.res);
    get(i, x.amount);
}
static void take(In& i, nemi::game::GridFieldHook& x) {
    get(i, x.field);
    get(i, x.value);
    get(i, x.fall);
}
static void take(In& i, nemi::game::BodyDef& x) {
    get(i, x.id);
    get(i, x.kind);
    get(i, x.radius);
    get(i, x.faceSize);
    get(i, x.seaLevel);
    get(i, x.orbitAltitude);
    get(i, x.parent);
    get(i, x.orbitRadius);
    get(i, x.orbitPeriod);
    get(i, x.orbitPhase);
    get(i, x.pos);
    get(i, x.rowBase);
    get(i, x.cornerBase);
}
static void take(In& i, nemi::game::SphereTables& x) {
    get(i, x.dir);
    get(i, x.nb);
    get(i, x.bodyOfRow);
    get(i, x.cs);
    get(i, x.cellSize);
    get(i, x.coarse);
    get(i, x.coarseBase);
    get(i, x.coarseSize);
}
static void take(In& i, nemi::lib::mechanics::DeckRules& x) {
    get(i, x.maxSlots);
    get(i, x.maxSameUnit);
    get(i, x.budget);
    get(i, x.heroSlot0);
    get(i, x.choices);
}
static void take(In& i, nemi::game::ProgPerkExt& x) {
    get(i, x.bullets);
    get(i, x.onHit);
    get(i, x.onHitChance);
    get(i, x.everyNth);
}
static void take(In& i, nemi::game::ProgFlightVariant& x) {
    get(i, x.type);
    get(i, x.weapon);
    get(i, x.mask);
    get(i, x.flight);
    get(i, x.perkOf);
    get(i, x.baseCount);
}
static void take(In& i, nemi::lib::mechanics::BattleDeck& x) {
    get(i, x.player);
    get(i, x.techLevel);
    get(i, x.choiceCount);
    get(i, x.enforceUnlocks);
    get(i, x.slots);
}
static void take(In& i, nemi::lib::mechanics::Offer& x) {
    get(i, x.open);
    get(i, x.revision);
    get(i, x.level);
    get(i, x.rerollsLeft);
    get(i, x.items);
}
static void take(In& i, nemi::lib::mechanics::RaceRacerState& x) {
    get(i, x.last);
    get(i, x.wrongWayFor);
    get(i, x.slowFor);
    get(i, x.respawns);
    get(i, x.finishTick);
    get(i, x.wrongWay);
    get(i, x.seen);
}
static void take(In& i, nemi::game::RaidLootEntry& x) {
    get(i, x.item);
    get(i, x.res);
    get(i, x.countMin);
    get(i, x.countMax);
    get(i, x.amount);
    get(i, x.weight);
}
static void take(In& i, nemi::game::RouteDef& x) {
    get(i, x.from);
    get(i, x.to);
    get(i, x.points);
    get(i, x.offsets);
    get(i, x.lines);
    get(i, x.zones);
    get(i, x.slowdown);
    get(i, x.blockers);
    get(i, x.coverage);
    get(i, x.flying);
}
static void take(In& i, nemi::fledge::MapDoors& x) {
    get(i, x.dirty);
    get(i, x.anyDirty);
    get(i, x.at);
    get(i, x.data);
    get(i, x.live_);
}
static void take(In& i, nemi::fledge::MapField& x) {
    get(i, x.goals);
    get(i, x.base);
    get(i, x.cost);
    get(i, x.done);
    get(i, x.open);
}
static void take(In& i, nemi::nav::Mesh& x) {
    get(i, x.cfg_);
    get(i, x.tw_);
    get(i, x.td_);
    get(i, x.built_);
    get(i, x.anyDirty_);
    get(i, x.revision_);
    get(i, x.telemetryEnabled_);
    get(i, x.lastRefresh_);
    get(i, x.tiles_);
    get(i, x.base_);
    get(i, x.rooms_);
    get(i, x.doors_);
    get(i, x.links_);
    get(i, x.search_);
    get(i, x.lastVisits_);
}
static void take(In&, nemi::nav::CompositeLegCache&) {
}
static void take(In& i, nemi::nav::PathRequestQueue<nemi::game::MapPathKey, std::vector<BasicVec3<Fixed>>, nemi::game::MapPathJob>::Request& x) {
    get(i, x.id);
    get(i, x.key);
    get(i, x.priority);
    get(i, x.submitTick);
    get(i, x.cacheable);
}
static void take(In& i, nemi::nav::PathRequestQueue<nemi::game::MapPathKey, std::vector<BasicVec3<Fixed>>, nemi::game::MapPathJob>::Active& x) {
    get(i, x.req);
    get(i, x.job);
    get(i, x.version);
    get(i, x.work);
}
static void take(In& i, nemi::lib::mechanics::TrafficNetConfig& x) {
    get(i, x.laneWidth);
    get(i, x.parkingLanes);
    get(i, x.maxRoadWidth);
    get(i, x.leftHand);
}
static void take(In& i, nemi::lib::mechanics::TrafficDriverParams& x) {
    get(i, x.steerGain);
    get(i, x.throttleGain);
    get(i, x.brakeGain);
    get(i, x.deadband);
}
static void take(In& i, nemi::lib::mechanics::TrafficSignalTiming& x) {
    get(i, x.green);
    get(i, x.yellow);
    get(i, x.allRed);
    get(i, x.walk);
}
static void take(In& i, nemi::game::TrafficPopulationRules& x) {
    get(i, x.count);
    get(i, x.dayTicks);
    get(i, x.startMinute);
    get(i, x.kinds);
    get(i, x.objects);
    get(i, x.types);
    get(i, x.walk);
    get(i, x.updatePeriodTicks);
    get(i, x.maxUpdatesPerTick);
    get(i, x.live);
    get(i, x.carShare);
    get(i, x.busShare);
    get(i, x.parents);
    get(i, x.carTypes);
    get(i, x.drive);
    get(i, x.ride);
    get(i, x.parked);
    get(i, x.stopRange);
}
static void take(In& i, nemi::game::TrafficGangRules& x) {
    get(i, x.on);
    get(i, x.everyMin);
    get(i, x.everyMax);
    get(i, x.sizeMin);
    get(i, x.sizeMax);
    get(i, x.targets);
    get(i, x.robTicks);
    get(i, x.jailTicks);
    get(i, x.catchChance);
    get(i, x.crew);
    get(i, x.owner);
}
static void take(In& i, nemi::game::TrafficIncidentRules& x) {
    get(i, x.body);
    get(i, x.wreck);
    get(i, x.fire);
    get(i, x.bodyTicks);
    get(i, x.wreckTicks);
    get(i, x.burnTicks);
    get(i, x.crimeTicks);
    get(i, x.timeoutTicks);
    get(i, x.fireDamage);
    get(i, x.fireRadius);
    get(i, x.lethal);
    get(i, x.treatTicks);
    get(i, x.abandonTicks);
    get(i, x.witness);
    get(i, x.bodies);
    get(i, x.patient);
    get(i, x.unarmed);
    get(i, x.lots);
}
static void take(In& i, nemi::game::TrafficStrip& x) {
    get(i, x.piece);
    get(i, x.junction);
    get(i, x.axis);
}
static void take(In& i, nemi::game::TrafficBusStop& x) {
    get(i, x.piece);
    get(i, x.dir);
    get(i, x.along);
    get(i, x.kerb);
}
static void take(In& i, nemi::game::TrafficPlace& x) {
    get(i, x.kind);
    get(i, x.pos);
    get(i, x.cell);
    get(i, x.object);
    get(i, x.stop);
    get(i, x.piece);
    get(i, x.dir);
    get(i, x.along);
}
static void take(In& i, nemi::game::TrafficRing& x) {
    get(i, x.on);
    get(i, x.x0);
    get(i, x.z0);
    get(i, x.x1);
    get(i, x.z1);
}
static void take(In& i, nemi::game::TrafficBusLine& x) {
    get(i, x.id);
    get(i, x.via);
    get(i, x.path);
    get(i, x.stops);
}
static void take(In& i, nemi::game::TrafficOccupied& x) {
    get(i, x.junction);
    get(i, x.count);
    get(i, x.longOne);
}
static void take(In& i, nemi::game::TrafficSiren& x) {
    get(i, x.pos);
    get(i, x.fwd);
}
static void take(In& i, nemi::game::TimeSlot& x) {
    get(i, x.checkTime);
    get(i, x.inverse);
    get(i, x.from);
    get(i, x.to);
    get(i, x.iterate);
    get(i, x.every);
    get(i, x.duration);
    get(i, x.levelBehind);
    get(i, x.behind);
    get(i, x.everyAbilities);
}
static void take(In& i, nemi::game::LevelDef& x) {
    get(i, x.at);
    get(i, x.modTags);
    get(i, x.modStat);
    get(i, x.modAdd);
    get(i, x.modMul);
    get(i, x.decayEvery);
    get(i, x.decayAmount);
    get(i, x.decayAfter);
}
static void take(In& i, nemi::game::StatMod& x) {
    get(i, x.stat);
    get(i, x.add);
    get(i, x.mul);
    get(i, x.lerp);
    get(i, x.floor);
    get(i, x.stackingGroup);
}
static void take(In& i, nemi::game::TransportDef& x) {
    get(i, x.slots);
    get(i, x.acceptTags);
    get(i, x.acceptLayers);
    get(i, x.fireFrom);
    get(i, x.loadRange);
    get(i, x.unloadInterval);
    get(i, x.killOnDeath);
    get(i, x.killOnDeathSet);
    get(i, x.heal);
    get(i, x.damagePerCargo);
    get(i, x.weaponFromCargo);
}
static void take(In& i, nemi::game::WeaponDef& x) {
    get(i, x.flight);
    get(i, x.id);
    get(i, x.range);
    get(i, x.minRange);
    get(i, x.damage);
    get(i, x.cooldown);
    get(i, x.preciseCooldown);
    get(i, x.windup);
    get(i, x.backswing);
    get(i, x.targets);
    get(i, x.targetTags);
    get(i, x.ignoreTags);
    get(i, x.extraTargets);
    get(i, x.extraTargetTags);
    get(i, x.extraIgnoreTags);
    get(i, x.projectileSpeed);
    get(i, x.splash);
    get(i, x.damageType);
    get(i, x.onHit);
    get(i, x.onHitChance);
    get(i, x.chargeTime);
    get(i, x.rangeAspect);
    get(i, x.armorClass);
    get(i, x.attackLight);
    get(i, x.hitsWalls);
    get(i, x.wrecksTag);
    get(i, x.bonus);
    get(i, x.killsCrew);
    get(i, x.attacks);
}
static void take(In& i, nemi::game::AbilityDef& x) {
    get(i, x.id);
    get(i, x.name);
    get(i, x.target);
    get(i, x.range);
    get(i, x.cooldown);
    get(i, x.initialCooldown);
    get(i, x.energyCost);
    get(i, x.cost);
    get(i, x.requiredLevel);
    get(i, x.requires_);
    get(i, x.autocast);
    get(i, x.effects);
    get(i, x.payload);
    get(i, x.aura);
    get(i, x.auraRadius);
    get(i, x.castTime);
    get(i, x.backswing);
    get(i, x.channel);
    get(i, x.channelTime);
    get(i, x.channelInterval);
    get(i, x.chargesMax);
    get(i, x.smart);
    get(i, x.levels);
    get(i, x.cardSlot);
}
static void take(In& i, nemi::game::GatherDef& x) {
    get(i, x.res);
    get(i, x.carry);
    get(i, x.time);
}
static void take(In& i, nemi::game::Requirement& x) {
    get(i, x.tech);
    get(i, x.index);
}
static void take(In& i, nemi::game::NeedDef& x) {
    get(i, x.enabled);
    get(i, x.interval);
    get(i, x.room);
    get(i, x.structure);
    get(i, x.starve);
    get(i, x.time);
    get(i, x.cost);
}
static void take(In& i, nemi::game::FieldEmitDef& x) {
    get(i, x.field);
    get(i, x.amount);
    get(i, x.radius);
    get(i, x.mode);
    get(i, x.period);
    get(i, x.whileBuilding);
}
static void take(In& i, nemi::game::FactionStart& x) {
    get(i, x.type);
    get(i, x.dx);
    get(i, x.dz);
    get(i, x.count);
}
static void take(In& i, nemi::game::DeliveryDef& x) {
    get(i, x.flight);
    get(i, x.speed);
    get(i, x.homing);
    get(i, x.arc);
    get(i, x.collide);
    get(i, x.arcHeight);
    get(i, x.scatter);
    get(i, x.falloff);
    get(i, x.delay);
    get(i, x.lifetime);
    get(i, x.interval);
    get(i, x.trigger);
    get(i, x.motion);
    get(i, x.maxTriggers);
    get(i, x.sight);
    get(i, x.blocksVision);
    get(i, x.teleport);
    get(i, x.teleportOffset);
    get(i, x.deathSpawn);
    get(i, x.jumps);
    get(i, x.jumpRadius);
    get(i, x.jumpFalloff);
    get(i, x.origins);
    get(i, x.consume);
    get(i, x.goal);
    get(i, x.onArrive);
    get(i, x.onExpire);
    get(i, x.onDeath);
    get(i, x.lifetimeMax);
    get(i, x.accel);
    get(i, x.minSpeed);
    get(i, x.maxSpeed);
    get(i, x.fromPoint);
    get(i, x.grow);
    get(i, x.orbitA);
    get(i, x.orbitB);
    get(i, x.orbitSpeed);
    get(i, x.orbitExpand);
    get(i, x.stagger);
    get(i, x.offsets);
    get(i, x.shuffle);
    get(i, x.shots);
}
static void take(In& i, nemi::game::FieldKernelDef& x) {
    get(i, x.kind);
    get(i, x.period);
    get(i, x.phase);
    get(i, x.amount);
    get(i, x.percent);
    get(i, x.rate);
    get(i, x.eight);
    get(i, x.above);
    get(i, x.below);
    get(i, x.set);
    get(i, x.chance);
    get(i, x.fuelChance);
    get(i, x.fuel);
    get(i, x.unitsPerHeight);
    get(i, x.minDepth);
    get(i, x.fuelField);
    get(i, x.out);
}
static void take(In& i, nemi::game::FieldEffectDef& x) {
    get(i, x.kind);
    get(i, x.above);
    get(i, x.period);
    get(i, x.perSecond);
    get(i, x.damageType);
    get(i, x.mul);
    get(i, x.height);
    get(i, x.status);
    get(i, x.seconds);
    get(i, x.resource);
    get(i, x.scaled);
    get(i, x.who);
    get(i, x.tags);
    get(i, x.notTags);
    get(i, x.units);
    get(i, x.structures);
    get(i, x.all);
}
static void take(In& i, nemi::game::TrigCondition& x) {
    get(i, x.kind);
    get(i, x.player);
    get(i, x.filter);
    get(i, x.area);
    get(i, x.index);
    get(i, x.name);
    get(i, x.cmp);
    get(i, x.value);
    get(i, x.negate);
    get(i, x.args);
}
static void take(In& i, nemi::game::TrigAction& x) {
    get(i, x.kind);
    get(i, x.player);
    get(i, x.filter);
    get(i, x.area);
    get(i, x.triggeringUnit);
    get(i, x.type);
    get(i, x.count);
    get(i, x.index);
    get(i, x.amount);
    get(i, x.duration);
    get(i, x.mod);
    get(i, x.at);
    get(i, x.hasAt);
    get(i, x.attackMove);
    get(i, x.text);
    get(i, x.name);
    get(i, x.op);
    get(i, x.speaker);
    get(i, x.portrait);
    get(i, x.voice);
    get(i, x.flag);
    get(i, x.args);
}
static void take(In& i, nemi::lib::mechanics::SearchPoint& x) {
    get(i, x.candidate);
    get(i, x.spot);
    get(i, x.position);
}
static void take(In& i, nemi::vehicles::VehicleType& x) {
    get(i, x.type);
    get(i, x.length);
    get(i, x.width);
    get(i, x.def);
    get(i, x.seats);
}
static void take(In& i, nemi::lib::mechanics::RaceSessionConfig& x) {
    get(i, x.countdownTicks);
    get(i, x.finishGraceTicks);
    get(i, x.timeoutTicks);
    get(i, x.race);
    get(i, x.bot);
}
static void take(In& i, nemi::lib::mechanics::RaceCourse& x) {
    get(i, x.checkpoints);
    get(i, x.laps);
    get(i, x.grid);
}
static void take(In& i, nemi::game::EncStatusHit& x) {
    get(i, x.status);
    get(i, x.duration);
}
static void take(In& i, nemi::lib::mechanics::BossPhaseDef& x) {
    get(i, x.id);
    get(i, x.hpBelowMilli);
    get(i, x.damageMilli);
    get(i, x.speedMilli);
    get(i, x.cooldownMilli);
    get(i, x.afterTicks);
    get(i, x.globalCooldown);
    get(i, x.transitionTicks);
    get(i, x.mode);
    get(i, x.pattern);
    get(i, x.adds);
}
static void take(In& i, nemi::game::GridFieldEmitter& x) {
    get(i, x.def);
}
static void take(In& i, nemi::lib::mechanics::StatDef& x) {
    get(i, x.id);
    get(i, x.name);
    get(i, x.minimum);
    get(i, x.maximum);
}
static void take(In& i, nemi::lib::mechanics::PerkDef& x) {
    get(i, x.id);
    get(i, x.key);
    get(i, x.hook);
    get(i, x.scope);
    get(i, x.bearer);
    get(i, x.effects);
    get(i, x.maxSelections);
    get(i, x.minLevel);
    get(i, x.weight);
    get(i, x.upgrades);
    get(i, x.needs);
    get(i, x.excludes);
    get(i, x.units);
    get(i, x.tags);
    get(i, x.offerable);
    get(i, x.aiPriority);
    get(i, x.aiPriorityLowHealth);
}
static void take(In& i, nemi::lib::mechanics::DeckUnitDef& x) {
    get(i, x.id);
    get(i, x.cost);
    get(i, x.hero);
    get(i, x.perks);
}
static void take(In& i, nemi::lib::systems::CurvePoint& x) {
    get(i, x.x);
    get(i, x.y);
}
static void take(In& i, nemi::lib::mechanics::VariantDef& x) {
    get(i, x.type);
    get(i, x.perk);
}
static void take(In& i, nemi::projectile::ProjectileFlight& x) {
    get(i, x.enabled);
    get(i, x.homing);
    get(i, x.blockTerrain);
    get(i, x.radius);
    get(i, x.maxDistance);
    get(i, x.lifetime);
    get(i, x.gravity);
    get(i, x.verticalSpeed);
    get(i, x.splitBudget);
    get(i, x.modifiers);
    get(i, x.arc);
    get(i, x.arcHeight);
    get(i, x.arcHeightPerDistance);
}
static void take(In& i, nemi::lib::mechanics::ModOccurrence& x) {
    get(i, x.id);
    get(i, x.perk);
    get(i, x.scope);
    get(i, x.slot);
    get(i, x.tick);
    get(i, x.initial);
}
static void take(In& i, nemi::lib::mechanics::RacerProgress& x) {
    get(i, x.team);
    get(i, x.lap);
    get(i, x.nextGate);
    get(i, x.lastGateTick);
    get(i, x.place);
    get(i, x.finished);
}
static void take(In& i, nemi::nav::Config& x) {
    get(i, x.width);
    get(i, x.depth);
    get(i, x.originX);
    get(i, x.originZ);
    get(i, x.cell);
    get(i, x.tile);
    get(i, x.flat);
    get(i, x.maxSpans);
    get(i, x.maxRectRatio);
}
static void take(In& i, nemi::fledge::NavSearch<Fixed>& x) {
    get(i, x.marks);
    get(i, x.state);
    get(i, x.turn);
    get(i, x.row);
    get(i, x.ways);
    get(i, x.stops);
}
static void take(In& i, nemi::game::MapPathKey& x) {
    get(i, x.from);
    get(i, x.to);
    get(i, x.maxNodes);
    get(i, x.layer);
    get(i, x.clearance);
    get(i, x.soft);
}
static void take(In& i, nemi::game::TrafficWeighted& x) {
    get(i, x.type);
    get(i, x.weight);
}
static void take(In& i, nemi::game::TrafficRules::LineDef& x) {
    get(i, x.id);
    get(i, x.via);
}
static void take(In& i, nemi::game::TrafficService& x) {
    get(i, x.id);
    get(i, x.answers);
    get(i, x.types);
    get(i, x.stations);
    get(i, x.range);
    get(i, x.crew);
    get(i, x.crewCount);
    get(i, x.custody);
    get(i, x.officers);
    get(i, x.wards);
    get(i, x.carry);
    get(i, x.workTicks);
    get(i, x.maxWorkTicks);
    get(i, x.max);
    get(i, x.speedMin);
    get(i, x.speedMax);
    get(i, x.siren);
    get(i, x.owner);
}
static void take(In& i, nemi::lib::mechanics::TrafficPiece& x) {
    get(i, x.axis);
    get(i, x.along0);
    get(i, x.along1);
    get(i, x.across0);
    get(i, x.across1);
    get(i, x.lanes);
    get(i, x.junction);
    get(i, x.line);
    get(i, x.at);
    get(i, x.len);
    get(i, x.laneW);
    get(i, x.median);
    get(i, x.side);
    get(i, x.dirLanes);
}
static void take(In& i, nemi::lib::mechanics::TrafficJunction& x) {
    get(i, x.x0);
    get(i, x.z0);
    get(i, x.x1);
    get(i, x.z1);
    get(i, x.piece);
    get(i, x.signal);
}
static void take(In& i, nemi::game::TrafficStation& x) {
    get(i, x.piece);
    get(i, x.dir);
    get(i, x.along);
    get(i, x.pos);
}
static void take(In& i, nemi::game::CyclePhase& x) {
    get(i, x.id);
    get(i, x.until);
    get(i, x.status);
}
static void take(In& i, nemi::game::ToggleDef& x) {
    get(i, x.ability);
    get(i, x.status);
    get(i, x.drain);
}
static void take(In& i, nemi::game::ItemDrop& x) {
    get(i, x.item);
    get(i, x.chance);
}
static void take(In& i, nemi::game::ModTarget& x) {
    get(i, x.tags);
    get(i, x.type);
    get(i, x.all);
}
static void take(In& i, nemi::game::FieldFuelDef& x) {
    get(i, x.field);
    get(i, x.fieldMin);
    get(i, x.materials);
    get(i, x.terrain);
    get(i, x.tags);
}
static void take(In& i, nemi::lib::mechanics::VehicleSurfaceDef& x) {
    get(i, x.id);
    get(i, x.name);
    get(i, x.grip);
    get(i, x.rolling);
}
static void take(In& i, nemi::lib::mechanics::VehicleControllerDef& x) {
    get(i, x.kind);
    get(i, x.wheeled);
    get(i, x.tracked);
    get(i, x.hover);
    get(i, x.flight);
}
static void take(In& i, nemi::lib::mechanics::VehicleSeatsDef& x) {
    get(i, x.seats);
    get(i, x.maxEnterSpeed);
    get(i, x.maxExitSpeed);
}
static void take(In& i, nemi::lib::mechanics::RaceConfig& x) {
    get(i, x.wrongWayTicks);
    get(i, x.wrongWaySpeed);
    get(i, x.respawnWrongWayTicks);
    get(i, x.stuckSpeed);
    get(i, x.stuckTicks);
}
static void take(In& i, nemi::lib::bots::RaceBotConfig& x) {
    get(i, x.lookahead);
    get(i, x.lookaheadTime);
    get(i, x.maxSpeed);
    get(i, x.cornerAccel);
    get(i, x.brakeDecel);
    get(i, x.brakeHorizon);
    get(i, x.speedMargin);
    get(i, x.steerGain);
    get(i, x.maxSteer);
    get(i, x.laneOffset);
    get(i, x.laneStep);
    get(i, x.overtakeDistance);
    get(i, x.laneWidth);
    get(i, x.carLength);
    get(i, x.carWidth);
    get(i, x.followDistance);
    get(i, x.handbrakeAngle);
    get(i, x.handbrakeSpeed);
    get(i, x.skillMilli);
    get(i, x.rubberBandMilli);
}
static void take(In& i, nemi::lib::bots::RaceLine& x) {
    get(i, x.points);
    get(i, x.distance);
    get(i, x.curvature);
    get(i, x.length);
}
static void take(In& i, nemi::lib::mechanics::BossVariant& x) {
    get(i, x.boss);
    get(i, x.weight);
    get(i, x.archetype);
}
static void take(In& i, nemi::spatial::CubeSphere& x) {
    get(i, x.n_);
    get(i, x.warp_);
}
static void take(In& i, nemi::lib::mechanics::DeckChoiceRule& x) {
    get(i, x.minTech);
    get(i, x.count);
}
static void take(In& i, nemi::projectile::ProjectileModifier& x) {
    get(i, x.kind);
    get(i, x.factor);
    get(i, x.radius);
    get(i, x.angle);
    get(i, x.after);
    get(i, x.count);
    get(i, x.timed);
}
static void take(In& i, nemi::lib::mechanics::DeckSlot& x) {
    get(i, x.slot);
    get(i, x.unit);
    get(i, x.level);
    get(i, x.opened);
    get(i, x.inTeam);
    get(i, x.perks);
}
static void take(In& i, nemi::lib::mechanics::OfferItem& x) {
    get(i, x.type);
    get(i, x.perk);
    get(i, x.slot);
}
static void take(In& i, nemi::nav::RefreshTelemetry& x) {
    get(i, x.revision);
    get(i, x.elapsedNs);
    get(i, x.rebuiltTiles);
    get(i, x.portalTiles);
    get(i, x.rectangles);
    get(i, x.tileIds);
}
static void take(In& i, nemi::nav::Mesh::Tile& x) {
    get(i, x.x0);
    get(i, x.z0);
    get(i, x.w);
    get(i, x.d);
    get(i, x.dirty);
    get(i, x.coarse);
    get(i, x.merged);
    get(i, x.colFirst);
    get(i, x.y);
    get(i, x.spanRect);
    get(i, x.rects);
    get(i, x.portals);
}
static void take(In& i, nemi::fledge::NavRoom& x) {
    get(i, x.x0);
    get(i, x.z0);
    get(i, x.x1);
    get(i, x.z1);
    get(i, x.area);
    get(i, x.first);
}
static void take(In& i, nemi::fledge::NavDoor<Fixed>& x) {
    get(i, x.line);
    get(i, x.low);
    get(i, x.high);
    get(i, x.y);
    get(i, x.owner);
    get(i, x.to);
    get(i, x.marks);
    get(i, x.pushLow);
    get(i, x.pushHigh);
}
static void take(In& i, nemi::nav::MeshLink& x) {
    get(i, x.from);
    get(i, x.to);
    get(i, x.cost);
    get(i, x.bidirectional);
    get(i, x.enabled);
    get(i, x.area);
    get(i, x.user);
}
static void take(In& i, nemi::game::MapPathJob& x) {
    get(i, x.from);
    get(i, x.to);
    get(i, x.layer);
    get(i, x.maxNodes);
    get(i, x.clear);
    get(i, x.soft);
    get(i, x.sx);
    get(i, x.sy);
    get(i, x.gx);
    get(i, x.gy);
    get(i, x.pathClear);
    get(i, x.endA);
    get(i, x.endB);
    get(i, x.goalOk);
    get(i, x.pathSoft);
    get(i, x.aside);
    get(i, x.stage);
    get(i, x.route);
    get(i, x.routeHpa);
    get(i, x.hpa);
    get(i, x.ownRows);
    get(i, x.rows);
    get(i, x.q);
    get(i, x.out);
    get(i, x.found);
}
static void take(In& i, nemi::game::TrafficPlaceKind& x) {
    get(i, x.id);
    get(i, x.lives);
    get(i, x.jobs);
    get(i, x.children);
    get(i, x.liveWithin);
    get(i, x.shifts);
}
static void take(In& i, nemi::game::TrafficBusLine::Step& x) {
    get(i, x.piece);
    get(i, x.dir);
    get(i, x.leg);
}
static void take(In& i, nemi::game::ClassAttack& x) {
    get(i, x.cls);
    get(i, x.amount);
}
static void take(In& i, nemi::lib::mechanics::VehicleWheeledConfig& x) {
    get(i, x.mass);
    get(i, x.gravity);
    get(i, x.cgHeight);
    get(i, x.torque);
    get(i, x.idleRpm);
    get(i, x.redlineRpm);
    get(i, x.shiftUpRpm);
    get(i, x.shiftDownRpm);
    get(i, x.gears);
    get(i, x.reverseGear);
    get(i, x.finalDrive);
    get(i, x.efficiency);
    get(i, x.shiftTicks);
    get(i, x.automatic);
    get(i, x.brakeForce);
    get(i, x.handbrakeForce);
    get(i, x.handbrakeGrip);
    get(i, x.maxSteer);
    get(i, x.steerRate);
    get(i, x.steerFalloffSpeed);
    get(i, x.friction);
    get(i, x.longitudinalGrip);
    get(i, x.lateralGrip);
    get(i, x.drag);
    get(i, x.rolling);
    get(i, x.driftEnter);
    get(i, x.driftExit);
    get(i, x.driftMinSpeed);
    get(i, x.wheels);
    get(i, x.suspension);
}
static void take(In& i, nemi::lib::mechanics::VehicleTrackedConfig& x) {
    get(i, x.mass);
    get(i, x.gravity);
    get(i, x.maxSpeed);
    get(i, x.reverseSpeed);
    get(i, x.acceleration);
    get(i, x.braking);
    get(i, x.trackWidth);
    get(i, x.lateralGrip);
    get(i, x.drag);
    get(i, x.pivotSpeed);
}
static void take(In& i, nemi::lib::mechanics::VehicleHoverConfig& x) {
    get(i, x.mass);
    get(i, x.gravity);
    get(i, x.height);
    get(i, x.stiffness);
    get(i, x.damping);
    get(i, x.thrust);
    get(i, x.reverseThrust);
    get(i, x.drag);
    get(i, x.lateralDamping);
    get(i, x.turnRate);
    get(i, x.yawResponse);
}
static void take(In& i, nemi::lib::mechanics::VehicleFlightConfig& x) {
    get(i, x.mass);
    get(i, x.gravity);
    get(i, x.thrust);
    get(i, x.drag);
    get(i, x.stallSpeed);
    get(i, x.recoverSpeed);
    get(i, x.pitchRate);
    get(i, x.rollRate);
    get(i, x.yawRate);
    get(i, x.maxPitch);
    get(i, x.maxRoll);
    get(i, x.bankTurnRate);
    get(i, x.levelRate);
    get(i, x.stallAuthority);
    get(i, x.stallPitchDrop);
    get(i, x.sinkRecovery);
    get(i, x.groundFriction);
}
static void take(In& i, nemi::lib::mechanics::RaceCheckpoint& x) {
    get(i, x.gate);
    get(i, x.respawn);
    get(i, x.respawnYaw);
}
static void take(In& i, nemi::lib::mechanics::BossPatternEntry& x) {
    get(i, x.attack);
    get(i, x.alternate);
    get(i, x.minRange);
    get(i, x.maxRange);
    get(i, x.weight);
}
static void take(In& i, nemi::lib::mechanics::AddWaveDef& x) {
    get(i, x.unit);
    get(i, x.count);
    get(i, x.maxAlive);
    get(i, x.every);
    get(i, x.minRadius);
    get(i, x.maxRadius);
}
static void take(In& i, nemi::lib::mechanics::ModEffect& x) {
    get(i, x.stat);
    get(i, x.op);
    get(i, x.value);
    get(i, x.stage);
    get(i, x.bearer);
}
static void take(In& i, nemi::fledge::NavSearch<Fixed>::Mark& x) {
    get(i, x.cost);
    get(i, x.at);
    get(i, x.from);
    get(i, x.by);
}
static void take(In& i, nemi::fledge::NavStop<Fixed>& x) {
    get(i, x.at);
    get(i, x.part);
}
static void take(In& i, nemi::fledge::MapRows& x) {
    get(i, x.cost);
    get(i, x.round);
    get(i, x.before);
    get(i, x.now);
}
static void take(In& i, nemi::fledge::MapSearch& x) {
    get(i, x.rows_);
    get(i, x.state_);
    get(i, x.looked_);
}
static void take(In& i, nemi::lib::mechanics::VehicleSuspensionConfig& x) {
    get(i, x.stiffness);
    get(i, x.damping);
    get(i, x.travel);
    get(i, x.bumpStop);
    get(i, x.antiRoll);
}
static void take(In& i, nemi::lib::mechanics::VehicleSeatDef& x) {
    get(i, x.id);
    get(i, x.role);
    get(i, x.entry);
    get(i, x.enterRadius);
    get(i, x.exits);
}
static void take(In& i, nemi::lib::mechanics::RouteGate& x) {
    get(i, x.id);
    get(i, x.center);
    get(i, x.normal);
    get(i, x.radius);
}
static void take(In& i, nemi::nav::Rect& x) {
    get(i, x.x0);
    get(i, x.z0);
    get(i, x.x1);
    get(i, x.z1);
    get(i, x.y);
    get(i, x.area);
}
static void take(In& i, nemi::lib::mechanics::VehicleCurvePoint& x) {
    get(i, x.x);
    get(i, x.y);
}
static void take(In& i, nemi::lib::mechanics::VehicleWheelDef& x) {
    get(i, x.offset);
    get(i, x.radius);
    get(i, x.driven);
    get(i, x.steered);
    get(i, x.braked);
    get(i, x.handbrake);
}
static void take(In& i, nemi::nav::Portal& x) {
    get(i, x.tile);
    get(i, x.rect);
    get(i, x.side);
    get(i, x.solid);
    get(i, x.pushLo);
    get(i, x.pushHi);
    get(i, x.fixed);
    get(i, x.lo);
    get(i, x.hi);
    get(i, x.y);
}
static void takeState(In& i, nemi::Simulation& sim) {
    nemi::World& w = sim.world();
    if (i.changed()) takeLiving(i, w);
    nemi::World none_cast; auto* casts_ = w.resource<nemi::game::EncounterCasts>();
    nemi::World& cw = casts_ ? casts_->world : none_cast;
    if (i.changed()) takeLiving(i, cw);
    if (i.changed()) takeHead(i, sim);
    if (i.changed()) takePool<nemi::game::AbilityState>(i, w);
    if (i.changed()) takePool<nemi::game::Advancer>(i, w);
    if (i.changed()) takePool<nemi::game::Altitude>(i, w);
    if (i.changed()) takePool<nemi::game::Ammo>(i, w);
    if (i.changed()) takePool<nemi::game::Area>(i, w);
    if (i.changed()) takePool<nemi::game::ArsenalCrate>(i, w);
    if (i.changed()) takePool<nemi::game::AuthoredPose>(i, w);
    if (i.changed()) takePool<nemi::game::AutoTrainState>(i, w);
    if (i.changed()) takePool<nemi::game::Belt>(i, w);
    if (i.changed()) takePool<nemi::game::Boarded>(i, w);
    if (i.changed()) takePool<nemi::game::BridgeLaid>(i, w);
    if (i.changed()) takePool<nemi::game::Buffs>(i, w);
    if (i.changed()) takePool<nemi::game::CampaignFight>(i, w);
    if (i.changed()) takePool<nemi::game::Capture>(i, w);
    if (i.changed()) takePool<nemi::game::Cargo>(i, w);
    if (i.changed()) takePool<nemi::game::Carrier>(i, w);
    if (i.changed()) takePool<nemi::game::CarryCar>(i, w);
    if (i.changed()) takePool<nemi::game::Channel>(i, w);
    if (i.changed()) takePool<nemi::game::CharacterUnit>(i, w);
    if (i.changed()) takePool<nemi::game::ClaimState>(i, w);
    if (i.changed()) takePool<nemi::game::Combat>(i, w);
    if (i.changed()) takePool<nemi::game::ComputerPlayerState>(i, w);
    if (i.changed()) takePool<nemi::game::Construction>(i, w);
    if (i.changed()) takePool<nemi::game::Crafter>(i, w);
    if (i.changed()) takePool<nemi::game::CrossingWait>(i, w);
    if (i.changed()) takePool<nemi::game::CustodyCar>(i, w);
    if (i.changed()) takePool<nemi::game::CustodyPlayer>(i, w);
    if (i.changed()) takePool<nemi::game::DamageTaken>(i, w);
    if (i.changed()) takePool<nemi::game::DefeatGuard>(i, w);
    if (i.changed()) takePool<nemi::game::DirectControlPilot>(i, w);
    if (i.changed()) takePool<nemi::game::Eater>(i, w);
    if (i.changed()) takePool<nemi::game::EncAdd>(i, w);
    if (i.changed()) takePool<nemi::game::EncBossState>(i, w);
    if (i.changed()) takePool<nemi::game::EncCast>(i, cw);
    if (i.changed()) takePool<nemi::game::EncMobState>(i, w);
    if (i.changed()) takePool<nemi::game::EnvBlizzard>(i, w);
    if (i.changed()) takePool<nemi::game::Extractor>(i, w);
    if (i.changed()) takePool<nemi::game::FieldAttackRun>(i, w);
    if (i.changed()) takePool<nemi::game::FieldSelfDestruct>(i, w);
    if (i.changed()) takePool<nemi::game::FieldStockpile>(i, w);
    if (i.changed()) takePool<nemi::game::Footprint>(i, w);
    if (i.changed()) takePool<nemi::game::Formation>(i, w);
    if (i.changed()) takePool<nemi::game::Garrison>(i, w);
    if (i.changed()) takePool<nemi::game::GarrisonGrowthMod>(i, w);
    if (i.changed()) takePool<nemi::GridBody>(i, w);
    if (i.changed()) takePool<nemi::game::GroupTag>(i, w);
    if (i.changed()) takePool<nemi::game::GrowState>(i, w);
    if (i.changed()) takePool<nemi::game::Guard>(i, w);
    if (i.changed()) takePool<nemi::heat::HeatVolume>(i, w);
    if (i.changed()) takePool<nemi::game::Hero>(i, w);
    if (i.changed()) takePool<nemi::game::InCustody>(i, w);
    if (i.changed()) takePool<nemi::game::Inventory>(i, w);
    if (i.changed()) takePool<nemi::game::ItemBag>(i, w);
    if (i.changed()) takePool<nemi::lib::mechanics::transmute::TransferAccess<transmute::Rule<transmute::BodyProperties, &transmute::BodyProperties::massKg, units::Unit::Kilogram>>>(i, w);
    if (i.changed()) takePool<nemi::game::LaneWalker>(i, w);
    if (i.changed()) takePool<nemi::game::MapRegion>(i, w);
    if (i.changed()) takePool<nemi::game::MapWave>(i, w);
    if (i.changed()) takePool<nemi::game::MapZone>(i, w);
    if (i.changed()) takePool<nemi::game::Merging>(i, w);
    if (i.changed()) takePool<nemi::game::Mobile>(i, w);
    if (i.changed()) takePool<nemi::game::ModePointStats>(i, w);
    if (i.changed()) takePool<nemi::game::Morale>(i, w);
    if (i.changed()) takePool<nemi::game::Needs>(i, w);
    if (i.changed()) takePool<nemi::game::ObjectDeformation>(i, w);
    if (i.changed()) takePool<nemi::game::Orders>(i, w);
    if (i.changed()) takePool<nemi::Owner>(i, w);
    if (i.changed()) takePool<nemi::game::PlanetSeaVolumeComponent>(i, w);
    if (i.changed()) takePool<nemi::game::PlayerEconomy>(i, w);
    if (i.changed()) takePool<nemi::PlayerInfo>(i, w);
    if (i.changed()) takePool<nemi::game::PortalState>(i, w);
    if (i.changed()) takePool<nemi::game::Possessed>(i, w);
    if (i.changed()) takePool<nemi::game::Production>(i, w);
    if (i.changed()) takePool<nemi::game::ProgUnit>(i, w);
    if (i.changed()) takePool<nemi::game::Projectile>(i, w);
    if (i.changed()) takePool<nemi::game::Pulled>(i, w);
    if (i.changed()) takePool<nemi::game::RaidPlayer>(i, w);
    if (i.changed()) takePool<nemi::game::RaidUse>(i, w);
    if (i.changed()) takePool<nemi::game::RallyPath>(i, w);
    if (i.changed()) takePool<nemi::lib::mechanics::transmute::TransferAccess<transmute::Rule<transmute::BodyProperties, &transmute::BodyProperties::restitution, units::Unit::Ratio, true>>>(i, w);
    if (i.changed()) takePool<nemi::game::ResourceStock>(i, w);
    if (i.changed()) takePool<nemi::game::Retreating>(i, w);
    if (i.changed()) takePool<nemi::game::ScriptCooldowns>(i, w);
    if (i.changed()) takePool<nemi::game::ScriptStats>(i, w);
    if (i.changed()) takePool<nemi::game::SendGate>(i, w);
    if (i.changed()) takePool<nemi::game::ServiceCrew>(i, w);
    if (i.changed()) takePool<nemi::game::ServiceHold>(i, w);
    if (i.changed()) takePool<nemi::game::ServicePassenger>(i, w);
    if (i.changed()) takePool<nemi::game::Shield>(i, w);
    if (i.changed()) takePool<nemi::game::SideAbilities>(i, w);
    if (i.changed()) takePool<nemi::game::SideAllyRequests>(i, w);
    if (i.changed()) takePool<nemi::game::SideAutoBuilt>(i, w);
    if (i.changed()) takePool<nemi::game::SideCareer>(i, w);
    if (i.changed()) takePool<nemi::game::SideDeck>(i, w);
    if (i.changed()) takePool<nemi::game::SideFogMemory>(i, w);
    if (i.changed()) takePool<nemi::game::SideFogSeen>(i, w);
    if (i.changed()) takePool<nemi::game::SideHand>(i, w);
    if (i.changed()) takePool<nemi::game::SideMatch>(i, w);
    if (i.changed()) takePool<nemi::game::SidePossessed>(i, w);
    if (i.changed()) takePool<nemi::game::SideProgression>(i, w);
    if (i.changed()) takePool<nemi::game::SidePrompt>(i, w);
    if (i.changed()) takePool<nemi::game::SideRoomCells>(i, w);
    if (i.changed()) takePool<nemi::game::SideTerritory>(i, w);
    if (i.changed()) takePool<nemi::game::SideVisibleCells>(i, w);
    if (i.changed()) takePool<nemi::game::SideVision>(i, w);
    if (i.changed()) takePool<nemi::game::SpeedModifier>(i, w);
    if (i.changed()) takePool<nemi::game::Squad>(i, w);
    if (i.changed()) takePool<nemi::game::Stance>(i, w);
    if (i.changed()) takePool<nemi::game::StandIn>(i, w);
    if (i.changed()) takePool<nemi::game::Statuses>(i, w);
    if (i.changed()) takePool<nemi::game::Summon>(i, w);
    if (i.changed()) takePool<nemi::game::Suppression>(i, w);
    if (i.changed()) takePool<nemi::game::TeleportBack>(i, w);
    if (i.changed()) takePool<nemi::game::Trader>(i, w);
    if (i.changed()) takePool<nemi::game::TrafficCar>(i, w);
    if (i.changed()) takePool<nemi::game::TrafficPerson>(i, w);
    if (i.changed()) takePool<nemi::game::TrafficUsedCar>(i, w);
    if (i.changed()) takePool<nemi::game::Transfer>(i, w);
    if (i.changed()) takePool<nemi::Transform>(i, w);
    if (i.changed()) takePool<nemi::game::Transit>(i, w);
    if (i.changed()) takePool<nemi::game::Transport>(i, w);
    if (i.changed()) takePool<nemi::game::TrapState>(i, w);
    if (i.changed()) takePool<nemi::game::TurnBudget>(i, w);
    if (i.changed()) takePool<nemi::game::Turret>(i, w);
    if (i.changed()) takePool<nemi::game::Unit>(i, w);
    if (i.changed()) takePool<nemi::game::UpgradeModifier>(i, w);
    if (i.changed()) takePool<nemi::game::VehicleDoor>(i, w);
    if (i.changed()) takePool<nemi::vehicles::VehicleDrive>(i, w);
    if (i.changed()) takePool<nemi::vehicles::VehicleOccupant>(i, w);
    if (i.changed()) takePool<nemi::game::VehicleSignals>(i, w);
    if (i.changed()) takePool<nemi::game::Veteran>(i, w);
    if (i.changed()) takePool<nemi::lib::nereid::WaterSphereComponent>(i, w);
    if (i.changed()) takePool<nemi::lib::nereid::WaterSphereWavesComponent>(i, w);
    if (i.changed()) takePool<nemi::game::Weathering>(i, w);
    if (i.changed()) takePool<nemi::game::Workshop>(i, w);
    if (i.changed()) takeSingle<nemi::game::AIPlayersConfig>(i, w);
    if (i.changed()) takeSingle<nemi::game::ArsenalRules>(i, w);
    if (i.changed()) takeSingle<nemi::game::ArsenalStore>(i, w);
    if (i.changed()) takeSingle<nemi::game::CareerRules>(i, w);
    if (i.changed()) takeSingle<nemi::game::CommerceRules>(i, w);
    if (i.changed()) takeSingle<nemi::game::CommerceStore>(i, w);
    if (i.changed()) takeSingle<nemi::game::DeformationContacts>(i, w);
    if (i.changed()) takeSingle<nemi::game::DirectControlConfig>(i, w);
    if (i.changed()) takeSingle<nemi::game::DirectControlStore>(i, w);
    if (i.changed()) takeSingle<nemi::game::DrivingConfig>(i, w);
    if (i.changed()) takeSingle<nemi::game::DrivingDecks>(i, w);
    if (i.changed()) takeSingle<nemi::game::DungeonRooms>(i, w);
    if (i.changed()) takeSingle<nemi::game::EncPreferred>(i, w);
    if (i.changed()) takeSingle<nemi::game::EncounterCasts>(i, w);
    if (i.changed()) takeSingle<nemi::game::EncounterConfig>(i, w);
    if (i.changed()) takeSingle<nemi::game::EncounterStore>(i, w);
    if (i.changed()) takeSingle<nemi::game::EnvState>(i, w);
    if (i.changed()) takeSingle<nemi::game::EnvironmentConfig>(i, w);
    if (i.changed()) takeSingle<nemi::game::FieldOpsRules>(i, w);
    if (i.changed()) takeSingle<nemi::game::FieldOpsStore>(i, w);
    if (i.changed()) takeSingle<nemi::game::GridFieldStore>(i, w);
    if (i.changed()) takeSingle<nemi::game::GridFieldsConfig>(i, w);
    if (i.changed()) takeSingle<nemi::GridHits>(i, w);
    if (i.changed()) takeSingle<nemi::game::LaneNetwork>(i, w);
    if (i.changed()) takeSingle<nemi::LocalInputHistory>(i, w);
    if (i.changed()) takeSingle<nemi::game::MapZoneIndex>(i, w);
    if (i.changed()) takeSingle<nemi::game::MatchOutcome>(i, w);
    if (i.changed()) takeSingle<nemi::game::ModesConfig>(i, w);
    if (i.changed()) takeSingle<nemi::game::PlanetSurfaceState>(i, w);
    if (i.changed()) takeSingle<nemi::PlayerRoster>(i, w);
    if (i.changed()) takeSingle<nemi::game::ProgressionConfig>(i, w);
    if (i.changed()) takeSingle<nemi::game::ProgressionStore>(i, w);
    if (i.changed()) takeSingle<nemi::game::PromptStore>(i, w);
    if (i.changed()) takeSingle<nemi::vehicles::RaceState>(i, w);
    if (i.changed()) takeSingle<nemi::game::RaidRules>(i, w);
    if (i.changed()) takeSingle<nemi::game::RaidStore>(i, w);
    if (i.changed()) takeSingle<nemi::game::ResurfaceQueue>(i, w);
    if (i.changed()) takeSingle<nemi::game::RoutesConfig>(i, w);
    if (i.changed()) takeSingle<nemi::game::ScriptStore>(i, w);
    if (i.changed()) takeSingle<nemi::game::SensorContacts>(i, w);
    if (i.changed()) takeSingle<nemi::game::SensorRules>(i, w);
    if (i.changed()) takeSingle<nemi::game::ServiceLedger>(i, w);
    if (i.changed()) takeSingle<nemi::game::SettlerRoads>(i, w);
    if (i.changed()) takeSingle<nemi::SharedMatch>(i, w);
    if (i.changed()) takeSingle<nemi::game::GameState>(i, w);
    if (i.changed()) takeSingle<nemi::game::TrafficConfig>(i, w);
    if (i.changed()) takeSingle<nemi::game::TrafficStore>(i, w);
    if (i.changed()) takeSingle<nemi::game::TriggerState>(i, w);
    if (i.changed()) takeSingle<nemi::game::TriggersConfig>(i, w);
    if (i.changed()) takeSingle<nemi::game::VisionScratch>(i, w);
    if (i.changed()) takeSingle<nemi::lib::mechanics::WavePacingState>(i, w);
    if (i.changed()) takeCore_ai_kind(i, sim);
    if (i.changed()) takeCore_avoidance_job_seq(i, sim);
    if (i.changed()) takeCore_gameplay_run(i, sim);
    if (i.changed()) takeCore_generic_separation(i, sim);
    if (i.changed()) takeCore_grid(i, sim);
    if (i.changed()) takeCore_modes(i, sim);
    if (i.changed()) takeCore_native_filtering(i, sim);
    if (i.changed()) takeCore_rules(i, sim);
    if (i.changed()) takeCore_triggers(i, sim);
    if (i.changed()) takeCore_vision_ref(i, sim);
}
};
void game::giveMatch(MatchWords& o, Simulation& sim) { MatchCrossing::state(o, sim); }
void game::takeMatch(MatchReader& i, Simulation& sim) { MatchCrossing::takeState(i, sim); }
} // namespace nemi

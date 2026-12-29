// Production-chain economy: goods stored in building inventories (storehouses
// form the player's stock), production chains (recipes), carriers hauling goods on request,
// construction materials delivered to sites, the player-built road network.
#include "Internal.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

namespace {
constexpr int kDx4[4] = {1, -1, 0, 0};
constexpr int kDy4[4] = {0, 0, 1, -1};

Real sum(const std::vector<Real>& v) { Real s{}; for (auto x : v) s += x; return s; }

// Cells around (and under) a structure footprint.
template <class Fn> void forRing(const Footprint& f, Fn&& fn) {
    for (int y = f.y - 1; y <= f.y + f.h; ++y)
        for (int x = f.x - 1; x <= f.x + f.w; ++x) fn(x, y);
}
} // namespace

bool GameCore::isGood(uint16_t res) const {
    return rules_->buildingStorage && res < rules_->resources.size() && rules_->resources[res].kind == ResourceKind::Stock && !rules_->resources[res].global;
}

std::vector<Amount> GameCore::upfrontCost(const std::vector<Amount>& cost) const {
    if (!rules_->buildingStorage) return cost;
    std::vector<Amount> out;
    for (auto& c : cost) if (!isGood(c.res)) out.push_back(c);
    return out;
}

// ================================================================= storehouses

void GameCore::depositGoods(Simulation& sim, uint8_t player, uint16_t res, Real amount) {
    if (amount <= Real{}) return;
    sim.world().each<Inventory, Unit, Owner>([&](Entity, Inventory& inv, Unit& u, Owner& o) {
        if (amount <= Real{} || o.player != player || (u.flags & kUnitUnderConstruction)) return;
        const UnitType& t = rules_->types[u.type];
        if (t.storeCapacity <= Real{}) return;
        Real put = fxMin(amount, fxMax(Real{}, t.storeCapacity - sum(inv.have)));
        inv.have[res] += put;
        amount -= put;
    });
}

void GameCore::withdrawGoods(Simulation& sim, uint8_t player, uint16_t res, Real amount) {
    if (amount <= Real{}) return;
    sim.world().each<Inventory, Unit, Owner>([&](Entity, Inventory& inv, Unit& u, Owner& o) {
        if (amount <= Real{} || o.player != player || (u.flags & kUnitUnderConstruction) || rules_->types[u.type].storeCapacity <= Real{}) return;
        Real take = fxMin(amount, inv.have[res]);
        inv.have[res] -= take;
        amount -= take;
    });
}

void GameCore::syncStorehouses(Simulation& sim) {
    const Real dt = sim.dt();
    for (size_t p = 1; p < sideEconomySlots(sim.world()); ++p)
        for (size_t r = 0; r < rules_->resources.size(); ++r) {
            if (!isGood(uint16_t(r))) continue;
            Real inc = sideEconomy(sim.world(), p).income[r] * dt;
            if (inc > Real{}) depositGoods(sim, uint8_t(p), uint16_t(r), inc);
            else if (inc < Real{}) withdrawGoods(sim, uint8_t(p), uint16_t(r), -inc);
        }
    for (auto& p : sideEconomies(sim.world()))
        for (size_t r = 0; r < rules_->resources.size(); ++r) if (isGood(uint16_t(r))) p.stock[r] = Real{};
    sim.world().each<Inventory, Unit, Owner>([&](Entity, Inventory& inv, Unit& u, Owner& o) {
        if (o.player == 0 || o.player >= sideEconomySlots(sim.world()) || (u.flags & kUnitUnderConstruction) || rules_->types[u.type].storeCapacity <= Real{}) return;
        for (size_t r = 0; r < rules_->resources.size(); ++r) if (isGood(uint16_t(r))) sideEconomy(sim.world(), o.player).stock[r] += inv.have[r];
    });
}

// ================================================================= roads

void GameCore::recomputeRoads(Simulation& sim) {
    World& w = sim.world();
    GameState& gs = state(sim);
    MapGrid& g = gs.grid;
    settlerRoads(w).roadsDirty = false;
    settlerRoads(w).roadComp.assign(g.flags.size(), -1);
    int comp = 0;
    for (size_t i = 0; i < g.flags.size(); ++i) {
        if (!(g.flags[i] & kCellRoad) || settlerRoads(w).roadComp[i] >= 0) continue;
        std::vector<int> q{int(i)};
        settlerRoads(w).roadComp[i] = comp;
        for (size_t qi = 0; qi < q.size(); ++qi) {
            int x = q[qi] % g.w, y = q[qi] / g.w;
            for (int k = 0; k < 4; ++k) {
                int nx = x + kDx4[k], ny = y + kDy4[k];
                if (!g.inside(nx, ny)) continue;
                size_t n = size_t(g.index(nx, ny));
                if (!(g.flags[n] & kCellRoad) || settlerRoads(w).roadComp[n] >= 0) continue;
                settlerRoads(w).roadComp[n] = comp;
                q.push_back(int(n));
            }
        }
        ++comp;
    }
}

namespace {
std::vector<int32_t> roadCompsOf(World& w, const GameState& gs, Entity e) {
    std::vector<int32_t> out;
    const MapGrid& g = gs.grid;
    auto* f = w.tryGet<Footprint>(e);
    if (!f || settlerRoads(w).roadComp.empty()) return out;
    forRing(*f, [&](int x, int y) {
        if (!g.inside(x, y)) return;
        int32_t c = settlerRoads(w).roadComp[size_t(g.index(x, y))];
        if (c >= 0 && std::find(out.begin(), out.end(), c) == out.end()) out.push_back(c);
    });
    return out;
}
} // namespace

bool GameCore::roadConnected(Simulation& sim, Entity a, Entity b) {
    if (!rules_->roadNetwork.enabled || !rules_->roadNetwork.required) return true;
    World& w = sim.world();
    GameState& gs = state(sim);
    if (settlerRoads(w).roadsDirty) recomputeRoads(sim);
    if (!w.has<Footprint>(a) || !w.has<Footprint>(b)) return true; // units deliver anywhere
    auto ca = roadCompsOf(w, gs, a), cb = roadCompsOf(w, gs, b);
    for (auto c : ca) if (std::find(cb.begin(), cb.end(), c) != cb.end()) return true;
    return false;
}

// ================================================================= commands

// ================================================================= carriers

// ================================================================= per-tick system

void GameCore::hashSettlers(Simulation& sim, Hasher& h) {
    World& w = sim.world();
    GameState& gs = state(sim);
    w.each<Inventory>([&](Entity e, Inventory& inv) { h.u64(e.packed()); for (auto x : inv.have) h.fx(x); });
    w.each<Workshop>([&](Entity e, Workshop& ws) { h.u64(e.packed()); h.fx(ws.progress); h.u32(ws.running); });
    w.each<Carrier>([&](Entity e, Carrier& c) { h.u64(e.packed()); h.u64(c.from.packed()); h.u64(c.to.packed()); h.i32(c.res); h.fx(c.amount); h.fx(c.loaded); });
    for (auto f : gs.grid.flags) h.u32(f);
}

} // namespace nemi::game

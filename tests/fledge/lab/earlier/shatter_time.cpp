#include "engine/destruction/Destruction.h"
#include <chrono>
#include <cstdio>
using namespace nemi; namespace ds = nemi::destruction; namespace fr = nemi::fracture;
using C = std::chrono::steady_clock;
static double us(C::time_point a) { return std::chrono::duration<double, std::micro>(C::now() - a).count(); }
static Entity house(World& w, int nx, int ny, int nz, bool split, std::vector<Entity>& g, int strong) {
    const Entity o = ds::createDestructible(w); if (split) w.add<ds::RuntimeFracture>(o);
    for (int y = 0; y < ny; ++y) for (int z = 0; z < nz; ++z) for (int x = 0; x < nx; ++x) {
        ds::ChunkSpec c; c.anchored = y == 0; c.mass = 10; c.box = {{Real::fromInt(x), Real::fromInt(y), Real::fromInt(z)}, {Real::fromInt(x + 1), Real::fromInt(y + 1), Real::fromInt(z + 1)}};
        g.push_back(ds::addChunk(w, o, c)); const std::size_t at = g.size() - 1;
        if (x) ds::addBond(w, g[at - 1], g[at], strong);
        if (z) ds::addBond(w, g[at - std::size_t(nx)], g[at], strong);
        if (y) ds::addBond(w, g[at - std::size_t(nx * nz)], g[at], strong);
    }
    return o;
}
int main() {
    double add = 1e18, one = 1e18, blast = 1e18, load = 1e18, shared = 1e18, fall = 1e18, idle = 1e18, land = 1e18, hit = 1e18;
    for (int k = 0; k < 15; ++k) {
        { World w; ds::ensureRoot(w); std::vector<Entity> g; auto t = C::now(); house(w, 10, 8, 10, false, g, 100000); add = std::min(add, us(t));
          t = C::now(); ds::loadStage(w, 1); load = std::min(load, us(t));
          w.get<ds::Settings>(ds::root(w)).sharedLoad = true; w.get<ds::Settings>(ds::root(w)).bendingLoad = true; w.get<ds::Settings>(ds::root(w)).loadPending = true;
          t = C::now(); ds::loadStage(w, 1); shared = std::min(shared, us(t));
          t = C::now(); for (int i = 0; i < 100; ++i) { ds::applyStage(w, 2); ds::loadStage(w, 2); ds::publishStage(w, 2); ds::debrisStage(w, 2); } idle = std::min(idle, us(t) / 100);
          t = C::now(); for (int i = 0; i < 200; ++i) ds::applyDamage(w, {std::uint64_t(i + 1), g[std::size_t(i)], 1}); hit = std::min(hit, us(t) / 200);
          t = C::now(); ds::applyStage(w, 3); one = std::min(one, us(t)); }
        { World w; ds::ensureRoot(w); std::vector<Entity> g; house(w, 10, 8, 10, true, g, 100000); ds::applyAreaDamage(w, {1, {Real::fromInt(5), Real::fromInt(2), Real::fromInt(5)}, Real::fromInt(3), 400});
          auto t = C::now(); ds::applyStage(w, 1); blast = std::min(blast, us(t)); }
        { World w; const Entity r = ds::ensureRoot(w); w.get<ds::DebrisSettings>(r).brittle = true; std::vector<Entity> g; house(w, 10, 8, 10, false, g, 100000);
          for (int i = 0; i < 100; ++i) ds::applyDamage(w, {std::uint64_t(i + 1), g[std::size_t(i)], 1000});
          ds::applyStage(w, 1); ds::loadStage(w, 1); fr::advance(w, 1); ds::publishStage(w, 1); auto t = C::now(); ds::debrisStage(w, 1); land = std::min(land, us(t));
          t = C::now(); for (int i = 2; i < 12; ++i) ds::debrisStage(w, std::uint32_t(i)); fall = std::min(fall, us(t) / 10); }
    }
    std::printf("make800 %.0f hitcall %.3f hits200 %.1f blast %.0f load %.0f shared %.0f idle4 %.2f spawn512 %.0f roll512 %.0f\n", add, hit, one, blast, load, shared, idle, land, fall);
}

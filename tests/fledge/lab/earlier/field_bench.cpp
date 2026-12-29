#include "nemilib/BehaviorSmartObjects.h"
#include "nemilib/mechanics/vehicle-fx/TyreTrails.h"
#include "nemilib/mechanics/vehicle-fx/VehicleLights.h"
#include "nemilib/world/GranularPlanetSoilGeometry.h"
#include "nemilib/world/PlanetTerrainResidency.h"
#include "nemilib/world/WorldProcessEntityBudget.h"
#include <chrono>
#include <cstdio>
using namespace nemi; using namespace nemi::lib; using namespace nemi::lib::mechanics; using namespace nemi::lib::worldprocess;
template <class F> static void time(const char* n, int k, F f) { double best = 1e30; for (int r = 0; r < 7; ++r) { auto a = std::chrono::steady_clock::now(); for (int i = 0; i < k; ++i) f(i); best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - a).count() / k); } printf("%s %.0f  ", n, best); }
int main() {
    volatile int64_t sink = 0;
    auto g = std::make_shared<game::Surface>(); game::BodyDef b; b.id = "p"; b.faceSize = 128; b.radius = Real::fromInt(120); g->bodies.push_back(b); g->build();
    PlanetTerrainCollisionConfig c; c.streamed = true; c.regions = {{g->cellCenter(g->gridCell(0, 0, 60, 60)), 8}};
    time("near8", 200, [&](int) { sink = sink + int64_t(planPlanetTerrainTiles(*g, 0, c)->size()); });
    c.regions[0].cellRings = 40; time("near40", 20, [&](int) { sink = sink + int64_t(planPlanetTerrainTiles(*g, 0, c)->size()); });
    const auto print = planetTerrainFootprint(*g, 0, g->gridCell(0, 0, 5, 5));
    time("footprint", 5000, [&](int) { sink = sink + planetTerrainFootprint(*g, 0, g->gridCell(0, 0, 5, 5))->faceSize; });
    granular::PlanetSoilTarget t; t.bodyId = "p"; t.body = 0; t.surfaceCell = print->surfaceCell; t.footprint = *print; t.volumeBudgetCm3 = 1ull << 60;
    time("dig", 500, [&](int) { sink = sink + granular::previewPlanetSoilGeometry(*g, t, 2, -100, 100)->heightDelta16; });
    EntityWorkPlan plan; for (int i = 0; i < 256; ++i) { EntityWorkDecision d; d.entity = {uint32_t(i), 0}; d.lod.due = i % 4 == 0; plan.entities.push_back(d); }
    EntityBudgetState st; uint32_t tick = 0; time("turns256", 2000, [&](int) { plan.diagnostics.tick = ++tick; st = prepareEntityBudget(plan, st, {32, {}}, 1000)->next; });
    VehicleLights l; time("motion", 100000, [&](int i) { l.motion(1, 2, 2, 0.01, i * 0.01, false); }); l.hazards = true; time("level", 100000, [&](int i) { sink = sink + int64_t(l.level("indicator_left", true, i * 0.01)); });
    TyreTrails tr; time("mark", 100000, [&](int i) { tr.sample(1, {float(i % 50) * 0.1f, 0, 0}, true, i * 0.01); });
    systems::ReservationBook book; systems::Quantities there; std::vector<AiSmartSlot> slots; for (int i = 1; i <= 32; ++i) { there[i] = 1; AiSmartSlot s; s.slot = i; s.object = 1; s.action = 1; s.sample.id = uint64_t(i); s.sample.reachable = true; s.sample.utility = i % 9; slots.push_back(s); }
    time("seats32", 2000, [&](int) { sink = sink + int64_t(queryAvailableSmartObjects(slots, book, there, {}, 100, 4, 1000).ranked.size()); });
    puts("");
}

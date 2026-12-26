// Map section "heat" (engine/world/heat, docs/heat.md): volumes of matter that melt, freeze and run, and what warms them. Solid
// matter in the way and deep liquid close the cells of the map; a wall of ice that melts opens the road, a pond that freezes carries.
// GPU-TWIN: exempt — a look at the columns of a volume when its shape changed.
#include "engine/game/GameCore.h"
#include "engine/game/HeatMap.h"
#include "engine/physis/PhysisEnvironment.h"
#include "engine/world/heat/HeatEcs.h"
#include <algorithm>
#include <cmath>

namespace aiverse::game {
namespace {
constexpr float kStep = .45f, kDeep = .45f, kHead = 1.8f;      // metres: a step that is no wall, water one can wade, room for a body

bool weather(const World& world, Vec3 at, float& kelvin) {
    physis::EnvironmentalResponse air;
    if (!physis::environmentAt(world, int32_t(at.x.floorInt()), int32_t(at.z.floorInt()), air)) return false;
    kelvin = float(air.temperature.toDouble()) + 273.15f;
    return true;
}
struct Area { int x, y, w, h; };
Area areaOf(const heat::HeatVolume& v) {
    const auto& c = v.field.config();
    const float x = float(v.origin.x.toDouble()), z = float(v.origin.z.toDouble());
    const int x0 = int(std::floor(x)), z0 = int(std::floor(z));
    return {x0, z0, int(std::ceil(x + float(c.size[0]) * c.cell)) - x0, int(std::ceil(z + float(c.size[2]) * c.cell)) - z0};
}
// Can a walker on the ground (y 0 of the map cell) pass this column of the volume?
bool passes(const heat::HeatVolume& v, int x, int z, float ground) {
    const auto& f = v.field;
    const float cell = f.config().cell, base = float(v.origin.y.toDouble()) - ground;
    float deep = 0;
    for (int y = 0; y < f.config().size[1]; ++y) {
        const float top = base + float(y + 1) * cell;
        if (!f.at(x, y, z)) continue;
        if (f.solid(x, y, z)) {
            deep = 0;                                          // a floor of ice over the water carries
            if (top > kStep && base + float(y) * cell < kHead) return false;
        } else if (base + float(y) * cell < kHead) deep += cell;
    }
    return deep < kDeep;
}
void updateWalls(Simulation& sim, GameCore& core) {
    MapGrid& g = core.state(sim).grid;
    if (g.surf) return;                                        // planets: no walls of heat yet
    sim.world().each<heat::HeatVolume>([&](Entity, heat::HeatVolume& v) {
        if (!v.walls || v.seen == v.field.version()) return;
        v.seen = v.field.version();
        const Area a = areaOf(v);
        const auto& c = v.field.config();
        const float ox = float(v.origin.x.toDouble()), oz = float(v.origin.z.toDouble());
        if (v.stopped.size() != size_t(a.w * a.h)) v.stopped.assign(size_t(a.w * a.h), 0);
        for (int cy = 0; cy < a.h; ++cy) for (int cx = 0; cx < a.w; ++cx) {
            if (!g.inside(a.x + cx, a.y + cy)) continue;
            const float ground = float(g.levelAt(a.x + cx, a.y + cy)) * float(core.rules().levelHeight.toDouble());
            int bad = 0, all = 0;
            const auto first = [&](int k, float o) { return std::max(0, int(std::ceil((float(k) - o) / c.cell - .5f))); };
            const auto last = [&](int k, float o, int n) { return std::min(n, int(std::ceil((float(k + 1) - o) / c.cell - .5f))); };
            for (int z = first(a.y + cy, oz); z < last(a.y + cy, oz, c.size[2]); ++z)
                for (int x = first(a.x + cx, ox); x < last(a.x + cx, ox, c.size[0]); ++x) { ++all; bad += !passes(v, x, z, ground); }
            const uint8_t stop = bad * 3 > all;                // a third of the cell in the way
            auto& was = v.stopped[size_t(cy * a.w + cx)];
            if (stop != was) { g.block(a.x + cx, a.y + cy, 1, 1, int(stop) - int(was)); was = stop; }
        }
    });
}
} // namespace

void setupHeat(Simulation& sim, GameCore& core, const Json& map) {
    if (map["heat"].isNull()) return;                          // nothing registered: other maps keep saves and checksums
    auto scene = heat::parseHeat(map["heat"], sim.tickRate());
    const bool walls = std::any_of(scene.volumes.begin(), scene.volumes.end(), [](const auto& v) { return v.walls; });
    heat::installHeat(sim, weather);
    heat::spawnHeat(sim, std::move(scene));
    if (!walls) return;
    sim.addSystem(SystemAccess::named("heat.walls").write<heat::HeatVolume>().writeResource<GameState>().stage("heat.walls"), [&core](Simulation& s) { updateWalls(s, core); });
    updateWalls(sim, core);
}

} // namespace aiverse::game

// Terrain analysis for the computer player (see ComputerPlayerTerrain.h): the C++ side of engine/fledge/rival_ground.fdg.
#include "ComputerPlayerTerrain.h"
#include "engine/fledge/Call.h"
#include <algorithm>

namespace nemi::game {
using namespace fledge::detail;

namespace {
template <class T> Items all(const std::vector<T>& list) { return items(std::span(list)); }
Items around(const MapGrid& g) { return g.surf ? all(g.surf->tab->nb) : Items{}; }
Items cliffs(const MapGrid& g) { return g.hf || g.surf ? Items{} : all(g.level); }   // where levels say who can climb
} // namespace

void AITerrain::build(Simulation& sim, GameCore& m, const std::vector<uint8_t>* savedPass) {
    const MapGrid& g = m.state(sim).grid;
    const Rules& R = m.rules();
    cells = int(g.flags.size());
    w = g.w;
    sphere = g.surf != nullptr;
    elev.assign(size_t(cells), 0);
    pass.assign(size_t(cells), 0);
    clear.assign(size_t(cells), 15);
    over.assign(size_t(cells), 0);
    crest.assign(size_t(cells), 0);
    if (!cells) return;
    // walkable = terrain minus neutral blockers (trees, mines, rocks); player structures don't count (they die).
    // A loaded save state hands back the mask computed at match start, so the analysis comes out the same
    // after loading as in the original run.
    const bool fromSave = savedPass && savedPass->size() == size_t(cells);
    std::vector<int32_t> built;
    if (!fromSave)
        sim.world().each<Footprint, Owner>([&](Entity, Footprint& f, Owner& o) {
            if (o.player != 0 && o.player != kHostileNeutral) built.insert(built.end(), {f.x, f.y, f.w, f.h});
        });
    std::vector<Real> hills;
    if (sphere || g.hf) {
        hills.reserve(size_t(cells));
        for (int c = 0; c < cells; ++c) hills.push_back(sphere ? g.surf->cellHeight(c) : g.cellHeight(c % g.w, c / g.w));
    }
    const Real step = R.levelHeight > Real{} ? R.levelHeight : Real::fromInt(1);
    const int h = cells / w;
    const ThreadMemory memory;
    relief = pick<Real>(nemi_fdg_rival_survey, nemi_fdg_rival_survey_float)(
        w, h, all(g.flags), g.hf ? all(g.slope) : Items{}, all(g.blocked), g.slopeLimitFor(kLayerGround), all(built), fromSave ? all(*savedPass) : Items{},
        all(pass), all(g.level), all(hills), value(step), all(elev));
    nemi_fdg_rival_width(w, h, around(g), all(pass), all(clear));
    if (relief) nemi_fdg_rival_overlook(w, h, around(g), all(elev), all(over), all(crest));
}

int AITerrain::nearestWalkable(const MapGrid& g, int c, int radius) const {
    if (c < 0 || c >= cells) return -1;
    if (pass[size_t(c)]) return c;
    for (int r = 1; r <= radius; ++r)
        for (int dy = -r; dy <= r; ++dy)
            for (int dx = -r; dx <= r; ++dx) {
                if (std::max(std::abs(dx), std::abs(dy)) != r) continue;
                const int n = g.offsetCell(c, dx, dy);
                if (n >= 0 && pass[size_t(n)]) return n;
            }
    return -1;
}

bool AITerrain::route(const MapGrid& g, int from, int to, int climbW, int exposureW, const std::vector<uint16_t>* avoid,
                      std::vector<int>& out, int maxVisit) const {
    out.clear();
    from = nearestWalkable(g, from);
    to = nearestWalkable(g, to);
    if (from < 0 || to < 0) return false;
    const ThreadMemory memory;
    out = copiedAs<int>(nemi_fdg_rival_way(w, cells / w, around(g), all(pass), cliffs(g), all(g.flags), all(elev), all(over), avoid ? all(*avoid) : Items{},
                                           climbW, exposureW, from, to, maxVisit));
    return !out.empty();
}

void AITerrain::distances(const MapGrid& g, const std::vector<int>& from, int32_t limit, std::vector<int32_t>& out) const {
    out.assign(size_t(cells), kFar);
    std::vector<int32_t> starts;
    for (int c : from) starts.push_back(nearestWalkable(g, c));
    const ThreadMemory memory;
    nemi_fdg_rival_distances(w, cells / w, around(g), all(pass), cliffs(g), all(g.flags), all(starts), limit, all(out));
}

} // namespace nemi::game

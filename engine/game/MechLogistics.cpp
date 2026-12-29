// agent-mech stage 4, L: logistics. Conveyor pieces carry one packet per cell in their
// direction; producers put packets on adjacent belts, crafters turn belt inputs into outputs, structures with
// "beltInput" take packets into the owner's stock. Belts are ordinary 1x1 structures (built, attacked, sold);
// their direction comes from build_line, the map entity "dir" or kCmdRotate.
#include "Internal.h"
#include "GateLock.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

namespace {
const int kBdx[5] = {0, 1, 0, -1, 0};
const int kBdy[5] = {0, 0, 1, 0, -1};
uint8_t dirFromName(const std::string& s) {
    if (s == "e" || s == "east" || s == ">") return 1;
    if (s == "s" || s == "south" || s == "v") return 2;
    if (s == "w" || s == "west" || s == "<") return 3;
    if (s == "n" || s == "north" || s == "^") return 4;
    return 0;
}
} // namespace

void GameCore::mechLogisticsSetup(Simulation& sim, const Json& map) {
    World& w = sim.world();
    GameState& gs = state(sim);
    const size_t n = size_t(gs.grid.w) * size_t(gs.grid.h);
    gs.mech.beltRes.assign(n, -1);
    gs.mech.beltAmt.assign(n, Real{});
    gs.mech.beltProg.assign(n, Real{});
    // map entities may give a conveyor its direction: {"type": "belt", "pos": [x, y], "dir": "e"}
    for (auto& ej : map["entities"].items()) {
        if (!ej.has("dir")) continue;
        const uint8_t d = dirFromName(ej.getStr("dir"));
        if (!d) throw std::runtime_error("map entity dir: expected e, s, w or n, got '" + ej.getStr("dir") + "'");
        const int x = int(ej["pos"][size_t(0)].fx().floorInt()), y = int(ej["pos"][size_t(1)].fx().floorInt());
        if (!gs.grid.inside(x, y)) continue;
        bool found = false;
        auto& plan = gs.mech.beltPlan;
        for (auto& p : plan) if (p.first == gs.grid.index(x, y)) { p.second = d; found = true; }
        if (!found) plan.push_back({gs.grid.index(x, y), d});
    }
    (void)w;
}

void GameCore::hashLogistics(Simulation& sim, Hasher& h) {
    const MechState& M = state(sim).mech;
    h.u32(0x10C1);
    for (size_t c = 0; c < M.beltRes.size(); ++c)
        if (M.beltRes[c] >= 0) { h.u32(uint32_t(c)); h.i32(M.beltRes[c]); h.fx(M.beltAmt[c]); h.fx(M.beltProg[c]); }
}

} // namespace nemi::game

// agent-mech stage 2, economy: market (prices move with every trade), trade carts between markets, tribute,
// diplomacy (alliances change in game), items (inventory, shops, use, drop, pick up, creep drops) and the
// card deck (only the first `hand` player abilities of a player's deck can be cast; a played card goes last).
#include "Internal.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

void GameCore::mechSetup(Simulation& sim, const Json& map) {
    GameState& gs = state(sim);
    MechState& m = gs.mech;
    const MechRules& M = rules_->mech;
    if (M.market) m.prices = M.basePrice;
    if (M.conveyors) mechLogisticsSetup(sim, map);
    const size_t np = sim.players().size();
    if (M.diplomacy) assignSides<SideAllyRequests>(sim.world(), SideAllyRequests{std::vector<uint8_t>(np + 1, 0)});
    if (M.deck) {
        assignSides<SideDeck>(sim.world(), SideDeck{});
        for (size_t p = 1; p <= np; ++p) {
            const Json& dj = map["players"][p - 1]["deck"];
            if (dj.isArray()) {
                for (auto& id : dj.items()) {
                    int a = rules_->findPlayerAbility(id.str());
                    if (a < 0) throw std::runtime_error("map player " + std::to_string(p) + " deck: unknown player ability '" + id.str() + "'");
                    sideOf<SideDeck>(sim.world(), p).abilities.push_back(a);
                }
            } else for (size_t a = 0; a < rules_->playerAbilities.size(); ++a) sideOf<SideDeck>(sim.world(), p).abilities.push_back(int(a));
        }
    }
    if (!M.cycles.empty()) m.cyclePhase.assign(M.cycles.size(), -1);
    if (!M.coverLevels.empty()) {   // map "cover": {"rows": ["0012..", ...]} digits = cover level per cell
        const MapGrid& g = gs.grid;
        m.cover.assign(size_t(g.w) * size_t(g.h), 0);
        const Json& rows = map["cover"]["rows"];
        for (size_t y = 0; y < rows.size() && int(y) < g.h; ++y) {
            const std::string row = rows[y].str();
            for (size_t x = 0; x < row.size() && int(x) < g.w; ++x)
                if (row[x] >= '1' && row[x] <= '9') m.cover[y * size_t(g.w) + x] = uint8_t(row[x] - '0');
        }
    }
    if (M.rounds) { m.roundPhase = 0; m.phaseEnd = uint32_t((M.prepareTime * int64_t(sim.tickRate())).floorInt()); }
}

Real GameCore::marketPrice(Simulation& sim, int res) const {
    const MechState& m = sim.world().resource<GameState>()->mech;
    return res >= 0 && size_t(res) < m.prices.size() ? m.prices[size_t(res)] : Real{};
}

// ================================================================= deck

bool abilityInHand(const World& w, uint8_t player, int ability) {
    const Rules& rules = *gameRules(w);
    if (player >= sideCount<SideDeck>(w) || sideOf<SideDeck>(w, player).abilities.empty()) return true;
    const auto& d = sideOf<SideDeck>(w, player).abilities;
    for (size_t i = 0; i < d.size() && int(i) < rules.mech.hand; ++i) if (d[i] == ability) return true;
    return false;
}

// ================================================================= items

namespace {
} // namespace

// ================================================================= trade carts

// ================================================================= commands

} // namespace nemi::game

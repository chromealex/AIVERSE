// Terrain analysis for the computer player (agent-ai-terrain): built once per match from the map grid, cheap
// (a few linear passes), integer only. Works on flat maps (cliff levels or heightfield) and on planets (the
// stacked cube-sphere grid, neighbours across face seams). The AI uses it to pick rally points on high ground,
// attack routes that avoid climbing into the enemy and cells overlooked by higher ground, siege spots, watch
// posts for scouts and chokepoints for towers.
#pragma once
#include <cstdint>
#include <vector>
#include "GameCore.h"

namespace nemi::game {

struct AITerrain {
    static constexpr int kUnit = 256;     // elevation of one cliff level (height advantage 1)
    int cells = 0, w = 0;
    bool sphere = false;
    bool relief = false;                  // some cells are higher than others
    std::vector<int32_t> elev;            // height advantage units * kUnit: cliff level, or height / levelHeight
    std::vector<uint8_t> pass;            // walkable for the default ground layer (terrain + neutral blockers at match start)
    std::vector<uint8_t> clear;           // steps to the nearest non-walkable cell (capped at 15): corridor half-width
    std::vector<int32_t> over;            // how much the highest ground within kOverR cells rises above this cell
    std::vector<int32_t> crest;           // elev minus the lowest ground within kOverR cells (prominence)
    static constexpr int kOverR = 4;

    void build(Simulation& sim, GameCore& m, const std::vector<uint8_t>* savedPass = nullptr);   // savedPass: from a save state
    bool valid() const { return cells > 0; }
    int nearestWalkable(const MapGrid& g, int c, int radius = 8) const;
    // Weighted shortest route between two cells (Dijkstra, ties by cell index) with steps to 8 neighbours for 10 or 14, no corner cutting. Extra cost per step:
    // climb (elevation gained) * climbW / kUnit, over[n] * exposureW / kUnit, avoid[n] when given.
    bool route(const MapGrid& g, int from, int to, int climbW, int exposureW, const std::vector<uint16_t>* avoid,
               std::vector<int>& out, int maxVisit = 1 << 22) const;
    // Plain step distances (10 per orthogonal step) from a set of cells, capped at `limit` (kFar beyond).
    static constexpr int32_t kFar = 1 << 30;
    void distances(const MapGrid& g, const std::vector<int>& from, int32_t limit, std::vector<int32_t>& out) const;
};

} // namespace nemi::game

// The "cannot get stuck" check (engine/playtest/SoftlockCheck.h, docs/softlock-check.md) on a GameCore map: walkable cells
// come from the match's own MapGrid (terrain, cliffs, slopes, structures, planets), rules from the map's and the project's
// triggers, plus an optional map block "softlock" for games whose doors and keys live in scripts or native code.
// Read-only: works on a freshly set up simulation and never steps it.
#pragma once
#include <functional>
#include <string>
#include <vector>
#include "engine/data/Json.h"
#include "engine/playtest/SoftlockCheck.h"
#include "engine/sim/Simulation.h"

namespace aiverse::game {
class GameCore;

struct SoftlockMapOptions {
    int player = 0;                  // slot; 0: the first slot that owns a movable object (else the first slot)
    std::string unit;                // type id that explores; empty: the slot's hero, else its first movable object
    bool destroyWalls = true;        // an armed player can break destructible enemy structures: they do not block
    // Puzzles of the "softlock" block ({"type": "sokoban", ...}): 1 solvable, 0 proven unsolvable, -1 not decided.
    std::function<int(const Json& puzzle, std::string& why)> puzzle;
};

struct SoftlockModel {
    playtest::SoftlockMap map;
    int player = 0;
    std::string unit;                // empty: no movable object, cells are checked for ground movement
    int width = 0, height = 0;       // grid cells (0: planet, no frames)
    std::function<Vec3(int cell)> position;
    int unreachable = 0;             // walkable cells no route leads to even with every gate open
    std::vector<std::string> notModelled;   // rules that could matter but the check cannot see through
    std::vector<std::string> assumptions;
};

// Throws std::runtime_error with the path of a wrong "softlock" key.
SoftlockModel softlockModel(Simulation& sim, GameCore& core, const Json& map, const SoftlockMapOptions& options = {});

// Verdict for people and agents: {"ok", "status", "summary", "findings": [{"steps", "area", "missing", ...}], "solution", ...}.
Json softlockReport(const SoftlockModel& model, const playtest::SoftlockResult& result);

// Top-down picture: walls grey, closed gates orange, where the player is trapped red, the way there white. Empty on planets.
std::vector<uint8_t> softlockFrame(const SoftlockModel& model, const playtest::SoftlockResult& result, size_t finding, int size = 512);

// Set up, model, check and report in one call (editor operation, headless, playtest).
struct SoftlockRun { Json report; std::vector<std::vector<uint8_t>> frames; };   // one frame per finding
SoftlockRun runSoftlockCheck(Simulation& sim, const Json& map, const SoftlockMapOptions& options = {},
                             const playtest::SoftlockOptions& search = {}, bool frames = true);

} // namespace aiverse::game

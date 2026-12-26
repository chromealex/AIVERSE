// "Cannot get stuck" check for a map (docs/softlock-check.md): proves that from every situation a player can reach there
// is still a way to a goal (or, on maps without a goal, back to the start), or shows the shortest way into a dead end.
//
// The model is neutral: walkable cells with their steps, gates (cells that are solid until something opens them),
// one-way links, and actions with integer conditions and effects (keys, abilities, levers, puzzles, exits). A host fills
// it from its own navigation and rules (engine/game/SoftlockMap.h does it from a GameCore map and its triggers).
//
// The search visits (place, open gates, used actions, variables), not just places. It is exhaustive within the budget:
// Safe is a proof for the model, Stuck comes with a witness, BudgetExceeded claims nothing.
// An authoring tool that runs on demand, outside the simulation: it never reads or writes a running match.
#pragma once
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace aiverse::playtest {

enum class SoftlockCmp : uint8_t { Ge, Gt, Le, Lt, Eq, Ne };
struct SoftlockNeed { int var = 0; SoftlockCmp cmp = SoftlockCmp::Ge; int64_t value = 1; };
struct SoftlockEffect { int var = 0; bool add = true; int64_t value = 1; };   // add: change by value, else set to it

struct SoftlockVar {
    std::string name;
    int64_t initial = 0;
    bool floorZero = false;          // a stock: never below zero (a "take" stops at 0)
};
struct SoftlockGate {
    std::string name;
    std::vector<int> cells;          // solid while the gate is closed
    bool open = false;               // at the start
};
struct SoftlockAction {
    enum class When : uint8_t {
        Choice,                      // the player may do it while able to stand on one of the cells (no cells: anywhere)
        Enter,                       // happens by itself on stepping into the cells
        Rise,                        // happens by itself when `rise` becomes true
        Start,                       // happens by itself at the start
    };
    std::string name;
    When when = When::Choice;
    std::vector<int> cells;
    std::vector<SoftlockNeed> needs;
    SoftlockNeed rise;
    std::vector<SoftlockEffect> effects;
    std::vector<int> opens, closes;  // gate indices
    bool once = false;
    bool goal = false;               // the player has finished
    bool lose = false;               // the attempt is over (defeat): neither stuck nor finished
    bool possible = true;            // false: can never succeed (a puzzle proven unsolvable)
};
struct SoftlockLink {                // one-way: a drop, a chute, a portal. A two-way portal is two links
    std::string name;
    std::vector<int> from;
    int to = -1;
    std::vector<SoftlockNeed> needs;
};

struct SoftlockStep { int cell = -1; int cornerA = -1, cornerB = -1; };   // a diagonal step also needs both corner cells
struct SoftlockMap {
    int cells = 0;
    std::vector<uint8_t> walkable;   // per cell, with every gate open
    // Steps from a walkable cell to neighbouring walkable cells with every gate open. Steps work both ways.
    std::function<void(int cell, std::vector<SoftlockStep>& out)> steps;
    std::vector<int> starts;         // checked one by one: every start must be safe
    std::vector<SoftlockVar> vars;
    std::vector<SoftlockGate> gates;
    std::vector<SoftlockAction> actions;
    std::vector<SoftlockLink> links;
};

struct SoftlockOptions {
    size_t budget = 200000;          // states per start
    size_t maxFindings = 16;
    bool reduce = true;              // take harmless pickups that can always be fetched later first (same verdict, fewer states)
};

enum class SoftlockStatus : uint8_t { Safe, Stuck, NoGoal, BudgetExceeded, Invalid };
const char* softlockStatusName(SoftlockStatus s);

struct SoftlockMove {                // one step of a witness
    // Step: walking off ground that cannot be walked back to (out of a gate that is closing, away from a trigger)
    enum class Kind : uint8_t { Start, Action, Enter, Link, Step } kind = Kind::Start;
    int index = -1;                  // action or link
    int cell = -1;                   // where it is done
    int arrive = -1;                 // links: where the player lands
};
struct SoftlockFinding {
    int start = 0;                   // index into SoftlockMap::starts
    std::vector<SoftlockMove> way;   // from the start to the mistake; the last move is the one that locks the player in
    std::vector<int> area;           // cells the player can still walk
    std::vector<int64_t> vars;       // variables in the dead end
    std::vector<int> closedGates;    // closed gates next to that area
    std::vector<int> missed;         // actions reachable in the area whose conditions fail
};
struct SoftlockResult {
    SoftlockStatus status = SoftlockStatus::Invalid;
    std::string error;               // Invalid: what is wrong with the model
    size_t states = 0;               // explored, all starts
    int regions = 0;                 // walkable regions after splitting at gates and triggers
    bool returnOnly = false;         // no goal in the model: "safe" means the start can always be reached again
    std::vector<SoftlockFinding> findings;   // one per distinct mistake, shortest way first
    std::vector<SoftlockMove> solution;      // shortest way from the first start to a goal
    std::vector<int> neverUsed;      // actions no explored situation could do (meaningless after BudgetExceeded)
    std::vector<int> impossible;     // actions marked possible = false
};

SoftlockResult checkSoftlock(const SoftlockMap& map, const SoftlockOptions& options = {});

} // namespace aiverse::playtest

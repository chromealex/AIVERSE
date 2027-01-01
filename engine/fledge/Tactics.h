#pragma once
// Turn tactics: square and hexagon boards, cover and lines of fire (tactics_board.fdg), storeys on each other (tactics_levels.fdg), fights by
// initiative or with orders of all teams at once (tactics_turns.fdg), a bot (tactics_bot.fdg). Whole numbers only; the same input gives the
// same result everywhere.
#include "engine/core/Random.h"
#include <compare>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace nemi { class Json; }

namespace nemi::lib::mechanics {

// ---------------------------------------------------------------- the board
enum class TacticsShape : uint8_t { Square, Hex }; // squares have 8 ways; hexagons have axial coordinates, x = q and y = r
enum class TacticsCover : uint8_t { None, Half, Full };
inline constexpr int32_t kTacticsMaxSide = 256, kTacticsStep = 2, kTacticsMaxCost = 50, kTacticsUnreachable = -1;
struct TacticsCell {
    uint8_t cost = 1;                       // of entering it; 0 = nobody can
    TacticsCover cover = TacticsCover::None; // for who stands next to it
    bool blocksSight = false;
    bool operator==(const TacticsCell&) const = default;
};
struct TacticsGrid {
    TacticsShape shape = TacticsShape::Square;
    int32_t width = 0, height = 0;
    std::vector<TacticsCell> cells;
    bool operator==(const TacticsGrid&) const = default;
};
struct TacticsCoord { int32_t x = 0, y = 0; bool operator==(const TacticsCoord&) const = default; };
bool valid(const TacticsGrid& g);
inline int32_t tacticsCellCount(const TacticsGrid& g) { return g.width * g.height; }
inline int32_t tacticsIndex(const TacticsGrid& g, TacticsCoord c) { return c.x < 0 || c.y < 0 || c.x >= g.width || c.y >= g.height ? -1 : c.y * g.width + c.x; }
inline TacticsCoord tacticsCoord(const TacticsGrid& g, int32_t index) { return {index % g.width, index / g.width}; }
inline bool tacticsInside(const TacticsGrid& g, int32_t index) { return index >= 0 && index < tacticsCellCount(g); }
int32_t tacticsDistance(const TacticsGrid& g, int32_t a, int32_t b); // in steps
std::vector<int32_t> tacticsNeighbors(const TacticsGrid& g, int32_t index, bool orthogonalOnly = false);
// In half steps: a step to the side costs 2 for each point of the cost of the cell, a diagonal one 3. -1 if it is not allowed.
int32_t tacticsStepCost(const TacticsGrid& g, int32_t from, int32_t to);

// Who holds a cell: nobody, an ally who lets pass, an enemy.
inline constexpr uint8_t kTacticsFree = 0, kTacticsPassOnly = 1, kTacticsBlocked = 2;
struct TacticsReach {
    int32_t start = -1;
    std::vector<int32_t> cost, parent; // -1 where there is no way
    bool canStop(int32_t cell, std::span<const uint8_t> occupancy) const {
        return cell >= 0 && size_t(cell) < cost.size() && cost[size_t(cell)] >= 0 && cell != start && occupancy[size_t(cell)] == kTacticsFree;
    }
};
std::optional<TacticsReach> tacticsReachable(const TacticsGrid& g, int32_t start, int32_t budget, std::span<const uint8_t> occupancy);
std::vector<int32_t> tacticsPath(const TacticsReach& r, int32_t target); // from the first step on
struct TacticsLine {
    std::vector<int32_t> cells;
    bool blocked = false; // by a cell between the two ends
    int32_t blocker = -1;
};
TacticsLine tacticsLine(const TacticsGrid& g, int32_t from, int32_t to);
struct TacticsCoverInfo {
    TacticsCover cover = TacticsCover::None;
    bool flanked = false, exposed = true; // cover, but not on this side; no cover at all
    bool operator==(const TacticsCoverInfo&) const = default;
};
// A cover protects from attackers whose direction is within an angle of its own; 707 is the cosine of 45 degrees in thousandths.
TacticsCoverInfo tacticsCoverAgainst(const TacticsGrid& g, int32_t target, int32_t attacker, int32_t coverCosMilli = 707);
struct TacticsFireRules {
    int32_t halfCoverMilli = 200, fullCoverMilli = 400, flankBonusMilli = 150, rangePenaltyMilli = 40, overwatchPenaltyMilli = 150;
    int32_t minHitMilli = 50, maxHitMilli = 950, coverCosMilli = 707;
    bool operator==(const TacticsFireRules&) const = default;
};
bool valid(const TacticsFireRules& r);
struct TacticsWeapon { int32_t aimMilli = 700, optimalRange = 5, maxRange = 8; };
struct TacticsShot {
    TacticsLine line;
    TacticsCoverInfo cover;
    int32_t distance = 0, hitMilli = 0; // no chance if the line is blocked or too long
    bool inRange = false, clear = false;
};
TacticsShot tacticsPreviewShot(const TacticsGrid& g, const TacticsFireRules& r, int32_t from, int32_t to, TacticsWeapon w, bool overwatch = false);
bool tacticsCanSee(const TacticsGrid& g, int32_t from, int32_t to, int32_t sight);

// ---------------------------------------------------------------- boards on each other
struct LevelCoord { int32_t level = 0, index = 0; auto operator<=>(const LevelCoord&) const = default; };
struct LevelConnector { LevelCoord a{}, b{}; int32_t cost = 4; bool bidirectional = true; }; // stairs, ladders, jumps
struct LevelBoard {
    std::vector<TacticsGrid> levels; // all of one size
    std::vector<std::vector<uint8_t>> floor; // cells with a floor that ends the sight from above
    std::vector<LevelConnector> connectors;
    int32_t heightBonusMilli = 100; // better chance for each level that the target is lower
};
bool valid(const LevelBoard& b);
struct LevelReach { std::map<LevelCoord, int32_t> cost; std::map<LevelCoord, LevelCoord> parent; };
std::optional<LevelReach> levelReachable(const LevelBoard& b, LevelCoord start, int32_t budget, const std::function<bool(int32_t level, int32_t index)>& occupied);
std::vector<LevelCoord> levelPath(const LevelReach& r, LevelCoord target); // with the start
bool levelCanSee(const LevelBoard& b, LevelCoord from, LevelCoord to, int32_t sight);
TacticsShot levelPreviewShot(const LevelBoard& b, const TacticsFireRules& rules, LevelCoord from, LevelCoord to, TacticsWeapon w, bool overwatch = false);

// ---------------------------------------------------------------- fights
inline constexpr size_t kTacticsMaxUnits = 256, kTacticsMaxDefs = 256, kTacticsMaxModifiers = 16;
inline constexpr int32_t kTacticsNoWinner = -1, kTacticsDraw = 0, kTacticsValueLimit = 1000000;
struct TacticsUnitDef {
    int64_t id = 0;
    std::string name;                   // a localization key
    int32_t hp = 6, ap = 2, mobility = 5; // cells of cost 1 for each action point
    int32_t aimMilli = 700, damage = 3, flankDamage = 1, optimalRange = 5, maxRange = 8, sight = 10, initiative = 10;
    bool operator==(const TacticsUnitDef&) const = default;
};
struct TacticsRules { TacticsFireRules fire; int32_t roundLimit = 30; bool attackEndsTurn = true; bool operator==(const TacticsRules&) const = default; };
struct TacticsScenario { TacticsGrid grid; TacticsRules rules; std::map<int64_t, TacticsUnitDef> defs; bool operator==(const TacticsScenario&) const = default; };
std::vector<std::string> tacticsScenarioErrors(const TacticsScenario& s);
bool valid(const TacticsScenario& s);

struct TacticsSpeedModifier { int64_t tag = 0; int32_t delta = 0; uint32_t untilRound = 0; bool operator==(const TacticsSpeedModifier&) const = default; };
struct TacticsUnit {
    int64_t id = 0, def = 0;
    int32_t team = 0, cell = 0, hp = 0, ap = 0;
    bool alive = true, delayed = false;
    std::vector<TacticsSpeedModifier> speed; // by tag
    bool operator==(const TacticsUnit&) const = default;
};
struct TacticsReservation { int64_t unit = 0; bool spent = false; bool operator==(const TacticsReservation&) const = default; }; // a unit on watch
struct TacticsState {
    std::map<int64_t, TacticsUnit> units;
    std::vector<int64_t> order;
    uint32_t cursor = 0, round = 1;
    std::vector<TacticsReservation> reservations; // by unit
    int32_t winner = kTacticsNoWinner;
    uint64_t lastCommand = 0;
    bool operator==(const TacticsState&) const = default;
};
enum class TacticsActionKind : uint8_t { EndTurn, Move, Attack, Overwatch, Delay };
struct TacticsAction { TacticsActionKind kind = TacticsActionKind::EndTurn; int32_t cell = -1; int64_t target = 0; bool operator==(const TacticsAction&) const = default; auto operator<=>(const TacticsAction&) const = default; };
struct TacticsCommand { uint64_t seq = 0; int32_t team = 0; int64_t unit = 0; TacticsAction action; };
enum class TacticsEventKind : uint8_t { RoundStarted, TurnStarted, Delayed, Stepped, Moved, OverwatchSet, ReactionShot, Shot, Hit, Missed, Died, Bumped, Fizzled, GameOver };
struct TacticsEvent {
    TacticsEventKind kind = TacticsEventKind::RoundStarted;
    int64_t unit = 0, target = 0;
    int32_t cell = -1, value = 0;
    bool operator==(const TacticsEvent&) const = default;
};
struct TacticsReport { std::vector<TacticsEvent> events; };

bool valid(const TacticsState& s);
bool tacticsCompatible(const TacticsScenario& sc, const TacticsState& s);
inline int64_t tacticsActiveUnit(const TacticsState& s) { return s.winner == kTacticsNoWinner && s.cursor < s.order.size() ? s.order[s.cursor] : 0; }
inline TacticsWeapon tacticsWeapon(const TacticsUnitDef& d) { return {d.aimMilli, d.optimalRange, d.maxRange}; }
// These two expect a state that is compatible.
std::vector<uint8_t> tacticsOccupancy(const TacticsScenario& sc, const TacticsState& s, int32_t team);
bool tacticsVisibleTo(const TacticsScenario& sc, const TacticsState& s, int32_t team, const TacticsUnit& u);
// Of the unit whose turn it is, ascending; none for others.
std::vector<TacticsAction> tacticsLegalActions(const TacticsScenario& sc, const TacticsState& s, int64_t unit);
int32_t tacticsMoveCost(const TacticsScenario& sc, const TacticsState& s, int64_t unit, int32_t cell); // action points, 0 if there is no way
std::optional<TacticsState> tacticsBegin(const TacticsScenario& sc, const std::vector<TacticsUnit>& units);
// Changes the initiative of a unit from the next round on, until a round.
bool tacticsSetSpeedModifier(TacticsState& s, int64_t unit, TacticsSpeedModifier m);
// The command must be newer than the last and one of the legal actions; draws one random number for each shot.
std::optional<TacticsReport> stepTactics(const TacticsScenario& sc, TacticsState& state, const TacticsCommand& cmd, Random& rng);

// What a team knows: its own units and the enemies that they see.
struct TacticsUnitView { int64_t id = 0, def = 0; int32_t team = 0, cell = 0, hp = 0, ap = 0; bool overwatch = false; bool operator==(const TacticsUnitView&) const = default; };
struct TacticsView {
    int32_t team = 0;
    uint32_t round = 0;
    int64_t active = 0;
    int32_t winner = kTacticsNoWinner;
    std::vector<TacticsUnitView> units;
    std::vector<int64_t> order;
    bool operator==(const TacticsView&) const = default;
};
std::optional<TacticsView> tacticsViewFor(const TacticsScenario& sc, const TacticsState& s, int32_t team);
std::vector<TacticsEvent> tacticsEventsFor(const TacticsView& view, const std::vector<TacticsEvent>& events);

// ---------------------------------------------------------------- rounds where all teams give orders and move at once. Not mixed with stepTactics.
struct TacticsOrder { int64_t unit = 0; int32_t moveTo = -1; int64_t attack = 0; bool overwatch = false; bool operator==(const TacticsOrder&) const = default; };
struct TacticsOrders { uint32_t round = 0; std::map<int32_t, std::vector<TacticsOrder>> teams; bool operator==(const TacticsOrders&) const = default; }; // of a team by unit
bool valid(const TacticsOrders& o);
bool tacticsSubmitOrders(const TacticsScenario& sc, const TacticsState& s, TacticsOrders& orders, int32_t team, std::vector<TacticsOrder> list); // once for each team
bool tacticsOrdersComplete(const TacticsState& s, const TacticsOrders& orders);
std::optional<TacticsReport> tacticsResolveWeGo(const TacticsScenario& sc, TacticsState& state, TacticsOrders& orders, uint64_t seq, Random& rng);

// ---------------------------------------------------------------- JSON files (TacticsFiles.cpp); errors are JsonError with the place
struct TacticsScenarioData { TacticsScenario scenario; std::vector<TacticsUnit> units; };
TacticsRules readTacticsRules(const Json& j, TacticsRules r);
TacticsScenarioData readTacticsScenario(const Json& root, const TacticsRules& defaults = {});

} // namespace nemi::lib::mechanics

namespace nemi::lib::bots {

struct TacticsBotConfig {
    uint32_t searchBudget = 512; // looks at an enemy from a cell
    int32_t damageWeight = 100, killBonus = 300, threatWeight = 60, coverWeight = 40, advanceWeight = 10, overwatchValue = 60;
    bool operator==(const TacticsBotConfig&) const = default;
};
bool valid(const TacticsBotConfig& c);
struct TacticsBotChoice { mechanics::TacticsAction action; int64_t score = 0; uint32_t evaluated = 0; };
// For the unit whose turn it is. `advanceTo` is a cell to go to while no enemy is seen. A move that an unseen enemy blocks is refused by
// stepTactics; the unit should end its turn then.
std::optional<TacticsBotChoice> tacticsBotChoose(const mechanics::TacticsScenario& sc, const mechanics::TacticsView& view, int32_t advanceTo = -1, const TacticsBotConfig& cfg = {});

} // namespace nemi::lib::bots

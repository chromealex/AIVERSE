#pragma once
// Puzzles: match-3, color flood, pipes, the 15-puzzle, sliding blocks, packing, number puzzles (sudoku, nonograms), sokoban and a small
// programmable machine, each with checks, moves, solvers and hints. The rules are in puzzles.fdg and puzzle_*.fdg; here are the types
// that games keep and save. nemilib/mechanics/PuzzleSolvers.h and nemilib/strategy/Puzzles.h bring them to games.
// Cells are row after row, y down. Directions are 0 left, 1 right, 2 up, 3 down. Moves carry a number that has to grow, so an old one
// does nothing. Randomness comes only from the caller, and every search looks at a limited number of nodes.
#include "engine/core/Random.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace nemi {
class Json; // engine/data/Json.h
}

namespace nemi::lib::strategy {

// ---------------------------------------------------------------- sokoban boards
struct PushBoard { int32_t width = 0, height = 0; std::vector<uint8_t> walls; std::vector<int32_t> goals; };
struct PushState { int32_t player = 0; std::vector<int32_t> boxes; bool operator==(const PushState&) const = default; }; // boxes ascending
struct PushHistory { PushState current; std::vector<PushState> past, future; };
enum class SolveStatus { Solved, Unsolvable, BudgetExceeded, Invalid };
struct PushSolution { SolveStatus status = SolveStatus::Invalid; std::vector<int32_t> moves; size_t expanded = 0; };

bool valid(const PushBoard& board, const PushState& state);
bool pushSolved(const PushBoard& board, const PushState& state);
bool pushMove(const PushBoard& board, PushState& state, int32_t direction);
bool pushMove(const PushBoard& board, PushHistory& history, int32_t direction, size_t capacity = 256);
bool pushUndo(const PushBoard& board, PushHistory& history);
bool pushRedo(const PushBoard& board, PushHistory& history);
// Shortest solution, breadth first: up to 256 cells, 16 boxes and 100000 positions.
PushSolution solvePush(const PushBoard& board, const PushState& start, size_t budget = 10000);
// Cells from which no push brings a box to a goal; empty for a wrong board.
std::vector<uint8_t> pushDeadCells(const PushBoard& board);
// True is a proof that the position cannot be solved, false is none.
bool pushDeadlocked(const PushBoard& board, const PushState& state, const std::vector<uint8_t>& dead);
bool pushDeadlocked(const PushBoard& board, const PushState& state);
// Shortest solution (A*): up to 1024 cells, 32 boxes and 2000000 positions.
PushSolution solvePushAStar(const PushBoard& board, const PushState& start, size_t budget = 100000);
std::optional<int32_t> pushHint(const PushBoard& board, const PushState& state, size_t budget = 100000);

// ---------------------------------------------------------------- machine
enum class PuzzleOp : uint8_t { Literal, Copy, Add, Subtract, Multiply, Divide, Load, Store, Jump, JumpZero, Read, Write, Yield, Halt };
struct PuzzleInstruction { PuzzleOp op = PuzzleOp::Halt; uint8_t dst = 0, src = 0; int32_t immediate = 0; };
struct PuzzleProgram { std::vector<PuzzleInstruction> code; uint32_t memoryWords = 64; };
enum class MachineFault : uint8_t { None, Arithmetic, Address, ProgramCounter, StepLimit };
struct MachineState {
    std::array<int32_t, 8> registers{};
    std::vector<int32_t> memory, input, output;
    uint32_t pc = 0, inputCursor = 0;
    uint64_t steps = 0;
    bool halted = false;
    MachineFault fault = MachineFault::None;
    bool operator==(const MachineState&) const = default;
};
enum class MachineStop { BudgetExceeded, WaitingInput, OutputFull, Yielded, Halted, Fault, Invalid };

bool valid(const PuzzleProgram& program);
bool valid(const MachineState& state);
bool compatible(const PuzzleProgram& program, const MachineState& state);
MachineState beginMachine(const PuzzleProgram& program);
// Adds values to those that were not read yet.
bool machineInput(MachineState& state, const std::vector<int32_t>& input);
// Runs up to `budget` instructions. To wait, or a full output, costs none. A fault leaves the state as it was before its instruction.
MachineStop runMachine(const PuzzleProgram& program, MachineState& state, uint32_t budget);

} // namespace nemi::lib::strategy

namespace nemi::lib::mechanics {

inline constexpr int32_t kPuzzleMaxSide = 32;
inline constexpr int32_t kPuzzleMaxCells = 1024;
inline constexpr uint64_t kPuzzleMaxBudget = 2000000;
enum class PuzzleDir : uint8_t { Left, Right, Up, Down };
// Unsolvable is a proof. Unknown: the nodes ran out first.
enum class PuzzleSearch : uint8_t { Solved, Unsolvable, Unknown, Invalid };
struct PuzzleBudget { uint64_t nodes = 20000, used = 0; };

// The neighbour of a cell, or -1 beyond the edge or for a wrong cell or direction.
int32_t puzzleStep(int32_t width, int32_t height, int32_t cell, int32_t direction);
// The cells that hang together with `start` through equal labels, nearest first; empty if start is outside or has the label 0.
std::vector<int32_t> puzzleFloodCells(int32_t width, int32_t height, int32_t start, const std::vector<int32_t>& labels);
template <class Same> std::vector<int32_t> puzzleFloodFill(int32_t width, int32_t height, int32_t start, Same&& same) {
    if (width < 1 || height < 1 || width > kPuzzleMaxSide || height > kPuzzleMaxSide) return {};
    std::vector<int32_t> labels(size_t(width * height));
    for (int32_t c = 0; c < width * height; ++c) labels[size_t(c)] = same(c) ? 1 : 0;
    return puzzleFloodCells(width, height, start, labels);
}
// Regions of equal labels are numbered from 1 by their first cells; a cell with the label 0 is in none.
struct PuzzleRegions { int32_t count = 0; std::vector<int32_t> regions; std::vector<int32_t> sizes; };
PuzzleRegions puzzleRegions(int32_t width, int32_t height, const std::vector<int32_t>& labels);
template <class Label> PuzzleRegions puzzleRegions(int32_t width, int32_t height, const std::vector<Label>& labels) {
    return puzzleRegions(width, height, std::vector<int32_t>(labels.begin(), labels.end()));
}

// ---------------------------------------------------------------- match-3
inline constexpr uint8_t kMatch3Blocked = 255; // the color of a hole
inline constexpr uint8_t kMatch3MaxColors = 8;
inline constexpr uint32_t kMatch3MaxCascades = 64;
enum class Match3Special : uint8_t { None, StripeRow, StripeColumn, Bomb, ColorBomb };
enum class Match3Shape : uint8_t { None, Line4, Line5, Corner };
struct Match3Tile { uint8_t color = 0; Match3Special special = Match3Special::None; bool operator==(const Match3Tile&) const = default; };
// The first rule for the shape of a group wins. `perpendicular` stripes clear across the run that made them.
struct Match3SpecialRule { Match3Shape shape = Match3Shape::Line4; Match3Special special = Match3Special::StripeRow; bool perpendicular = false; };
struct Match3Rules {
    int32_t width = 8, height = 8;
    uint8_t colors = 5;                      // 3..8
    std::vector<uint8_t> holes;              // empty or one flag for each cell
    std::vector<Match3SpecialRule> specials; // at most 8
    bool colorBombSwap = true;               // a color bomb may be swapped with any tile and clears its color
    int64_t tileScore = 10;
    uint32_t shuffleAttempts = 32;
    bool autoShuffle = true;                 // false: a board without a move is lost
};
struct Match3Goals { uint32_t moveLimit = 20; int64_t targetScore = 0; std::vector<std::pair<uint8_t, uint32_t>> collect; }; // by color
struct Match3Level { Match3Rules rules; Match3Goals goals; std::vector<Match3Tile> start; }; // start empty: a random board
enum class Match3Status : uint8_t { Playing, Won, Lost };
struct Match3State {
    std::vector<Match3Tile> tiles;
    std::vector<uint32_t> collected; // of each color; item 0 is not used
    int64_t score = 0;
    uint32_t moves = 0, lastMove = 0, shuffles = 0, maxChain = 0;
    Match3Status status = Match3Status::Playing;
    bool operator==(const Match3State&) const = default;
};
struct Match3Swap { uint32_t move = 0; int32_t from = -1, to = -1; };
struct Match3Report {
    uint32_t chains = 0, cleared = 0;
    int64_t score = 0;
    std::vector<std::pair<int32_t, Match3Special>> created;
    bool shuffled = false;
    Match3Status status = Match3Status::Playing;
};
struct Match3Group { uint8_t color = 0; std::vector<int32_t> cells; Match3Shape shape = Match3Shape::None; bool horizontal = false; int32_t crossing = -1; };
enum class Match3HintMode : uint8_t { First, Best };

inline bool match3Colored(const Match3Tile& t) { return t.color != 0 && t.color != kMatch3Blocked; }
bool valid(const Match3Rules& rules);
bool valid(const Match3Goals& goals, const Match3Rules& rules);
bool valid(const Match3Level& level);
bool valid(const Match3State& state);
bool match3Compatible(const Match3Rules& rules, const Match3State& state);
std::vector<Match3Group> match3Groups(const Match3Rules& rules, const std::vector<Match3Tile>& tiles);
bool match3Legal(const Match3Rules& rules, const std::vector<Match3Tile>& tiles, int32_t from, int32_t to);
std::vector<std::pair<int32_t, int32_t>> match3Moves(const Match3Rules& rules, const std::vector<Match3Tile>& tiles);
bool match3HasMove(const Match3Rules& rules, const std::vector<Match3Tile>& tiles);
bool match3Shuffle(const Match3Rules& rules, std::vector<Match3Tile>& tiles, Random& rng);
std::vector<Match3Tile> match3Generate(const Match3Rules& rules, Random& rng);
bool match3GoalsMet(const Match3Goals& goals, const Match3State& state);
std::optional<Match3State> match3Begin(const Match3Level& level, Random& rng);
std::optional<Match3Report> match3Apply(const Match3Level& level, Match3State& state, const Match3Swap& swap, Random& rng);
std::optional<std::pair<int32_t, int32_t>> match3Hint(const Match3Level& level, const Match3State& state, Match3HintMode mode = Match3HintMode::Best);

// ---------------------------------------------------------------- color flood
struct PuzzleFloodLevel { int32_t width = 0, height = 0; uint8_t colors = 0; std::vector<uint8_t> cells; int32_t origin = 0; uint32_t moveLimit = 0; };
enum class PuzzleFloodStatus : uint8_t { Playing, Won, Lost };
struct PuzzleFloodState { std::vector<uint8_t> cells; uint32_t moves = 0, lastMove = 0; PuzzleFloodStatus status = PuzzleFloodStatus::Playing; bool operator==(const PuzzleFloodState&) const = default; };
struct PuzzleFloodPick { uint32_t move = 0; uint8_t color = 0; };
struct PuzzleFloodSolution { PuzzleSearch status = PuzzleSearch::Invalid; std::vector<uint8_t> colors; uint64_t nodes = 0; };
bool valid(const PuzzleFloodLevel& level);
bool valid(const PuzzleFloodState& state);
bool puzzleFloodCompatible(const PuzzleFloodLevel& level, const PuzzleFloodState& state);
std::vector<int32_t> puzzleFloodRegion(const PuzzleFloodLevel& level, const std::vector<uint8_t>& cells);
PuzzleFloodState puzzleFloodBegin(const PuzzleFloodLevel& level);
std::optional<uint32_t> puzzleFloodApply(const PuzzleFloodLevel& level, PuzzleFloodState& state, const PuzzleFloodPick& pick); // cells that joined
PuzzleFloodSolution puzzleFloodSolve(const PuzzleFloodLevel& level, const PuzzleFloodState& state, PuzzleBudget budget = {});
std::optional<uint8_t> puzzleFloodHint(const PuzzleFloodLevel& level, const PuzzleFloodState& state, PuzzleBudget budget = {});

// ---------------------------------------------------------------- pipes
// Openings are bits 1 left, 2 right, 4 up, 8 down; a turn is a quarter clockwise.
inline constexpr uint8_t kPuzzlePipeRotatable = 1, kPuzzlePipeSource = 2, kPuzzlePipeSink = 4;
struct PuzzlePipeLevel { int32_t width = 0, height = 0; std::vector<uint8_t> masks, flags; bool noLeaks = false; };
struct PuzzlePipeState { std::vector<uint8_t> rotation; uint32_t moves = 0, lastMove = 0; bool solved = false; bool operator==(const PuzzlePipeState&) const = default; };
struct PuzzlePipeRotate { uint32_t move = 0; int32_t cell = -1; uint8_t turns = 1; };
struct PuzzlePipeSolution { PuzzleSearch status = PuzzleSearch::Invalid; std::vector<uint8_t> rotation; uint64_t nodes = 0; };
uint8_t puzzlePipeTurn(uint8_t mask, uint32_t turns);
bool valid(const PuzzlePipeLevel& level);
bool valid(const PuzzlePipeState& state);
bool puzzlePipeCompatible(const PuzzlePipeLevel& level, const PuzzlePipeState& state);
std::vector<uint8_t> puzzlePipeReach(const PuzzlePipeLevel& level, const std::vector<uint8_t>& rotation);
bool puzzlePipeSolved(const PuzzlePipeLevel& level, const std::vector<uint8_t>& rotation);
PuzzlePipeState puzzlePipeBegin(const PuzzlePipeLevel& level, std::vector<uint8_t> rotation = {});
bool puzzlePipeApply(const PuzzlePipeLevel& level, PuzzlePipeState& state, const PuzzlePipeRotate& turn);
PuzzlePipeSolution puzzlePipeSolve(const PuzzlePipeLevel& level, PuzzleBudget budget = {});
std::optional<PuzzlePipeRotate> puzzlePipeHint(const PuzzlePipeLevel& level, const PuzzlePipeState& state, PuzzleBudget budget = {});

// ---------------------------------------------------------------- 15-puzzle
struct PuzzleTilesState { int32_t width = 0, height = 0; std::vector<uint16_t> tiles; uint32_t moves = 0, lastMove = 0; bool solved = false; bool operator==(const PuzzleTilesState&) const = default; };
struct PuzzleTilesSlide { uint32_t move = 0; int32_t cell = -1; };
struct PuzzleTilesSolution { PuzzleSearch status = PuzzleSearch::Invalid; std::vector<int32_t> cells; uint64_t nodes = 0; };
bool puzzleTilesPermutation(int32_t width, int32_t height, const std::vector<uint16_t>& tiles);
bool valid(const PuzzleTilesState& state);
bool puzzleTilesSolvable(int32_t width, int32_t height, const std::vector<uint16_t>& tiles);
std::vector<uint16_t> puzzleTilesShuffle(int32_t width, int32_t height, Random& rng);
std::optional<PuzzleTilesState> puzzleTilesBegin(int32_t width, int32_t height, std::vector<uint16_t> tiles);
bool puzzleTilesApply(PuzzleTilesState& state, const PuzzleTilesSlide& slide);
PuzzleTilesSolution puzzleTilesSolve(const PuzzleTilesState& start, PuzzleBudget budget = {});
std::optional<int32_t> puzzleTilesHint(const PuzzleTilesState& state, PuzzleBudget budget = {});

// ---------------------------------------------------------------- sliding blocks
struct PuzzleBlockDef { int32_t width = 1, height = 1; bool interchangeable = true; };
struct PuzzleBlocksLevel { int32_t width = 0, height = 0; std::vector<uint8_t> walls; std::vector<PuzzleBlockDef> blocks; std::vector<int32_t> start; int32_t target = 0, goal = 0; };
struct PuzzleBlocksState { std::vector<int32_t> positions; uint32_t moves = 0, lastMove = 0; bool solved = false; bool operator==(const PuzzleBlocksState&) const = default; }; // top left cells
struct PuzzleBlocksMove { uint32_t move = 0; int32_t block = -1, direction = -1; };
struct PuzzleBlocksSolution { PuzzleSearch status = PuzzleSearch::Invalid; std::vector<std::pair<int32_t, int32_t>> moves; uint64_t nodes = 0; };
bool valid(const PuzzleBlocksLevel& level);
bool valid(const PuzzleBlocksState& state);
PuzzleBlocksState puzzleBlocksBegin(const PuzzleBlocksLevel& level);
bool puzzleBlocksShift(const PuzzleBlocksLevel& level, std::vector<int32_t>& positions, int32_t block, int32_t direction);
bool puzzleBlocksApply(const PuzzleBlocksLevel& level, PuzzleBlocksState& state, const PuzzleBlocksMove& move);
PuzzleBlocksSolution puzzleBlocksSolve(const PuzzleBlocksLevel& level, const std::vector<int32_t>& start, PuzzleBudget budget = {});

// ---------------------------------------------------------------- packing
struct PuzzlePieceDef { std::vector<std::array<int32_t, 2>> cells; bool rotate = true, flip = false; };
struct PuzzlePackLevel { int32_t width = 0, height = 0; std::vector<uint8_t> target; std::vector<PuzzlePieceDef> pieces; bool useAll = true; };
struct PuzzlePlacement { int32_t piece = -1, orientation = 0, x = 0, y = 0; bool operator==(const PuzzlePlacement&) const = default; };
struct PuzzlePackState { std::vector<PuzzlePlacement> placed; uint32_t moves = 0, lastMove = 0; bool solved = false; bool operator==(const PuzzlePackState&) const = default; };
enum class PuzzlePackAction : uint8_t { Place, Remove };
struct PuzzlePackCommand { uint32_t move = 0; PuzzlePackAction action = PuzzlePackAction::Place; PuzzlePlacement placement; };
struct PuzzlePackSolution { PuzzleSearch status = PuzzleSearch::Invalid; std::vector<PuzzlePlacement> placements; uint32_t count = 0; uint64_t nodes = 0; };
std::vector<std::vector<std::array<int32_t, 2>>> puzzlePieceOrientations(const PuzzlePieceDef& piece);
bool valid(const PuzzlePackLevel& level);
bool valid(const PuzzlePackState& state);
// Counts the ways to go on from `fixed` up to `limit`; 2 tells whether there is only one.
PuzzlePackSolution puzzlePackSolve(const PuzzlePackLevel& level, const std::vector<PuzzlePlacement>& fixed = {}, uint32_t limit = 1, PuzzleBudget budget = {});
bool puzzlePackApply(const PuzzlePackLevel& level, PuzzlePackState& state, const PuzzlePackCommand& command);
std::optional<PuzzlePackCommand> puzzlePackHint(const PuzzlePackLevel& level, const PuzzlePackState& state, PuzzleBudget budget = {});

// ---------------------------------------------------------------- puzzles of numbers
inline constexpr int32_t kPuzzleCspMaxValue = 31;
enum class PuzzleConstraintKind : uint8_t { AllDifferent, Sum, Count, Runs };
// Sum: the values add up to `value`. Count: `count` cells have `value`. Runs: the cells with `value` stand in blocks of these lengths.
struct PuzzleConstraint { PuzzleConstraintKind kind = PuzzleConstraintKind::AllDifferent; std::vector<int32_t> cells; int32_t value = 0, count = 0; std::vector<int32_t> runs; };
struct PuzzleCsp { int32_t width = 0, height = 0; std::vector<uint32_t> domains; std::vector<PuzzleConstraint> constraints; }; // bit v of a domain: value v
struct PuzzleCspState { std::vector<int8_t> values; uint32_t moves = 0, lastMove = 0; bool solved = false; bool operator==(const PuzzleCspState&) const = default; };
struct PuzzleCspAssign { uint32_t move = 0; int32_t cell = -1; int8_t value = -1; }; // -1 empties the cell
struct PuzzleCspSolution { PuzzleSearch status = PuzzleSearch::Invalid; std::vector<int8_t> values; uint32_t count = 0; uint64_t nodes = 0; };
struct PuzzleCspUniqueness { PuzzleSearch status = PuzzleSearch::Invalid; bool unique = false; std::vector<int8_t> values; uint64_t nodes = 0; };
bool valid(const PuzzleCsp& puzzle);
bool valid(const PuzzleCspState& state);
bool puzzleCspGiven(const PuzzleCsp& puzzle, int32_t cell);
// Takes values out of `domains` that the rules forbid. Unsolvable: a cell has none left.
PuzzleSearch puzzleCspNarrow(const PuzzleCsp& puzzle, std::vector<uint32_t>& domains, PuzzleBudget& budget);
PuzzleCspSolution puzzleCspSolve(const PuzzleCsp& puzzle, const std::vector<int8_t>& values = {}, uint32_t limit = 1, PuzzleBudget budget = {});
PuzzleCspUniqueness puzzleCspUnique(const PuzzleCsp& puzzle, PuzzleBudget budget = {});
std::vector<int32_t> puzzleCspViolations(const PuzzleCsp& puzzle, const std::vector<int8_t>& values);
bool puzzleCspComplete(const PuzzleCsp& puzzle, const std::vector<int8_t>& values);
PuzzleCspState puzzleCspBegin(const PuzzleCsp& puzzle);
bool puzzleCspApply(const PuzzleCsp& puzzle, PuzzleCspState& state, const PuzzleCspAssign& assign);
std::optional<PuzzleCspAssign> puzzleCspHint(const PuzzleCsp& puzzle, const PuzzleCspState& state, PuzzleBudget budget = {});
std::optional<PuzzleCsp> puzzleSudokuCsp(int32_t boxWidth, int32_t boxHeight, const std::vector<int8_t>& givens);
std::optional<PuzzleCsp> puzzleNonogramCsp(const std::vector<std::vector<int32_t>>& rows, const std::vector<std::vector<int32_t>>& columns);

// ---------------------------------------------------------------- sokoban sessions
struct PuzzleSokobanLevel { strategy::PushBoard board; strategy::PushState start; uint32_t undoCapacity = 256; };
enum class PuzzleSokobanAction : uint8_t { Move, Undo, Redo };
struct PuzzleSokobanCommand { uint32_t move = 0; PuzzleSokobanAction action = PuzzleSokobanAction::Move; int32_t direction = 0; };
struct PuzzleSokobanSession { strategy::PushHistory history; uint32_t moves = 0, pushes = 0, undos = 0, lastMove = 0; bool solved = false; };
struct PuzzleSokobanSolution { PuzzleSearch status = PuzzleSearch::Invalid; std::vector<int32_t> directions; uint64_t nodes = 0; };
bool valid(const PuzzleSokobanLevel& level);
bool valid(const PuzzleSokobanSession& session);
bool puzzleSokobanCompatible(const PuzzleSokobanLevel& level, const PuzzleSokobanSession& session);
PuzzleSokobanSession puzzleSokobanBegin(const PuzzleSokobanLevel& level);
bool puzzleSokobanApply(const PuzzleSokobanLevel& level, PuzzleSokobanSession& session, const PuzzleSokobanCommand& command);
bool puzzleSokobanDeadlocked(const PuzzleSokobanLevel& level, const PuzzleSokobanSession& session);
PuzzleSokobanSolution puzzleSokobanSolve(const PuzzleSokobanLevel& level, const strategy::PushState& from, PuzzleBudget budget = {});
std::optional<PuzzleSokobanCommand> puzzleSokobanHint(const PuzzleSokobanLevel& level, const PuzzleSokobanSession& session, PuzzleBudget budget = {});

// ---------------------------------------------------------------- levels from JSON (docs/mechanics-packages.md); JsonError says what is wrong and where
Match3Level readMatch3Level(const Json& json, const std::string& path = "puzzle.match3");
PuzzleSokobanLevel readSokobanLevel(const Json& json, const std::string& path = "puzzle.sokoban");
PuzzleCsp readSudoku(const Json& json, const std::string& path = "puzzle.sudoku");
PuzzleCsp readNonogram(const Json& json, const std::string& path = "puzzle.nonogram");
PuzzleCsp readCsp(const Json& json, const std::string& path = "puzzle.csp");
PuzzleFloodLevel readFloodLevel(const Json& json, const std::string& path = "puzzle.flood");
std::pair<PuzzlePipeLevel, std::vector<uint8_t>> readPipeLevel(const Json& json, const std::string& path = "puzzle.pipes");
PuzzleTilesState readTilesLevel(const Json& json, const std::string& path = "puzzle.tiles");
PuzzleBlocksLevel readBlocksLevel(const Json& json, const std::string& path = "puzzle.blocks");
PuzzlePackLevel readPackLevel(const Json& json, const std::string& path = "puzzle.packing");
// Whether a level can be solved at all; its "type" says what it is. 1 yes, 0 proven that it cannot, -1 the nodes ran out (`why`).
int puzzleVerdict(const Json& puzzle, std::string& why, uint64_t nodes = 400000);

} // namespace nemi::lib::mechanics

namespace nemi::lib::bots {

// Moves of a player for each kind of puzzle, for the same functions that take those of people. Errors are random legal moves.
struct PuzzleBotSkill {
    uint64_t budget = 20000;  // nodes for each move
    int64_t mistakeMilli = 0; // 0..1000
    mechanics::Match3HintMode match3 = mechanics::Match3HintMode::Best;
};
bool valid(const PuzzleBotSkill& skill);
std::optional<PuzzleBotSkill> puzzleBotSkillPreset(int level); // 0 easy, 1 normal, 2 hard
std::optional<mechanics::Match3Swap> puzzleBotMatch3(const mechanics::Match3Level&, const mechanics::Match3State&, const PuzzleBotSkill&, Random&);
std::optional<mechanics::PuzzleFloodPick> puzzleBotFlood(const mechanics::PuzzleFloodLevel&, const mechanics::PuzzleFloodState&, const PuzzleBotSkill&, Random&);
std::optional<mechanics::PuzzlePipeRotate> puzzleBotPipes(const mechanics::PuzzlePipeLevel&, const mechanics::PuzzlePipeState&, const PuzzleBotSkill&, Random&);
std::optional<mechanics::PuzzleTilesSlide> puzzleBotTiles(const mechanics::PuzzleTilesState&, const PuzzleBotSkill&, Random&);
std::optional<mechanics::PuzzleBlocksMove> puzzleBotBlocks(const mechanics::PuzzleBlocksLevel&, const mechanics::PuzzleBlocksState&, const PuzzleBotSkill&, Random&);
std::optional<mechanics::PuzzlePackCommand> puzzleBotPack(const mechanics::PuzzlePackLevel&, const mechanics::PuzzlePackState&, const PuzzleBotSkill&, Random&);
std::optional<mechanics::PuzzleCspAssign> puzzleBotCsp(const mechanics::PuzzleCsp&, const mechanics::PuzzleCspState&, const PuzzleBotSkill&, Random&);
std::optional<mechanics::PuzzleSokobanCommand> puzzleBotSokoban(const mechanics::PuzzleSokobanLevel&, const mechanics::PuzzleSokobanSession&, const PuzzleBotSkill&, Random&);

} // namespace nemi::lib::bots

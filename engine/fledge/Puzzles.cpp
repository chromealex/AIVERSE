#include "Puzzles.h"
#include "Call.h"
#include <algorithm>

namespace nemi {
namespace {

using namespace fledge::detail;
using lib::mechanics::PuzzleBudget;
using lib::mechanics::PuzzleSearch;
using lib::mechanics::kPuzzleMaxCells;
using lib::mechanics::kPuzzleMaxSide;

template <class T> Items list(const std::vector<T>& from) { return items(std::span<const T>(from)); }
template <class T> Items one(T& from) { return items(std::span<T, 1>(&from, 1)); }

// The random numbers of the caller for a call.
struct Stream {
    Random& from;
    int64_t numbers[2];
    explicit Stream(Random& rng) : from(rng), numbers{int64_t(rng.state()), int64_t(rng.inc())} {}
    ~Stream() { from.restore(uint64_t(numbers[0]), from.inc()); }
    operator Items() { return items(std::span<int64_t, 2>(numbers)); }
};

PuzzleSearch outcome(const PuzzleEnd& end) { return PuzzleSearch(end.outcome); }
bool grid(int32_t width, int32_t height) { return width >= 1 && height >= 1 && width <= kPuzzleMaxSide && height <= kPuzzleMaxSide; }
size_t cellsOf(int32_t width, int32_t height) { return grid(width, height) ? size_t(width * height) : 0; }

} // namespace

namespace lib::strategy {

static_assert(sizeof(PuzzleInstruction) == sizeof(PuzzleOrder) && offsetof(PuzzleInstruction, immediate) == offsetof(PuzzleOrder, n));

#define BOARD(b) (b).width, (b).height, list((b).walls), list((b).goals)
#define STATE(s) (s).player, list((s).boxes)

bool valid(const PushBoard& b, const PushState& s) {
    const SmallMemory memory;
    return nemi_fdg_boxes_valid(BOARD(b), STATE(s));
}
bool pushSolved(const PushBoard& b, const PushState& s) {
    const SmallMemory memory;
    return nemi_fdg_boxes_solved(BOARD(b), STATE(s));
}
bool pushMove(const PushBoard& b, PushState& s, int32_t direction) {
    const SmallMemory memory;
    const BoxStep step = nemi_fdg_boxes_step(BOARD(b), STATE(s), direction);
    if (step.player < 0) return false;
    s.player = step.player;
    return true;
}
bool pushMove(const PushBoard& b, PushHistory& h, int32_t direction, size_t capacity) {
    if (capacity == 0 || capacity > 4096 || h.past.size() > capacity || h.future.size() > capacity) return false;
    PushState next = h.current;
    if (!pushMove(b, next, direction)) return false;
    if (h.past.size() == capacity) h.past.erase(h.past.begin());
    h.past.push_back(std::move(h.current));
    h.current = std::move(next);
    h.future.clear();
    return true;
}
static bool goBack(const PushBoard& b, PushState& now, std::vector<PushState>& from, std::vector<PushState>& to) {
    if (from.empty() || to.size() >= 4096 || !valid(b, now) || !valid(b, from.back())) return false;
    to.push_back(std::move(now));
    now = std::move(from.back());
    from.pop_back();
    return true;
}
bool pushUndo(const PushBoard& b, PushHistory& h) { return goBack(b, h.current, h.past, h.future); }
bool pushRedo(const PushBoard& b, PushHistory& h) { return goBack(b, h.current, h.future, h.past); }

static PushSolution solved(const PushBoard& b, const PushState& s, size_t budget, bool wide) {
    const ThreadMemory memory;
    PuzzleEnd end{};
    const auto found = nemi_fdg_boxes_solve(BOARD(b), STATE(s), wide, int64_t(budget), one(end));
    PushSolution out{SolveStatus(end.outcome), {}, size_t(end.nodes)};
    if (out.status == SolveStatus::Solved) out.moves = copiedAs<int32_t>(found);
    return out;
}
PushSolution solvePush(const PushBoard& b, const PushState& start, size_t budget) { return solved(b, start, budget, true); }
PushSolution solvePushAStar(const PushBoard& b, const PushState& start, size_t budget) { return solved(b, start, budget, false); }
std::vector<uint8_t> pushDeadCells(const PushBoard& b) {
    const SmallMemory memory;
    return copiedAs<uint8_t>(nemi_fdg_boxes_dead_cells(BOARD(b)));
}
bool pushDeadlocked(const PushBoard& b, const PushState& s, const std::vector<uint8_t>& dead) {
    if (dead.empty() || dead.size() != b.walls.size()) return false;
    const SmallMemory memory;
    return nemi_fdg_boxes_stuck(BOARD(b), STATE(s), list(dead));
}
bool pushDeadlocked(const PushBoard& b, const PushState& s) {
    const SmallMemory memory;
    return nemi_fdg_boxes_stuck(BOARD(b), STATE(s), {});
}
std::optional<int32_t> pushHint(const PushBoard& b, const PushState& s, size_t budget) {
    const PushSolution solution = solvePushAStar(b, s, budget);
    if (solution.moves.empty()) return std::nullopt;
    return solution.moves.front();
}

static MachineNow now(const MachineState& s) {
    return {int64_t(s.steps), int32_t(s.pc), int32_t(s.inputCursor), int32_t(s.output.size()), int32_t(s.fault), 0, s.halted};
}
bool valid(const PuzzleProgram& p) { return nemi_fdg_machine_valid(list(p.code), int32_t(std::min(p.memoryWords, 65536u))); }
bool valid(const MachineState& s) { return nemi_fdg_machine_valid_state(now(s), int32_t(s.memory.size()), int32_t(s.input.size())); }
bool compatible(const PuzzleProgram& p, const MachineState& s) { return p.memoryWords == s.memory.size() && s.pc <= p.code.size() && valid(p) && valid(s); }
MachineState beginMachine(const PuzzleProgram& p) {
    MachineState s;
    if (valid(p)) s.memory.resize(p.memoryWords);
    return s;
}
bool machineInput(MachineState& s, const std::vector<int32_t>& input) {
    if (!valid(s) || s.halted || s.fault != MachineFault::None || input.size() > 4096 - (s.input.size() - s.inputCursor)) return false;
    s.input.erase(s.input.begin(), s.input.begin() + s.inputCursor);
    s.inputCursor = 0;
    s.input.insert(s.input.end(), input.begin(), input.end());
    return true;
}
MachineStop runMachine(const PuzzleProgram& p, MachineState& s, uint32_t budget) {
    if (budget == 0 || budget > 1000000 || s.output.size() > 4096 || p.memoryWords != s.memory.size()) return MachineStop::Invalid;
    const SmallMemory memory;
    const MachineNow before = now(s);
    static thread_local std::vector<int32_t> written;
    written.resize(std::max(written.size(), std::min<size_t>(4096, budget)));
    const MachineNow after = nemi_fdg_machine_run(list(p.code), int32_t(p.memoryWords), before, items(std::span<int32_t, 8>(s.registers)), list(s.memory),
                                                  list(s.input), list(written), int32_t(budget));
    s.output.insert(s.output.end(), written.begin(), written.begin() + (after.output - before.output));
    s.steps = uint64_t(after.steps);
    s.pc = uint32_t(after.at);
    s.inputCursor = uint32_t(after.read);
    s.fault = MachineFault(after.fault);
    s.halted = after.halted;
    return MachineStop(after.stop);
}

} // namespace lib::strategy

namespace lib::mechanics {

using Pairs = std::vector<std::pair<int32_t, int32_t>>;

int32_t puzzleStep(int32_t width, int32_t height, int32_t cell, int32_t direction) { return nemi_fdg_puzzle_step(width, height, cell, direction); }
std::vector<int32_t> puzzleFloodCells(int32_t width, int32_t height, int32_t start, const std::vector<int32_t>& labels) {
    if (labels.empty() || labels.size() != cellsOf(width, height) || start < 0 || size_t(start) >= labels.size() || !labels[size_t(start)]) return {};
    const SmallMemory memory;
    std::vector<int32_t> found(labels.size());
    found.resize(size_t(nemi_fdg_puzzle_flood_fill(width, height, start, list(labels), list(found))));
    return found;
}
PuzzleRegions puzzleRegions(int32_t width, int32_t height, const std::vector<int32_t>& labels) {
    PuzzleRegions out;
    if (labels.empty() || labels.size() != cellsOf(width, height)) return out;
    const SmallMemory memory;
    out.regions.resize(labels.size());
    out.sizes.resize(labels.size());
    out.count = nemi_fdg_puzzle_regions(width, height, list(labels), list(out.regions), list(out.sizes));
    out.sizes.resize(size_t(out.count));
    return out;
}

// ---------------------------------------------------------------- match-3
static_assert(sizeof(Match3Tile) == sizeof(PuzzleTile) && sizeof(Match3SpecialRule) == sizeof(PuzzleSpecialRule));

static Match3Numbers numbers(const Match3Rules& r, const Match3Goals& g = {}) {
    return {r.tileScore, g.targetScore, r.width, r.height, r.colors, int32_t(std::min(r.shuffleAttempts, 1u << 30)), int32_t(std::min(g.moveLimit, 1u << 30)),
            r.colorBombSwap, r.autoShuffle};
}
struct Collect { // pairs of a color and a number
    std::vector<int64_t> numbers;
    explicit Collect(const Match3Goals& g) {
        numbers.reserve(g.collect.size() * 2);
        for (const auto& [color, count] : g.collect) numbers.insert(numbers.end(), {int64_t(color), int64_t(count)});
    }
};
static Match3Count counts(const Match3State& s) { return {s.score, s.moves, s.lastMove, s.shuffles, int32_t(s.maxChain), int32_t(s.status)}; }
static void take(Match3State& s, const Match3Count& c) {
    s.score = c.score;
    s.moves = uint32_t(c.moves);
    s.lastMove = uint32_t(c.last);
    s.shuffles = uint32_t(c.shuffles);
    s.maxChain = uint32_t(c.rounds);
    s.status = Match3Status(c.status);
}
static bool sized(const Match3Rules& r, const std::vector<Match3Tile>& tiles) { return !tiles.empty() && tiles.size() == cellsOf(r.width, r.height); }

#define RULES(r) list((r).holes), list((r).specials)

bool valid(const Match3Rules& r) {
    const SmallMemory memory;
    return nemi_fdg_match3_valid(numbers(r), RULES(r), {});
}
bool valid(const Match3Goals& g, const Match3Rules& r) {
    const SmallMemory memory;
    return nemi_fdg_match3_valid_goals(numbers(r, g), list(Collect(g).numbers));
}
bool valid(const Match3Level& l) { return valid(l.rules) && valid(l.goals, l.rules) && (l.start.empty() || sized(l.rules, l.start)); }
bool valid(const Match3State& s) { return nemi_fdg_match3_valid_board(list(s.tiles), list(s.collected), counts(s)); }
bool match3Compatible(const Match3Rules& r, const Match3State& s) {
    const SmallMemory memory;
    return nemi_fdg_match3_fits(numbers(r), RULES(r), list(s.tiles), list(s.collected), counts(s));
}
std::vector<Match3Group> match3Groups(const Match3Rules& r, const std::vector<Match3Tile>& tiles) {
    std::vector<Match3Group> out;
    if (!sized(r, tiles)) return out;
    const SmallMemory memory;
    const auto row = nemi_fdg_match3_groups(numbers(r), list(tiles));
    for (const int32_t *at = row.ptr, *end = at + row.len; at < end; at += 5 + at[4])
        out.push_back({uint8_t(at[0]), std::vector<int32_t>(at + 5, at + 5 + at[4]), Match3Shape(at[1]), at[3] != 0, at[2]});
    return out;
}
bool match3Legal(const Match3Rules& r, const std::vector<Match3Tile>& tiles, int32_t from, int32_t to) {
    const SmallMemory memory;
    return sized(r, tiles) && nemi_fdg_match3_legal(numbers(r), list(tiles), from, to);
}
Pairs match3Moves(const Match3Rules& r, const std::vector<Match3Tile>& tiles) {
    Pairs out;
    if (!sized(r, tiles)) return out;
    const SmallMemory memory;
    const auto found = nemi_fdg_match3_moves(numbers(r), list(tiles), 2 * kPuzzleMaxCells);
    out.reserve(size_t(found.len));
    for (int64_t i = 0; i < found.len; ++i) out.emplace_back(found.ptr[i].from, found.ptr[i].to);
    return out;
}
bool match3HasMove(const Match3Rules& r, const std::vector<Match3Tile>& tiles) {
    const SmallMemory memory;
    return sized(r, tiles) && nemi_fdg_match3_moves(numbers(r), list(tiles), 1).len > 0;
}
bool match3Shuffle(const Match3Rules& r, std::vector<Match3Tile>& tiles, Random& rng) {
    if (!sized(r, tiles)) return false;
    const SmallMemory memory;
    Stream stream(rng);
    return nemi_fdg_match3_shuffle(numbers(r), RULES(r), list(tiles), Items(stream));
}
std::vector<Match3Tile> match3Generate(const Match3Rules& r, Random& rng) {
    const SmallMemory memory;
    Stream stream(rng);
    return copiedAs<Match3Tile>(nemi_fdg_match3_generate(numbers(r), RULES(r), Items(stream)));
}
bool match3GoalsMet(const Match3Goals& g, const Match3State& s) {
    const SmallMemory memory;
    return nemi_fdg_match3_done(numbers({}, g), list(Collect(g).numbers), list(s.tiles), list(s.collected), counts(s));
}
std::optional<Match3State> match3Begin(const Match3Level& l, Random& rng) {
    const SmallMemory memory;
    Stream stream(rng);
    Match3Count count{};
    const auto tiles = nemi_fdg_match3_begin(numbers(l.rules, l.goals), RULES(l.rules), list(Collect(l.goals).numbers), list(l.start), Items(stream), one(count));
    if (tiles.len == 0) return std::nullopt;
    Match3State s;
    s.tiles = copiedAs<Match3Tile>(tiles);
    s.collected.assign(size_t(l.rules.colors) + 1, 0);
    take(s, count);
    return s;
}
std::optional<Match3Report> match3Apply(const Match3Level& l, Match3State& s, const Match3Swap& swap, Random& rng) {
    const SmallMemory memory;
    Stream stream(rng);
    Match3Count count = counts(s);
    Match3Report out;
    const ::Match3Report r = nemi_fdg_match3_play(
        numbers(l.rules, l.goals), RULES(l.rules), list(Collect(l.goals).numbers), list(s.tiles), list(s.collected), one(count), swap.move, swap.from, swap.to,
        Items(stream), {[](void* to, int32_t cell, int32_t special) { static_cast<Match3Report*>(to)->created.emplace_back(cell, Match3Special(special)); }, &out});
    if (!r.ok) return std::nullopt;
    take(s, count);
    out.chains = uint32_t(r.rounds);
    out.cleared = uint32_t(r.cleared);
    out.score = r.score;
    out.shuffled = r.shuffled;
    out.status = Match3Status(r.status);
    return out;
}
std::optional<std::pair<int32_t, int32_t>> match3Hint(const Match3Level& l, const Match3State& s, Match3HintMode mode) {
    const SmallMemory memory;
    const PuzzleSwap swap = nemi_fdg_match3_hint(numbers(l.rules, l.goals), RULES(l.rules), list(Collect(l.goals).numbers), list(s.tiles), list(s.collected), counts(s),
                                                 mode == Match3HintMode::First);
    if (swap.from < 0) return std::nullopt;
    return std::pair{swap.from, swap.to};
}

// The counters of all other states are alike.
template <class Count, class State> static Count countsOf(const State& s) { return {s.moves, s.lastMove, s.solved}; }
template <class Count, class State> static void takeCounts(State& s, const Count& c) {
    s.moves = uint32_t(c.moves);
    s.lastMove = uint32_t(c.last);
    s.solved = c.solved;
}

#define NODES(b) int64_t((b).nodes), int64_t((b).used)

// ---------------------------------------------------------------- color flood
static FloodNumbers numbers(const PuzzleFloodLevel& l) { return {l.width, l.height, l.colors, l.origin, int32_t(std::min(l.moveLimit, 1u << 30))}; }
static FloodCount counts(const PuzzleFloodState& s) { return {s.moves, s.lastMove, int32_t(s.status)}; }

#define FLOOD(l) numbers(l), list((l).cells)

bool valid(const PuzzleFloodLevel& l) { return nemi_fdg_flood_valid(FLOOD(l)); }
bool valid(const PuzzleFloodState& s) { return nemi_fdg_flood_valid_board(list(s.cells), counts(s)); }
bool puzzleFloodCompatible(const PuzzleFloodLevel& l, const PuzzleFloodState& s) {
    const SmallMemory memory;
    return nemi_fdg_flood_fits(FLOOD(l), list(s.cells), counts(s));
}
std::vector<int32_t> puzzleFloodRegion(const PuzzleFloodLevel& l, const std::vector<uint8_t>& cells) {
    if (cells.empty() || cells.size() != cellsOf(l.width, l.height)) return {};
    const SmallMemory memory;
    std::vector<int32_t> found(cells.size());
    found.resize(size_t(nemi_fdg_flood_region(numbers(l), list(cells), list(found))));
    return found;
}
PuzzleFloodState puzzleFloodBegin(const PuzzleFloodLevel& l) {
    PuzzleFloodState s;
    if (valid(l)) s.cells = l.cells;
    return s;
}
std::optional<uint32_t> puzzleFloodApply(const PuzzleFloodLevel& l, PuzzleFloodState& s, const PuzzleFloodPick& pick) {
    const SmallMemory memory;
    FloodCount count = counts(s);
    const int32_t joined = nemi_fdg_flood_play(FLOOD(l), list(s.cells), one(count), pick.move, pick.color);
    if (joined < 0) return std::nullopt;
    s.moves = uint32_t(count.moves);
    s.lastMove = uint32_t(count.last);
    s.status = PuzzleFloodStatus(count.status);
    return uint32_t(joined);
}
PuzzleFloodSolution puzzleFloodSolve(const PuzzleFloodLevel& l, const PuzzleFloodState& s, PuzzleBudget budget) {
    const ThreadMemory memory;
    std::vector<int32_t> path(std::max<size_t>(s.cells.size(), 1));
    const PuzzleEnd end = nemi_fdg_flood_solve(FLOOD(l), list(s.cells), counts(s), NODES(budget), list(path));
    PuzzleFloodSolution out{outcome(end), {}, uint64_t(end.nodes)};
    if (out.status == PuzzleSearch::Solved) out.colors.assign(path.begin(), path.begin() + end.ways);
    return out;
}
std::optional<uint8_t> puzzleFloodHint(const PuzzleFloodLevel& l, const PuzzleFloodState& s, PuzzleBudget budget) {
    const ThreadMemory memory;
    const int32_t color = nemi_fdg_flood_hint(FLOOD(l), list(s.cells), counts(s), NODES(budget));
    return color < 0 ? std::nullopt : std::optional(uint8_t(color));
}

// ---------------------------------------------------------------- pipes
#define PIPES(l) (l).width, (l).height, (l).noLeaks, list((l).masks), list((l).flags)
#define PIPES_OPEN(l) (l).width, (l).height, list((l).masks), list((l).flags)

uint8_t puzzlePipeTurn(uint8_t mask, uint32_t turns) { return uint8_t(nemi_fdg_pipes_turn(mask, int32_t(turns % 4))); }
bool valid(const PuzzlePipeLevel& l) { return nemi_fdg_pipes_valid(PIPES_OPEN(l)); }
bool valid(const PuzzlePipeState& s) { return nemi_fdg_pipes_valid_board(list(s.rotation), countsOf<PipeCount>(s)); }
bool puzzlePipeCompatible(const PuzzlePipeLevel& l, const PuzzlePipeState& s) {
    const SmallMemory memory;
    return nemi_fdg_pipes_fits(PIPES_OPEN(l), list(s.rotation), countsOf<PipeCount>(s));
}
std::vector<uint8_t> puzzlePipeReach(const PuzzlePipeLevel& l, const std::vector<uint8_t>& rotation) {
    if (rotation.size() != l.masks.size() || !valid(l)) return {};
    const SmallMemory memory;
    std::vector<uint8_t> wet(l.masks.size());
    nemi_fdg_pipes_reached(PIPES_OPEN(l), list(rotation), list(wet));
    return wet;
}
bool puzzlePipeSolved(const PuzzlePipeLevel& l, const std::vector<uint8_t>& rotation) {
    const SmallMemory memory;
    return nemi_fdg_pipes_solved(PIPES(l), list(rotation));
}
PuzzlePipeState puzzlePipeBegin(const PuzzlePipeLevel& l, std::vector<uint8_t> rotation) {
    PuzzlePipeState s;
    if (!valid(l)) return s;
    if (rotation.empty()) rotation.assign(l.masks.size(), 0);
    s.rotation = std::move(rotation);
    s.solved = puzzlePipeSolved(l, s.rotation);
    return s;
}
bool puzzlePipeApply(const PuzzlePipeLevel& l, PuzzlePipeState& s, const PuzzlePipeRotate& turn) {
    const SmallMemory memory;
    PipeCount count = countsOf<PipeCount>(s);
    if (!nemi_fdg_pipes_play(PIPES(l), list(s.rotation), one(count), turn.move, turn.cell, turn.turns)) return false;
    takeCounts(s, count);
    return true;
}
PuzzlePipeSolution puzzlePipeSolve(const PuzzlePipeLevel& l, PuzzleBudget budget) {
    const ThreadMemory memory;
    std::vector<uint8_t> rotation(l.masks.size());
    const PuzzleEnd end = nemi_fdg_pipes_solve(PIPES(l), NODES(budget), list(rotation));
    PuzzlePipeSolution out{outcome(end), {}, uint64_t(end.nodes)};
    if (out.status == PuzzleSearch::Solved) out.rotation = std::move(rotation);
    return out;
}
static std::optional<PuzzlePipeRotate> turned(uint32_t last, const PipeTurn& t) {
    if (t.cell < 0) return std::nullopt;
    return PuzzlePipeRotate{last + 1, t.cell, uint8_t(t.turns)};
}
std::optional<PuzzlePipeRotate> puzzlePipeHint(const PuzzlePipeLevel& l, const PuzzlePipeState& s, PuzzleBudget budget) {
    const ThreadMemory memory;
    return turned(s.lastMove, nemi_fdg_pipes_hint(PIPES(l), list(s.rotation), countsOf<PipeCount>(s), NODES(budget)));
}

// ---------------------------------------------------------------- 15-puzzle
#define TILES(s) (s).width, (s).height, list((s).tiles)

bool puzzleTilesPermutation(int32_t width, int32_t height, const std::vector<uint16_t>& tiles) {
    const SmallMemory memory;
    return nemi_fdg_tiles_valid(width, height, list(tiles));
}
bool valid(const PuzzleTilesState& s) { return s.lastMove >= s.moves && puzzleTilesPermutation(s.width, s.height, s.tiles); }
bool puzzleTilesSolvable(int32_t width, int32_t height, const std::vector<uint16_t>& tiles) {
    const SmallMemory memory;
    return nemi_fdg_tiles_solvable(width, height, list(tiles));
}
std::vector<uint16_t> puzzleTilesShuffle(int32_t width, int32_t height, Random& rng) {
    if (width < 2 || height < 2 || width > 8 || height > 8) return {};
    const SmallMemory memory;
    std::vector<uint16_t> tiles(size_t(width * height));
    Stream stream(rng);
    nemi_fdg_tiles_shuffle(width, height, list(tiles), Items(stream));
    return tiles;
}
std::optional<PuzzleTilesState> puzzleTilesBegin(int32_t width, int32_t height, std::vector<uint16_t> tiles) {
    if (!puzzleTilesSolvable(width, height, tiles)) return std::nullopt;
    const bool solved = nemi_fdg_tiles_solved(list(tiles));
    return PuzzleTilesState{width, height, std::move(tiles), 0, 0, solved};
}
bool puzzleTilesApply(PuzzleTilesState& s, const PuzzleTilesSlide& slide) {
    const SmallMemory memory;
    TilesCount count = countsOf<TilesCount>(s);
    if (!nemi_fdg_tiles_play(TILES(s), one(count), slide.move, slide.cell)) return false;
    takeCounts(s, count);
    return true;
}
PuzzleTilesSolution puzzleTilesSolve(const PuzzleTilesState& s, PuzzleBudget budget) {
    const ThreadMemory memory;
    PuzzleEnd end{};
    const auto found = nemi_fdg_tiles_solve(TILES(s), countsOf<TilesCount>(s), NODES(budget), one(end));
    PuzzleTilesSolution out{outcome(end), {}, uint64_t(end.nodes)};
    if (out.status == PuzzleSearch::Solved) out.cells.assign(found.ptr, found.ptr + end.ways);
    return out;
}
std::optional<int32_t> puzzleTilesHint(const PuzzleTilesState& s, PuzzleBudget budget) {
    const ThreadMemory memory;
    const int32_t cell = nemi_fdg_tiles_hint(TILES(s), countsOf<TilesCount>(s), NODES(budget));
    return cell < 0 ? std::nullopt : std::optional(cell);
}

// ---------------------------------------------------------------- sliding blocks
struct Sizes {
    std::vector<PuzzleBlock> list;
    explicit Sizes(const PuzzleBlocksLevel& l) {
        list.reserve(l.blocks.size());
        for (const PuzzleBlockDef& b : l.blocks) list.push_back({b.width, b.height, b.interchangeable});
    }
};

#define BLOCKS(l) (l).width, (l).height, (l).target, (l).goal, list((l).walls), list(Sizes(l).list)

bool valid(const PuzzleBlocksLevel& l) {
    const SmallMemory memory;
    return nemi_fdg_blocks_valid(BLOCKS(l), list(l.start));
}
bool valid(const PuzzleBlocksState& s) { return !s.positions.empty() && s.positions.size() <= 64 && s.lastMove >= s.moves; }
PuzzleBlocksState puzzleBlocksBegin(const PuzzleBlocksLevel& l) {
    PuzzleBlocksState s;
    if (!valid(l)) return s;
    s.positions = l.start;
    s.solved = s.positions[size_t(l.target)] == l.goal;
    return s;
}
bool puzzleBlocksShift(const PuzzleBlocksLevel& l, std::vector<int32_t>& positions, int32_t block, int32_t direction) {
    if (positions.size() != l.blocks.size()) return false;
    const SmallMemory memory;
    return nemi_fdg_blocks_shift(l.width, l.height, list(l.walls), list(Sizes(l).list), list(positions), block, direction);
}
bool puzzleBlocksApply(const PuzzleBlocksLevel& l, PuzzleBlocksState& s, const PuzzleBlocksMove& move) {
    const SmallMemory memory;
    BlocksCount count = countsOf<BlocksCount>(s);
    if (!nemi_fdg_blocks_play(BLOCKS(l), list(l.start), list(s.positions), one(count), move.move, move.block, move.direction)) return false;
    takeCounts(s, count);
    return true;
}
PuzzleBlocksSolution puzzleBlocksSolve(const PuzzleBlocksLevel& l, const std::vector<int32_t>& start, PuzzleBudget budget) {
    const ThreadMemory memory;
    PuzzleEnd end{};
    const auto found = nemi_fdg_blocks_solve(BLOCKS(l), list(l.start), list(start), NODES(budget), one(end));
    PuzzleBlocksSolution out{outcome(end), {}, uint64_t(end.nodes)};
    if (out.status == PuzzleSearch::Solved)
        for (int32_t i = 0; i < end.ways; ++i) out.moves.emplace_back(found.ptr[2 * i], found.ptr[2 * i + 1]);
    return out;
}

// ---------------------------------------------------------------- packing
static_assert(sizeof(PuzzlePlacement) == sizeof(PiecePlace));

struct Pieces {
    std::vector<PuzzlePiece> list;
    std::vector<std::array<int32_t, 2>> cells;
    explicit Pieces(const std::vector<PuzzlePieceDef>& from) {
        list.reserve(from.size());
        for (const PuzzlePieceDef& p : from) {
            list.push_back({int32_t(cells.size()), int32_t(p.cells.size()), p.rotate, p.flip});
            cells.insert(cells.end(), p.cells.begin(), p.cells.end());
        }
    }
};

#define PACK(l, p) (l).width, (l).height, (l).useAll, list((l).target), list((p).list), list((p).cells)

std::vector<std::vector<std::array<int32_t, 2>>> puzzlePieceOrientations(const PuzzlePieceDef& piece) {
    const SmallMemory memory;
    const Pieces p({piece});
    const auto all = copiedAs<std::array<int32_t, 2>>(nemi_fdg_pack_forms(list(p.cells), p.list[0]));
    std::vector<std::vector<std::array<int32_t, 2>>> out;
    for (size_t i = 0; i < all.size(); i += piece.cells.size()) out.emplace_back(all.begin() + ptrdiff_t(i), all.begin() + ptrdiff_t(i + piece.cells.size()));
    return out;
}
bool valid(const PuzzlePackLevel& l) {
    const SmallMemory memory;
    const Pieces p(l.pieces);
    return nemi_fdg_pack_valid(PACK(l, p));
}
bool valid(const PuzzlePackState& s) { return nemi_fdg_pack_valid_board(list(s.placed), countsOf<PackCount>(s)); }
PuzzlePackSolution puzzlePackSolve(const PuzzlePackLevel& l, const std::vector<PuzzlePlacement>& fixed, uint32_t limit, PuzzleBudget budget) {
    const ThreadMemory memory;
    const Pieces p(l.pieces);
    PuzzleEnd end{};
    const auto found = nemi_fdg_pack_solve(PACK(l, p), list(fixed), limit, NODES(budget), one(end));
    PuzzlePackSolution out{outcome(end), {}, uint32_t(end.ways), uint64_t(end.nodes)};
    if (out.count) out.placements = copiedAs<PuzzlePlacement>(found);
    return out;
}
bool puzzlePackApply(const PuzzlePackLevel& l, PuzzlePackState& s, const PuzzlePackCommand& command) {
    const SmallMemory memory;
    const Pieces p(l.pieces);
    PackCount count = countsOf<PackCount>(s);
    const auto placed = nemi_fdg_pack_play(PACK(l, p), list(s.placed), one(count), command.move, int32_t(command.action), value(command.placement));
    if (count.moves == int64_t(s.moves)) return false;
    s.placed = copiedAs<PuzzlePlacement>(placed);
    takeCounts(s, count);
    return true;
}
static std::optional<PuzzlePackCommand> command(uint32_t last, const PackAdvice& a) {
    if (a.action < 0) return std::nullopt;
    return PuzzlePackCommand{last + 1, PuzzlePackAction(a.action), value(a.place)};
}
std::optional<PuzzlePackCommand> puzzlePackHint(const PuzzlePackLevel& l, const PuzzlePackState& s, PuzzleBudget budget) {
    const ThreadMemory memory;
    const Pieces p(l.pieces);
    return command(s.lastMove, nemi_fdg_pack_hint(PACK(l, p), list(s.placed), countsOf<PackCount>(s), NODES(budget)));
}

// ---------------------------------------------------------------- puzzles of numbers
struct Laws {
    std::vector<PuzzleRule> list;
    std::vector<int32_t> cells, runs;
    explicit Laws(const PuzzleCsp& p) {
        size_t many = 0;
        for (const PuzzleConstraint& c : p.constraints) many += c.cells.size();
        cells.reserve(many);
        list.reserve(p.constraints.size());
        for (const PuzzleConstraint& c : p.constraints) {
            list.push_back({int32_t(c.kind), c.value, c.count, int32_t(cells.size()), int32_t(c.cells.size()), int32_t(runs.size()), int32_t(c.runs.size())});
            cells.insert(cells.end(), c.cells.begin(), c.cells.end());
            runs.insert(runs.end(), c.runs.begin(), c.runs.end());
        }
    }
};

#define LAWS(p, r) (p).width, (p).height, list((p).domains), list((r).list), list((r).cells), list((r).runs)

bool valid(const PuzzleCsp& p) {
    const SmallMemory memory;
    const Laws laws(p);
    return nemi_fdg_rules_valid(LAWS(p, laws));
}
bool valid(const PuzzleCspState& s) { return nemi_fdg_rules_valid_board(list(s.values), s.moves, s.lastMove); }
bool puzzleCspGiven(const PuzzleCsp& p, int32_t cell) {
    const uint32_t set = p.domains[size_t(cell)];
    return set != 0 && (set & (set - 1)) == 0;
}
PuzzleSearch puzzleCspNarrow(const PuzzleCsp& p, std::vector<uint32_t>& domains, PuzzleBudget& budget) {
    if (domains.size() != p.domains.size() || !valid(p)) return PuzzleSearch::Invalid;
    const SmallMemory memory;
    const Laws laws(p);
    const PuzzleEnd end = nemi_fdg_rules_narrow(p.width, p.height, list(domains), list(laws.list), list(laws.cells), list(laws.runs), NODES(budget));
    budget.used = uint64_t(end.nodes);
    return outcome(end);
}
PuzzleCspSolution puzzleCspSolve(const PuzzleCsp& p, const std::vector<int8_t>& values, uint32_t limit, PuzzleBudget budget) {
    const ThreadMemory memory;
    const Laws laws(p);
    PuzzleCspSolution out;
    out.values.resize(p.domains.size());
    const PuzzleEnd end = nemi_fdg_rules_solve(LAWS(p, laws), list(values), limit, NODES(budget), list(out.values));
    out.status = outcome(end);
    out.count = uint32_t(end.ways);
    out.nodes = uint64_t(end.nodes);
    if (!out.count) out.values.clear();
    return out;
}
PuzzleCspUniqueness puzzleCspUnique(const PuzzleCsp& p, PuzzleBudget budget) {
    PuzzleCspSolution r = puzzleCspSolve(p, {}, 2, budget);
    return {r.status, r.status == PuzzleSearch::Solved && r.count == 1, std::move(r.values), r.nodes};
}
std::vector<int32_t> puzzleCspViolations(const PuzzleCsp& p, const std::vector<int8_t>& values) {
    if (values.size() != p.domains.size()) return {};
    const SmallMemory memory;
    const Laws laws(p);
    return copiedAs<int32_t>(nemi_fdg_rules_broken(LAWS(p, laws), list(values)));
}
bool puzzleCspComplete(const PuzzleCsp& p, const std::vector<int8_t>& values) {
    if (values.size() != p.domains.size()) return false;
    const SmallMemory memory;
    const Laws laws(p);
    return nemi_fdg_rules_solved(LAWS(p, laws), list(values));
}
PuzzleCspState puzzleCspBegin(const PuzzleCsp& p) {
    const SmallMemory memory;
    const Laws laws(p);
    PuzzleCspState s;
    s.values.resize(p.domains.size());
    if (!nemi_fdg_rules_begin(LAWS(p, laws), list(s.values))) return {};
    s.solved = nemi_fdg_rules_solved(LAWS(p, laws), list(s.values));
    return s;
}
bool puzzleCspApply(const PuzzleCsp& p, PuzzleCspState& s, const PuzzleCspAssign& a) {
    const SmallMemory memory;
    const Laws laws(p);
    RulesCount count = countsOf<RulesCount>(s);
    if (!nemi_fdg_rules_play(LAWS(p, laws), list(s.values), one(count), a.move, a.cell, a.value)) return false;
    takeCounts(s, count);
    return true;
}
static std::optional<PuzzleCspAssign> entry(uint32_t last, const PuzzleEntry& e) {
    if (e.cell < 0) return std::nullopt;
    return PuzzleCspAssign{last + 1, e.cell, int8_t(e.value)};
}
std::optional<PuzzleCspAssign> puzzleCspHint(const PuzzleCsp& p, const PuzzleCspState& s, PuzzleBudget budget) {
    const ThreadMemory memory;
    const Laws laws(p);
    return entry(s.lastMove, nemi_fdg_rules_hint(LAWS(p, laws), list(s.values), countsOf<RulesCount>(s), NODES(budget)));
}

// ---------------------------------------------------------------- sokoban sessions
bool valid(const PuzzleSokobanLevel& l) { return l.undoCapacity >= 1 && l.undoCapacity <= 4096 && strategy::valid(l.board, l.start); }
bool valid(const PuzzleSokobanSession& s) {
    if (s.lastMove < s.moves || s.history.past.size() > 4096 || s.history.future.size() > 4096) return false;
    const auto ok = [](const strategy::PushState& p) {
        return p.player >= 0 && p.player < 4096 && !p.boxes.empty() && p.boxes.size() <= 256 &&
               std::adjacent_find(p.boxes.begin(), p.boxes.end(), [](int32_t a, int32_t b) { return a >= b; }) == p.boxes.end();
    };
    return ok(s.history.current) && std::all_of(s.history.past.begin(), s.history.past.end(), ok) && std::all_of(s.history.future.begin(), s.history.future.end(), ok);
}
bool puzzleSokobanCompatible(const PuzzleSokobanLevel& l, const PuzzleSokobanSession& s) {
    if (!valid(l) || !valid(s) || s.history.past.size() > l.undoCapacity) return false;
    std::vector<int32_t> all;
    all.reserve((1 + s.history.past.size() + s.history.future.size()) * (1 + l.board.goals.size()));
    const auto add = [&](const strategy::PushState& p) {
        if (p.boxes.size() != l.board.goals.size()) return false;
        all.push_back(p.player);
        all.insert(all.end(), p.boxes.begin(), p.boxes.end());
        return true;
    };
    if (!add(s.history.current) || !std::all_of(s.history.past.begin(), s.history.past.end(), add) || !std::all_of(s.history.future.begin(), s.history.future.end(), add))
        return false;
    const SmallMemory memory;
    return nemi_fdg_boxes_valid_all(BOARD(l.board), list(all));
}
PuzzleSokobanSession puzzleSokobanBegin(const PuzzleSokobanLevel& l) {
    PuzzleSokobanSession s;
    s.history.current = l.start;
    s.solved = strategy::pushSolved(l.board, l.start);
    return s;
}
bool puzzleSokobanApply(const PuzzleSokobanLevel& l, PuzzleSokobanSession& s, const PuzzleSokobanCommand& c) {
    if (c.move <= s.lastMove || !puzzleSokobanCompatible(l, s)) return false;
    switch (c.action) {
    case PuzzleSokobanAction::Move:
        if (s.solved || !strategy::pushMove(l.board, s.history, c.direction, l.undoCapacity)) return false;
        if (s.history.current.boxes != s.history.past.back().boxes) ++s.pushes;
        break;
    case PuzzleSokobanAction::Undo:
        if (!strategy::pushUndo(l.board, s.history)) return false;
        ++s.undos;
        break;
    case PuzzleSokobanAction::Redo:
        if (!strategy::pushRedo(l.board, s.history)) return false;
        break;
    default: return false;
    }
    ++s.moves;
    s.lastMove = c.move;
    s.solved = strategy::pushSolved(l.board, s.history.current);
    return true;
}
bool puzzleSokobanDeadlocked(const PuzzleSokobanLevel& l, const PuzzleSokobanSession& s) { return !s.solved && strategy::pushDeadlocked(l.board, s.history.current); }
PuzzleSokobanSolution puzzleSokobanSolve(const PuzzleSokobanLevel& l, const strategy::PushState& from, PuzzleBudget budget) {
    if (!valid(l) || budget.nodes < 1 || budget.nodes > kPuzzleMaxBudget || budget.used > budget.nodes) return {};
    strategy::PushSolution r = strategy::solvePushAStar(l.board, from, size_t(budget.nodes - budget.used));
    return {PuzzleSearch(r.status), std::move(r.moves), r.expanded};
}
static std::optional<PuzzleSokobanCommand> command(uint32_t last, const BoxAdvice& a) {
    if (a.action < 0) return std::nullopt;
    return PuzzleSokobanCommand{last + 1, PuzzleSokobanAction(a.action), a.direction};
}
std::optional<PuzzleSokobanCommand> puzzleSokobanHint(const PuzzleSokobanLevel& l, const PuzzleSokobanSession& s, PuzzleBudget budget) {
    if (s.solved || budget.used > budget.nodes || !puzzleSokobanCompatible(l, s)) return std::nullopt;
    const ThreadMemory memory;
    return command(s.lastMove, nemi_fdg_boxes_hint(BOARD(l.board), STATE(s.history.current), !s.history.past.empty(), int64_t(budget.nodes - budget.used)));
}

} // namespace lib::mechanics

namespace lib::bots {

using namespace lib::mechanics;

static PuzzleSkill skillOf(const PuzzleBotSkill& s) {
    return {int64_t(s.budget), int32_t(std::clamp<int64_t>(s.mistakeMilli, -1, 1001)), s.match3 == Match3HintMode::First ? 1 : s.match3 == Match3HintMode::Best ? 0 : -1};
}
bool valid(const PuzzleBotSkill& s) { return nemi_fdg_puzzle_skill(skillOf(s)); }
std::optional<PuzzleBotSkill> puzzleBotSkillPreset(int level) {
    switch (level) {
    case 0: return PuzzleBotSkill{500, 250, Match3HintMode::First};
    case 1: return PuzzleBotSkill{5000, 80, Match3HintMode::Best};
    case 2: return PuzzleBotSkill{100000, 0, Match3HintMode::Best};
    default: return std::nullopt;
    }
}
std::optional<Match3Swap> puzzleBotMatch3(const Match3Level& l, const Match3State& s, const PuzzleBotSkill& skill, Random& rng) {
    const ThreadMemory memory;
    Stream stream(rng);
    const PuzzleSwap swap = nemi_fdg_match3_bot(numbers(l.rules, l.goals), RULES(l.rules), list(Collect(l.goals).numbers), list(s.tiles), list(s.collected), counts(s),
                                                skillOf(skill), Items(stream));
    if (swap.from < 0) return std::nullopt;
    return Match3Swap{s.lastMove + 1, swap.from, swap.to};
}
std::optional<PuzzleFloodPick> puzzleBotFlood(const PuzzleFloodLevel& l, const PuzzleFloodState& s, const PuzzleBotSkill& skill, Random& rng) {
    const ThreadMemory memory;
    Stream stream(rng);
    const int32_t color = nemi_fdg_flood_bot(FLOOD(l), list(s.cells), counts(s), skillOf(skill), Items(stream));
    if (color < 0) return std::nullopt;
    return PuzzleFloodPick{s.lastMove + 1, uint8_t(color)};
}
std::optional<PuzzlePipeRotate> puzzleBotPipes(const PuzzlePipeLevel& l, const PuzzlePipeState& s, const PuzzleBotSkill& skill, Random& rng) {
    const ThreadMemory memory;
    Stream stream(rng);
    return turned(s.lastMove, nemi_fdg_pipes_bot(PIPES(l), list(s.rotation), countsOf<PipeCount>(s), skillOf(skill), Items(stream)));
}
std::optional<PuzzleTilesSlide> puzzleBotTiles(const PuzzleTilesState& s, const PuzzleBotSkill& skill, Random& rng) {
    const ThreadMemory memory;
    Stream stream(rng);
    const int32_t cell = nemi_fdg_tiles_bot(TILES(s), countsOf<TilesCount>(s), skillOf(skill), Items(stream));
    if (cell < 0) return std::nullopt;
    return PuzzleTilesSlide{s.lastMove + 1, cell};
}
std::optional<PuzzleBlocksMove> puzzleBotBlocks(const PuzzleBlocksLevel& l, const PuzzleBlocksState& s, const PuzzleBotSkill& skill, Random& rng) {
    const ThreadMemory memory;
    Stream stream(rng);
    const int32_t move = nemi_fdg_blocks_bot(BLOCKS(l), list(l.start), list(s.positions), countsOf<BlocksCount>(s), skillOf(skill), Items(stream));
    if (move < 0) return std::nullopt;
    return PuzzleBlocksMove{s.lastMove + 1, move / 4, move % 4};
}
std::optional<PuzzlePackCommand> puzzleBotPack(const PuzzlePackLevel& l, const PuzzlePackState& s, const PuzzleBotSkill& skill, Random& rng) {
    const ThreadMemory memory;
    Stream stream(rng);
    const Pieces p(l.pieces);
    return command(s.lastMove, nemi_fdg_pack_bot(PACK(l, p), list(s.placed), countsOf<PackCount>(s), skillOf(skill), Items(stream)));
}
std::optional<PuzzleCspAssign> puzzleBotCsp(const PuzzleCsp& p, const PuzzleCspState& s, const PuzzleBotSkill& skill, Random& rng) {
    const ThreadMemory memory;
    Stream stream(rng);
    const Laws laws(p);
    return entry(s.lastMove, nemi_fdg_rules_bot(LAWS(p, laws), list(s.values), countsOf<RulesCount>(s), skillOf(skill), Items(stream)));
}
std::optional<PuzzleSokobanCommand> puzzleBotSokoban(const PuzzleSokobanLevel& l, const PuzzleSokobanSession& s, const PuzzleBotSkill& skill, Random& rng) {
    if (s.solved || !puzzleSokobanCompatible(l, s)) return std::nullopt;
    const ThreadMemory memory;
    Stream stream(rng);
    return command(s.lastMove, nemi_fdg_boxes_bot(BOARD(l.board), STATE(s.history.current), !s.history.past.empty(), skillOf(skill), Items(stream)));
}

} // namespace lib::bots
} // namespace nemi

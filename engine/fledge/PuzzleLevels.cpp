// Levels of puzzles from JSON (puzzle_levels.fdg); apart from Puzzles.cpp, which does without Json.
#include "Puzzles.h"
#include "Call.h"
#include "engine/data/Json.h"

namespace nemi::lib::mechanics {

using namespace fledge::detail;

struct Row {
    const int64_t* at;
    template <class T = int32_t> T next() { return T(*at++); }
    template <class T> std::vector<T> many() {
        std::vector<T> out(next<size_t>());
        for (T& v : out) v = next<T>();
        return out;
    }
};
template <class Array> static Row rowOf(const Array& a) { return {a.ptr}; }

static PuzzleCsp laws(Row row) {
    PuzzleCsp p;
    p.width = row.next();
    p.height = row.next();
    p.domains = row.many<uint32_t>();
    p.constraints.resize(row.next<size_t>());
    for (PuzzleConstraint& c : p.constraints) {
        c.kind = row.next<PuzzleConstraintKind>();
        c.value = row.next();
        c.count = row.next();
        c.cells = row.many<int32_t>();
        c.runs = row.many<int32_t>();
    }
    return p;
}
std::optional<PuzzleCsp> puzzleSudokuCsp(int32_t boxWidth, int32_t boxHeight, const std::vector<int8_t>& givens) {
    const ThreadMemory memory;
    const auto row = nemi_fdg_rules_sudoku(boxWidth, boxHeight, items(std::span<const int8_t>(givens)));
    return row.len ? std::optional(laws(rowOf(row))) : std::nullopt;
}
std::optional<PuzzleCsp> puzzleNonogramCsp(const std::vector<std::vector<int32_t>>& rows, const std::vector<std::vector<int32_t>>& columns) {
    if (rows.size() > size_t(kPuzzleMaxSide) || columns.size() > size_t(kPuzzleMaxSide)) return std::nullopt;
    const ThreadMemory memory;
    std::vector<int32_t> lines, runs;
    for (const auto* side : {&rows, &columns})
        for (const std::vector<int32_t>& line : *side) {
            lines.push_back(int32_t(line.size()));
            runs.insert(runs.end(), line.begin(), line.end());
        }
    const auto row = nemi_fdg_rules_nonogram(int32_t(columns.size()), int32_t(rows.size()), items(std::span<const int32_t>(lines)), items(std::span<const int32_t>(runs)));
    return row.len ? std::optional(laws(rowOf(row))) : std::nullopt;
}

enum class Kind : int32_t { Match3, Boxes, Sudoku, Nonogram, Rules, Flood, Pipes, Tiles, Blocks, Packing }; // of puzzle_levels.fdg

// Calls `read` with the row of a level.
template <class Read> static auto level(Kind kind, const Json& json, const std::string& path, Read read) {
    const std::string text = json.dump(-1);
    const ThreadMemory memory;
    fl_arr_long row{};
    if (nemi_fdg_puzzle_level(int32_t(kind), given(text), given(path), &row) != 0) throw JsonError(nemi_fdg_error());
    return read(rowOf(row));
}

Match3Level readMatch3Level(const Json& json, const std::string& path) {
    return level(Kind::Match3, json, path, [](Row row) {
        Match3Level l;
        l.rules.tileScore = row.next<int64_t>();
        l.goals.targetScore = row.next<int64_t>();
        l.rules.width = row.next();
        l.rules.height = row.next();
        l.rules.colors = row.next<uint8_t>();
        l.rules.shuffleAttempts = row.next<uint32_t>();
        l.goals.moveLimit = row.next<uint32_t>();
        l.rules.colorBombSwap = row.next<bool>();
        l.rules.autoShuffle = row.next<bool>();
        l.rules.holes = row.many<uint8_t>();
        l.rules.specials.resize(row.next<size_t>());
        for (Match3SpecialRule& s : l.rules.specials) {
            s.shape = row.next<Match3Shape>();
            s.special = row.next<Match3Special>();
            s.perpendicular = row.next<bool>();
        }
        for (size_t i = row.next<size_t>() / 2; i > 0; --i) {
            const auto color = row.next<uint8_t>();
            l.goals.collect.emplace_back(color, row.next<uint32_t>());
        }
        l.start.resize(row.next<size_t>());
        for (Match3Tile& t : l.start) t.color = row.next<uint8_t>();
        return l;
    });
}
PuzzleSokobanLevel readSokobanLevel(const Json& json, const std::string& path) {
    return level(Kind::Boxes, json, path, [](Row row) {
        PuzzleSokobanLevel l;
        l.board.width = row.next();
        l.board.height = row.next();
        l.start.player = row.next();
        l.undoCapacity = row.next<uint32_t>();
        l.board.walls = row.many<uint8_t>();
        l.board.goals = row.many<int32_t>();
        l.start.boxes = row.many<int32_t>();
        return l;
    });
}
PuzzleCsp readSudoku(const Json& json, const std::string& path) { return level(Kind::Sudoku, json, path, laws); }
PuzzleCsp readNonogram(const Json& json, const std::string& path) { return level(Kind::Nonogram, json, path, laws); }
PuzzleCsp readCsp(const Json& json, const std::string& path) { return level(Kind::Rules, json, path, laws); }
PuzzleFloodLevel readFloodLevel(const Json& json, const std::string& path) {
    return level(Kind::Flood, json, path, [](Row row) {
        PuzzleFloodLevel l;
        l.width = row.next();
        l.height = row.next();
        l.colors = row.next<uint8_t>();
        l.origin = row.next();
        l.moveLimit = row.next<uint32_t>();
        l.cells = row.many<uint8_t>();
        return l;
    });
}
std::pair<PuzzlePipeLevel, std::vector<uint8_t>> readPipeLevel(const Json& json, const std::string& path) {
    return level(Kind::Pipes, json, path, [](Row row) {
        PuzzlePipeLevel l;
        l.width = row.next();
        l.height = row.next();
        l.noLeaks = row.next<bool>();
        l.masks = row.many<uint8_t>();
        l.flags = row.many<uint8_t>();
        return std::pair{std::move(l), row.many<uint8_t>()};
    });
}
PuzzleTilesState readTilesLevel(const Json& json, const std::string& path) {
    return level(Kind::Tiles, json, path, [](Row row) {
        const int32_t width = row.next(), height = row.next();
        return *puzzleTilesBegin(width, height, row.many<uint16_t>());
    });
}
PuzzleBlocksLevel readBlocksLevel(const Json& json, const std::string& path) {
    return level(Kind::Blocks, json, path, [](Row row) {
        PuzzleBlocksLevel l;
        l.width = row.next();
        l.height = row.next();
        l.target = row.next();
        l.goal = row.next();
        l.walls = row.many<uint8_t>();
        l.blocks.resize(row.next<size_t>());
        for (PuzzleBlockDef& b : l.blocks) {
            b.width = row.next();
            b.height = row.next();
            b.interchangeable = row.next<bool>();
            l.start.push_back(row.next());
        }
        return l;
    });
}
PuzzlePackLevel readPackLevel(const Json& json, const std::string& path) {
    return level(Kind::Packing, json, path, [](Row row) {
        PuzzlePackLevel l;
        l.width = row.next();
        l.height = row.next();
        l.useAll = row.next<bool>();
        l.target = row.many<uint8_t>();
        l.pieces.resize(row.next<size_t>());
        for (PuzzlePieceDef& p : l.pieces) {
            p.rotate = row.next<bool>();
            p.flip = row.next<bool>();
            p.cells.resize(row.next<size_t>());
            for (auto& c : p.cells) {
                c[0] = row.next();
                c[1] = row.next();
            }
        }
        return l;
    });
}
int puzzleVerdict(const Json& puzzle, std::string& why, uint64_t nodes) {
    const std::string text = puzzle.dump(-1);
    const ThreadMemory memory;
    int32_t verdict = 0;
    if (nemi_fdg_puzzle_verdict(given(text), int64_t(nodes), &verdict) != 0) throw JsonError(nemi_fdg_error());
    if (verdict < 0) why = "is too large to solve within the budget";
    return verdict;
}

} // namespace nemi::lib::mechanics

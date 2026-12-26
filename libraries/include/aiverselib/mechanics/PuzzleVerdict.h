#pragma once
// Can this puzzle level be solved at all? One entry over every level format of PuzzleData.h and its solver, for checks that
// only need the verdict (map_softlock_check, docs/softlock-check.md): {"type": "sokoban", ...level keys...}.
// 1: solvable, 0: proven unsolvable, -1: the budget ran out (`why` says so). Throws on a wrong level.
#include "aiverselib/mechanics/PuzzleData.h"
#include <stdexcept>
namespace aiverse::lib::mechanics {
inline int puzzleVerdict(const Json& puzzle,std::string& why,uint64_t nodes=400000){
    if (!puzzle.isObject()) throw std::runtime_error("puzzle: expected an object");
    const std::string type = puzzle.getStr("type");
    Json level = puzzle;
    level.erase("type");
    const PuzzleBudget budget{nodes,0};
    const auto verdict = [&](PuzzleSearch s) {
        if (s == PuzzleSearch::Solved) return 1;
        if (s == PuzzleSearch::Unsolvable) return 0;
        why = "is too large to solve within the budget";
        return -1;
    };
    if (type == "sokoban") { const auto l = readSokobanLevel(level, "puzzle"); return verdict(puzzleSokobanSolve(l, l.start, budget).status); }
    if (type == "sudoku") return verdict(puzzleCspSolve(readSudoku(level, "puzzle"), {}, 1, budget).status);
    if (type == "nonogram") return verdict(puzzleCspSolve(readNonogram(level, "puzzle"), {}, 1, budget).status);
    if (type == "csp") return verdict(puzzleCspSolve(readCsp(level, "puzzle"), {}, 1, budget).status);
    if (type == "flood") { const auto l = readFloodLevel(level, "puzzle"); return verdict(puzzleFloodSolve(l, puzzleFloodBegin(l), budget).status); }
    if (type == "pipes") return verdict(puzzlePipeSolve(readPipeLevel(level, "puzzle").first, budget).status);
    if (type == "tiles") {    // half of all arrangements can never be solved; the reader refuses those
        try { return verdict(puzzleTilesSolve(readTilesLevel(level, "puzzle"), budget).status); }
        catch (const JsonError& e) { if (std::string(e.what()).find("solvable") != std::string::npos) return 0; throw; }
    }
    if (type == "blocks") { const auto l = readBlocksLevel(level, "puzzle"); return verdict(puzzleBlocksSolve(l, l.start, budget).status); }
    if (type == "packing") return verdict(puzzlePackSolve(readPackLevel(level, "puzzle"), {}, 1, budget).status);
    throw std::runtime_error("puzzle: unknown type '" + type + "' (sokoban, sudoku, nonogram, csp, flood, pipes, tiles, blocks, packing)");
}
} // namespace aiverse::lib::mechanics

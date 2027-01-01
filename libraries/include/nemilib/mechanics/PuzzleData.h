#pragma once
// Validated JSON level data for puzzle-solvers (example: examples/libraries/mechanics/puzzles/levels.json). Grids are
// arrays of equal-length row strings. Unknown keys, wrong types, out-of-range integers and inconsistent boards throw
// JsonError("puzzle.<path>: ..."), where <path> starts with the caller's prefix (e.g. "puzzle.match3").
//  match3:   {"rows":["12312","#...."], "colors":5, "specials":[{"shape":"line4|line5|corner","special":"stripe|stripeRow|
//             stripeColumn|bomb|colorBomb"}], "colorBombSwap":true, "tileScore":10, "shuffleAttempts":32,
//             "autoShuffle":true, "goals":{"moves":20,"score":0,"collect":[{"color":1,"count":10}]}}
//             rows: '#' hole, digits 1..8 authored tiles; a board of only '.' and '#' is generated from the seed.
//  sokoban:  {"rows":["#####","#@$.#","#####"], "undo":256}   (# wall, @ player, + player on goal, $ box, * box on goal, . goal)
//  sudoku:   {"box":[3,3], "rows":["53..7....", ...]}         ('.' or '0' empty, 1-9 then A-V for larger boards)
//  nonogram: {"rows":[[1,1],[3]], "columns":[[2],[1],[2]]}
//  csp:      {"width":3,"height":1,"values":[1,3],"givens":[{"cell":0,"value":1}],
//             "constraints":[{"kind":"allDifferent|sum|count|runs","cells":[0,1,2],"value":6,"count":1,"runs":[2]}]}
//  flood:    {"rows":["1122","2311"], "colors":3, "moves":6, "origin":0}
//  pipes:    {"rows":["6a","5c"], "kinds":["S.","#T"], "rotation":["00","10"], "noLeaks":true}
//             rows: hex opening masks (bit 1 left, 2 right, 4 up, 8 down); kinds: S source, T sink, '.' rotatable,
//             '#' fixed (S/T may be lowercase to mark them rotatable).
//  tiles:    {"width":3,"height":3,"tiles":[1,2,3,4,5,6,7,0,8]}   (0 = blank; must satisfy the parity rule)
//  blocks:   {"rows":["AAB.","CC.#"], "target":"A", "goal":[2,0], "interchangeable":true}   (letters = rectangular blocks)
//  packing:  {"rows":["...","..#"], "pieces":[{"rows":["XX","X."],"rotate":true,"flip":false}], "useAll":true}
#include "engine/data/Json.h"
#include "engine/fledge/Puzzles.h"

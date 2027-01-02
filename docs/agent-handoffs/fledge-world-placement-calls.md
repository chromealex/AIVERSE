# Placement parity and the cost of native calls

Plan 2b2362a8a5. Regression tests 56cf22e329. Progress 31.4% switched, 59.8% written.

The standalone match already runs game_core.free_spot_near, find_auto_spot and place_structure in Fledge. GameCore and Fidelity still expose native methods. A local experiment (ceccaa3053) routed the four individual methods, including spotScoreFidelity, through MatchSession. It did not pass the speed gate and is omitted from the release branch.

- Compared GameCore.cpp, Fidelity.cpp, game/game_core.fdg and game/fidelity.fdg. Added paired regression fixtures in tests/tests_fidelity.inc and tests/fledge/modules/script_build_test.fdg. They cover rally direction, tie order, unchanged output without an anchor, a walking builder, placement and completion events, and the 17.5 units left on a depleted 73-unit seam.
- The Release arm64 native fid_placement_match_calls test passed 14 checks on both implementations. The Fledge script_build module passed with the experimental calls and again with direct standalone operations.
- A 32 by 32 flat foundation map with two 2 by 2 yards at (6,6) and (26,26), player 1 placing a 2 by 2 plant, yielded entity 4 and checksum 17941264674333362339 in both runs. Measured 40 searches followed by 40 nearby queries toward the selected point per group, eight groups including warmup. Outside a loan, roughly 48 µs per search and 0.11 µs per nearby query rose to 231–250 and 152–162 µs respectively after warmup. The benchmark includes creating and returning the match on every call.
- Next keep the match in Fledge across a complete script operation. Avoid transferring the world to ask about one cell. Repeat both parity tests and timings before replacing native entry points.

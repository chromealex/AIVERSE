# fledge-clients, stage 39: maps with planets

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

`world_block.fdg` reads the block "world" of a map, called by `engine/game/Planets.cpp` (`mapPos` and the first part of `setupWorld`).

Results (Linux container, x64): 50 000 random maps give the same grid, bodies, unit places and errors as the C++ before; 0.61 against 0.48 ms for
a match set up from one. The Fledge test "the ground of a body" passes.

NOT RUN: `nemi_tests` with this stage, a run with `Real` = `FloatReal`, web, macOS, Windows, Studio.

Next: the command `assetpipe` (`tools/assetpipe/main.cpp`).

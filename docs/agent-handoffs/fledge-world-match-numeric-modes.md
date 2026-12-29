# Match setup in deterministic and floating-point builds

Implementation 7079237341.

Base `4ca1792ccd`. Before integration `python3 tools/fledge/progress.py` reports 31.3% moved and 55.4% written.

## Native comparison

The original heat and liquid assertions in `engine/fledge/game/match_setup.fdg` contained only fixed-point values. The previous stage made the native float target build. Using the exact maps and rules of those two tests, seed 7 and 20 Hz, `tools/fledge/compare_match/old_match.cpp` ran against both native libraries. All 44 checksums from ticks 0 through 10 matched Fledge. The original three fixed expectations stay intact. The float references are 16137395712086727853 at heat setup, 5047001035964051444 at liquid setup and 12912992574323119064 after ten liquid ticks. The fixtures are shared with `tests/fledge/modules/match_setup_test.fdg`, which checks every full simulation step against the corresponding native reference and reloads a fresh match.

## Liquid archive

Once the numeric expectations were separated, the floating-point liquid test reached another failure. The original C++ and Fledge readers both rejected the ten-tick save. The terrain in `liqua.volume` had 39,528 byte differences after a round trip. A standalone C++ probe through `engine/fluid/LiquaEcs.h` reproduced the issue with a 2 by 2 by 2 distance field, h of 0.2 and a sample of -0.7. Rebuilding the solver from metres by multiplication with the rounded reciprocal moved the value by one ULP.

`engine/fledge/liquid_world.fdg` now corrects a loaded floating-point sample only if it would serialize to different metres and direct division recovers the exact archived value. The file format, fixed-point read path, map setup, solver steps and GPU path are unchanged. `tests/fledge/modules/liquid_ground_archive_test.fdg` failed before this change and passes after it. The native C++ liquid reader retains the original limitation.

## Checks

- `python3 tools/fledge/module_tests.py match_setup liquid_ground_archive` passed both modules.
- Direct Fledge tests of match_setup passed 203/203 in each numeric mode. The liquid archive tests passed 32/32 in each.
- A temporary native probe also emitted actual tick-10 saves. Fledge read both maps in each matching mode and reproduced three more ticks of uninterrupted Fledge simulation.
- The native float headless target was built in the previous stage. The existing deterministic libraries supplied the other reference. No full repository test suite ran here.

Next use the two-mode reference checks when moving the remaining native callers. Include the liquid archive round trip when deciding whether to retire the C++ loader.

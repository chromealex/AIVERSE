# Restoring a match without copying the entire pool

Target 6.0.0, base f99c0f009a. Plan c90dd0553c. Implementation f8ff0dc952. Additional swap case 63108460be. Progress 31.4% switched, 59.8% written.

MatchCrossing.cpp takeRows keeps matching owners and recovers moved components by packed identity. In game/crossing.fdg the unfinished suffix holds displaced rows. Move their slots with them and reuse an object only when its generation matches. Internal snapshots must have one row per entity index. Completely disjoint inputs can temporarily retain both sets of rows. The neutral row is independent.

Ten scalar readers check remaining words before allocating and produce independent arrays. Entity generation, alive, free and deferred rows no longer need intermediate lists. Updated the corresponding pool and list templates in tools/fledge/game_translator/glue.py. Matched all ten emitted reader pairs to crossing.fdg without regenerating the manually maintained module.

## Checks

- Four match_crossing tests passed in both fixed and float after including gpu.c in the staged fixture. The first standalone test invocation omitted the C dependency and failed before tests. Covered the neutral row, swaps with and without generation changes, deletion, regrowth, scalar boundaries, cursor consumption and array ownership.
- Mac arm64 Release microbenchmark against f99c0f009a, 2048 entries, 100 operations per batch, median of 11 alternating pairs after warmup. Same sums. Stable pool 14.72 to 9.20 microseconds, reversing owners 14.81 to 11.56. Lists in microseconds per read, long 4.53 to 0.23, int 4.24 to 0.67, u8 4.27 to 1.02, Num 4.60 to 1.92, u64 4.57 to 0.40.
- module_tests.py passed match_crossing, native_moment, script_moment, world_moment, project_snapshot, host_rules, shared_damage and system_registration. The fourth crossing case ran separately in both modes.
- Desktop deterministic Release nemi_headless passed both build guards. Pulse and Relay, seed 5, one worker, save at 60 seconds. Both restore paths replayed from tick 100. Medians in milliseconds across 40 rotated launches after warmup. At 1200 ticks and 60 replay checks each, original 257968fad3 C++ 20.34, compiled 10.96, interpreter 12.40, prior Fledge source kit 10.61. At 4800 ticks and 4000 replay checks each, 65.01, 44.05, 54.38, 44.41 respectively. Compiled saves equal to C++ byte for byte (4170 bytes), checksums 70c8bdb0db7def9d and d9a7e01a3be074d5. Interpreter retained both edits and passed its own restores at 66ac49d0ce7b183c and 1f872ae451213b60.
- Short launches repeated in 250 alternating pairs took 10.81 vs 10.50 ms for the previous kit. Long runs in 80 pairs took 44.26 vs 44.36 ms. The kits use different C flags (desktop disables FP contraction), so do not attribute the short difference solely to the decoder. Both beat original C++ here. No claim for mixed GameCore or overall startup improvement.

Next compare matching desktop configurations and isolate the per-tick native session hand-off before changing Wizard. Check the existing traffic_reader against the native rules interface for removing duplicated setup code.

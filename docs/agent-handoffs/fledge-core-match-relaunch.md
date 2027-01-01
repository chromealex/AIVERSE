# Relaunch from a paused Fledge match

Based on `ab3f93cae2`. Plan `5ff9860d85`, code `b2c475a5c7`. Last shared progress measurement before this stage was 31.4% switched and 58.9% written.

## Scope

`engine/fledge/game/match_relaunch.fdg` completes the simulation part of `engine/livepatch/Relaunch.cpp` and `Relaunch.h`. The existing `relaunch.fdg` still owns header validation, the save digest and the report. The host supplies a paused match and opaque save. A preview consumes real match steps, samples the state hash without live data marks and restores the snapshot and command log even after callback refusal. Restoration compares the tick and state hash. A missing preview gives a non-comparable report without a host error. An active desktop code swap blocks portable snapshots.

`engine/livepatch/NativeParity.h` maps to the same module. Scalar keys are ordered and filtered, capped at 32 valid probes and read by module ID in the rebuilt match. The existing game client and native tests still reference C++. The next step is switching those hosts when their save-slot and paused-session plumbing moves.

## Comparison

The existing `nemi_livepatch_relaunch_tests` passed. For a smaller deterministic native fixture, link `tests/fledge/compare/old_sums/match_relaunch.cpp` with that target's libraries in place of its test main and both generated Pulse objects. The first attempt retaining the Pulse objects exited 139. The standalone GameCore fixture without either Pulse object ran successfully. It uses no Pulse modules.

At tick 5, the native checksum was 13792905263937868468. With the move speed preview the first and last state checksums across 12 ticks were 13719073069972607239 and 14279796808850333064. The 4,196-byte bundle had FNV-1a 2459493345120119172. The fixed Fledge test checks all four values and the length. Both reports showed equal state and equal clock and absent probes. Five timed batches of ten traces after warmup had medians of 91.703 ms for the existing C++ x86_64 unoptimized build and 1.813 ms for arm64 Fledge run. Different architectures and optimization levels preclude a Release speed claim.

- `tests/fledge/modules/match_relaunch_test.fdg` passed 4/4 in fixed and 4/4 in float under the interpreter. Also covers invalid, missing, reordered and throwing readers, trace failure restoration, mismatched snapshots and corrupt saves.
- Existing `relaunch.fdg` tests passed 2/2 in fixed.
- Staged `tests/fledge/pulse/live_test.fdg` with the project installer and twins as in `tests/tools/fledge_headless_pulse.py --live`. The interpreter passed 8/8 for each of v1 and v2 in fixed and float. The new comparison takes the snapshot at tick 25, observes 30 ticks and verifies that the counter agrees while only cfg.amount differs. The second version is selected through the existing linked offer. No external library or device deployment was used.

No full engine rebuild, regeneration or publication in this stage.

# Setting up two matches on two threads no longer writes shared driving data

Branch `fix/driving-race-shared-default`, base `main` at d041688cf1. Code commit 236632d913.

## Problem

ThreadSanitizer reports a data race in `ecs_transmute_gamecore_test`, which sets up two simulations on two threads. `drivingDataOf` returns a function-local static `DrivingData` for a world without driving; its comment says it is never written. `drivingLoadRace` runs for every map load and called `T.race.reset()` on it unconditionally. Both threads write the same shared pointer. The value was null before and stays null, so no wrong result is known.

## Change

`drivingLoadRace` resets the race only when there is one. The shared object never has a race, so it is no longer written.

## Evidence

Linux x64 clang, ThreadSanitizer. Before: two data race reports in `drivingLoadRace`, the test fails. After: 39 of 39 selected tests pass, this one included. The same 39 tests pass under ASan + UBSan after the change.

## Not run

The full test suite with this change, other platforms, the Mac quick gate.

## Next step

Review; squash into main.

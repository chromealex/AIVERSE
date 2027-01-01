# Shared headless match output

Base 57c21db0d6, implementation 1168906b60, pin 7e23e18aa9.
With actor boundaries, twin parity and the navigation frontier integrated,
tools/fledge/progress.py reports 31.3% switched and 58.4% written.
Legacy count went from 674001 to 673971. All 30 lines were already marked ready.

## Ownership

game/headless_roster.fdg formats the minute and final status, winner,
slot commands, events, raid receipts, progression and unit dump for both
hosts. game/match_run.seats_of uses the existing ECS seat order. The
native project supplies the real module verdict, elapsed double bits,
event counts and commands per slot. MatchCall 31 takes a read-only
snapshot when no loan exists, avoiding a write back over project data.
The native host retains project setup, stepping, save and replay I/O.

## Checks

The new headless_bench report test passed fixed and float. It checks a
winning team, asymmetric slot counts, a sparse event map, zero elapsed
time, quiet plus dump, status alone and unchanged checksum.

Compared arm64 Release 57c21db0d6, the relinked native host and standalone
using seed 7 and zero workers. All eight cases matched exit status and
both streams after masking setup and simulation time and speed. Skirmish
covered one second with dump, two quiet, ten with restore at 2 for 50
ticks and sixty with periodic status. Also checked perk_arena, voxel_sandbox
and flat and planet fixtures. Restore ended at d2d85f1eedf4ced3.
Raid receipt output needs a dedicated live case.

Skirmish 60 seconds with dump ended at 640ddf7bef24bc00 across all builds.
Twelve rotating runs after warmup gave median wall and loop ms of
118.36 / 96 for C++ 257968fad3, 2056 / 2027.5 for native 57c21db0d6,
2084.70 / 2047.5 for the new native compatibility host and 109.32 / 100
for standalone. A further 30 runs per build gave 94 ms C++ versus 98 ms
for both previous and current standalone loops. Wall times varied widely
during concurrent builds. The standalone loop still needs profiling
against C++ and native compatibility still pays for match serialization.
Do not infer a general performance pass or remove the native target.

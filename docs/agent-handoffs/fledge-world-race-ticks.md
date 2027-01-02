# Per-tick work of the grid and actor vehicle hosts

Implementation dc8ff95c69 on bf2ab84142. Progress 31.4% switched,
58.4% written. Compare engine/mechanics/RaceSession.h and the borrowed
configuration of engine/vehicles/VehicleSystems.h.

- Borrow the immutable settings for the duration of a tick. The old
  translation deep-copied all vehicle types, wheels, surfaces and curves
  even for callbacks that only read the scale. Both hosts borrow the
  grid and checkpoints. Neither retains them across restore.
- Prepare the bot line only if a driver needs it. Make private copies of
  bot memories for failed input decisions. Race steps validate scratch
  rows before committing changes. Copy the race state only at the start
  transition where the counters must be reset before validation.
- Size the flat course and state arrays before writing, and reuse the
  checkpoints already passed to the ranking algorithm.

Two added race_restore tests exercise duplicate input samples during
countdown and a late rejection by the second bot. All five tests passed
in each numeric mode. The shared actor regression in the parallel
combatant work was fixed separately in 54319befbd.

Release, deterministic, one warmup and nine alternating trials, seed 1,
workers 0, max 120 seconds. Simulation medians for road_race went from
236 to 27 ms with checksum 06bbb4b8f58a824c. The original C++ build
257968fad3 took 25 ms. End-to-end time for this pair was 34.5 vs 42.2 ms.
For racing, simulation fell from 121 to 94 ms, still behind C++ at 56 ms,
checksum 8736642723110005139. Continue with the per-car controller packing.
These intermediate results precede the wheel telemetry and shared actor fix.

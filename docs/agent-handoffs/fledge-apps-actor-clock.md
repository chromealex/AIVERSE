# Shared actor clock and continuation checks

Base 266d59ae16, registration 181b376606, implementation e9d50de718.
Both FPS runners now use headless_clock.actor and actor_verify. Replaced
the C++ loop, collision wait, file handling, comparisons and elapsed time
with the same Fledge timeline as standalone. The bridge owns simulation
instances, project content, the snapshot and exception propagation.

## Checks on Mac arm64 deterministic Release

- First generation failed FDG0006 on the callback name step. Renamed it
  advance. Regenerated the game library. actor_timeline, headless_actor
  and headless_clock passed. Checked 1920 combinations against the old
  model plus stalled steps, error propagation and high-bit checksum drift.
- fledge_headless_actors.py --timeline passed before and after the change,
  including tied events, resume past the requested time, zero duration,
  refused recording, unavailable output and malformed data. Both rebuilt
  hosts cross-loaded four FPS games, racing, shared_triggerlab and both
  direct bench registrations. The latter measured 176 to 11 ms per 100
  ticks. All 108 standalone rows matched the original checksum reference.
- Nine alternating samples for each program on fps_arena (3600 ticks).
  Original 257968fad3, mixed before/after, standalone before/after measured
  32 / 34 / 34 / 21 / 21 ms. With verification and save these were
  41 / 43 / 43 / 29 / 29 ms. Every checksum and save matched.
- Shared triggerlab 600 ticks, seven alternating samples for original
  and standalone before/after, 59 / 68 / 68 ms and 75 / 86 / 86 ms
  with verification and save. This older regression is also visible at
  100 ticks. The mixed host is particularly slow (177 ms for 100 ticks).
  Next reduce shared actor grid copying and recheck before landing.

Progress remains 31.4% switched and 59.8% written. Callback glue still
has the same line count as the retired C++ scheduler. Float runtime,
web and real streamed collision delays were not exercised.

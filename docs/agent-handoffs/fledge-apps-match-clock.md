# Match clock on the extension host

Plans f419b70896 and c9e163dd99, implementation b0b9806707, generated
game C and header 3feb235f30 for 6.0.0.

headless_clock.fdg drives the normal OFF match through the game library.
The native adapters keep the Simulation, extension callbacks, bot state,
timing, event counts and I/O. Exceptions are rethrown after leaving Fledge.
The clock validates restore before printing the match banner. It captures
before bot decisions, checks after step, then records the checkpoint,
minute report and save in that order. A streaming gate may leave tick
unchanged. This preserves post-step work even on that path. The standalone
runner shares the limit and due predicates, retaining its positive-tick
guard for replay samples. The generated API replaces two private restore
entry points with match_clock. Rebuild consumers with the matching header.

## Verification

Built the previous 0fc6aa5526 OFF executable before applying the switch.
The first 300-tick Release arm64 comparison was slower, 406 to 408 ms.
MatchSession now reserves transfer buffers from a bounded size hint on
each thread and reuses the same vectors on refresh. No match state is
cached between loans. Final paired skirmish seed 7, zero workers:

- headless_speed.py on 12 pairs of 300 ticks, old OFF to new OFF, median
  loop 408.5 to 399.5 ms, step 1155.86 to 1133.28 us, p95 1310.5 to
  1285 us. Checksum 3c15a646098c2951.
- fledge_headless_clock.py on 17 pairs of 60 ticks, median elapsed
  99.994 to 97.905 ms. Also ran on lua_lab without timing. Both matched
  tick logs, exact saves and bot state, cross-load and replay with a
  checkpoint, restore and save at tick 40.
- Original C++ 257968fad3 versus standalone Fledge, 12 pairs of 2400
  ticks. Median loop 247 to 86 ms, step 83.84 to 24.39 us and p95
  220.5 to 44 us. Checksum e3ecb1b0cd5666b8. Mixed OFF still costs
  considerably more than these two executables.
- Seven modules with dependencies passed 423/423 in fixed and float
  JIT and interpreted. Native script_data passed. Eight restore cases
  passed on prior OFF, updated OFF and standalone. Interop passed AI
  error handling, replay and continuation on 300 ticks, 22 commands
  and 15 checkpoints.
- Standalone .github/scripts/headless-checksums.sh matched the existing
  native reference on all 108 rows including winners. Structural feature
  gate passed. No long-duration OFF memory or non-Mac coverage here.

Progress remains 31.4% switched and 59.9% written. The native adapter
grew by 20 counted lines, including transfer buffer reuse. The native
entry point still handles file operations and C++ extension objects.
Next move native save, load and replay file handling to shared Fledge
functions, then retire those adapters as their last callers switch.

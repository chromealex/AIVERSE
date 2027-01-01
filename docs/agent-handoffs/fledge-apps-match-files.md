# Headless match files on 6.0.0

Base `d81b3666c0`, plan `b679ec88b3`, generated API `5d19d2768c`, hosts and tests
`84df935917`, recording fast path `0c465281e3`.

The OFF match host delegates file handling to `engine/fledge/headless_files.fdg`
and `nemi_game_fdg.fdg`. Standalone shares save pair ordering and messages,
replay and timing formats. The native simulation and extension callbacks still
supply opaque data. The C++ replay codec is still needed. Without a recording,
skip hashing the composed project and copying the command stream. Without a
recording or checkpoint log, skip intermediate checkpoints. Final and restore
checksums remain mandatory.

## Verified on Mac arm64 Release

- Eight module suites passed 431 checks each in deterministic and float modes,
  both JIT and interpreted. Locked fetch succeeded. Both headless targets built.
- `tests/tools/fledge_headless_files.py` compared both OFF executables on skirmish
  and fps_arena. Saves, AI data, checkpoint logs, playtest JSON, PNG and replay
  payload matched (build ID excluded). Checked record alone, log alone, neither,
  load in both directions, malformed inputs and failed writes. Running the old
  executable as the candidate reproduced its false success on missing parents.
  The new one exits 2. A failed sidecar write can still leave a new save with
  stale or missing AI data. These two writes are sequential.
- Clock collision at tick 40, eight restore cases and native/standalone interop
  passed. Both replays matched at 300 ticks, 22 commands and 15 checkpoints.
  All 108 standalone checksum lines matched the native reference.
- Deterministic skirmish, seed 7, zero workers. In 12 paired runs at 2400 ticks,
  original C++ `257968fad3` took 247.5 ms and standalone took 86 ms.
  At 300 ticks, previous OFF vs new OFF loop medians were 398.5 and 396.5 ms,
  mean step 1131.61 and 1120.85 us, p95 1257 and 1274.5 us.
- First 11 save/resume pairs during compilation were 173.565 vs 174.343 ms.
  The first isolated 51 pairs were 166.823 vs 165.773 ms. After optimization,
  concurrent voxel tests gave 170.398 vs 181.348 ms. Isolated 101 pairs gave
  168.306 vs 166.922 ms. Short quiet launch including startup was 96.416 vs
  96.106 ms under load and 97.895 vs 98.137 ms isolated. No consistent startup
  gain. The isolated test does not establish parity under concurrent disk load.
- Feature manifest passed. Progress 31.4% switched, 59.9% written. The remaining
  native count grew by three lines. No change to other C++ hosts or Lua support.

Next move native desync capture onto the existing Fledge report encoder,
preserving extension-provided sections, then verify the headless link graph.
Remeasure the short launch and file contention before removing the native path.

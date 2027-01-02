# Offline replay diagnostics on 6.0.0

Base `0d37a30f02`. Plans `f1ee04d0f8` and `e53889cd82`, generated bindings
`42edd00755` and `3711a29148`, implementation and tests `cfc8751fd7`.

Native headless hands the replay's section names, IDs, levels and hashes
to `engine/fledge/headless_desync_report.fdg`. The match host still owns
the live Simulation for custom C++ modules. The Fledge hosts share report
assembly, encoding, file writes, messages and the composed file checksum.
Only a fresh host save may supply the last eight bytes as its checksum.
An empty snapshot falls back to sampling the simulation. The network host
still needs `engine/net/lockstep/Desync.cpp`.

The voxel game builds VoxelGame.cpp once. Its complete archive retains
VoxelSession.cpp for existing linkers. The Mac Makefiles dependency closure
of nemi_headless contains nemi_voxelgame_core and excludes both nemi_net
and nemi_voxelgame. The client and voxel server include both full targets.
Extensions with their own network dependencies should declare them through
nemi_native_link. The final mixed executable grew from 32,826,688 to
32,839,360 bytes after inclusion of the common recording checksum path.

## Release verification on Mac arm64

- Rebuilt both deterministic runners, nemi_client, nemi_voxel_game_tests
  and nemi_voxel_server. All five voxel CTests, the voxel AUTO/OFF fixture
  and the server selection matrix passed. All 108 standalone checksum lines
  matched the native reference. No graphical client session run.
- Ran seven diagnostic module suites (428 passes per mode) and two transfer
  and benchmark suites (387 passes per mode) in fixed/float JIT and interpreter.
  The first fixture used a high-bit literal as long. Corrected its u64 type.
- `tests/tools/fledge_native_desync.py` compared both OFF runners at 0, 20 and
  beyond the end, both detail levels, with and without state. All 12 reports
  were byte-identical on equal build IDs. Negative checks included changed
  rules, truncated input, a different recording ID and refused output.
  `fledge_headless_desync.py` passed against the previous host and standalone.
- Old cached Pulse objects crashed both executables. Recompiled Pulse and
  its registrar with matching Release flags, relinked both host objects
  against current libraries, then matched all 12 reports and the 0..40
  cross-replay checksums, save and log. Eight restore cases and native/Fledge
  interop passed. For `fledge_headless_files.py` use `--fixed-baseline` with
  this base. The legacy expectation of success on refused writes failed as
  expected. Both hosts now return 2. FPS, playtest PNG, JSON and replay passed.

## Performance

Skirmish seed 7, zero workers for the 300-tick loop. First diagnostic timings
were 52.601 vs 55.405 ms in 51 pairs. A second series gave 49.085 vs 48.819.
After reusing the serialized checksum, the 32-pair step gate still failed
by 0.31%, then by 0.25% with uninitialized CopyOut storage. The match now
reuses its own decoded input buffer for the return transfer. The host writes
every word through transfer.write or the flat reply copy. No previous
session's buffer is retained.

Final 101 paired detail-2 reports including state at tick 20 took 35.718
vs 35.035 ms median wall time. The 32-pair speed gate passed, step 1139.46
vs 1121.88 us, p95 1297.5 vs 1276 us, loop 400 vs 394.5 ms. Standalone
compared with original C++ `257968fad3` on 2400 ticks took 87 vs 247 ms
with identical checksums. These results cover the measured workloads only.

Feature manifest passed. Progress 31.4% switched, 59.9% written. The
remaining native line count increased by 17 for host callbacks and buffer
management. Next consolidate replay orchestration and remove redundant
native CLI adapters. Keep custom C++ sections and project data checks.

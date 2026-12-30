# Replay checkpoint cursor and checksum logs

Implementation e73a7a8ac3 on 46793075e0. Merged observer, softlock and bot
archives at ed1cf467d2, generated C at 1e73794e8d using 7e23e18aa9.
Local progress 31.3% switched and 58.4% written, 673906 legacy lines.

replay_checks.fdg owns playback from an initialized world after submission.
The original apps/headless/main.cpp advanced one tick and inspected just
the next checkpoint. It did not skip duplicate ticks or look beyond an
old entry. Both hosts now advance to each reachable checkpoint, stop at
the first difference, and reuse the last checksum when the recording ends
on a checkpoint. The final row of --checksum-log still repeats that tick.
Native step exceptions remain inside the host until the callback returns.
The new adapter and bot callbacks add nine lines to main.cpp. Across the
four changed C++ files the net reduction is 23 lines.

## Comparison

- tests/fledge/modules/replay_checks_test.fdg and imports passed 8/8 per
  numeric mode. module_tests.py passed replay_checks, headless_replay,
  headless_sums (256 native logs), headless_restore, headless_save,
  playtest_observer, softlock_boundary and headless_softlock. LF check passed.
- tests/tools/fledge_replay_checks.py with template skirmish, 257968fad3,
  prior compatibility runner and both updated deterministic hosts matched
  seven recordings and byte-identical logs. Covered valid, wrong first,
  wrong second, wrong final, duplicate, stale and future marks.
- For arm64 Release the deterministic compatibility executable was
  relinked against existing libraries with new game and apps C objects
  and rebuilt Playtest, PlaytestHost, SoftlockCheck and main. The float
  attempt with old planet libraries failed to link due to missing
  Simulation and match functions. A clean native float build with
  NEMI_FLEDGE_HEADLESS=OFF succeeded. The linker reduced common section
  alignment to the platform limit. Both standalone programs were built
  with NEMI_HEADLESS_ONLY=ON and an absent C++ compiler.
- tests/tools/fledge_headless_interop.py passed both modes on the new
  executables including invalid sidecars, saved bytes, replay build
  checks, snapshot and fresh restores and mutual resume. Fixed ended at
  3c15a646098c2951 and float at 5ff28d9a94c05197 after 300 ticks.
- CTest passed all 23 fixed checks and five float runner checks. The
  relinked playtest_test passed with 5 incidents and 9 frames, playtest_watch
  matched bc33e71723f45db7. Softlock check passed 20000 maps, plus the
  map and vault demo executables. Standalone playtest_headless.py passed.
  The four playtests and eight softlock cases in fledge-apps-playtest-output.md
  matched prior binaries per host, including frames for the observed matches.
- Four long fixed matches up to 6000 ticks and eight cross-replays with
  257968fad3 agreed at all checkpoints.

## Performance

Arm64 Release, Skirmish, fixed, 120 seconds, seed 7, workers 0. Rotate
three programs after one warm-up, median of 21 per program in ms.
Simulation runs include --dump. Playback uses a single C++ recording.
All normalized simulation outputs and all playback outputs agreed.

| Program | Wall | Simulation | Playback wall |
| --- | ---: | ---: | ---: |
| C++ 257968fad3 | 249.47 | 233 | 215.72 |
| Fledge 46793075e0 | 89.97 | 83 | 70.14 |
| Fledge merged | 89.66 | 83 | 69.63 |

The small difference between the two Fledge builds is within run
variation. These measurements do not establish float performance or
editor compatibility. The remaining native match loop, registered
factories and protected reader still need their own switch.

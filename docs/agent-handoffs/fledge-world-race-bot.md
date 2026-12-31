# Race bot settings, steering and track queries

Base `bf2ab84142`, implementation `e467caadb5`. Shared progress from
`tools/fledge/progress.py` was 31.4% switched and 58.4% written.

## Source and callers

- `engine/bots/RaceBot.h` defines the limits, defaults, validation, line
  construction, progress and point queries, and the monotonic bot step.
  The common driver remains `engine/fledge/race_driver.fdg`.
  `game/race_bot.fdg` supplies the records and adapters, including a real
  18-value settings array in place of the old in-place memory stub. Line
  construction copies point values, as in the header. Rejected decisions
  do not update the bot state.
- Both `game/drive_setup.fdg` and `game/vehicle_files.fdg` consume the same
  eleven named settings from the validated vehicles section, matching
  `engine/mechanics/VehicleConfigured.h`. Grid and actor race loading keep
  the car steering override. `vehicle_systems` and `vehicle_host` both call
  `race_session_inputs`, which supplies standings and the other drivers.
- `prepare` packs coordinates once into a sized array and binds the settings.
  `step_prepared` keeps mutable scratch local. A session can share the
  inputs among drivers for a single step. The integrator owns this call
  site in `race_session.fdg`. Never retain a prepared view across restore.

## Evidence and outstanding integration

- 7/7 in each numeric mode with the pinned 7e23e18aa9 interpreter,
  `tests/fledge/modules/race_bot_test.fdg` and `race_restore_test.fdg`.
  The grid match actually starts a bot in the second seat and checks its
  decision tick. Other tests exercise the actor settings reader, invalid
  and duplicate decisions, unsigned hints, windows and wraparound.
- The initial native probe matched for ordinary hints. Trying UINT32_MAX
  exposed FDG1017 in the existing library at race_driver line 99. The
  driver now reduces the unsigned value modulo point count before
  narrowing the result to int. The prior order overflowed.
- Ran `python3 -B tests/tools/fledge_race_bot.py "$BUILD_ROOT/perf-arm-OFF" --legacy-hint`
  with FLEDGE and TMPDIR set. The probe compiles a small standalone module
  with the real driver and game wrapper, extracting only required types
  and constructors from the vehicle and record modules. It checks the
  original library's FDG1017 before comparing with the equivalent reduced
  hint in C++. Each of 1,024 decisions also checks progress and placement
  via a combined bit digest. The results matched, fixed
  `76641b8ba40c6db3` and float `0c926092d67310e6`.
- Nine alternating Release samples on a four-point track gave medians
  of 0.335 ms C++ versus 0.527 ms standalone in fixed, and 0.269 versus
  0.542 ms in float. Standalone was slower in this probe. It reuses the
  same immutable inputs throughout and does not measure a whole match.
- No shared generated files changed. Regenerate the shared driver,
  rebuild the native library and repeat the comparison **without**
  `--legacy-hint` for direct UINT32_MAX parity. Check full racing timing
  after session integration before deciding Ready. No Ready entry here.

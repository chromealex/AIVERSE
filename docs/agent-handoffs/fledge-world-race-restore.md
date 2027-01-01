# Road Circuit save before the first tick

Implementation fcc533fe45.

Base `927c147a29`. Latest shared progress 31.3% switched and 57.4% written.

## Failure and change

The original `engine/vehicles/VehicleRace.cpp` lines 147–151 and
`game/persistence.io_race` both checked the session whenever loading.
`game/drive_setup.race_of` installs the empty race. Only the first call
of `game/driving.tick_driving` starts it and registers its racers.
`race_session.valid2` requires a course with a populated route, through
`race_course.valid` and `objectives.sound_route`. At tick zero the
apparently corrupt record is the one the writer just produced.

For an unstarted race the Fledge reader now requires the exact bytes
produced by the same archive fields for `vehicle_race.new_race_state()`.
This also checks the raw phase byte before enum conversion. Validation
for active races still requires a valid session and matching racer counts.
The archive layout and writer did not change. No C++ changes.

## Checks

Before the fix a two-car test returned `corrupt module state` on load,
and the direct empty record test also failed. In the final revision all
three `race restore` cases in `tests/fledge/modules/race_restore_test.fdg`
passed with the pinned interpreter in both fixed and float. One additional
case using the same verification helper with `headless_project.open` on
the installed road_race project and seed 7 passed in each mode. The helper
compares ticks 1–3 following a shared snapshot, a serialized restore and a
fresh serialized restore, including byte-exact re-save. It also loads a
started race. Negative cases include truncation, changed phase, nonempty
timing, winner, started flag and wrong racer counts.

No native rebuild here. The original C++ reader still rejects its own
tick-zero save. For compiled acceptance run the standalone CLI on road_race
with `--seed 7 --cow-snapshots --verify-restore-at 0 --verify-restore-ticks 3`
in both modes. Keep the native comparison for later checkpoints.

# Mechanics520 physics actions

Implementation 31525e7606.

Base `60fc6154bf`. The latest integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 55.6% written.

Compared `libraries/include/nemilib/mechanics/project/PhysicsBindings.h`
and `PhysicsActions.h` with `engine/mechanics/PhysicsFields.h` and
`tests/libraries/mechanics520_actions_tests.cpp`. The project installer
calls `game/workshop_physics.install` once with normalized bindings,
then `actions`. Repeated rows preserve the first value. Each v1 schema
is registered only for a valid live binding. Command admission and
the project cursor stay with the shared workshop owner.

The six actions retain target ownership, mutual exclusion, mobility
checks and the planar restriction. `magnets`, `resonance` and `umbra`
supply the numeric policies. A rising response flips the source pole.
A hold extends the existing stun by one tick without shortening a
longer lease. `units.move_to` and `units.stop_moving` bracket GameCore
movement, leaving collision, speed and routing with their existing owner.

The pinned compiler accepted
`tests/fledge/modules/workshop_physics_test.fdg` with `fledge check`.
Cases use the authored workshop map and rules, all six actions,
the 160 Hz crossing, blocked targets, save and restore of a grip, stale
targets, invalid archive bytes and absent or repeated binding rows.
Expected component sizes are 25 and 10 bytes for magnet and grip, 32
and 21 for resonator and drive, 104 and 9 for projection and hold.
The targeted in-memory run with `fledge test --interpret --filter "absent, invalid"` passed the sparse bindings and missing movement case (1 passed, 234 skipped). Remaining runtime checks are deferred during the build pause. Run
`python3 tools/fledge/module_tests.py workshop_physics`, then compare
the native action replay and checksums with the combined project module.

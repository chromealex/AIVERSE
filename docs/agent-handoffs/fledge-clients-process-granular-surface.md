# GRANULAR Surface placement and gravity

Implementation 4e9761e99b.

Base `bbe0a29168` on `codex/nemi-dec29-port`. The last integration
measurement with `python3 tools/fledge/progress.py` was 31.3% switched
and 55.7% written.

Compared the library's `GranularSurfaceField.h`, `WorldProcessGravity.h`
and `WorldProcessesNativeModule.h` with
`engine/fledge/game/process_granular.fdg`. The existing installer chooses
one `granular.settle` callback. On a sphere it reads the current Surface
each tick, resolves the field owner's Transform, samples
`process_gravity.at`, converts the acceleration using `process_frame`
and calls `local_pull.falls` with the native 1/100 dead zone. The
existing `advance_with_direction` stages all sources and grids and
refuses the whole tick when an enabled field cannot be placed.
The flat path and two persistent schemas are unchanged.

`surface_cell` and `surface_patch` read a vertical section. They use
`planet_sites.column`, the canonical projection and resolved body check.
Patch dimensions are bounded to 32 by 32 and 1024 cells. The caller
supplies the origin, cell size in centimetres and lower clearance in
centimetres. Neither read touches soil or terrain corners.

The first check caught an immutable fixture Transform, fixed by making
the local mutable. Pinned `fledge check` passed. Interpreter results
in fixed and float modes were identical.

- `tests/fledge/modules/process_granular_surface_test.fdg`, filter
  `process granular surface`, 4/4 passed per mode (164 filtered).
  Reproduced the 3 by 3 seam fixture and attract, repel, disabled and
  invalid-origin cases from `tests/world_processes_gamecore_native_test.cpp`
  using live PHYSIS fields. Also checked missing Surface, absent second
  Transform, source rollback and disabled-field behavior.
- `tests/fledge/modules/process_granular_test.fdg`, filter
  `granular grids take`, 1/1 passed per mode (257 filtered).
  Flat match save, restore and rollback checksums matched.

Source comparison only for native C++. No builds or full planetary match.
The integration owner handles suite admission. Next verify planetary
save and replay through the combined installer after the build pause.

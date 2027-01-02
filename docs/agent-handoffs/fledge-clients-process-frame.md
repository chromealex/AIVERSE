# World process surface frames

Implementation 0e575dac58.

Base `950c732b60`. The last integration measurement with
`python3 tools/fledge/progress.py` was 31.3% switched and 55.7% written.

Compared `engine/world/WorldProcessSurfaceFrame.h` with
`engine/fledge/game/process_frame.fdg`. The adapter accepts body-local
simulation positions. With no Surface, `frame` returns the identity
directions, body and cell -1. On a sphere it checks the original Q16
body index before the canonical lookup can clamp it to an existing
body. It rejects missing tables, out-of-bounds positions, empty bodies
and the body center. The existing `game/surface` owner supplies the
cell, up and face tangents. Use `local` and `simulation` on vectors.
`same_body` compares the indices. `distance` uses XZ length on a plane
and the surface owner's ground distance on a single body.

The first check caught a shared mutable body in the too-many-bodies
fixture. The fixture now clones each entry. The pinned compiler passed
`fledge check` and `fledge test --interpret --filter "process frame"`
on `tests/fledge/modules/process_frame_test.fdg` passed 3/3 fixed and
3/3 with `--feature float` (147 filtered each). The fixture uses the
six face centers, neighboring seam cell and second body from
`tests/world_processes_gamecore_native_test.cpp`. It also checks
plane distance, tangents away from the face center, the inclusive
2048 bound and an unused body band.

No native build, PHYSIS sampling or full match run. Next integrate the
adapter into gravity and related world-process callers, then run the
native GameCore planet tests after the build pause.

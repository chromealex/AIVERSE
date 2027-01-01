# fledge-apps, stage 50: changes of roads in the editor

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-project-steps.md, target `6.0.0`.

- `engine/fledge/road_edit.fdg` snaps points, cuts edges, draws roads (straight, smooth, Bezier) with their branches and bridges over
  water, moves and removes. It works on the network of `road_net.fdg`, whose lines and checks it uses; `road_net` and `road_rows` only
  made some of their functions public.
- `engine/fledge/RoadNet.cpp`: `roadChanged`, one call for a whole operation. `apps/editor/core/RoadOps.cpp` (709 lines before, 457 now)
  reads the arguments, keeps texts, bays, entrances and bridges of the edges, and registers the operations.
- `lane_at` and `cubic` had no callers in C++ either; they are kept.

Two faults of the C++ before are gone:
- A road that crossed water got up to eight bridges without length at its start, because its length was counted only up to the far bank.
  Now the piece over water becomes a bridge, as docs/roads.md says.
- `fromLanes` / `toLanes` for an end that lands elsewhere read outside the list of edges (a crash). Now it is an error with a text.

Results (Linux container, GCC): 6300 random operations on 450 maps through `Workspace::call`: same answers and errors as the C++ with
these two faults corrected. `tests/fledge/road_edit.cpp` has the digest (2905be167814fea3). Best times before and now: a road on an empty map
0.90 and 0.69 ms, a smooth one through 5 points 1.50 and 1.13 ms, on a map with 200 roads 4.9 and 4.5 ms; cutting, moving and removing there
4.1-4.2 and 4.2-4.3 ms, nearly all of it the shape of the whole network for the answer.

NOT RUN: the full build and CTest of this stage, float numbers, WebAssembly, MSVC, macOS.

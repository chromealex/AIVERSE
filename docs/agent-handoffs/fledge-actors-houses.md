# fledge-actors — stage 16: moving parts of buildings

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/actors.md.

- `house_panes.fdg`: where a building stands, boxes of its openings, halves of doors and windows, doors and floors of lifts, their picture, cells of the
  mesh of ways. `lift_passage.fdg`: the free space in the door of a lift, who gets through, riders. `room_sight.fdg`: rooms one sees through doors.
  `building_route.fdg` got the way over the stairs, `lift_frames.fdg` the packet of an order.
- `engine/buildings/BuildingBoxes.h` and `BuildingRoomSight.h` declare them; the owners of doors and lifts keep their maps, the calls to `SpatialWorld` and
  to the graph of changes, because those wait for the ECS World. `BuildingLiftCommand` lives in `BuildingLiftCommandWire.h` now.

Checked on Linux, gcc, against the headers of buildings from this stage and the rest of the engine from before: `tests/fledge/house_panes.cpp` gives the
digests of the C++ before in both kinds of numbers; `building_modules_test`, `building_lift_authored`, `building_lift_authored_collision`,
`building_lift_authored_ecs`, `building_authored_world_test` and `examples/world/runtime-building` (also with `--lockstep`) pass.

NOT RUN: a full build and the tests of the merged tree (main port thread), WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: the rest of `engine/buildings` that has no ECS World in it (graph of rooms, routes of changes, pieces of broken buildings, models of lifts).

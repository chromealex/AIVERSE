# Handoff: what was left of the roads, in Fledge

2026-12-29, branch `claude/project-thread-5t7520`, landed in `claude/project-thread-85kgdi`.

## Done

- `road_rain.fdg`: the wet film, puddles, the height of a road under a wheel (tiles in two lists instead of a map).
- `road_stuff.fdg`: the look of the 25 materials of roads, the seven of their bridges, the sizes that the generator of bridges can build.
- `road_lines.fdg`: a sample, the nearest place and the deck of one road, over `road_net.fdg`.
- `engine/roads/fledge/` calls them.
- Helpers of `RoadNet.h` and `RoadKit.h` that nobody called and that are in Fledge already are gone: `roadBezier`, `roadBezierScalar`, `roadBayWidth`, `roadLaneOffset`,
  `roadLanePoint`, `roadStripPolygons`, `roadFillPolygon`, `roadNormal`, `paintMargin`, `markUv`, `vergeSlot`, `roadkit::shape`, `roadSurfacePainted`.

## Checked

- `tests/fledge/road_view.cpp`, the old C++ and the new linked with the same rest, in both modes of numbers: 400 random networks with 750 decks, all materials, 40 bridges,
  300 sets of puddles and 400000 heights under wheels are the same bit by bit. So were the triangles of eight bridges and the heights of 20 random networks.
- `road_net`, `road_model`, `road_data`, `bridge_world_integration_tests` pass. Linux, linked by hand.
- A height under a wheel in a network of 400 tiles: 118 to 168 ns before, 70 to 121 ns now.

## Not run

Full build, tests with a device (`tests_script_commands`), a picture of roads in the rain, macOS, MSVC, WebAssembly, iOS, Android.

## Next

What is left in `engine/roads`: the types with their small accessors, rows between them and Fledge, and `RoadView`, which owns models, textures and buffers of the
GPU and swaps them between frames. They move with `render::Model` and the device.

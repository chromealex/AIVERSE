# Fledge port, area sim: houses, structures, bridges

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-growth.md.

## Done

- `box_house.fdg`: houses made of boxes, by hand, for both numbers of the simulation.
- `house_kit.fdg` (types), `house_mesh.fdg` (mesher), `house_rooms.fdg` (graph of a building with rooms), `house_feature.fdg` (its meshes), `house_hull.fdg`
  and `house_facade.fdg` (structures), `house_outside.fdg` (outside of a house made of boxes), `house_bridge.fdg`, `house_rows.fdg` and `house_told.fdg`
  (the way to C++). They were made with `tools/fledge/translate.py` and then split; the mesher is written by hand.
- `engine/fledge/Houses.cpp` with `HouseRows.h` is the C++ side. `engine/toolkit/*.h` keep types, names, JSON readers and declarations;
  `BuildingInteriorGrammar.h` and most of `archon/` are gone.
- How big meshes cross without copies is in `docs/fledge/translate.md`.

## Checked

- Old and new code on random input, bit for bit: houses from boxes 896 of 896, buildings with rooms 896 of 896, structures 535 of 535,
  bridges 1792 of 1792.
- Linux, gcc, release: all 26 tests of buildings and bridges that were built pass (`fledge_houses`, `library_building_*`,
  `library_bridge_generator`, lifts, modules, the authored world, bridges in the world, the falling building). `vivid_motionweave_bridge` was not
  built.
- Times: `docs/fledge/sim.md`.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

Still C++ in `engine/toolkit`: pictures of surfaces and signs (`BuildingSurfacePattern.h`), lifts and ways in buildings (`BuildingCirculationRuntime.h`), the JSON
readers of styles, recipes and specs, the caches.

## Second stage: surfaces, signs, lifts, ways

- `house_surface.fdg` makes the heights of a pattern once for a picture (the C++ made them anew for each neighbour), `house_sign.fdg` writes signs.
- `building_lift.fdg` has the rules of a lift, `building_route.fdg` the way through rooms. `BuildingLiftController` keeps the cabin in its ECS component.
- `tests/fledge/building_lifts.cpp` has the digests of the C++. 2416 pictures of random arguments were equal byte for byte.
- Linux/gcc: 18 of 18 CTests of buildings passed (`ctest -R "fledge_houses|building"`). Not run: the whole suite, other systems.
- `BuildingRouteExecutor.h`, the readers of styles and the caches are still C++.

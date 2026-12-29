# Fledge: pieces of planets, turns, lamps, free places

Area sim of the move to Fledge, 2026-12-29.

## Done

- `planet_tiles.fdg`: which pieces of a planet the physics holds, what an edit of a cell touches, digging, the triangles of a piece with and without detailed snow.
  C++ side `engine/fledge/PlanetTiles.*`.
- `entity_turns.fdg`: whose turn it is to work in a tick (also for the regions of EVOLVE). C++ side `engine/fledge/EntityTurns.*`.
- `car_lights.fdg`: lamps and tyre marks. C++ side `engine/fledge/CarLights.*`.
- `smart_places.fdg`: free places of things, with `stock.fdg` and `whereabouts.fdg`. C++ side `engine/toolkit/fledge/SmartPlaces.*`.

## Checked

- Old and new C++ side by side on random numbers, fixed and floating point: equal bit for bit, the triangles for the physics too.
- `tests/fledge/planet_pieces.cpp` keeps digests of the old code (without the triangles, which need the physics library).
- Times: `docs/fledge/sim.md`.

## Not run

`world_processes_planet_host_test`, the whole engine, the whole test suite, macOS, iOS, Android, Windows, WebAssembly.

## Next

The fight of a scenario, crowds, the parts of PHYSIS that are joined to the ECS. Parts given away: the list of free parts of the project.

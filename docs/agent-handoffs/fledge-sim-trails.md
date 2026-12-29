# Fledge: traces of those who move, things of circuits, regions on the ground

Area sim of the move to Fledge, 2026-12-29.

## Done

- `trails.fdg`: trackers leave traces in cells of IMPRINT, on the plane and on planets. `imprint.fdg` has `sound()` for a cell.
- `switches.fdg`: switches drive nodes of CIRCUIT, things run from them.
- `region_places.fdg`: rectangles of EVOLVE, the observer nearest to one, offsets and ways on the ground of planets, the drift of water between cells.
- C++ sides: `engine/world/ProcessTrails.h` (the components moved there from `nemilib/world`), `engine/fledge/RegionPlaces.*`.
- The systems check first and then write where the world keeps the components: no copies, no sorting.

## Checked

- Old and new C++ side by side on random worlds, 6 groups: 9200 cases of each in fixed point and in float, equal bit for bit.
- `tests/fledge/trails.cpp` keeps digests of the old code. Times: `docs/fledge/sim.md`.
- The drift of water lies inside of the step of nutrients: compared with the old lines, not through that step.

## Not run

The old tests of forests and World Processes, the whole engine, the whole test suite, macOS, iOS, Android, Windows, WebAssembly.

## Next

The parts of PHYSIS and of forests of planets that still call no Fledge.

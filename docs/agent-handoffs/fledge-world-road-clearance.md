# Road fill and map clearance

Plan 40e1180bb5. Implementation 5b0b7928a6. Baseline 370edd0ffa on 6.0.0.

The road helpers named in the switch map had already gone. The new road_clearance module covers the centre crossing and lane rules from RoadNet.cpp and RoadNet.h before 400e739ece, including the concave notch, reverse winding, clipped rows and five lane types. TrafficNet still uses road_rows.cells_inside and road_net.for_cars.

Removed the unused width-based MapWays mapRoom overload, its core export and both map_steps distance routines. MapGrid already uses MapCells for both flat maps and planets. No change to the live path or to script extension points.

## Checks on Apple arm64

- Compared both C++ entry points compiled with clang++ -O3 against the same Release Fledge archive. The test fixture in tests/fledge/modules/road_clearance_test.fdg reproduces the flags, obstacles, slopes, clipped bounds and neighbours. All 16,384 bytes matched on every comparison, including untouched bytes. Stored the old rolling checksums in that test.
- Median nanoseconds per call across 21 alternating pairs of 20 calls after warm-up, with the old closed mask already supplied. Full flat queue 365841 to 54643, full rectangle 332497 to 54568, clipped rectangle 65125 to 10618, wrapped neighbours 149185 to 124239. These compare algorithms, with no additional runtime gain claimed from deleting unused code.
- python3 tools/fledge/module_tests.py road_clearance grid_host project_grid passed. map_cells.fdg passed 4 tests. The locked float fixture passed 14 including imports.
- Linked tests/fledge/map_grid.cpp and traffic_net.cpp with the edited MapWays.cpp and existing Release libraries. Both matched their original C++ digests. Full engine rebuild and GPU tests were outside this CPU-only change.
- Baseline progress 31.4% switched and 59.8% written. Regenerate the shared exports through land.sh. Next check project camera loading against native failures before retiring its unused header.

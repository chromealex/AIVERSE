# Planet terrain height and bank rollback costs
World, claude/project-thread-85kgdi.
Implementation beeacf621e.


Compared engine/game/Surface.cpp and MapGridSphere.cpp with surface.fdg and map_grid_sphere.fdg. Compute the first corner per row, widen gradient arithmetic before squaring and reuse all four samples. Keep unused columns on narrow bodies unchanged. The transaction in process_banks.fdg already holds the immutable original surface. Split the mutable crossing payload out of the full grid codec and restore the old binding separately, preserving the complete public snapshot layout.

Built dedicated Release deterministic runners for examples/native/world_processes/planet-demo against 257968fad3 OFF and this checkout ON. Only the Fledge installer differs in project sources. A C++ probe linked with the reference runner libraries gave 442869848885646644 over 528 triples (height, level, slope). planet_height_rows_test.fdg matched it and checked the formulas independently in fixed and float. Three process_banks tests including rejection and rollback passed both modes. module_tests.py planet_height_rows process_banks grid_host map_requests passed. No hardware graphics tests.

tests/tools/fledge_headless_processes.py passed all four cases before and after the edit, including byte-identical AVS5 archives, bots, restore checks and both directions of cross-loading. tools/fledge/headless_speed.py on each prepared case, six alternating runs, 2400 ticks, seed 1, one worker. Original banks took 232 ms vs 164.5 native. After the fix native to Fledge in ms:
- demo 33 to 26, 89d8f705059f9cc4.
- banks 169.5 to 126.5, 9eb3afbb0a4d2256.
- forest 106.5 to 34, 39c26a8aa14ed4e3.
- grass 102.5 to 30, 19c56df0613c6599.

The short 120-tick demo originally took 2.566 ms vs 2.404 native, estimated from the printed realtime multiplier over ten pairs because sim rounds to integer milliseconds. Repeated after the fix, 2.039 vs 2.424 ms. Standalone float before this edit passed the planet acceptance fixture, a9657310208d75d1. Float cross-loading and timings remain open. 31.3% switched, 58.0% written. Next select the deterministic project automatically without the optional physics host.

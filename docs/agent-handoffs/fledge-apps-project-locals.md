# Project file locals and integrated standalone checks

Base 7e61aefff2. Implementation 80cbdfc85d. Project hooks now read
scalar lists, const attributes, literal record settings and named helper
references. Missing scalar results become nil. The loader binds imports
through the existing module cache, requires explicit slots after require,
and refuses mutable records, aliases escaping to state, arbitrary calls,
nested tables and inline methods in a settings constructor. These still
need native Lua. No new native entry point or generated runtime wrapper.

Compared Script.cpp registrations, save state and event delivery against
the original 257968fad3 runners on ARM64 Release. Fledge 7e23e18aa9.
tests/tools/fledge_project_hooks.py with --repeat 8 --seconds 60
passed for all five scripts in fixed and float (the latter with
--different-float-builds). This checks script logs, checksums, exact saves,
bot data, restore and playback. The settings case ended at f5331658819c5d45
and 108aaa0d81dc2c79 respectively. Median simulation loop in milliseconds
on 1200 ticks went from 111 to 46 fixed and 110 to 48 float. The other
four script cases also improved. Float rejects replay from a different
build in both directions and accepts its own.

## Integrated checks

* Desktop AUTO and float headless-only rebuilt. All 108 fixed checksum
  rows matched the original C++. On 11000 Income ticks headless_speed.py
  measured 17 to 8 ms without slower steps.
* The first module_tests.py lists incorrectly included nonexistent
  ecs_world_test and mechanic_plan_test. Repeated with the actual tests
  importing those modules. All 14 passed. Staging those 14 together,
  fetch --locked then fledge test passed 450/450 in each mode. A float
  literal precision warning remains.
* On the previous standalone versus current standalone, 12 rotating
  pairs on 4800 ticks gave Skirmish 213.5 to 213 ms, Libraries 221 to
  219 and Strategy 221 to 221.5. Rechecked Strategy on 48 pairs, 223
  to 222 ms and 34.846 to 34.740 microseconds per step. Against rebuilt
  Release C++ Strategy the current loop went from 629 to 223 ms.
* See fledge-world-process-copy-runtime.md for the original comparison.
  Repeated against both new executables with the same project and the
  original optimized registration. Float also matched C++ on 120, 300
  and 1200 ticks including saves, bot sidecars and replay bodies.
  Cross-build float playback was refused as required. Using
  headless_speed.measure and compare on eight pairs, seed 7 workers 0,
  1200 ticks, fixed 103 to 40 ms (6e4f3b434c968df5) and float 105 to
  40 ms (703ffdad862165b0). These are loop times, not summed tick probes.
* Initial CTest results were 31/32 desktop and 16/17 float. The same
  copies test assumed the old target existed after adding a source.
  Reproduced by delaying the addition past the timestamp boundary.
  CONFIGURE_DEPENDS correctly regenerated with selection OFF. The test
  now invokes the pinned factory guard directly on the changed inventory
  and verifies the new selection separately (6068da8854).
  The isolated failed case passed on rerun in both builds.

Progress 31.4% switched, 59.3% written. No files reclassified.
Next close the remaining project callback and native registration gaps.
Keep OFF, custom extensions and protected hosts until equivalent paths
are available. See the ECS journal and JSON prefix notes for core limits.

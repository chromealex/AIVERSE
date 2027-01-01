# Standalone project selection for edited Income ticks

Base 2632137682. Registration fd80f5df40, implementation edfa51117e.
Previous AUTO rejected a local Income project after adding one state
increment to its Lua twin. That case first failed as OFF in
tests/tools/fledge_headless_copies.py. The new selector still requires
the complete unmodified C++ version 1 registration, implementation and
exact directory layout. With a pinned compiler it reads the edited
source as data through tools/income_catalog.fdg. Check the restricted
single-tick grammar, Lua local limit and actual module binder without
calling the hook. Bind the raw source hash in the build guard.

Use --compare-income with the original C++ Income executable and the
standalone runner. Both reported the same first-tick mismatch with
amount 589824 vs 589825. Changing the increment while preserving the
timestamp failed the build guard. Reconfiguration with float accepted
the new value. The tests reject unknown locals, too many locals,
top-level loops, unsupported calls, custom C++ and mismatched modules.
The previous 16 project selections also passed. Offline kits retain
the existing exact-copy policy. A new kit with edited source validation
would need a checked binding stored by the producer.

## Integrated Mac arm64 checks

Used the 257968fad3 Release reference and the original Income registration
linked as in [the previous comparison](fledge-apps-income-copy.md).
In the fixture add zero to s.v.amount before fx.raw to force the loaded
hook path. Run --lua-twin-parity --require-twins --quiet --seed 37
--twin-ticks 11000. Compare exit, JSON, stderr and rotate the runners
after one warmup, eight measured pairs. Median process times in ms

- Standalone C-only build before the GridLinks changes 84.934 native,
  45.047 Fledge. Incrementing the raw field at tick one to force
  divergence took 16.844 and 5.496. The Income CLI suite also passed.
- Integrated desktop standalone 70.695 native and 43.226 Fledge,
  17.371 and 6.408 for divergence. Ordinary simulation timing with
  headless_speed.py --seconds 550 --repeats 8 gave 17 and 8 ms,
  same checkpoint logs and final checksum e76bcf28977906a9.

With all changes through 949bce7ac5 the 108 official match rows matched
the native reference. 32/32 selected CTests passed. On Skirmish with
1024 queries, seed 7, zero workers, clearance 1 and ratio 0.1, the
21-run medians including startup were 92.539 to 71.329 ms for paths
and 80.569 to 55.817 ms for navigation. Matching found, lengths,
waypoints, mesh, fallback and tile counters. Rounded hybrid query
average 0.023 to 0.016 ms. All 69 twin modules together passed
650/650 in each mode. module_tests.py passed graph_search, graph_regions,
graph_ways, cave_walkers, twin_global_values, nav_links, composite_planner,
path_workers, path_reuse and grid_host.

Progress 31.4% switched, 59.2% written. Five navigation headers now
have replacements, 427 lines waiting for remaining C++ callers.
Next extend admission to local helper and wrapper declarations while
keeping arbitrary top-level execution out of configuration.

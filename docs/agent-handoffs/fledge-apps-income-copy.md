# Standalone Income project copies

Base 3e354a3022. Registration 6b919323e2, implementation d52320ebbf.
The example in examples/native/income declares createIncomeModule v1.
Its native state stores resource and amount. The Fledge owner in
game/resource_goal handles the same setup and per-player payouts.
Use the complete directory pin and the existing --sample validation
of composed rules, maps and project bindings. Also recheck the original
Skirmish factory in compiler-backed builds.

Before the change tests/tools/fledge_headless_copies.py observed OFF
for a local copy. With --compare-income and the two runners it passed
both shapes (with and without income.twin.lua), byte comparisons of
saves and AI sidecars, cross-load, restore and the previous 16 project
selections. Seed 7 checksum 4d9149d4965cd147. The test reconfigures
float for the second selector check. Both runtime binaries were fixed.
A preserved-timestamp Lua replacement stops the build. Changed twins,
typed registration and the wrong rules module select the native host.

## Integrated checks

C++ baseline 257968fad3, arm64 deterministic Release. For Income only,
compiled a registration for the unchanged Income.cpp with its original
target flags and linked with the original objects, libraries and link
settings. The linker warned about common-section alignment. The general
template oracle is the unmodified executable. See the accompanying
[benchmark record](fledge-apps-speed-c-only.md).

- C-only AUTO project build passed both input guards and the full
  fledge_headless_income.py suite against C++, including 20,000 operands.
- Merged desktop standalone build after ce615e9aad, 5ed9b1bad0 and
  00bfae0408 passed 32/32 selected CTests. First template run exhausted
  temporary storage. Rerun after space recovery matched all 108 rows
  byte for byte. Income 11,000 ticks, eight measured pairs, median
  loop 17 ms native and 8 ms standalone with the same replay signature.
- Across 21 rotated samples on Skirmish with 1024 requests, seed 7,
  --workers 0 --bench-clear 1 --bench-ratio 0.1, native, interim
  C-only and merged standalone median process milliseconds respectively
  were 92.286, 71.127, 71.280 for --bench-paths and 80.802, 56.233,
  56.427 for --bench-nav. Rounded hybrid query averages 0.023, 0.016,
  0.016 ms. Matching found, lengths, waypoints, mesh, fallback and
  tile counters. No claim of gain over the interim Fledge binary.
- 68 combined twin modules passed 647/647 fixed and float. Targeted
  module_tests.py passed composite_planner, path_workers, path_reuse,
  grid_host, twin_local_targets, graph_regions, graph_ways and cave_walkers.

Progress 31.4% switched, 59.2% written. Three navigation headers account
for 614 more lines ready for their callers. Keep the native host for
unported extensions. Next cover custom twin source admission with the
actual loader, preserving native handling of unsupported Lua.

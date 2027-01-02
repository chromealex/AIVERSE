# Embedded project module loading

Loader `d607f9a8be`, project inventory `ee8b7cb8df`, scalar syntax
`e43ac75280`, native cases `7ca205a57c` and AUTO `4dea57480c` on
`5b962c0033`.

Script.cpp sbRequire normalizes the source path before looking in
game.loaded. Top-level literal imports in game/project_hooks.fdg load
only from the embedded source graph. The reader registers each required
module once, in first-use order, preserving false and replacing nil with
true. A listed root is still executed separately. Scalar captures use a
separate sequential project_file frame in twin_tick.fdg. This avoids
the ordinary twin constant map keyed by name, so earlier closures keep
their own bindings even across a later local declaration of the same
name. Import aliases share one function value within the callback.
Mutable captures, dynamic require calls, table exports and cycles remain
outside this loader. Keep native fallback. Next compare library tables
and functions loaded during a callback against the native sandbox.

The project_callbacks (368), project_hooks (362), twin_project_constant
(355) and project_closures (356) suites passed in fixed and float, including
imported tests. The project_imports and wizard_catalog cases are recorded
in fledge-core-project-imports.md. CMake AUTO selected standalone for a
map importing an indirect dependency, then rejected a changed leaf with
its original size and timestamp.

Arm64 Release, original C++ `257968fad3` against standalone, fixed,
workers 0, seed 1. Run tests/tools/fledge_project_require.py and the
helpers, veto, timers, state and hooks drivers with --repeat 5 --seconds 60.
All 25 cases agreed on logs, checksums, save and AI data, cross-load
and replay. Median elapsed time after warmup improved 2.26x to 2.59x.
New cases in milliseconds:

| Project | Native | Fledge |
| --- | ---: | ---: |
| scope | 127.25 | 51.44 |
| nested | 126.99 | 51.70 |
| values | 126.28 | 51.30 |
| call | 127.34 | 51.46 |

Release CTest passed 27/27 in 244.43 s. The CI headless checksum
script matched all 108 native rows byte for byte (36 projects and seeds
1, 3 and 7). Progress remains 31.4% switched and 59.1% written.

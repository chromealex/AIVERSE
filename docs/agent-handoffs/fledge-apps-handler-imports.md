# Project imports inside handlers

Implementation `62240db825`, syntax `f1bb8ede78` and native comparison
`afddadc868` on `676382e5c4`. Compare Script.cpp sbRequire and
ScriptEngine.cpp addHandler, registration order and strict globals.

Resolve embedded literal paths only after reading all root chunks. A
module registered by a later root can be used by an earlier callback.
A delayed first load that would register new handlers or globals is
rejected before dispatch. Static validation checks the full dependency
graph, including imports inside library functions. The VM materializes
exports on demand. A session cache keeps function and table identity
across aliases and synchronous nested calls until the outer return.
Only immutable exports are admitted, so the cache can be reconstructed
after restore. Dynamic path expressions and mutable exports still need
the native fallback.

Fixed and float Fledge runs passed project_callbacks (372),
project_exports (356), twin_project_require (2), project_imports (362),
project_guards (362), project_state (361), including imported tests.
Release against original C++ `257968fad3` on arm64, fixed, seed 1,
workers 0. Run tests/tools/fledge_project_late_require.py with both
runners and --repeat 5 --seconds 60. Median wall milliseconds after
warmup, alternating execution order:

| Case | C++ | Fledge |
| --- | ---: | ---: |
| Shared function during nested damage | 132.22 | 54.31 |
| First import in start | 130.88 | 54.11 |
| First grid import in tick | 131.03 | 54.67 |
| Registered module returning false | 130.63 | 52.36 |

Together with the library, require, helpers, veto, timers, state and
hooks drivers, all 32 cases matched logs, checksums, save and AI data,
cross-load and replay. Speedup ranged from 2.25x to 2.58x. All 108
CI rows matched the saved C++ output byte for byte.
Release CTest passed 27/27 in 214.16 seconds, including the CMake AUTO
map that loads grid.lua from tick. Progress remains 31.4% switched and
59.1% written.

Next close the offline kit selection gap. Default.cmake currently skips
the registration checker for kits. At packaging time validate the exact
project through wizard_catalog.fdg. Bind the resulting digest of all
script bytes and per-map registrations to the trusted kit manifest,
then verify it before selection and on rebuild without a compiler.

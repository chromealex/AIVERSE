# Read-only project library tables

Loader `7e0fa87875` with syntax `f6620aa327`, VM `20d952a398` and
Release comparison `f2fa69aed1` on `f249d691a9`.

Compare Script.cpp sbRequire and the original Lua Lab scripts/lib/grid.lua
and util.lua. The library comparison copies both files unchanged and
loads them through new entry points, outside the compiled lab binding.
The loader admits named table exports with functions and literal fields,
including fx constants. The VM binds the table before capturing function
bodies, so one method can call a later one. Repeated imports within the
callback return the same table and functions. The loader rejects mutable
uses, and the VM checks writes to the underlying record.

Fixed and float Fledge runs passed project_callbacks (370), project_exports
(356), twin_project_methods (355), project_imports (362), project_guards
(362) and project_state (361), including imported tests. The interpreter
accepted all three source inventories through wizard_catalog.

Release arm64 against original C++ `257968fad3`, seed 1, workers 0.
Run tests/tools/fledge_project_library.py with both executables and
--repeat 5 --seconds 60. Median elapsed milliseconds after warmup:

| Case | C++ | Fledge |
| --- | ---: | ---: |
| Shared export identity and multiple returns | 131.42 | 77.37 |
| Cell conversion, map bounds, fixed point distance | 131.11 | 52.95 |
| Unit counts and selection by missing health | 134.07 | 55.13 |

Together with the require, helpers, veto, timers, state and hooks drivers
all 28 cases agreed on dispatch, checksums, save and AI data, cross-load
and replay. Wall time speedups ranged from 1.69x to 2.58x.
The CI script matched 108 native rows for 36 projects x 3 seeds.
Release CTest passed 27/27 in 218.37 s, including the expanded AUTO test.
Progress remains 31.4% switched and 59.1% written.

Keep native fallback for mutable or nested exports and calls to require
inside handlers. Next check delayed module resolution, including registration
after loading and replay with cached results.

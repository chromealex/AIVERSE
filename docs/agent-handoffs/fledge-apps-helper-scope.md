# Project Lua helper scope and callback references

Implementation `fe40dbb3b9` on `a0d7b8ef23` with syntax `202532642e`,
shared session `370a37b6e0` and native comparison `064b749c98`.

ScriptEngine.cpp executes files in order, stores the current Lua function
in addHandler and checks object identity before registering global on_*
handlers. game/project_hooks.fdg now binds local functions from the same
file up to the registration point. The VM's file node builds closures in
lexical order before event arguments are bound. A subsequent declaration
can shadow an earlier one without changing already registered handlers.
The same global can be registered explicitly twice. Only its automatic
registration is suppressed. A replacement global is still eligible.

The VM shares the closure list until the outermost project call returns.
The separate mixed host probe in fledge-core-project-closures.md failed
inside match_transfer.fdg:20 on game.damage. The original C++ Release
runner at `257968fad3` and standalone Fledge runner both executed that
path directly in scripts/closures.lua and produced 13, 13, 18 and checksum
`96056e7d6d6a6047`. The transient functions are cleared before save.

Fledge tests passed in fixed and float with project_guards (362),
project_callbacks (366), project_state (361), project_closures (356)
and twin_helper_syntax (355) including imported tests in each run.
Release tests/tools/fledge_project_{helpers,veto,timers,state,hooks}.py
passed all 21 cases with matching logs, checksums, save and AI data and
cross-runner load and replay. Wall time medians in ms for 60 game seconds,
seed 1, workers 0, five alternating pairs after warmup:

| Project | Native | Fledge |
| --- | ---: | ---: |
| closures | 132.08 | 57.36 |
| registered | 132.27 | 55.14 |
| reference | 132.04 | 53.81 |
| recursive | 134.21 | 53.77 |
| data | 162.33 | 87.46 |
| shadow | 132.90 | 56.69 |

Across all 21 wall time speedups ranged from 1.83x to 2.76x.

Release CTest passed 27/27 in 312.28 s. The CI headless checksum script
matched the saved C++ output byte for byte for 36 projects x 3 seeds.
Progress remains 31.4% switched and 59.1% written.

Keep native fallback for mutable file captures, arbitrary project imports
and unresolved global calls. Next compare the Lua module loader and the
source inventory in headless_rules with original require semantics.

# Project order, admission and damage hooks

Implementation `514c616cab` on `a62d917969`, including project parameter
binding `af17bf2405`, input projection `94abad363d` and the headless
oracle `0704cf47ff`. Compare ScriptEngine.cpp, ScriptCommands.cpp and
ScriptApi.cpp with game/project_guards.fdg and game/project_inputs.fdg.

- Accept the supported project Lua functions for orders, before_command,
  can_build, can_train, can_cast and before_damage. Preserve the difference
  between false, nil and zero, an optional refusal reason, and the original
  post-armor amount on error. Keep callback disablement in rollback state.
- A synchronous game.damage from start originally saw nil instead of 20,
  and the caller observed 20 and 1 instead of 21 and 21. Share the record
  arena while calls are nested and commit once on outer return. The nested
  fixture in tests/tools/fledge_project_veto.py now checks this case.
- Fixed and float Fledge module runs passed project_guards (362),
  project_callbacks (362), project_state (361), battle_bindings (395)
  and script_cooldowns (356) in each mode. They cover reentry suppression,
  failed admission without charges, retry, and restore of disabled hooks.

Release checks against original C++ `257968fad3` on arm64, fixed point,
seed 1, workers 0. Run tests/tools/fledge_project_{veto,timers,state,hooks}.py
with the native and standalone runners and --repeat 5 --seconds 60.
All 15 projects agreed on dispatch, final checksums, checksum traces, saves
and AI sidecars. Each consumed the other's saves and replayed its commands.
Median elapsed milliseconds after warmup, alternating runner order:

| Script | C++ | Fledge |
| --- | ---: | ---: |
| nested | 131.23 | 55.20 |
| orders | 130.27 | 58.94 |
| cast | 137.09 | 61.28 |
| damage | 132.43 | 55.52 |

Across all 15, elapsed speedup ranged from 2.21x to 2.56x. A separate
one-second probe returned 20 and 3 inside before_damage, then 21 and 21
in start, checksum `2c2a9d76443b67e4` on both runners.

Release nemi_headless CTest passed 27/27 in 251.81 s. The output of
.github/scripts/headless-checksums.sh matched the saved original C++
output byte for byte (36 projects, seeds 1, 3 and 7, 108 rows).
Progress remains 31.4% switched and 59.1% written.

The intermediate mixed runner failed a nested call in match_transfer.fdg:20
(FDG1008). The checks above cover the original C++ and standalone runners.
Keep native fallback for unsupported scripts and native extensions. Next
check local helper calls, module imports and shared references between
independent state roots before expanding AUTO selection.

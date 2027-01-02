# GameCore access and state in standalone matches

Implementation d0eddaf6a9.

Started after `8f6f1f1359`. Progress before this commit was 31.3% switched
and 56.9% written. This stage leaves native and generated files intact.

## Correspondence

* `engine/game/GameCoreAccess.cpp` is Ready. `game/core_access.fdg`
  supplies all 45 declarations by name, including command composition from
  `Native.cpp::nativeOpsAccess(All)` and `Prompts.cpp::promptCommandAccess`.
  It extends the sets for scripts, encounters, waves, regions, zones and
  the five resources split out of GameState. Unknown names fail setup.
  `match_run.add_core` attaches separate declarations to the actual installed
  systems and the command phase. Project systems retain their own identity
  even if a name collides. Wrapping a system for profiling or a twin retains
  its declaration. The system order and match serialization are unchanged.
* `engine/game/GameState.h` is Ready. The side roster, neutral resources,
  seat queries and slot-ordered copies use `sides.fdg` and `game_state.fdg`.
  `pools.fdg` supplies sorted index and packed lists. Region and wave lookups,
  player economy, fog, terrain, roads, lanes, rooms, trigger and resurfacing
  resources have corresponding game state records. Added the read-only
  settler roads lookup. All six ioByIndex specializations now share one
  implementation. A failed field callback drops the incomplete row, keeping
  previously completed rows as in C++.
* `engine/game/GameCore.h` stays outside Ready. The headless path has the
  scratch pools, batch state, command, query, gameplay and match hooks.
  Reject negative Fledge weapon slots and recipient indices before indexing.
  The native weapon query uses size_t and rejects a converted negative slot.
  Desktop GPU submission and device ownership, and desktop native code
  replacement are outside this headless step.

## Checks and boundaries

The initial tests exposed a partial component still present after truncation
and an out-of-range negative index in current_weapon_damage. The pinned
interpreter then passed `core access` 6/6 in fixed and 6/6 in float. Coverage
includes a generation replacement in the gather count, neutral vision, road
resource creation, declaration isolation, installed order and unchanged hash.

For the table comparison, independently expanded the C++ access calls and
compared the four sorted name sets of every system with the interpreter.
The initial reference digest differed. Rechecking each set directly gave
zero differences and a combined digest of 8846870997570491419. The test
keeps that reference using the GameCoreAccess.cpp order, unqualified game
types and qualified vehicle names. It includes the structural flag and
checks the ordered flag, stage and name separately.

The existing lab memory profile passed `fledge check` only. No profile,
native build or full suite was run. Actual write tracing and declarations
for host-specific extensions are separate from the core table. Next verify
the callers with the native access audit before deleting C++ declarations.

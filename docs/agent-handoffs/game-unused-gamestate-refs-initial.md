# game-unused-gamestate-refs — initial handoff

Branch `fix/game-unused-gamestate-refs`, base `main` at 9d23c4e3f2. Code commit: 8149918a13.

## Problem

11f2947310 (E1.3) and 81faf20f60 (E1.2) moved side economies and per-side match data from `GameState` into
components. 67 functions still start with a local `GameState` reference that no statement reads any more, for example
`engine/game/Traffic.cpp`:

```cpp
GameState& gs = m.state(sim);
```

Clang reports each one as `-Wunused-variable`; with `-Werror` the build stops:

```
engine/game/Traffic.cpp:136:16: error: unused variable 'gs' [-Werror,-Wunused-variable]
```

Seen in Linux CI with clang (address sanitizer build, 58 errors in `aiverse_game` and `aiverse_editor_core` before
ninja stopped). A scan of the whole tree finds 67 such declarations: `engine/game` (58 in 20 files),
`apps/editor/core/Workspace.cpp`, `apps/client/ClientActions.cpp`, `apps/client/ClientGamepadHost.cpp`,
`apps/headless/main.cpp`, `games/bunker-wars/native/bw-ai/BwAISkills.cpp`, `tests/tests.cpp` (4) and
`tests/tests_view.cpp`.

## Change

- The 67 declarations are deleted. One of them was the init-statement of an `if`
  (`engine/game/GameCore.cpp`): `if (auto* gs = w.resource<GameState>(); owner < sideEconomySlots(w))` becomes
  `if (owner < sideEconomySlots(w))`.
- No local that fed only these declarations is left unused (checked by a scan of each changed function).

`World::resource<T>()` is not a pure accessor: it notes the resource in the access audit and makes a copy-on-write copy
when the resource is shared. These functions therefore no longer note `GameState` in the access audit and no longer force
a copy of it. Simulation state and results do not change: nothing read the reference.

## Test

The build itself (clang, `-Werror`), plus `aiverse_tests` and the ECS guarded, wave, replay and parallel tests on the
change.

Linux CI (linux-clang, full build): pending.

## Not run

- Windows, macOS, iOS, Android, web; the Mac quick gate.

## Next step

Linux CI result; review; squash into main.

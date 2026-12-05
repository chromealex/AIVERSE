# The disabled simulation adapters compile again

PR pending.

## Problem
A project that turns simulation systems off with `packaging.engineModules` in `game.json` does not build on main. The stubs in `engine/game/disabled/` no longer match their headers:
- `Arsenal`, `Career`, `Commerce`, `Encounters` and `Traffic`: `setup` still takes `GameCore&`; the headers take `GameHost&` since 7550e98e2.
- `Arsenal::hash` has no `bool includeCadence` parameter; the header has it since 3429f0cdb.

I found no CI job that builds the client with a module off, so the drift was not seen.

## Fix
The six signatures in the five files. The stubs stay empty.

The `Encounters.cpp` line is the same as in draft #309, which also adds two new stubs to that file. This PR does not touch those.

## Not fixed here
With `fx` or `gamepad` also off the client does not link: `apps/client` calls `fx::ParticleSystem` (`stop`, `setWind`, `play`, `move`, `effect`, `define`), `fx::parseEffect` and `ClientGamepad::keyName` / `keyFromName` without a guard. That is a separate change.

## Tests
Engine at e171e29dc. Project: only `game.json` with `"packaging": { "engineModules": ["fx", "gamepad"] }`, so every simulation system is off.

✅ Windows, MSVC: `aiversebuild --target windows` builds. The packaged game runs 30 frames (`AIVERSE_EXIT_AFTER_FRAMES=30`) and exits with code 0.
✅ Web, Emscripten: `aiversebuild --target web` builds and links. Before the fix the five files do not compile.
❌ Web: the page stops with `Aborted(undefined)` after the pack is mounted. The cause is not known. The same project runs on Windows, so the stubs alone do not explain it. A web build of the empty project with all modules was not started for comparison.
⚪ gcc, clang, MinGW, macOS, Android: not built with modules off.
⚪ No test added: the fix is signatures only, and the build tree has no target that builds the client with a module off.

Code commit 9aff25658.

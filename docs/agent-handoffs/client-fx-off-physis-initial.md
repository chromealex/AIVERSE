# Web client without the fx module links again (PHYSIS nature runtime)

Base: main at 27dae8195f. Code commit 367b03b2b3 (`engine/world/PhysisNatureRuntime.h`).

## Problem

A game client built with `AIVERSE_CLIENT_WITH_FX=OFF` does not link on web and Android:

```
wasm-ld: error: lto.tmp: undefined symbol: aiverse::fx::ParticleSystem::stop(aiverse::fx::FxHandle)
```

and the same for `ParticleSystem::setWind`, `play`, `move`, `effect`, `define` and `fx::parseEffect`. `aiversebuild` (`engineModuleVars`) sets `AIVERSE_CLIENT_WITH_FX=OFF` for every project with `packaging.engineModules` and no FX resources, so such projects cannot be packaged for web.

`GameClient` always owns a `world::PhysisNatureRuntime` (`apps/client/GameClientMembers.h`). Its `update` and `stop` call the SpectraFX host (`PhysisNatureFxHost`: `init`, `update`, `updateTornadoes`, `reset`), which call `fx::ParticleSystem` and `fx::parseEffect`. Without fx the client does not set `Targets::particles` (`GameClient::natureTargets`, already under `AIVERSE_CLIENT_NO_FX`), so these calls never run, but they are compiled and referenced. Desktop clients do not show it: `aiverse_fx` reaches them through other libraries.

## Change

`engine/world/PhysisNatureRuntime.h`: the two fx blocks (in `update` and in `stop`) are compiled only without `AIVERSE_CLIENT_NO_FX`, the switch the client target already gets with fx off (`CMakeLists.txt`) and that `apps/client/ClientFx.h` uses for its stub. Audio, sky, vegetation and water wind are unchanged; without fx the flame/smoke/tornado counters stay 0, as they did at runtime.

Open for the owner: the engine header now names a client switch. Alternatives: a neutral engine macro set next to it, or the fx host behind an interface the client provides.

## Tests

No new test: the fx-off web build is the check.

Fork CI, Web (Emscripten 3.1.74), `-DAIVERSE_CLIENT_WITH_FX=OFF`, with the -Werror fixes of #326:
- ❌ main 27dae8195f (run 47657714899): the undefined symbols above.
- ✅ this branch (run 47657747825): links; the web smoke test passes.

Fork CI, Android arm64 native library (NDK), `-DAIVERSE_CLIENT_WITH_FX=OFF`, with #326:
- ❌ main 27dae8195f (run 47663523081): the same undefined symbols (`ld.lld`).
- ✅ this branch (run 47663525781): links.

Windows MSVC 2022, Release, `aiverse_client` with `AIVERSE_CLIENT_WITH_FX=OFF`: builds and links with the change (it also linked before, see above).

Linux x64 gcc, default options (fx on), PHYSIS tests (run 47660786309): 47 of 47 pass.

## Not run

macOS; an fx-off APK on a phone; a game with a PHYSIS map in an fx-off client.

## Next step

Mac quick gate on the merged tree.

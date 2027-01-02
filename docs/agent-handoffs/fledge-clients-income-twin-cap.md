# Income parity at capacity and PlanetDemo eligibility

Implementation d483a024bd.

Base `74b8899f5a`. The branch measurement before this stage was 31.3% switched and 57.5% written. Neither candidate enters Ready.

## Income

The [ipairs comparison](fledge-clients-twin-ipairs.md) verified the actual income source with uncapped stock. The [binding comparison](fledge-world-twin-api.md) found a difference in the two original code paths. `examples/native/income/Income.cpp` writes directly to the stock. `examples/native/income/income.twin.lua` uses `game.give`. In `engine/game/ScriptApi.cpp`, `gGive` calls `GameCore::addResource`, which clips capped stock to available storage. The Fledge equivalents are `game/resource_goal.fdg` and `game/twin_api.fdg` through `game/game_core.fdg`.

The new `tests/fledge/modules/income_twin_cap_test.fdg` imports the original file through `game/headless_twins.fdg` with twins required. At 20 Hz and starting stock zero, the first grant of five fits within capacity seven. On the second grant, the module can reach ten while the imported twin stops at seven. The headless comparison must report divergence after 21 steps, equal module fields, no hook errors and exit code 1. This regression passed 1/1 in fixed and 1/1 in float with the pinned interpreter. Both runs used a temporary staged package on the build volume.

The Fledge importer still reads the original Lua file. Before marking it Ready, supply an independent Fledge entry for the unedited example and preserve the ability to import real edited sources. Do not alias the twin to the direct-stock module, since this would mask the difference that the test verifies.

## Planet demo

The [compiled runner handoff](fledge-world-planet-runner.md) records four deterministic runs on the authored project and checksum `57583523a734be82` at tick 120. The factory in `examples/native/world_processes/planet-demo/native/WorldProcessesModule.cpp` already has a Ready entry. Its sibling `project_native.fdg` supplies the ordinary PHYSIS configuration. `PlanetDemoModule.h` also passes the forest physics authority when its CMake target links NEMI physics. `WorldProcessesNativeModule.h` admits that option only with the forest enabled and a linked single-authority host. `engine/fledge/game/process_module.fdg` currently refuses every `planetForestPhysics=true` request. Cover that branch, including restore, before marking the header Ready.

Linked the original Income.cpp and its registrar against the native headless objects. Two initial fixture extraction attempts failed to materialize valid project files. With the three exact JSON literals and the original Lua file, both compiled runners returned 1 and reported the same first divergence at 21, empty differences and equal module state. JSON key order differed. No new planet run or generated code changes.

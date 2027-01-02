# PHYSIS in standalone actor matches

Branch `codex/nemi-kit-check`, base `08b7a2b890`, implementation `4ef2350061`. Plan `docs/fledge/world.md`, manifest `docs/features/fledge-world.json`. Last shared progress reading 31.3% switched and 58.4% written.

## Native order and Fledge owner

`apps/headless/ActorRunner.h` calls Simulation::setup in both the main and verification matches. With NEMI_SIM_PHYSIS enabled, `engine/sim/Simulation.cpp` calls `engine/physis/PhysisAutoInstall.cpp` after module setup and before sealing persistent ECS. The standalone Fledge actor path previously skipped that call. In a native comparison the old Fledge executable accepted five invalid maps for which C++ rejected a non-object block, non-boolean autoInstall or missing grid/climate.

`engine/fledge/game/nature_setup.fdg` now takes the run and map book, obtaining the world directly from the run. `game/match_setup.fdg` uses that signature for grid and shared matches. `game/headless_actor.fdg` calls it in arena for maps with a physis key after actor setup and before finish_setup. No new climate solver or duplicate system for shared matches. The existing field_changes.auto_install owns validation, enabled/autoInstall and authored tracking. The existing persistent ECS and moment paths carry the data through saves and rollback.

## Verification on macOS arm64

`tests/fledge/modules/actor_nature_test.fdg` sets up loose game.json, rules.json and map.json. The actor map uses two players, a static floor and optional 4 by 3 climate. Keep JSON field order as in the fixture. Ran both native numeric modes with the following arguments for each map.

```sh
"$HEADLESS" --project "$PROJECT" --seed 1 --max-seconds 1 --verify-restore-at 0 --verify-restore-ticks 3 --save-at 0 --save "$SAVE"
python3 tools/fledge/module_tests.py actor_nature headless_actor
```

The native tick 20 checksums below matched Fledge. The four enabled tick-one save SHA-256 values in the test were computed from the C++ archives. They matched exactly. Reopening those Fledge saves yielded the same tick 20 results.

| Map | Fixed | Float | Fixed / float bytes |
| --- | ---: | ---: | ---: |
| No block | 4748298846710507892 | 13526628519184427948 | 1625 / 1632 |
| Climate | 6645755463259976445 | 6457937612525747556 | 3505 / 3508 |
| Tracked climate | 7287474529877159297 | 11127322652693447720 | 3553 / 3556 |
| Disabled | 16288340945376992812 | 9177085183598764676 | 1625 / 1632 |
| Manual | 9147383356573121585 | 10484837938932874969 | 1625 / 1632 |

Both module invocations passed. The focused actor nature tests passed 3/3 in fixed and 3/3 in float on pin 7e23e18aa9. No changes to native files, generated code or weather kernels. No complete native PHYSIS suite, packaged Fledge executable, or non-Apple platform run here.

## Timing

Measured the fixed Fledge CLI in memory with the same arguments, using time.monotonic around the complete CLI call. For the no-block control, ran 12 calls each using the old and new headless_actor implementations with the same other dependencies. Skipped the first two in each series. Median 509 us before, 492.5 us after. A separate four-call series per map with one warmup gave medians of 510 us plain, 900 us with climate and 915 us tracked. These are short local checks including setup, validation, save and verification. They do not predict large-map timings.

Next exercise a streamed arena with active storm fields through the compiled carrier and the actor authority. This comparison used the default PHYSIS-enabled simulation and an unstreamed arena.

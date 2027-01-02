# Collision content after PHYSIS map setup

Branch `codex/nemi-kit-check`, base `a9193ba27a`, implementation `3a32b68f59`. Plan `docs/fledge/world.md`, manifest `docs/features/fledge-world.json`. Last shared progress reading 31.3% switched and 58.4% written.

## Setup order

In `apps/headless/ActorRunner.h`, `Simulation::setup` finishes the module, then PHYSIS installation, then ECS sealing before opening collision content. On an invalid streamed climate map, the old Fledge runner opened both the base and adjacent pack before rejecting the climate grid. `tests/fledge/modules/actor_stream_nature_test.fdg` reproduced two opens instead of zero in fixed and float. The native error for chunkCells 2 was `PHYSIS grid bounds: chunkCells`.

`engine/fledge/game/headless_actor.fdg` now separates creating the match from assigning the world source. It uses the actual land selected by actor setup, avoiding a second JSON parse to guess the reader. Both standalone and mixed projects finish setup first. The ordinary and authority entry points keep their existing signatures. The initial and verification worlds share one reader and open two sources total. Invalid setup opens neither source.

## Native comparison

Used arm64 C++ headless in fixed and float with the exact ordered project fields in actor_stream_nature_test. The asynchronous collision file contains the two bytes `{}`. The 4 by 3 climate grid has a tracked hurricane. The second version also requests 4-cell climate streaming and one anchor. Ran the loose map and then the independent split fixture from `tests/tools/fledge_headless_actor_content.py` with a damaged loose cell.

```sh
"$HEADLESS" --project "$PROJECT" --seed 1 --max-seconds 1 --verify-restore-at 0 --verify-restore-ticks 3 --save-at 0 --save "$SAVE"
python3 tools/fledge/module_tests.py actor_stream_nature actor_nature headless_actor shared_damage actor_content
```

All four native split saves matched the loose ones byte for byte. Fledge matched the four SHA-256 digests of the native tick-one saves and the native tick 20 checksums, including continuation from the saves.

| Climate | Fixed | Float | Fixed / float bytes |
| --- | ---: | ---: | ---: |
| Tracked storm | 998542982200939971 | 16586043943274666996 | 3742 / 3745 |
| Streamed storm | 5607024993575066650 | 1124883583779314913 | 3841 / 3844 |

The focused tests passed 2/2 per mode on pin `7e23e18aa9`. The first module runner staging overlapped a temporary benchmark module going out of scope. The copy failed before tests. After the timing harness finished, the module command passed all five files.

## Timing

Timed in-memory fixed Fledge CLI calls for the streamed storm, including save and three restore verification steps. Sequential series in different processes gave medians 4451.5 and 4878 microseconds over ten samples each. To control scheduling, loaded the previous and current headless_actor in one process with identical dependencies. An initial paired harness attempted to select between two distinct Reply types and was corrected to select the return codes. Ran 48 calls in old, new, new, old order, dropping the first four. All returned success. The remaining 22 old samples had median 4432.5 microseconds (4242–8518). The 22 new samples had median 4399 microseconds (4294–4593). The difference is too small to claim a speedup.

No full native PHYSIS suite, packaged Fledge CLI or actor authority server run here. Next verify the authority with this same streamed fixture and an explicit delayed source.

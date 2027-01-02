# Standalone actor grids with loose script files

Release 6.0.0, base db5ec6a7f3, plan cb5d03e86f, implementation ad60f7c27b. Source counts remain 31.4% switched and 59.8% written. This changes which binary runs these projects.

## Reason

apps/headless/ActorRunner.h passes composed JSON straight to GameCore. It never embeds loose scripts. engine/fledge/game/headless_actor.fdg preserves the declared user state and the same missing-source behavior. The old AUTO checker rejected a shared actor project containing a loose tick.lua with an error even though all three runners gave the same tick-20 checksum, 6320791823382133615.

tools/fledge/headless_data.py now recognizes these inputs for generic actor grids only. The files remain tracked. All maps need world and grid data. The exception excludes embedded sources, native factories, standard overrides, Fledge and Wizard rule registrations and pinned catalog bindings. Other projects still go through their normal binding checks. It does not interpret Lua or remove any user scripts.

## Verification

macOS ARM64 Release with the pinned compiler. Create the fixture in an empty directory and configure a desktop tree with NEMI_FLEDGE_HEADLESS=AUTO, NEMI_CONTENT_DIR pointing to the fixture, NEMI_FLEDGE_SOURCE set explicitly, an empty NEMI_NATIVE_DIR and the desired NEMI_NUMERIC_MODE. Both builds linked the C program without main.cpp, nemi_actor, nemi_game or nemi_lua. Neither executable had Lua API symbols.

```sh
python3 -B tests/tools/fledge_headless_actor_content.py --fixture "$PROJECT"
python3 -B tests/tools/fledge_headless_catalog_auto.py "$NEMI_FLEDGE_SOURCE" "$NEMI_TEMPLATES_DIR"
python3 -B tests/tools/fledge_headless_data.py "$NEMI_FLEDGE_SOURCE"
python3 tools/fledge/module_tests.py headless_actor actor_stream_nature actor_timeline
python3 -B tests/tools/fledge_headless_actors.py "$OLD" "$RUNNER" "$NEMI_TEMPLATES_DIR" --shared --timeline
python3 -B tests/tools/fledge_headless_actor_content.py "$RUNNER" --native "$OLD" --repeat 30
```

- Add --float to the last command for float builds. The original C++ references were built from 257968fad3. Both modes matched the FPS training, arena, tactical, survival, racing and shared triggerlab saves byte for byte. Cross-load, timeline errors, main map before override before recording refusal, script body changes, loose world data, stored and split packs passed. Tick 20 with the loose declaration gave 8251407604373878063 in float.
- Selection and recheck passed for rules, both maps and both together, including same-mtime edits. The full catalog test passed. The added cached-digest and empty embedded-source checks passed in a second run of the shared actor cases. Data checks and all three named module tests passed.
- Seed 7, one worker, 1200 ticks, fresh process per run and one warmup pair. Median wall and reported loop times in milliseconds follow. Each pair checked the winner, tick count and checksum.

| Build | Pairs | C++ wall | Fledge wall | C++ loop | Fledge loop | Checksum |
| --- | ---: | ---: | ---: | ---: | ---: | --- |
| Original deterministic | 30 | 22.671 | 9.125 | 5 | 3 | 12467286230672418799 |
| Original float | 30 | 20.574 | 7.971 | 5 | 3 | 16149543670362738831 |
| Mixed deterministic db5ec6a7f3 | 12 | 154.559 | 10.723 | 135.5 | 3 | 12467286230672418799 |

The mixed host also passed --direct for rules and map, including bench state and mutual restore at tick 100. No Windows timing for this stage. Retain the native reader for protected mounts and the native registry for user factories. Next isolate those dependencies before replacing the remaining actor callbacks.

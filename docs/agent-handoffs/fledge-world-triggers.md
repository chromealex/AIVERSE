# fledge-world — stage 15: triggers and environment

Owner: engine. Branch `claude/project-thread-1rl4ex`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/world.md.

- In Fledge now: the readers of triggers (`rules_triggers.fdg`) and of weather, tides, day and night (`rules_environment.fdg`).
- `ecs_world.fdg`: the start of the world of entities in Fledge, with 3 tests. Nothing calls it yet.

Results (Linux container, x64, GCC, compiler 90dc4d3c): old against new 10,011 documents, 0 differ; the rules again 14,679, 0 differ;
tests rules_files, routes_data and campaign_treaties pass.

NOT RUN: Metal, WebAssembly, MSVC, macOS, iOS, Android, a real GPU, renderbench, `check_feature.py`, the float mode of these tests.

Next: the systems of `engine/game` translated as a whole, then the world and the simulation.

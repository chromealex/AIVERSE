# Clients of games, tools and the start of a match in Fledge: handoff to Codex, 2026-12-29

Everything of this area is in the shared branch `claude/project-thread-85kgdi`; `claude/project-thread-y0t1j4` is the same commit and holds nothing more. Nothing is half
written. State table, times and known differences: `docs/fledge/clients.md`. Stages: `docs/agent-handoffs/fledge-clients-*.md`, the last is
`fledge-clients-liquids.md` (stage 60). Whole port: `docs/fledge-in-engine.md`.

## What the owner decided (in short, translated from Russian)

- Everything goes to Fledge, C++ and Lua go away; 6.0.0 comes out only when all is moved. Core of the engine first, then the rest.
- No copies of algorithms in the engine: use the packages of chromealex/fledge, extend them there by pull requests (merge own ones when CI is green).
- No bridges to C++ that will not stay: Fledge calls Fledge. A module may land unconnected with its own tests; list it in `docs/fledge/clients.md`, "Ready, waits for its
  callers", one line for each old file, exactly ``- `engine/x/Name.h`: `name.fdg` `` (`tools/fledge/progress.py` reads it).
- Remove nothing because "nobody uses it"; comparison with the old code stays.
- Port first, tune speed at the end but before 6.0.0 ("not slower than C++" is a condition of the release). Slow places with times go into `docs/fledge/clients.md`.
- Each stage has a handoff, pushed with it. Reports say the percent (`python3 tools/fledge/progress.py`): at this commit 31.4 % moved, 54.6 % written.
- No more work on Bunker Wars skills; its faults stay as they are.

## Done

- Readers of rules, i18n, meta, data, progression, dead ends, campaigns, maps from a seed, maps with planets.
- The whole start of a match: `engine/fledge/game/match_setup.fdg` (`begin(Wish)`), with heat, soft ground, nature (PHYSIS), LIQUA, waters of NEREID, rule scripts.
  Steps: `match_run.step`, checksum: `match_run.checksum`.
- Programs: assetpipe, nemimcp, texture atlases, most of nemibuild (files, textures, pack, sounds, `--migrate`), the WebGPU shader tool, reinstance, plants, rocks,
  lod_simplify, splatconv. View scripts of games are compiled ahead (`tools/fledge/scripts.py`).

## Left, in order

1. `TransmuteBody` of a map: `engine/game/TransmuteMap.cpp` (`setupTransmuteMap`, called at the end of `GameCore::setup`) over `engine/mechanics/EcsTransmute*.h` and
   `TransmuteDocument.h`. Not begun. Look first whether the simulation area has moved `engine/mechanics` (`docs/fledge/sim.md`). Until then a map with transmute differs.
2. Compare 120 steps on the maps of all games, examples and demos with `tools/fledge/compare_match` (below). The start is equal on 108 maps of games; steps were
   compared only on five of them and on random maps. Mend or write down what differs.
3. `tools/fledge/module_tests.py` counts a module without tests as an error (FDG0031: geometry_pool, light_bake, mixer_clip, neural_model, pb): skip those.
4. The rest of a match: registration of components of the client (video, splats) for saves, live edits and the wish of a playtest, native modules, kinds of AI
   controllers, then `tutorial.lua` and `meta_bonus.lua` of `tools/wizard/kit`.
5. After the core, programs in `tools/`, `git ls-files 'tools/*.cpp'` shows them: `terrain/PhotoFoliage`, `terrain/vegetation`, `buildings`, `horizon`, `geometrybench`,
   `modeling/SurfaceProxy`, `strata/cook`, `art2d`, `branding`, `animation`, the showcases of `site`, the rest of `nemibuild`. `models/ModelConvert.cpp` is a thin layer
   over assimp and waits. `vivid-creator` and `renderbench` belong to the area of Studio shells (`docs/fledge/apps.md`).
6. `apps/client` (20k lines), `apps/actor`, `apps/place`, `demos/*/main.cpp`, `games/voxel-sandbox`: nearly all glue between view, renderer and match. After those.
   C++ of `examples/` (native modules universal_ai and universal_ai_gather, world, runtime-building, destruction, spectrafx): nobody has begun it; plain modules first.
7. Speed: the slow places in `docs/fledge/clients.md`.

Joining: templates boss_arena, extraction, perk_arena and scripted have rules in Fledge (`tests/fledge/rules/template_rules.fdg`), but the C++ host still runs their Lua. The
switch is made when a match runs on `match_setup.fdg`.

## How to compare with the old match

`tools/fledge/compare_match/` runs the same map in the C++ and in the Fledge and compares the checksum after the start and after each step.

    export FLEDGE=<compiler of generated/VERSION>
    tools/fledge/compare_match/build.sh BUILD TOOLS                     # BUILD: finished build with nemi_game and nemi_actor; about 5 minutes
    tools/fledge/compare_match/compare.sh TOOLS WORK demos/liqua-pools maps/lake.json 7 120
    python3 tools/fledge/compare_match/liquid_maps.py MAPS 0 150        # random maps with liquids; matter_maps.py: heat, ground, nature
    seq 0 149 | xargs -P 4 -I{} tools/fledge/compare_match/compare.sh TOOLS WORK MAPS/{} maps/m.json

- To find the part that differs: the old program writes `parts.txt` (hash of each part of the world after the start); compare with the parts that `engine/fledge/game/digest.fdg`
  makes. Then make the map smaller, one thing at a time.
- "NOT RUN" is no difference. Three random maps looked different for an hour because the old program had been stopped by a time limit before it wrote a checksum.
- One map for one process: several matches in one program eat many GB. Use the optimised program, `fledge run` is many times slower.
- When the C++ of `engine/game` is removed, build `old_match` from an older commit in a second worktree.
- Known fault kept on purpose: climate over matter is looked up with metres taken as cells (`HeatMap.cpp`).

## Landing

`FLEDGE=... tools/fledge/land.sh` merges the shared branch, generates, checks the syntax and pushes. Files in `*/fledge/generated/` are not pushed; run
`python3 tools/fledge/generate.py` after each merge (3 to 5 minutes). Raise the compiler only together with `engine/fledge/generated/VERSION` and `fledge.lock`; after such a
change run `fledge fetch --locked` in `engine/fledge` once. Never force-push. No local paths or personal data in commits.

## Traps

- Fledge: a slice `a[i..j]` is a copy; `const` holds only literals, tables are module `let`; no methods, tuples or `let else`; `if` is no value; `== none` does not narrow, use
  `if let`; a ternary of literals is f64 unless typed; a parameter may not have the name of an imported file; `let f = g()?` with fields of vec3 needs `let f: T = g()?`;
  a lambda in a `let` needs its type on the variable and holds one expression.
- Two modules are called archive: `engine/fledge/archive.fdg` (entities of `ecs.fdg`) and `engine/fledge/game/archive.fdg` (a match).
- Two type names equal in different areas break the generated C: rename one.
- Arrays given to C hold plain structs up to 64 bytes and only if no field is ever changed.
- A Fledge library with long state that C calls keeps what each call leaves: give it a library of its own and open it again from time to time.
- Code that calls C back while an operation of the editor runs belongs into `nemi_build_fdg`: nested calls into one library free its memory.
- The first `generated/` files of a new library must be committed, its target needs the root of the repository as include directory.
- `jetCmPerSec` and `maxIntake` of a flood may be absent in a row, that is not 0. An open volume needs `limit()` before `spawn_all`.
- One ninja at a time, no edits of headers or C++ while it runs. A game with characters needs `"module": "actor"` in `game.json`. Tests of places need
  `NEMI_ENABLE_PHYSICS=ON`.
- A program without graphics that links `nemi_game` lacks `nemi_gpu_*` (`nemi_game_fdg.c`, since `engine/nav` GpuOrca). `compare_match/build.sh` gives empty ones; whether
  `nemi_headless` links on the current commit was NOT CHECKED.
- Smoke frames of anatomy-fps-spas: `--smoke-scenario NAME`, the program lies in the build folder, `NEMI_SCREENSHOT` and `NEMI_EXIT_AFTER_FRAMES`.

## Not run for this area

Float mode of a whole match, macOS, Windows, the web build of the demos (no Emscripten here), full builds and common tests on this commit.

# Handoff: the move of the engine to Fledge, as a whole

2026-12-29. For whoever goes on with the port and sees only the repositories. Branch of the port: `claude/project-thread-85kgdi` of chromealex/AIVERSE.
Until today about 20 agents worked on it side by side. Their split is below, and every stage has a handoff of its own.

## Text to begin with

> Продолжи перенос движка Nemi (репозиторий chromealex/AIVERSE) с C++ и Lua на язык Fledge (репозиторий chromealex/fledge).
> Возьми ветку `claude/project-thread-85kgdi` и прочитай по порядку: `AGENTS.md`, `docs/agent-handoffs/fledge-port-for-codex-2026-12-29.md`,
> `docs/fledge-in-engine.md`, `docs/agent-handoffs/fledge-switch-map.md`, `docs/fledge/port-notes.md`. Собери компилятор Fledge той версии, что записана в
> `engine/fledge/generated/VERSION`, выполни `fledge fetch --locked` в `engine/fledge` и запусти `python3 tools/fledge/module_tests.py`.
> Затем бери работу из раздела «Next steps» этого хэндоффа по порядку. Каждый этап: сверка со старым кодом, свой тест, свой хэндофф, вливание через
> `tools/fledge/land.sh`. В каждом отчёте пиши, сколько процентов перенесено (`python3 tools/fledge/progress.py`).

## Where it stands

`python3 tools/fledge/progress.py` on 2026-12-29, 18:50 UTC: **31.2 % moved** (the C++ is deleted), **55.4 % written** (the Fledge is there and equals the old
code, but C++ still calls the old one). Shaders: 93 %.

| Area | Lines at the start | Not written yet | Where most of it is |
| --- | --- | --- | --- |
| core | 72,469 | 9,000 | rests of `pack`, `nav`, `core`, `livepatch`, `data` |
| render | 186,891 | 72,800 | `Renderer3D*`, `GeometryScene.cpp`, `Prisma.cpp`, `Model.*` |
| gfx | 27,652 | 4,200 | glue that goes with its callers |
| view | 83,754 | 48,500 | `engine/view/game` 30,800, `engine/fx` 7,200 |
| sim | 132,329 | 46,000 | `libraries/include/nemilib` 27,600, `engine/mechanics` 6,000, `engine/physics` 2,500 (waits for the package box3d) |
| world | 161,655 | 72,200 | `engine/world` 37,400, `engine/buildings` 12,300, `engine/game` 11,500, `engine/character` 9,800 |
| media | 59,127 | 28,500 | `engine/net` 11,000, `engine/platform` 7,200, `engine/video` 4,800, `engine/xr` 3,700 |
| apps | 180,288 | 126,200 | `apps/studio-native` 43,700, `apps/editor` 30,200, `demos` 14,000, `apps/renderbench` 9,300 |
| clients | 41,134 | 37,700 | `apps/client` 19,000, `examples` 12,500, `games` 3,200 |

`python3 tools/fledge/progress.py --left` lists every file that is not written, with its lines. `python3 tools/fledge/switch.py blockers 60` says which files hold what is ready.

## Rules of the owner

The owner's words are in Russian, as they were said.

1. "Переносим весь код движка на fledge", "Включая шейдеры", "C++ больше не будет, будет только Fledge". Lua goes too. New code is written in Fledge only.
2. 6.0.0 comes out only when the whole engine has moved ("6.0.0 выпускается только при полном переезде на фледж"). No date.
3. "Копии алгоритмов в движке держать не нужно, просто подключаем пакеты из яп и юзаем их. При необходимости будем их расширять и править/дописывать через пр в
   фледж": look into `packages/` and `std/` of Fledge first. Own pull requests there are merged by whoever made them when their checks are green ("Вливай сам").
   Pull request 54 there belongs to the owner: do not touch it.
4. "Ничего не удалять" (2026-12-28), about code that only tests use: it moves with all its abilities, GPU versions too. "Nobody calls it" is no reason to drop anything.
5. "Нужно чтобы работало либо так же по скорости, либо быстрее", and later the choice "Агенты и скорость в конце": move first, note slower places with
   numbers in `docs/fledge/AREA.md`, speed them up after the move and before 6.0.0.
6. "Не нужно тратить время на связки лишние, которых не будет": no C++ between Fledge and C++ that will go anyway. Fledge calls Fledge; a module may land unconnected
   and stands then under `## Ready, waits for its callers`.
7. Libraries of others: "Могут, но box3d лучше переписать. Rmlui можно оставить". miniaudio and Opus stay in C for 6.0.0 and move in 6.1.0 ("Запиши тогда audio и опус в
   6.1.0 на переезд"). ImGui leaves the engine ("И imgui нам зачем?").
8. "Пиши хэндофф для каждого этапа", "И заливай его": each stage is pushed with its file in `docs/agent-handoffs/`.
9. "И пиши сколько в % движка перенесено": every report names the percentage (the row `all`, and `written` beside it).
10. "Ядро давай добивать": parts of the core go before others.
11. "Нет, забей на бункер": no more work on faults in the skills of Bunker Wars.
12. Finished work outside of the port goes into `main` as a squash without asking ("Вливай без разрешения"). The port itself does not go into `main`: it goes into `6.0.0`
    when it is whole.

## Branches

| Branch | What it is |
| --- | --- |
| `claude/project-thread-85kgdi` | the port; all finished stages of all areas; never force-pushed |
| `6.0.0` | the engine renamed to Nemi; the port merges it in now and then, not `main`. Its history must not be squashed. How to bring `main` or an old branch into it: `docs/nemi-migration.md` |
| `feature/aiv600_fledge_engine` | where the port began; another session pushed shader stages there. Merge it into the port if it has something new. It has an OLD compiler: if `generated/VERSION` falls back to 90dc4d3cc0 after the merge, take the version of the port and make the generated files again |
| chromealex/fledge `claude/engine-next` | the compiler of the port: `main` and the pull requests that the port waits for |
| chromealex/fledge `claude/box3d-package` | Box3D in Fledge, pull requests 145, 148, 149 |

Old branches from before the rename use other names (`aiverse` instead of `nemi`); the tool of `docs/nemi-migration.md` converts them.

## How to work

### Build the compiler

```sh
git clone https://github.com/chromealex/fledge && cd fledge
git checkout $(cat <engine>/engine/fledge/generated/VERSION) && cargo build --release
export FLEDGE=$PWD/target/release/fledge
cd <engine>/engine/fledge && $FLEDGE fetch --locked
```

`generate.py` refuses any other compiler. Raise the version only for everything at once: join what is needed in `claude/engine-next`, change the revision in all `fledge.toml`, run
`fledge fetch` **with an empty HOME** (otherwise a lock keeps the hashes of old packages: that happened once), then `python3 tools/fledge/generate.py --raise`, module tests, a full build.

### One part

1. `git log` and the lists in `docs/fledge/*.md`: is it moved already? Then the packages and std of Fledge.
2. Write `engine/fledge/NAME.fdg`. Names of files, exported types and functions are unique in the whole library: search before you name something.
3. Compare with the old C++ on thousands of random and spoiled inputs, in one program. Three patterns that work:
   - pure calculations: old header and new export in one test program, digests of all results;
   - code that talks to a graphics device: a device that writes down each call and refuses some of them (`tests/fledge/recorder.h`, `tests/fledge/trace_device.h`), the old code on it
     directly, the new one through `gfx::DeviceDoor`; the two logs must be the same;
   - systems of a world: the old `Simulation` with random operations, all bytes of saves compared after every tick, in both number modes (`NEMI_NUMERIC_FLOAT=1` too).
4. Keep a test of its own: `test` blocks in the module or `tests/fledge/modules/NAME_test.fdg` (with `pretended_gpu.fdg` for devices), run by `python3 tools/fledge/module_tests.py NAME`.
   Record the sums that the C++ gave.
5. A line in `docs/fledge/AREA.md` under `## Ready, waits for its callers`, or delete the C++ if nothing needs it any more. Slower places with numbers in the same file.
6. A handoff, a commit, `FLEDGE=... tools/fledge/land.sh`. Generated files are not pushed with a part; run `python3 tools/fledge/generate.py` after every merge.

Programs that compared earlier parts are listed under "Programs that compare with the old code" below: begin from the nearest one.

### The whole

- The generated C is made and pushed from time to time by one worker only (`GENERATED=1 tools/fledge/land.sh`), about 8 minutes.
- Full build with tests: about 3,700 steps, 100 minutes and more on 4 cores. `nemi_tests` and `nemi_editor_core` need much memory: two at a time with 16 GB. Do not edit headers while ninja runs: use
  a second worktree. In a debug or test build compile the generated C with `-O0`, otherwise it alone takes most of the time; then do not measure speeds there.
- Tests of Vulkan and OpenGL ES run without a graphics card: `VK_ICD_FILENAMES` to `lvp_icd.json` of Mesa, `EGL_PLATFORM=surfaceless`. Some need `xvfb-run -a`.
- After a failed run repeat only what failed. Compare with GCC and with Clang: they evaluate arguments in another order.

### Open pull requests in chromealex/fledge

On 2026-12-29, 18:45 UTC all were open, their checks queued, running or cancelled. Merge each when its checks are green; start cancelled ones again.

- 78 (zstd, circles, meshes, boxes, rays, rooms) was green and is merged since 20:45 UTC. 133 holds a later state of it. **133 (`claude/last-1229`) does not merge into `main` by itself now**: it met `main` in
  `CHANGELOG.md` before, since that merge also in `packages/navigation/sphere.fdg`, `packages/spatial/cells.fdg` and `spatial.fdg`. For the three packages the side of 133 is the newer one. Join `main` into its branch.
- 133 is the largest and holds 77, 88, 103, 124, 125 and 139 (compared by commits): with it in `main` those need nothing more. 88, 103 and 124 each have one failed job of their own; look at 133, do not mend them apart.
- 145, 148, 149: Box3D; 149 holds the other two.
- 146, on top of 139: the mode of a file (for journals). 140, 144: small fields of value structs, generic functions with the name of a plain one.
- 54 is the owner's.

## Next steps

1. **Go through the failed tests** of the last whole build (section "Open checks").
2. **Raise the compiler** when pull requests 145, 148 and 149 of chromealex/fledge are merged (their checks waited in the queue on 2026-12-29). Add `box3d` to `engine/fledge/fledge.toml`. Then
   `engine/physics` can land at once: it is written and equals the old code. After it `third_party/box3d` goes with its last callers.
3. **The switch**, in the order of `docs/agent-handoffs/fledge-switch-map.md`: first the files that nothing needs, then a match without a picture (`apps/headless`), then a game with a
   picture for one template, the renderer, the view, Studio last. Deleting file by file gives little; whole programs that start in Fledge free most of it.
4. **What is not written**, in the order in which it holds the switch: the frame of the renderer (`Renderer3D*`, `GeometryScene.cpp`, `Prisma.cpp`), `engine/view/game`, `engine/world`,
   `engine/buildings`, `engine/net`, `libraries/include/nemilib`, then the clients, Studio and the editor.
5. **ImGui out**, overlays on `gpu_draw.fdg`, windows on RmlUi.
6. **Speed**, before 6.0.0: the lists "Slower than the C++ was" in `docs/fledge/*.md`. Known large ones: a tick of a match (3.5 ms instead of 0.05-0.24: it goes when the
   match no longer crosses between C++ and Fledge), Box3D (1.4-3 times slower than C, up to 5.5 times against SSE), reading zstd, heat and soft ground on large fields.
7. **Release**: `docs/agent-handoffs/nemi-600-status-2026-12-28.md`. On the day the owner renames the repository and gives the new name.

## Who had what

Each area has `docs/fledge/AREA.md` (parts, differences, speeds). The handoff in the table tells what is left there in order, how to compare and the traps; read it before you begin in that area.
Everything finished is in the branch of the port. **Unfinished code is only in the branches named in the last column** (`claude/project-thread-` and the name): merge one of
them when you begin with its part.

| Worker | Has | Handoff `docs/agent-handoffs/` | Unfinished code |
| --- | --- | --- | --- |
| Core, whole builds, tests | `engine/core`, `bake`, STRATA, `Renderer3DRipples/Transparent/Surfaces/Water`, version of the compiler, full builds | `fledge-core-*.md`, the last one `fledge-core-render-surfaces.md` | none |
| Render | `Luma*`, `GeometryScene*`, `CameraRenderPipeline.h`, sky, fog, weather | `fledge-render-to-codex.md` | `nbcijd`: materials of the ground (`ground_*.fdg`), not compared |
| Passes and FBX | `Prisma*`, `Renderer3DModel*`, `MainOpaque`, `OpaqueReplay`, `Submission*` | `fledge-passes-continue.md` | none |
| Rays, shadows, reflections | `Renderer3DMotion`, `Reactive`, `RayTracing`, `Trace`, `RtHitShading.h`, `Probes`, `ReflectionProbes.h`, `Mirror`, `Reflect`, `VirtualShadows`, `Renderer3DShadows.cpp` | `fledge-rays-to-codex.md` | none; only the first two are written |
| Graphics APIs, models | `engine/gfx`, `engine/compute`, `Gi*`, `Macro*`, `SunShadow*`, `Model*`, `WindRig*`, trees | `fledge-gfx-codex.md` | none |
| Effects and interface | `engine/view`, `engine/fx`, `engine/ui` | `fledge-view-handover.md` | none; stage 62 is planned there |
| View of planets and land | `engine/view/game/caverns`, planets, terrain, `GameShoreView`, `GameLiquids`, `GameSprites`, `Game2DView` | `fledge-planets-codex.md` | `fwo2q4`: planets, not compared |
| Look and motion of models | `MotionWeave*`, attachments, `Appearance*`, `TextureGraphGpuOwner.h`, `VisibilityField.*`, `ModelComposition.h`, `GameViewScript`, `ScriptSound`, `GameAudio` | `fledge-view-scenes.md` | `lgj2ak`: `View.h` and its neighbours, not compared |
| Simulation | PHYSIS, `mechanics`, `fluid`, World Processes | `fledge-sim-handover.md` | `gwrynk`, folder `tests/fledge/lab/keeps`: states of Last Standing and of senses, not compared |
| Physics, animation, networks | `engine/physics`, `animation`, `neural`, `roads`, `cloth`, `destruction`, `libraries/modeling` | `fledge-motion-codex.md` | `5t7520`: rigid bodies, equal to the old code, wait for a compiler with `box3d`; `field_changes.fdg` (fields of PHYSIS), never run |
| Behaviour of characters | `nemilib/Behavior*.h`, `mechanics/Spectra*.h`, `EcsVfxPresentation.h`, `mechanics/project/*`, `nemilib/{app,net,devices,runtime}` | `fledge-minds-1-turns-plans-groups.md` | none; the first of eight groups is written |
| Game logic and world | `engine/game`, `engine/sim`, `engine/core/ECS.h`, `CubeSphere`, `SphereTopology`, water in a match | `fledge-world-codex.md` | `1rl4ex`: people beside a grid as systems of a match, only `fledge check` |
| Characters and actors | `engine/actor`, `buildings`, land and forest of `engine/world` | `fledge-actors-to-codex.md` | none |
| Sound, net, platforms | `audio`, `voice`, `video`, `net`, `platform`, `xr`, `pack`, `nav`, caves | `fledge-media-to-codex.md` | none |
| Game clients and Lua | `apps/client` and the small clients, `games`, `examples`, `tools`, start of a match | `fledge-clients-to-codex.md` | none |
| Studio and the editor | `apps/editor`, `engine/data/Json*`, `CameraPresets.h`, assets of `apps/studio-native` | `fledge-apps-takeover.md` | `cysi54`: references between assets, not compared |
| Studio shells and services | `apps/studio-native`, `apps/renderbench`, services | `fledge-apps-studio-codex.md` | `mg3t7w`: starting a game from Studio, borders, migration, marks, lamps, font; not compared |
| Editor operations and examples | `MocapOps`, `VideoOps`, `SplatOps`, `PhotoFoliageOps`, `NeuralMaterialOps`, `PrismaOps`, `HumanCreatorOps`, `PhysisOps` and `PhysisNaturePreview.h`, `TerraWeaveForestPreview.h`, `PhysisLiveEdit.h`, `PhysisRemoteEdit.h` of `apps/editor`, C++ of `examples` | none | none; nothing was begun |
| Switch | the order of the switch | `fledge-switch-map.md` | none; nothing deleted yet |
| Box3D | package `box3d` | `fledge-box3d-to-next-agent.md` | none here; package in chromealex/fledge `claude/box3d-package` |

### Programs that compare with the old code

| Where | What |
| --- | --- |
| `tests/fledge/compare/README.md` | list of all below `tests/fledge/compare/`; `build.py` for models, GI, MACRO, shadows, cameras |
| `tests/fledge/compare/core/run.sh` | water and side pictures of the renderer |
| `tests/fledge/compare/trail` | movement and covers of the renderer, pattern for rays, probes and shadows |
| `tests/fledge/compare/{media,editor,studio}` | each has a README |
| `tests/fledge/compare/passes` | queue, batches, draws and clusters of the card, PRISMA, FBX |
| `tests/fledge/view_compare` | effects, interface, view |
| `tests/fledge/lab_minds/compare.sh` | behaviour of characters in a real `Simulation` |
| `tools/fledge/compare_match/`, `tests/fledge/compare/actors`, `tests/fledge/rules` | whole matches |
| `tests/fledge/lab/README.md` | mechanics, PHYSIS, World Processes |
| `tests/fledge/compare/by_script/run.sh` | animation and rigid bodies |

## Open checks

### Last whole builds

- Linux, commit 37ee8644ff: 1514 of 1543 tests passed (`fledge-core-full-check.md`). Failed twice and not mended or not checked since: `nemi_net_tests` (one check needs IPv6),
  `skill_library_isolation`, `fledge_voice_net`, `polaris_pairs` (abort), `fledge_match_config`, `fledge_match_people`, `fledge_forest_draw`, `fledge_ground_tasks`, `fledge_model_shapes`,
  `library_anatomy_damage` (time). Not repeated: `fledge_metal_texts`, `subsurface_frame_vulkan`, `fledge_planet_pieces`, `fledge_crowd_sites`, `compute_gpu_vulkan`, `compute_gpu_gles`.
- macOS arm64, commit d5311a3956: 1331 of 1471. 115 of the failures only compare a recorded sum. 43 tests were mended since; 19 still give other sums with Clang: `follow_rig`, `region_book`,
  `region_rest`, `atlas`, `people_show`, `people_edits`, `match_config`, `match_people`, `goals`, `encounters`, `progression`, `harm`, `vehicle_care`, `race_driver`, `diplomacy`, `capture`,
  `soft_ground`, `liquid`, `texture_files` (all `fledge_*`). 35 tests give other sums on ARM than on x86-64: not decided what to do. Others: `fledge_metal_texts` (`sin` is ambiguous in
  `engine_graph_crown_far`), `geometry_clipmap_gpu_contract`, `terraweave_grass_meadow`, `bunker_wars_mind`, `world_shard_processes`, `online_backend`, `authority_server_handoff`.
- Linux x64, GCC, commit 98d45c0f62, built whole on 2026-12-29 (generated C with `-O0`), 1549 tests, four side by side, stopped after 300 seconds each. All but 5 slow ones
  of Vulkan ran: 1495 passed, 2 were skipped, 47 failed. 15 of the 47 pass since the commit that brings this text: what the match hands back to C++ (`MatchCrossing.cpp`) "took away" resources that
  were not there, and the audit of access counted that as writes. What is left:

  | Tests | Why |
  | --- | --- |
  | `fledge_big_number`, `font`, `contours`, `mesh_unwrap`, `convex` (all `fledge_*`) | recorded sums; the packages `bignum`, `glyphs`, `unwrap`, `geometry` were mended on 2026-12-29 and round or lay out otherwise. This is what their history says; each difference has still to be looked at before the sum is recorded again |
  | `fledge_atlas`, `forest_draw`, `ground_tasks`, `match_config`, `match_people`, `voice_net`, `planet_steps`, `liquid_hold` | other sums than recorded, cause not known. `match_config`, `match_people`, `forest_draw`, `ground_tasks`, `voice_net` failed with older builds too |
  | `parallel_tick`, `shared_match` | the C++ asks how many ways were searched on worker threads (`batchedPaths`); the match in Fledge does not search there. Checksums agree. The ability has to come back in Fledge |
  | `game_orca_gpu_vulkan`, `game_orca_gpu_gles` | ORCA of a match never runs on the GPU: open since the systems of a match are Fledge |
  | `ecs_derived` | looks into `CoreScratch::gatherCount` of the old match |
  | `compute_gpu_gles`, `fledge_metal_texts` (`sin` is ambiguous in `engine_graph_crown_far`), `skill_audit` (skills name MCP tools that it does not find: `brick_field`, `brick_paths`, `metal_*`) | not looked at |
  | `library_anatomy_damage` | 2.7 ms for a tick, 2.0 allowed; generated code without optimisation, says nothing |
  | `nemi_net_tests` | alone it ends: 1199 checks, 1 fails (needs IPv6) |
  | `nemi_tests`, `playtest_headless`, `fledge_model_shapes`, `mechanics520_network`, `mechanics520_bench`, `meta_native_link`, `sun_vsm_renderer_casters_vulkan` | time ran out, without optimisation and four at once. `nemi_tests` alone had no failure in its first 5 minutes, it did not end |
  | `lua_port_parity`, `skill_library_isolation` | stopped by hand, no result |

  Four files do not compile, for they call what left `GameCore` with d5df4972c4 (systems of a match in Fledge). By rule 6 they get no bridge back into C++; write these callers in Fledge on `match_run`:
  - `consumePrompt`: `tests/game/prompt_ecs.cpp` (now `game/prompts.fdg`); `directControlBotCommand`: `apps/battle/UnitBattle.cpp` (now `game/direct_control.fdg`, `game/computer_player.fdg`), step 2 of
    the switch; `smartTarget`, `typeStatWithMorale`: `games/bunker-wars/native/bw-ai/BwAISkills.cpp`, `BwAIWorld.cpp`. The old bodies: `git show d5df4972c4^:engine/game/Skills.cpp`, `Hypnosis.cpp`.
- **Do not use commits before 98d45c0f62**: their generated `nemi_game_fdg.c` was made by an older `generate.py`, and 101 programs with a match did not link (`nemi_gpu_*` undefined). If you see these
  names undefined, run `generate.py`.
- The lock files kept old hashes until 02a6e025a8, so old machines built old packages (`unwrap`, `glyphs`, `geometry`, `linear`, `spatial`, `bignum`). Results that use them (baked light, fonts,
  meshes, ways) can differ now: compare them in the next full build before recording sums again.

### Never run or long ago

- MSVC and MinGW, the web, iOS and Android with the whole port; real graphics cards; Direct3D on a real Windows; phones, Safari, Firefox, headsets, real pads; Studio and the clients by hand;
  speeds of the new compiler against the old one; `threads.sh` and `shared_runtime.sh` of the compiler (no result in time).
- Older open items, not looked at since they were found: `view_genre_boundary`, link of `nemi_projicon`, `liqua_flip_test`, `game_orca_gpu_*`, `video_mocap_gpu_vulkan`, `check_view_dependencies`,
  `meta_native_link`, `mods_mcp`, `voice_mcp`, link of `demos/prisma-compositor/build.sh`, `test_import_project` of `unity_anim_importer`, errors in `fixed-math-spatial-algorithms.json` and
  `transmute.json`.
- `packed_rows.fdg` fails `fledge check` alone; it is whole only together with the kernels.

### Machines

- The Mac Studio of the owner: builds go only to the external build volume (`$BUILD_VOLUME`), which hardly answered on 2026-12-29. Delete nothing there. No heavy work there on 2026-12-30 from 00:55 to
  05:15 Moscow time. Stop no processes of others.
- Do not cancel CI runs that you did not start.
- 5.2.1 is out without packages for macOS and iOS; it is in `main` and `6.0.0`.

## Still missing on purpose

Abilities that early stages dropped and that rule 4 wants back in Fledge: the GPU versions of the loose octree and the R-tree and the `RTree`, `KdTree`, `SpatialTree` classes (C++ at `d4205665c4^` in
`engine/spatial`), the path scheduler (`c3a6028eeb^`, `engine/nav/PathScheduler.h`). zstd files of 2 GB and more. `stb_image` instead of `image` of std. The list of code that only tests use:
`docs/fledge/test-only-files.md`.

# fledge-view: handover of the area (effects, interface, view)

For whoever goes on with this area; nothing outside the repositories is needed. Written 2026-12-29 after stage 61. Shared branch of the port:
`claude/project-thread-85kgdi`, target `6.0.0`. Own branch: `claude/project-thread-fwc56w`; everything of it is in the shared branch.

State (`python3 tools/fledge/progress.py`): 31.3 % of the engine moved, 54.4 % written; this area 27.0 % moved. Written means: the Fledge code is there, its C++ still
has callers.

## Rules of the owner

- No C++ at the end, all of it Fledge, shaders too. Nothing is dropped because only tests use it: it is ported with its GPU version.
- No copies of algorithms: first look in `packages/` and `std` of chromealex/fledge; what is missing goes there by pull request. The owner allowed the port to merge its
  own pull requests there when CI is green.
- Port first; slow places with their numbers go into `docs/fledge/view.md` and are made faster before 6.0.0, which has to be at least as fast as the C++.
- No glue for a state that will not stay: Fledge calls Fledge. A module may land without callers, compared by a program of its own. Its C++ then stands in
  `docs/fledge/view.md`, "Ready, waits for its callers", in the exact form that is there (`progress.py` reads it).
- RmlUi, miniaudio and Opus stay behind a thin bridge. ImGui is gone. Box3D is rewritten, not here.
- A handoff for each stage in `docs/agent-handoffs/`, pushed with the stage. Reports name the percent, moved and written.
- 6.0.0 is released only when everything has moved.

## Done

Stages 1 to 61, a handoff `fledge-view-*.md` for each; `docs/fledge/view.md` has the table of parts, differences and speeds. The last ones: shader graphs (60), the
owner of the effects of particles (61: `effects.fdg`, `fx_files.fdg`, `rooms.fdg`).

## Half done

No code. Stage 62 was read and planned only, so there is no unfinished branch. The plan:

1. `graph_world.fdg` for `engine/fx/SpectraBatchWorld.*`: a map from `fx_files.write(file, true)` to the number of the effect over one `effects.Effects`, names
   `__spectrafx_batch_N` that are never used twice, `release`, the error texts of the C++; everything does nothing before `init`.
2. An owner of playback for `SpectraFxHybridPlayback.*`, `SpectraFxGpuEmitterLibrary.h`, `SpectraFxHybridEmitter.h`, `SpectraFxGpuSharedArena.h`,
   `SpectraFxGpuBillboardRenderer.h` over `fx_playback.fdg`, `fx_emitter.fdg`, `fx_arena.fdg`, `emitter_files.fdg`, `kept_files.fdg`, `particle_draw.fdg`,
   `effect_budget.fdg`, `gpu_budget.fdg`. It answers the questions `ASK_*` as `State::of` in `engine/fx/fledge/HybridPlayback.cpp`, `GpuEmitter.cpp`, `GpuArena.cpp`.
   - The playback, each emitter and each pool get a room (`rooms.room`), because their `operate` frees what it makes. Their questions go through
     `rooms.door(home, ...)`.
   - Keep the records, doors and closures of emitters in slots that are used again: answers run at home, where nothing is freed. An answer makes no arrays; it
     uses kept buffers.
   - For an empty slot: `fx_emitter.emitter` with a wish of zeros and `fx_arena.arena` with count 0 ask nothing and are not ready (read in the code, not run).
   - `move` for OpenGL ES is the kernel that writes buffers, for others the one that writes pictures; kernels come as `ptr` from the caller.
   - Numbers of looks and births (`ASK_NUMBER`) are counted for the whole program in C++: take the counters from the caller. The ledger of bytes belongs to the
     device: take its row (`gpu_budget.fdg`) from the caller too.
3. An owner for `SpectraFxEntityEffects` over `fx_entities.fdg` (a room; a new one for each table), with functions for "is this an emitter of the GPU" and "route".
4. The scene for `SpectraFxSceneHost.h` over 2, 3, `effects.fdg`, `fx_signals.Inbox`, `effect_routes.fdg`, `effect_budget.weight`, `fx_surroundings.push_at`.
   The inbox needs no room: it calls nobody, so its drains can run in a loop that frees. The order of a frame: signals of entities, inbox (256 at most, by weight if switched on),
   update of the GPU with the time held to 0..0.1; then view, 32 effects of hits, update of the particles; then drawing, particles first. The end waits for the device.

Compare 2 to 4 as `tests/fledge/view_compare/ow` does, with the recorders `gx/play.inc`, `gx/emit.inc` and `gx/many.inc`.

## Left, in this order

1. Stage 62 above.
2. The rest of `engine/fx`, the same pattern (the module with the rules exists, its owner is C++): `GraphRuntime.cpp` (`graph_play`), `GraphPool.cpp` (`graph_pool`),
   `GraphParticles.cpp` (`graph_cloud`), `GraphOnCard.cpp` (`graph_on_card`), `GpuPool.cpp` with `SpectraGpuPoolWorld.h` and `SpectraGpuParticles.h` (`particle_pool`),
   `CueScheduler.cpp` (`fx_cues`), `SceneVolumes.cpp` with `SpectraSceneVolumeWorld.h` (`volume_scene`), `GpuGas.cpp` and `GasGrid.cpp` (`gas_gpu`, `gas_box`), `EffectVolumes.cpp`,
   `EffectFlames.cpp`, `VolumeFiles.cpp`, `VolumePictures.cpp`, `KeptFiles.cpp`, `CheckpointFiles.cpp`, `SharedFields.cpp`, `ProgramAlone.cpp`.
   Not in Fledge yet: `SpectraAdaptiveCheckpoint.h`, `SpectraCheckpointReadbackBudget.h` (small rules), the numbers of versions in `FxLiveAppearance.h` and the live
   changes of births, `AnimatedModelEffectView.h`, `FxModelMesh.h` (use `model_files.fdg`, `model_scene.fdg`).
3. `engine/ui`: `GameMenus.cpp`, `UiLua.cpp`, `MatchDocuments.cpp`, `JsonModel.h`, `UiModelView`, `UiPatch`, `UiLayer` go with their callers in `apps/client`. The bridge to
   RmlUi (`engine/ui/fledge/Tree.cpp`, `Renderer.cpp`, `Letters.cpp`) and `UiStb.cpp` stay as long as RmlUi does.
4. `engine/splash`, `engine/spine`, `ParticleSystem.*` and the others under "Ready": delete the C++ when `apps/client` calls the modules.
5. The core of the view: `GameView.*`, `GameViewDraw`, `GameLook`, `GameAnimate`, `GameFx`, `GameGroundFx`, `GameOverlaysDraw`. They stand on `View.h` with
   `ModelComposition.h`, which another part of the port was writing as `scene_view.fdg` and `model_attach.fdg` (branch `claude/project-thread-lgj2ak`): look there first.
6. Not of this area any more: planets, caverns, terrain, shores, liquids, sprites of `engine/view/game` (another part of the port); `MotionWeave*`, attachments, `Appearance*`,
   `TextureGraphGpuOwner.h`, `VisibilityField.*`, `GameViewScript`, `ScriptSound`, `GameAudio` (branch `claude/project-thread-lgj2ak`).
7. The slow places in `docs/fledge/view.md`.

Border: `engine/render`, shaders and `Animation*` are not of this area.

## How to compare and land

- `tests/fledge/view_compare/README.md`: the programs, a small library in about 40 seconds, the way to old C++. Both sides in one program, the old one with
  `-Dnemi=oldn`; thousands of random and spoiled inputs; then the memory over 60,000 frames; then times with no build running.
- C++ is the build with fixed point: give `exact` false when comparing with it.
- Compiler: the commit in `engine/fledge/generated/VERSION`, now `daf7494932` of chromealex/fledge, `cargo build --release`. Run `fledge fetch --locked` in `engine/fledge`
  once. After each merge run `tools/fledge/generate.py`; generated files are not pushed.
- `FLEDGE=<compiler> tools/fledge/land.sh` merges, generates, checks the syntax and pushes. Before it, with changed C++: `python3 tools/layers/check_layers.py`,
  `python3 tools/ecs/check_ecs.py .`, `python3 tools/view/check_view_dependencies.py .`.
- C++ sides go into `engine/<area>/fledge/`; those that name types of a game into `engine/view/game/fledge/`.

## Traps

- What an operation makes is freed only in `for _ in 0..1 { r = _work(...) }`, and only if nothing inside calls an unknown function value or stores new arrays or structs in
  the object. Questions go to C through a door whose first field is the function (`engine/fledge/AskDoor.h`, `gpu.ask`), or to Fledge through `rooms.door`.
- A function value that C calls directly runs in the memory in use: what it keeps in a loop that frees is lost. Answer in another memory.
- An array or a `str` as a parameter of an operation of an object with state leaks 16 bytes for each call: pass `ptr` and a count. This may still be so in
  `nemi_fdg_game_texts`, `nemi_menus_fdg_open` and `nemi_fdg_collab_*`; not checked.
- Tickets of reads from the GPU belong to the `DeviceDoor`: keep one door as long as the object.
- A result of an export lives until the call after next. A `str` parameter is copied, `[u8]` is not. `xs[a..b]` is a copy.
- Names of exports and types are unique in the whole library. Fields of structs reach C with the largest first.
- `int` has 32 bits and stops on overflow (`long`, `unchecked`). Storing a negative number in `u32` fails. Constants are made of literals and earlier constants only. A struct
  literal needs all fields. A parameter cannot have the name of a used module. `game_data.parse` reads `//` comments only.
- Shader modules used on the CPU come in through a symlink; their type names must be unique as well.
- `Json::number(double)` rounds to 3 decimals. Never two random calls among the arguments of one call: GCC and Clang take them in another order.

## Not checked

For stages 25 to 61 nobody of this area ran: the full build, `nemi_tests`, tests on real GPUs, the MARKUP tests, a phone. `ecs_scene_hierarchy_simulation_test` was known to
fail before. At stage 61 in particular: `retire`, and drawing for the display (`display`).

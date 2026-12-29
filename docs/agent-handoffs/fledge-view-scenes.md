# Handoff: how models look and move (engine/view), in Fledge

2026-12-29. Work stopped here on purpose: the port goes on with another agent. This file is on the shared branch `claude/project-thread-85kgdi`; the code below is only on
`claude/project-thread-lgj2ak`, because it has not been compared with the old C++.

## Done and landed

Nothing of this part. No line of the old C++ was removed or changed.

## Half done, on `claude/project-thread-lgj2ak`

All in `engine/fledge`; `fledge check` accepts every module. No callers yet, and none is listed in `docs/fledge/view.md`.

| Module | Replaces | State |
| --- | --- | --- |
| `model_attach.fdg` | `engine/view/ModelComposition.h` | written, not compared |
| `scene_view.fdg` | `engine/view/View.h` | written, not compared |
| `stage_copy.fdg` | the copy of a presentation world in `View::cloneForPreparation` | written, not compared |
| `camera_copy.fdg` | `engine/view/CameraModelSnapshot.h` | written, not compared |
| `scene_layers.fdg` | `engine/view/SceneLayers.h`, `SceneLayerProviders.h` | written, own test passes, not compared |
| `graph_history.fdg` | `engine/render/graph/GraphTelemetry.h` | written, own test passes, not compared |
| `view_trial.fdg` | the test of the first four: random scenes | runs through without a fault; its sum was made by the modules themselves, so it proves nothing about the C++ |

Left out on purpose: the budget of kept scratch memory of `View.h` (`setRetargetScratchBudgetBytes`), a detail of C++ memory. `View` in C++ creates its worker threads itself; in Fledge the
host gives a scheduler to `view(threads)`.

## Next, in this order

1. Compare `view_trial.fdg` with the C++ (below), correct what differs, record the sums, and compare the two small modules. Add lines such as
   ``- `engine/view/View.h`: `scene_view.fdg` `` to `docs/fledge/view.md` under "Ready, waits for its callers" (`progress.py` reads this form), then land with
   `FLEDGE=<compiler> tools/fledge/land.sh`. `GameView`, `GameLook`, `GameAnimate` belong to the part "effects and interface" and are to be built on `scene_view.fdg`.
2. `engine/view/VisibilityField.*` (680 lines): fog of war on the map, on top of `fog_look.fdg`, `fog_field.fdg` and `gpu.fdg`.
3. Attachments: `AttachmentLayout.h`, `ImportedAttachmentAuthoring.h`, `EcsAttachmentScene.h`, `SceneAttachmentHost.h`, `AnimatedSceneAttachmentSources.h` (1,380).
4. `MotionWeave*.h` of `engine/view` (1,710): `CameraFrame`, `SceneAssetBuilder`, `SceneCoordinatorAdapter`, `SceneGameHost`, `SceneOwnedHost`, `ScenePrefabBindings`, `ScenePublication`.
5. `AppearanceAssetRegistry.h`, `AppearanceAuthoringService.h`, `AppearanceChoiceAuthoring.h`, `AppearancePacket.h` (1,390).
6. `TextureGraphGpuOwner.h` (1,195), on `texture_run.fdg`.
7. `engine/view/game`: `GameViewScript.*` with `GameViewScriptFledge.inl` (1,970), `ScriptSound.*` (310), `GameAudio.cpp` (240) with `engine/audio/GameAudio.h`, `ScriptSound.h`. The sound engine is
   Fledge already (`sound_engine.fdg`, `game_sounds.fdg`).

None of 2 to 7 is begun. Everything moves, also what only tests use.

## How to compare with the old code

- Compiler: chromealex/fledge at the commit in `engine/fledge/generated/VERSION`, `cargo build --release`. After a merge run `FLEDGE=<compiler> python3 tools/fledge/generate.py` once; do not commit its output.
- The old C++ is still in the tree. Write a C++ program that makes the same scenes as `view_trial.fdg`, call by call from the same `Dice` (`capture_trial.fdg`: xorshift, FNV sum), plays them with
  `nemi::view::View` and `render::CameraModelSnapshot`, and prints the sum of each seed. Call `play(seed, true)` on the Fledge side: then every bit counts. Record rounded sums (`false`) in the test, since the last
  bits of a sine differ between platforms. This program is not written yet.
- `Renderer3D` need not run: `#define private public`, a zeroed block of memory as the renderer with only `camPos_` set, and own definitions of `drawModel`, `drawMesh`, `drawSelectionMesh`, `line`, `triangle`,
  `quadXZ`, `circleXZ` that add to the sum (`drawModel` also has to call `modelPacketTap_`, the others `geometryPacketTap_`). Link the objects of `engine/{data,core,fledge,render,animation}` and their `fledge/`
  folders with the C of `tools/fledge/object.sh <out.o>` (over a minute) and `-Wl,--unresolved-symbols=ignore-all`.
- In the C++ a level of detail keeps its state by the addresses of its maps and plans; in Fledge `Level.change` stands for them, so give the C++ new objects where the trial takes a new number.
- When a sum differs, print the numbers that go into it for that seed and look for the first other one.

## Not run

Any comparison with the old C++, `tools/fledge/module_tests.py`, `nemi_tests`, a real GPU, wasm, macOS, Windows, speed. The whole was not built.

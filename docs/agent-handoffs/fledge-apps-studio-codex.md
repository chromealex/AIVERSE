# Studio shells and services in Fledge: state for whoever goes on

Written 2026-12-29 for the next agent, who sees only the repositories. Area: `apps/studio-*`, `tools/vivid-creator`, `engine/{services,playtest,agent_bridge,
livepatch,scene,markup,pulse,mods,atlas}`, `apps/renderbench`, `apps/client/Markup*.h`, buildings and voxels of `engine/toolkit`. Not in it: `apps/editor`, `tools`.
In `apps/studio-native`, the asset transfers and the two journals (`StudioAssetTransfers.*`, `StudioAssetReferences.h`, `StudioMoveJournal.h`,
`StudioMaterialPublicationJournal.h`) belong to the editor area.

## Rules of the owner

- 6.0.0 comes out only when the whole engine is Fledge. Write Fledge that calls Fledge; a bridge to C++ only where the branch would not build without it. A module
  may land although nothing calls it; its C++ stays until its callers move, and `docs/fledge/<area>.md` says so under "Ready, waits for its callers".
- Nothing is dropped, also what only tests use. Every module is compared with the old code before it lands. Speed is tuned after everything is moved, but before
  6.0.0; slow places are noted in `docs/fledge/<area>.md`.
- No copies of algorithms that are packages of Fledge: use them, extend them there.
- Every stage gets its own handoff here and is pushed together with it. Progress is told with both numbers of `python3 tools/fledge/progress.py`.
- RmlUi may stay in C++; ImGui leaves the engine.

## Done

All of the area except `apps/studio-native` is written. What is still C++ there waits for its callers or for the C++ `Simulation`
(`engine/livepatch`: ObjectPatch, LogicPatch, Relaunch, LuaTwinParity, NativeParity) or draws with ImGui (windows of the render bench, vivid-creator, MARKUP).
In `apps/studio-native` everything listed in `docs/fledge/apps.md` is written; the handoffs `fledge-apps-studio-*.md` say what was compared and what was not.
All engine, at this point: 31.4 % moved, 53.9 % written.

## Half done, on `claude/project-thread-mg3t7w` only

The last commit there ("unfinished: starting a game from Studio ...") is NOT on the shared branch. Tests of the modules pass; nothing was compared with the
old code, no marks in `docs/fledge/apps.md` yet.

| Module of `apps/editor/fledge` | Old code in `apps/studio-native` |
| --- | --- |
| `play_launch.fdg` (uses `studio_host.check_server`) | `StudioGameLaunch.h`, `StudioNetworkPlay.h` |
| `region_borders.fdg` | `StudioRegionBorders.h` |
| `project_review.fdg` | `StudioProjectMigration.h` |
| `mark_facts.fdg` | `StudioSceneMarks.h` |
| `scene_lamps.fdg`, `studio_lamps.fdg` made callable | `StudioAuthoredLights.h` |
| `engine/fledge/caption_font.fdg` | `StudioCaptionFont.h` |

`tests/fledge/compare/studio/cmp41` on that branch has the Fledge side (`try41.fdg`, checked by the compiler) and stand-ins for `Workspace.h` and
`StudioScene.h`. Its `cmp.cpp` is not written. Next: write it like that of `cmp40`, run both kinds of numbers, add the marks, land.

## Left in `apps/studio-native`, in this order

1. `StudioPlanetGlobe.h`, `StudioPlanetCavernsRim.h`, then `StudioCavernsPreview.h`: they need the reader of planetary cave regions
   (`apps/editor/core/TerraWeavePlanetCavernsDoc.h`), which has no Fledge of its own yet; the parts are in `cave_planet.fdg`, `cave_chart.fdg`, `cave_rim.fdg`.
2. `StudioWindPreview.h`: the state is small, the library of curves needs `WindMaskLibrary` of `engine/render/WindRig.h` (another thread was moving it).
3. Rest of `StudioBuildingRegeneration.h` (recipes are found by `building_sources.fdg`, reading and making again are not there), `StudioBuildingMaterialPublish.h`,
   `StudioHumanCharacterBuild.h` (only its files are in `studio_files.fdg` and `character_files.fdg`), `StudioHumanCreator.cpp`.
4. Small ones without a renderer: `StudioAgentHistoryPolicy.h`, `StudioHierarchyFrame.h`, `StudioMapBlocks.h`, `StudioMaterialValidation.h`, `StudioMacroMaterialPatch.h`,
   `StudioVisualPicking.h`, `StudioModelPicking.h`, `StudioFont6x11.h`, `StudioTelemetry.h`, `StudioLightBakeFiles.h`, `StudioLightBakeJob.h`, `StudioEffectPlayback.h`,
   `StudioPhysisRemoteFields.h`, `StudioOverlayPlan.h`.
5. After the simulation: `StudioPlanet*Snapshot.h`, `StudioRuntimeInspect.h`, `StudioRuntimeEdit.h`, `StudioPlanetForestWeather.h`, `StudioPhysisFieldEdit.h`.
6. After the renderer: `StudioScene*`, `StudioGameSurface*`, `StudioPreviewRenderer*`, `StudioFacial*`, `StudioSpectra*`, panels and render targets.
7. Last: `StudioSession`, `StudioHost` and the windows of `linux`, `mac`, `win`.

## Comparing

`tests/fledge/compare/studio` has the programs of all stages and a README. In short: a file that exports the module to C, one C++ program with the old headers,
one random script for both, texts compared, files on the disk too. Run it with fixed and with floating point if numbers of the simulation count.

## Landing

`FLEDGE=<compiler> tools/fledge/land.sh`, 4 to 10 minutes, tracked files must be clean and stay so meanwhile. The compiler is built from `chromealex/fledge` at
the commit in `engine/fledge/generated/VERSION`; one that is older refuses. Before a commit put `*/fledge/generated` back as it was: generated files are not pushed with a stage.
The script checks modules of `engine/fledge` and the syntax of C++ there; for the editor library run `fledge test nemi_editor_fdg.fdg` and the test of every new
module in `apps/editor/fledge`. Once after a merge with a new `fledge.lock`: `fledge fetch --locked` in `engine/fledge`.

## Traps

- Look whether a name is free before making a module: about 1,900 share two folders. `studio_play.fdg` and `fonts.fdg` are taken, for example.
- `apps/editor/fledge` has links to modules of the engine. `sed -i` turns a link into a file. The library runs in Studio on the web too: no `process`, no `image`.
- Names of structs are unique in a library, and no type may be exported by two libraries.
- `vec3` and `mat4` do not work inside of functions with a type parameter, `==` does not work on `[long]`, a constant list holds only literals, `T?!` is not allowed: use an
  empty string or list for "none".
- `f64("1e999")` stops the program: ask `is_f64` first, or use `scene_objects.value`.
- A function `-> !` cannot stand in `if` or `??`; wrap it as `bool!`.
- Three compiles of `StudioSession.cpp` at once run out of 16 GB.

## Never run for this area

Full CTest after the stages, a real Studio, speed, MSVC, macOS, the web.

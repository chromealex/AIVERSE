# Handoff: museum demo loading screen (branch `museum/splash`)

Feature manifest: `docs/features/renderbench-loading-screen.json`. Owner rules: AGENTS.md, render contract
(no new screen pipeline: the engine splash owns it), `docs/game-format.md` "Icons and splash" (block format).
Base: `origin/museum/integration` at `fd99be810`. Never merge into `main` from here; MAIN integrator squashes.

Request (user): «у демо должен быть лого движка при загрузке и плавная загрузка» — the museum demo
(`aiverse_renderbench --walk`, the Mac/Windows download) showed a black or frozen window while the scene,
MetaHumans, STRATA, shadows and the light grid initialised, then popped in.

## Stage 1 — code (SHA `c5b754171f1b792b9beb636d85e564037c7bb48b`)

Reuse, no second splash system: the walk is one more consumer of the engine's shared `splash::Boot`
(`engine/splash/SplashBoot.h`, used by the game / actor / voxel clients) with its default AIVERSE screen
(`splash::defaultBlock`, logo layers `engine/assets/branding/splash_*.png`, progress bar, crossfade).

- `engine/splash/SplashBoot.{h,cpp}` (generic, opt-in, existing users unchanged): `Hooks::stepUntil`
  (a step that returns false is called again next frame — worker jobs, sliced uploads, warm-up),
  `Hooks::stepProgress` (finished share of the running step, fills its weighted part of the bar),
  `Hooks::overlayFades` (overlay also runs while the screen fades); accessors `fading()`, `step()`,
  `opacity()`, `shownProgress()`. Off mode loops `stepUntil` inside init.
- `apps/renderbench/Bench.h`: `init()` split into `kInitSteps = 8` steps (`initStep`), weights
  3,3,4,1,2,1,3,5, labels RU · EN:
  0 scene — cameras, renderer, PRISMA; main model `loadModel` on a worker (file reads without platform state);
  1 exhibits — `SceneAssets::load` one model per frame (new first/count range), then VIVID recipe, light counts;
  2 shadows — point-shadow / bounce / probe-GI bake on a worker (progress = baked lights);
  3 lighting — animated geometry, Luma, dynamic GI (GPU objects, owner thread);
  4 light grid — cache decode or `StaticLightGrid::build` on a worker, upload on the owner thread;
  5 halls — report, walk collision, range, static geometryScene, LOD gallery;
  6 textures — main model `ModelUploadSlices` (~96 MB per frame), `uploadModel`, then renderer settings / walk bar;
  7 warm-up (screen only) — `BenchStreaming::settleStep` (new: `settle()` a slice per frame), VIVID humans of a
    wanted cell (`VividHumans::ready/readiness`, non-blocking `sync`), `warmModelPipelinesChecked` for every
    resident model, then real `draw()` frames under the screen until no shader/pipeline was built for 8 frames
    (`prewarming`: no walking, frames kept out of the stall histogram and the walk pacing).
  Without the screen `init()` runs the same steps back to back; the warm-up is skipped (frame 0 settles as before).
- `apps/renderbench/BenchSplash.h` (new): mode (`--walk` full; `--walk --capture` / autopilot: LoadingOnly;
  no `--walk`: never), block (`walk.splash` or `{"base":"engine","fadeOut":0.8}`), image reads through the
  hosted view (`HostedView::engineAssets` = build-tree engine assets, else `<scene>/engine/branding`),
  overlay with the engine `ImGuiLayer` (UI font, Latin + Cyrillic, density = framebuffer scale): "AIVERSE",
  subtitle (`walk.title`), stage + percent above the bar, all faded with the screen. `--splash-frames DIR`
  writes the frames of the screen and fade (one capture at a time, <= 960 px).
- `main.cpp`: init/frame/event/shutdown through BenchSplash; while loading only Esc (quit) reaches the demo.
- `tools/renderbench/museum_terra.py` copies `splash_*.png` into `<scene>/engine/branding` (Mac run.command
  and the Windows workflow both call it); the Windows workflow checks the logo is in the package.
- `tests/splash/boot_steps.cpp` (`splash_boot_steps`): stepUntil order, partial progress (0.5 of a 1-2-1
  weighted run), overlay through the fade, Off mode — on the headless CPU device.
- `CMakeLists.txt`: renderbench links `aiverse_splash`; the new test target.

Local checks (cloud container, no build per the session rules): `clang++ -fsyntax-only` of
`apps/renderbench/main.cpp` with `AIVERSE_BENCH_WALK/RANGE/VIVID` (only the pre-existing
`BenchStreaming.h:252` missing-initializer warning), of `engine/splash/SplashBoot.cpp` and the new test:
clean. `tools/msvc/check_string_limits.py`: 0 oversized pieces.

Tests: Mac build + `splash_boot_steps` / `splash_choice` + walk runs queued as `splash-1`
(`/Volumes/KINGSTON/aiverse-buildq/done/splash-1.{status,log}`): **NOT RUN yet at this commit.**
Windows CI: push to `museum/windows-splash` (run 46398176834): **result pending.**

Known limit (not this branch's area): the hall-strata STRATA publish is one 4.1 s owner-thread call
(`a-integ-2` log: "hall-strata resident in 4381.9 ms (... publish 4122.0 ms)"); inside the warm-up it is one
long frame — the screen holds still for that time instead of a black window. Splitting it is STRATA work.

Next: read `splash-1`, look at the frames, fix what they show, record evidence in the manifest.

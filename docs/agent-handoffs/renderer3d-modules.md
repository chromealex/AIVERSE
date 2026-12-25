# Renderer3D modules

Base 20c17dff94. Branch claude/renderer3d-modules. Module table and rules: docs/agents/renderer3d-modules.md.

## What changed

Earlier stages (renderer3d-selection-pass) split the methods of `Renderer3D` into files but left one class with every
field. Here the state moves too. 25 classes own the shadows, water, tracing, mirrors, probes, motion, surfaces, MACRO,
pipelines, batches, caches, custom draws and diagnostics. `Renderer3D` holds them by value, forwards its public API and
schedules the frame. `Renderer3D.h` went from 3958 to 1765 lines. Value types used without the renderer have their own
headers (`MeshBuilder.h`, `RenderSettings.h`, `PostProcess.h`, `ModelDraw.h`, `ModelRenderStats.h`), included by
`Renderer3D.h`.

Every public name of `Renderer3D` is still there. Code moved verbatim except for the access path. Two deliberate
differences: abandoned scenes and `beginScene` now share one reset per module, and modules release their resources
together in `Renderer3D::shutdown()` after the idle barrier.

`TerrainRenderer` is a friend of the renderer and used its fields; it now calls `VirtualShadowPass`.
`Renderer3DModelShadows.cpp` is gone: its content is in `Renderer3DVirtualShadows.cpp` and `Renderer3DShadows.cpp`.

## Verification

macOS arm64, Metal, Release, unmodified base in its own worktree.

- Full build: one target fails, `aiverse_demo_anatomy_fps_spas`. It fails on the base as well.
- CTest, 1180 tests: `nereid_sea_renderer`, `strata_metal_two_pass_hiz` and `lighting_animated_host` fail, on the base
  too, with the same messages. The same seven tests are skipped. `online_backend` failed once in the parallel run and passed
  twice alone; it passed on the base. `compute_twin_catalog` failed until the catalog named the moved file. The full run
  was made before that last fix; afterwards the failed tests and the parity fixtures were repeated.
- `docs/evidence/renderer3d-modules-parity-mac.json`: 22 fixture frames identical to the base.
- 52 frames at up to 1920x1080 identical to the base: the museum scene from 17 cameras, the same scene with planar mirrors,
  reflection probes, a river, a far shadow cascade, ray tracing and its reflections, the low and baseline profiles,
  the persistent, static cache, multi-draw, ICB and MACRO switches, and five demos in the game client. The scene is a
  local copy without two generated plants and with smaller static light shadows.
- 11 frames of `tests/render/verify_nereid_flow.py` identical to the base.
- Client frames depend on how many frames loading took. One earlier run of `client-command-controls` differed by one
  animation step; 30 later runs of each build were identical. `model-triplanar` has several variants in both builds.

## Not checked

- Vulkan, GLES, WebGL and WebGPU frames. The browser branches (`__EMSCRIPTEN__`) and Debug branches passed a compiler
  syntax check on macOS only, the former with a stub of the Emscripten header.
- Performance was not measured.
- The sun virtual shadow modes of the museum scene were refused by the scene certificate, in both builds. Virtual
  shadows are covered by the `sun_vsm_*` tests, not by those frames.
- The Mac quick run on the merged tree, required before main.

## Next

Water, MACRO and trace state still have fields that several modules touch through `Renderer3D`. The next step would be to
move `renderReflection` and `renderSpotShadow` out of the host.

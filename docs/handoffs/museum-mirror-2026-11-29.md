# Museum hall 4 planar mirror — handoff 2026-11-29

Branch `museum/mirror` (base `feature/material-showcase-20261129` 37ca4e6d0; main NOT merged in). Code commit 3203fa263.

## Changes
- Engine (any game): `engine/render/PlanarMirror.h` (data, JSON `planar_mirror::parse`, reflection matrix, oblique near plane on a combined matrix, clipped footprint), `PlanarMirrorShaders.h` (GLSL + MSL surface), `Renderer3DMirror.cpp` (pass + surface). Hooks: `Renderer3D.h/.cpp` (`setPlanarMirrors`, `planarMirrorStats`, call after `renderReflection()`, surface after opaque scene, shutdown), `Renderer3DModels.cpp` (two water-only reflection culls skipped in the mirror pass). Shaders.h / LightShaders.h untouched.
- One mirror per frame (largest on screen); skipped when behind/off-screen/too small/beyond maxDistance/CPU-occluded; pass scissored to the mirror's screen box at resolutionScale.
- renderbench: recipe `"planarMirrors"` (off in profile low), rows `planarMirror*`.
- Museum: hall 4 back wall mirror 5.6 x 2.8 m (scale 0.75, maxDistance 16 m) with steel frame + polished backing; camera index 8 `Hall4-Mirror` (appended, other indices unchanged); `run.command` regenerates the scene when the generator is newer than scene.json (terra/ and strata/cooked kept).
- Test `tests/render/planar_mirror.cpp` (`--unit` in CTest; real-backend mode). Docs: lighting.md, aiverse-lighting skill, museum README, roadmap (in-progress), feature manifest docs/features/planar-mirrors.json (still scaffold/not_run).

## Tests really run (Linux, gcc 13, Release, build /home/claude/build-mirror)
- Built aiverse_planar_mirror and aiverse_renderbench, no warnings in changed files.
- `ctest -R planar_mirror_unit`: passed.
- `aiverse_planar_mirror` under Xvfb: GL (llvmpipe) ok, Vulkan (lavapipe) ok — red box reflected, box behind mirror clipped, mirror off shows panel. Images docs/evidence/museum-mirror-20261129/test-*.png.
- renderbench museum (--no-strata, no terra, 960x540, GL llvmpipe, --profile full, camera 8): mirror shows the hall correctly — docs/evidence/museum-mirror-20261129/hall4-mirror-gl.png.

## Not run
Metal/MSL (not compiled here), Mac quick gate, D3D (no HLSL: mirrors skip there), performance on Mac, walk mode.

## Check on Mac
1. git pull; `./run.command stills` (scene regenerates automatically) — camera-8.png must show the room reflected in the back-wall mirror, no MSL compile error in the log.
2. Walk into hall 4 (ramp, 6.75 m): reflection follows the view, no gaps at the edges, glass blocks and LED strips visible in it; nothing from behind the wall; no flicker at the frame.
3. Camera: eye (-15.0, 8.4, -2.4), target (-21.9, 8.15, 0.9), fov 55 (camera 8).
4. If too costly: lower resolutionScale in museum_showcase.py (0.5).
Next: Metal verification, MCP/Studio authoring, ECS component, multiple mirrors per frame.

# Museum SSR fix — handoff 2026-11-29

Branch `museum/ssr` (worktree `/home/claude/wt-ssr`), based on `feature/material-showcase-20261129`
37ca4e6d0. Code commit **0df91dd17**; this handoff is the next commit on the branch.

## Problem (owner screenshots, Metal)
Reflections looked like stacked slices/"cubes", chrome and gold spheres had black holes, glossy
spheres left banded rings on the floor, LED strips broke into chunks, a gold sculpture left stretched
columns in a marble floor, a ramp near a pillar showed white specks, glass boxes were not reflected.

Two SSR paths run in the museum (`--profile full`):
1. Forward SSR of the trace tier (`Renderer3D`, `Shaders.h` `AIVERSE_GLSL_SSR_AT`/`AIVERSE_MSL_SSR`):
   water and, with `setModelReflectionsEnabled`, every opaque PBR model with roughness < 0.8 (the
   floors are models too). It ignored the recipe (`trace3` hard-coded 48 m / 0.6 / 16 steps), had a
   24-step cap and x1.12 geometric world steps starting at ~1 m, no jitter, 4 bisections and a
   hard thickness `break`. Causes: slices/rings (coarse un-jittered steps), black holes (the first
   1 m step lands behind the sphere; the "hit" sampled the sphere's own dark captured pixels —
   the environment fallback on a real miss was fine), chunked LED strips.
2. PRISMA `screenSpaceReflections` (post, surfaces with normal.y >= minNormalY): quadratic steps and
   thickness `max(thickness, 1.5 x world step)` accepted rays passing far behind objects (stretched
   columns, specks).

## Changes (0df91dd17)
- `engine/render/Shaders.h`: new `ssrTrace(wpos, n, V, rough, hit)` (GLSL + MSL, kept in sync);
  `ssrWater` is a wrapper (rough 0). Ray clipped in front of the camera and to the viewport,
  equal SCREEN steps (perspective-correct depth; `ceil(span px / 2)` clamped 4..`trace3.z`, loop cap
  64), per-pixel interleaved-gradient jitter varying per frame (`camPos.w` time) for
  temporalResolve. Hit = crossing front→behind, 6 bisections, accepted if within `trace3.y`
  thickness (+ residual step slack) and in front of the start's tangent plane (no self hits);
  otherwise the ray keeps marching. Rough: 5-tap cone footprint rotated per pixel; HDR clamp at
  luma 32. Edge fade 8 % of the screen, distance fade over the last 30 %. Miss: `hit = 0`.
- `engine/render/ModelShaders.h` (GLSL + MSL): models call `ssrTrace(..., rough, hit)` and blend
  `(reflected * (F0*AB.x + AB.y) - ambSpec) * ao * hit`, `hit *= 1 - smoothstep(0.45, 0.8, rough)`
  (was Schlick weight times `(1-rough)^2`). A miss keeps `ambSpec` (environment / HDR probe /
  hemisphere) — never black.
- `engine/render/PrismaShadersExtra.h`: `kSsr` rewritten with the same algorithm (`kSsrHelpers`:
  HDR clamp, perspective-correct distance); `Prisma.cpp` registers the helpers.
- One recipe for both paths: `PostProcess::screenReflectionRay` (new virtual, `Renderer3D.h`),
  implemented by `Prisma` (active `screenSpaceReflections` effect with intensity > 0), forwarded by
  `PrismaScreenLighting` and `LumaWeavePostProcess`. `Renderer3D::render` copies it into `trace3`
  each frame; without the effect `Renderer3D::setScreenReflections(distance, thickness, steps)`
  applies (defaults 48 m, 0.6 m, 32 steps; getters `screenReflection*`).
- Glass: the PRISMA pass samples the colour after transparents and the PRISMA depth, into which
  `kDrawTransparent` objects write their depth after blending (`renderModels(4)`), so alpha-blended
  glass is reflected on floors at its own depth. The forward model path cannot see glass (it shades
  opaque models before transparents, from the opaque capture — kept that way to avoid feedback).
- `tools/renderbench/museum_showcase.py` (generates `demos/museum/scene/scene.json`): SSR
  `steps` 48→64, `roughness` 0.4→0.25, `edgeFade` 0.12→0.1; `groundColor` 0.08→0.14 (the
  hemisphere fallback that downward rays of chrome show on a miss). Regenerate the scene.
- `tests/render/ssr_shader_compile.cpp` + `CMakeLists.txt` (`ssr_shader_compile`, under
  `AIVERSE_VULKAN` + `AIVERSE_BUILD_TESTS`): compiles the lit shader, 5 model permutations and the
  PRISMA SSR pass for GLSL ES 3.00, GLSL 3.30 core and Vulkan SPIR-V (vendored glslang, CPU only),
  plus source contracts (64-step loop, no geometric steps, roughness passed in GLSL and MSL).
- `docs/prisma.md`: Stage 99.1 note; Stage 99 table row updated.

## Tests really run (Linux x86_64, clang, `/tmp/build-ssr`, Release, `-DAIVERSE_SPIRV_OPT=OFF
-DAIVERSE_BUILD_TESTS=ON -DAIVERSE_BUILD_RENDERBENCH=ON`)
- `ctest -R "prisma_new_effects|ssr_shader_compile"`: 2/2 passed (`ssr_shader_compile` 43 PASS
  lines: GLSL ES 3.00 / GLSL 3.30 / SPIR-V, LDR + HDR).
- Compiled without errors or warnings: `Renderer3D.cpp`, `Renderer3DModels.cpp`, `Renderer3DTrace.cpp`,
  `Prisma.cpp`, `PrismaScreenLighting.cpp` (aiverse_runtime objects), `apps/renderbench/main.cpp`
  (Bench.h, includes `LumaWeavePostProcess.h`).

## Not run
- **MSL is not compiled here** (no Metal toolchain on Linux): the Metal model, lit and PRISMA SSR
  shaders compile only at run time on the Mac. Any Metal compile error shows as a model pipeline or
  "[postfx] prisma screen-space reflections" error in the renderbench log.
- No GPU run, no capture, full `aiverse_renderbench` link, merged-tree Mac quick gate
  (`run-tests.sh --quick`), Windows/Vulkan, Web, mobile.

## Check on the Mac (coordinator)
1. Build `aiverse_renderbench` (KINGSTON tree from the museum handoff) and regenerate the scene
   (`demos/museum/run.command stills`, which re-runs `museum_showcase.py`).
2. Log: no shader errors; report `settings.ssr` true.
3. Stills, compare with `docs/evidence/museum-20261129/`:
   - `Hall1-Materials`: chrome and gold spheres without black holes (lower part shows the floor or
     the dim hemisphere fallback), floor reflections of the spheres without slices or rings.
   - `Hall4-Glass`: tinted glass boxes now appear in the floor reflection; mirror floor/wall sharp,
     LED strips continuous lines in the reflection.
   - `Hall5-STRATA`: bronze knot reflected in the marble floor without stretched columns.
   - `Ramp` and `Atrium`: no white specks or black band next to the pillar / handrail kerb.
   - `Hall2-Luma`: neon strip reflections continuous.
4. Motion (walk or `diag`): reflections stable, no crawling slices; temporal noise of hall 1 not
   worse than the previous 0.61 mean RGB8 (`diag`). Jitter noise must be resolved by
   temporalResolve; if visible at the walk frame rate, raise `historyWeight` or lower the jitter.
5. Performance: forward SSR now marches up to 64 screen steps + 6 bisections + 5 taps for every
   glossy pixel (was ≤ 24 + 4); compare frame time with the previous run.

## Next step
Mac verification above; if clean, include in the museum branch's squash to main. Possible follow-up:
a reflection probe / environment for the museum (renderbench has no `setModelEnvironment` recipe
key) so SSR misses fall back to a captured interior instead of the hemisphere colour.

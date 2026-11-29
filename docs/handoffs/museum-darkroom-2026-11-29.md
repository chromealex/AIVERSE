# Museum dark room: triangular light patches on the walls — handoff 2026-11-29

Branch `museum/darkroom` (worktree `/home/claude/wt-dark`), based on `feature/material-showcase-20261129`
1096032ea. Code commit **9fca01a02** (shader, test, manifest, evidence); this handoff commit sits on top.

## Diagnosis

User report (Metal tour video, camera `DarkRoom`, 10–15 s): blotchy, triangular light/dark patches on the
wall panels, mostly the upper part of the left wall. Ablations on Linux GL (llvmpipe), DarkRoom camera
(index 9), museum scene without STRATA/streaming, 960x540, `--profile full --warmup 30`:

| Variant | Upper-left wall band |
|---|---|
| as generated | present (bright, diagonal lower edge) |
| `staticPointShadows: false` | present (image changes by 0.016/255 on average: the room's 2 lights are weak) |
| no `dynamicGI` | present |
| `sunIntensity: 0` | **gone** |
| no ambient sky/ground | present (lit by the sun alone) |

So the band is **sunlight inside a closed room**. A CPU ray cast of the sun direction against the generated
`museum.gltf` (scratch script, not committed) from a 30 x 9 grid on each dark-room wall: every ray blocked —
the room is sealed geometrically, the light is a shadow-map artefact.

Root cause in shared engine code: `shadowAtSurface` (engine/render/Shaders.h, GLSL and MSL) uses a
receiver-plane depth gradient from `dFdx/dFdy` to offset each PCSS blocker-search and filter tap. For a
receiver almost parallel to the sun (the museum sun is 10.7° off vertical, so every wall), that gradient
is practically unbounded; extrapolating the wall plane across a 0.05–0.35 m disk lifts the taps several
metres above the room's roof (shell top 0.25 m above the 3.2 m ceiling), so up to half the taps read "lit".
The lift shrinks with distance below the roof → a bright band under the ceiling whose lower edge follows the
disk/derivative quads → the "triangular" patches. Only walls facing the sun's azimuth (the left wall in this
camera) receive it (`ndl > 0`). The cloud-like blotches elsewhere are the concrete albedo texture.

Not the cause: static point-shadow cubes, the GI probe field (no `staticPointBounce`/`probeGI` in the museum,
so `gridIndirect` is off), star emitters, mesh vertex AO (`meshOcclusion` not used by the museum).

## Change

- `engine/render/Shaders.h`: after the gradient is computed (both twins), its length is bounded to
  `2 * depthPerWorld / uvPerWorld` (2 m of light depth per metre across, ≈ 63° from the light). Surfaces up to
  that slope keep exact receiver-plane correction; more grazing ones keep the existing normal offset
  (`offset * (0.35 + k)`) against acne and get at most `ndl ≤ 0.45` of sun anyway. Cost: one `length` and a
  compare per shadowed pixel, no extra fetches.
- `tests/render/sun_shadow_slope_glsl_test.cpp` + CTest `sun_shadow_slope_glsl`: the bound exists in both
  GLSL and MSL before the first `dot(gradient, …)`, and the model FS compiles (glslang) as GL 3.3, ES 3.00, 4.50.
- `docs/agents/lighting.md` note, manifest `docs/features/museum-darkroom-sun-leak.json`.
- Museum generator unchanged (no museum-specific cause); static light grid budget unchanged:
  `museum_check.py` → `static light grid texels: 4057674 of 4194304`, `RESULT: OK`.

## Tests really run (Linux x86_64, GCC 13, Release, Ninja, `/home/claude/build-dark`, at 9fca01a02's tree)

- `ninja aiverse_renderbench` (configured `-DAIVERSE_BUILD_RENDERBENCH=ON -DAIVERSE_ENABLE_PHYSICS=ON`): built.
- `ctest -R '^(sun_shadow_slope_glsl|light_shaders_glsl)$'`: 2/2 passed.
- `python3 tools/renderbench/museum_showcase.py <scene>` + `museum_check.py <scene>`: RESULT OK (above).
- `xvfb-run aiverse_renderbench --scene scene-dark.json --profile full --camera N --warmup 30 --samples 2
  --capture …`, device `GLES3 llvmpipe (Mesa 25.2.8)`. "Before" used a binary built from the same base commit
  (`/home/claude/build-vivid`, unrelated VIVID working-tree changes only), "after" this branch. Looked at all:
  - DarkRoom (9): `docs/evidence/museum-darkroom-20261129/darkroom-{before,after}-gl.png` and ×12 exposure
    boosts `*-x12.png` — the sunlit band on the upper left wall is gone, matching the `sunIntensity 0`
    ablation (`darkroom-nosun-nogi-gl-x12.png`). Metal report frame for reference: `darkroom-metal-report.png`.
  - Landing-Hall3 (12), Hall6-Range (15): `landing-hall3-after-gl.png`, `hall6-after-gl.png` — no sun there,
    images unchanged (mean |Δ| 0.12 and 0.17 of 255); no sun band of this kind in those halls.
  - Terrace (6, sun through the oculus): `terrace-before-after-gl.png` — sun disc and shadows unchanged
    (mean |Δ| 0.12/255).

## Not run / open

- MSL not compiled (no Metal here); Vulkan not rendered (no lavapipe run); Mac quick gate not run;
  no `tools/agents/evidence.py` test report recorded.
- Seen on llvmpipe only, not part of this fix: (1) PRISMA `ambientOcclusion` draws strong vertical wedge
  stripes on the dark-room walls/plinth at the Linux quality tier (gone with AO off:
  `darkroom-noao-nogi-gl-x12.png`; not visible in the Metal frame); (2) dashed diagonal streaks on the upper
  Hall 6 left wall, unaffected by this change (likely reflection/SSR — owned by `museum/ssr`).

## Next step (Mac)

`./run.command stills` (regenerates nothing: generator unchanged) and the tour video: in the dark room the
upper left wall must read as evenly lit concrete under the ceiling, no bright diagonal band while the eye
adapts. Also glance at sunlit exteriors at low sun (walk time-of-day "evening") for acne on grazing walls.

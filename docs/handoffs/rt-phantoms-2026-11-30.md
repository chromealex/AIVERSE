# rt/phantoms — black "tubes" in the RT floor reflections of museum hall 4 (2026-11-30)

Branch `rt/phantoms` from `origin/main` 8b6b6a8bf (rt/fixes-m3 squash). Not merged; the owner checks on the Mac.
Linux: clang 18 Release, Mesa lavapipe (Vulkan 1.4.318, software ray query).

## Result: not phantom geometry

The museum was regenerated here (`AIVERSE_MUSEUM_RT=1 museum_showcase.py <dir> --no-strata`, VIVID removed, terra
placeholders removed, 640x360). The black tubes reproduce on lavapipe on camera 3 (Hall4-Glass), hybrid,
`--profile full`: under the gold sphere, under the violet glass block, and along the wall LED strips. They are not
geometry:
- with the new reflection instance view (`--rt-debug reflection`, below), every reflected pixel there hits the hall
  shell or the objects the raster shows. The TLAS has nothing extra there: 383 instances, all `drawModel`, list in
  the report;
- the raw traced radiance (composite bypassed) has no dark area: the wall and LEDs reflect correctly
  (`docs/evidence/rt-phantoms-20261130/hall4-traced-E-colour-lavapipe.png`, left);
- the dark shapes are exactly the shapes of the box-probe LED reflections in the specular G-buffer E (middle):
  blurred rectangles / capsules ("tubes").

**Cause.** The RT composite replaces the environment specular the model shader added:
`colour + (L_rt * W - E) * weight`. The scene colour reaching PRISMA had been attenuated before the composite by
`PrismaScreenLighting`: the volumetric light / aerial haze that renderbench `--profile full` (and so the museum)
runs in front of PRISMA. E, captured in the model shader, was not attenuated.
- Measured on the floor around the strips: E ~1.2x the colour with the volumetric pass on, ~1.07x without, equal
  with `--profile hdr`.
- Where E is large, i.e. the bright box-probe reflections of the 16x emissive LED strips, `colour - E` went far
  below zero, `max(0)` made it black, and TAA rounded the half-res blocks into tubes. Elsewhere the error was a few
  percent darker.
- Excluded by A/B on lavapipe: AO, auto exposure, TAA, physical sky / fog, LumaWeave, dynamic GI, static light grid,
  point shadows, planar mirror, hit AO, shadow rays, glass, denoiser. Without box probes the tubes vanish (no large E).

**Fix (general, `RtReflectionComposite.h`).** The composite never removes more than the pixel holds:
`colour - min(E, colour) * k + L_rt * W * k`. Consistent pixels (E <= colour, every earlier test) are unchanged.
Where the colour was attenuated after E was captured, the reflection now replaces what is there, with no hole.
- Lavapipe hall 4 before / after: `hall4-glass-before-after-lavapipe.png`.
- Camera 8: `hall4-mirror-after-lavapipe.png`.
Remaining limit: on attenuated pixels the traced reflection is not attenuated by the haze in front of it (a few
percent). The exact fix would be running the volumetric / haze pass after the RT composite, or giving the composite
its transmittance; that is left open, noted here.

## Diagnostics added (for the Mac)

- Report `rayTracing.instanceList`: every TLAS instance with `row` (custom index), `debugColor` (its colour in the
  instance views), `origin` (`drawModel` / `registered` / `drawMesh` / `terrain`), `model`, `node`, `mesh`,
  `material`, `mask`, `transparent`, `deforming`, `triangles` and world `boundsMin/Max`. Sources carry `node` and
  `origin` (`RtSourceItem` / `RtInstanceRecord`); `Renderer3D::rayTracingInstanceInfo()`; `rtDebugInstanceColor()`.
- `--rt-debug reflection`: the scene's `rayTracedReflections` effect gets the new parameter `debugInstances: true`.
  Every reflected pixel shows the colour of the TLAS row its ray hit (glass layer first, then opaque). There is no
  denoiser / history, the composite writes it unblended, and the other post effects are removed. Hybrid
  SSR-accepted pixels show no colour (no ray); use mode full.
- `tools/renderbench/rt_debug.command <scene.json> reflection` (`RT_CAMERA`, `RT_PROFILE`, `RT_MODE`) and the views
  instance / distance / mask / primitive. Each prints the instance list summary.
- `tools/renderbench/rt_debug_identify.py <capture.ppm> <report.json> x,y ...` names the instance under a pixel:
  exact colour, or the three nearest by hue, with bounds. Checked on lavapipe: the hall 4 gold sphere pixel ->
  row 48 `detail_glass.gltf / GoldSphere / PolishedGold`.

## Test

`rt_reflection_chain_vulkan`, new case: a bright HDR emissive ceiling captured by the box probe, mirror floor, RT
full, behind `PrismaScreenLighting` with volumetric light + aerial haze (as renderbench `--profile full`). Pixels of
the RT frame darker than 25 % of the probe-only frame where that one is lit:
- old composite: **337** (fails);
- fixed composite: **0** (37 checks, 0 failures).

Regression set (28 ctest: `rt_*`, `*_vulkan` of PRISMA SSR / AO / GI, `subsurface*`, `vulkan_backend`,
`msvc_string_limits`, `reflection_probes_unit`, `prisma_new_effects`): 28/28 passed. Renderbench built-in scene vs
`main`: off / ssr / full byte-identical.

## Check on the Mac

1. Hall 4, cameras 3 and 8, `--profile full`, hybrid: no black tubes under the gold sphere, the violet block, the
   glass box edge or the plinth:
   `RT_PROFILE=full RT_CAMERA=3 tools/renderbench/rt_reflections.command <scene.json> hybrid`, then the same with
   `RT_CAMERA=8`.
2. If anything dark remains, identify it:
   `RT_PROFILE=full RT_CAMERA=3 tools/renderbench/rt_debug.command <scene.json> reflection`, then
   `python3 tools/renderbench/rt_debug_identify.py <captures>/rt-reflection.ppm <captures>/rt-reflection.json x,y`.
   The report's `rayTracing.instanceList` lists every TLAS instance with model / node / material / origin / bounds.
3. Metal: the MSL kernel has the same debug-colour block (`u.pad1.w`). Expect no `kernel unavailable`.

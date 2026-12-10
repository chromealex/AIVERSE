# PRISMA stage: sediment stochastic tiling — stage 2 (Mac evidence)

Branch `feature/sediment-tiling-dec05`. Tested commit `85a5a8c84a6f96e8441fca808072a75857fd4faf`
(implementation `e955fab57c` + stage 1 handoff). Main was then merged in as `f073bbd5bc` (no conflicts;
main changed `CMakeLists.txt` and `apps/studio-native/StudioTools.h` around our lines). A rerun on the
merged tip (Mac job 79, evidence id `sediment-tiling-mac-stage1c`) was queued but had not finished when
this handoff was written.

## Real results (Apple M3 Ultra, Metal, Release)

Evidence: `docs/evidence/sediment-tiling-mac-stage1b.{json,log.txt}` (ctest exit 0, 4/4), captures and
metrics in `docs/evidence/sediment-tiling-20261205/`.

CPU metric (`stochastic_tile`, 128 px gravel map, one-tile lag, luminance X/Z):

| footprint (tile/px) | plain | legacy 4-tile detile | stochastic | std stochastic / plain |
|---|---|---|---|---|
| 1/96 | 1.000 / 1.000 | .897 / .896 | .001 / -.004 | .0393 / .0394 |
| 1/24 | 1.000 / 1.000 | .906 / .899 | .006 / -.001 | .0242 / .0243 |
| 1/8  | 1.000 / 1.000 | .930 / .909 | .007 / .013  | .0089 / .0100 |

Normal-map response follows the same pattern (stochastic within ±.044). Lattice anchoring exact, no
seams (max luminance step over 1e-4 tile below .02), shader text parity and wiring checks pass.

Native frame (`stochastic_tile_frame`, production `terrainControlSampleMaterial`, 1280x720, camera
1.6 m, 0.5 m tile, reprojected one-tile lag X/Z):

| band | plain | legacy | stochastic |
|---|---|---|---|
| near 1.8–3.5 m | .998 / .958 | .907 / .875 | -.004 / .005 |
| mid 5–10 m | .998 / .930 | .903 / .859 | -.004 / .005 |
| far 12–30 m | .989 / .814 | .863 / .749 | .033 / .070 |

Contrast (luminance std) stochastic vs plain: near .0644/.0644, mid .0194/.0218, far .0032/.0029.
The legacy capture shows the tile grid by eye; the stochastic capture does not
(`legacy-vs-stochastic.webp`).

`stochastic_tile_metal_compile`: 18/18 MSL libraries (clipmap direct, VT colour, VT feedback, each with
and without transition; game terrain tier 0–2 × detail × HDR). MCP audit of the built `aiversemcp`:
`terrain_layer_tiling` registered, `tools/list == mcp_registry`.

## Not verified

- `stochastic_tile_glsl`: `aiverse_glslang` exists only in Vulkan configurations, so the GLSL compile was
  not built on the Mac. GLSL ES / GL, Vulkan, WebGL and Android runtime are untested.
- GPU time not measured (fetch budget by construction only). Live Studio panel use not exercised.
- The stage1c rerun on the merged tip is pending; until it lands, the stage1b record is stale for the
  shared `CMakeLists.txt` / `StudioTools.h` paths in a strict `--ready` audit.

## Next

Record `sediment-tiling-mac-stage1c` when job 79 lands; run `stochastic_tile_glsl` on Linux/Vulkan CI;
measure GPU cost on Metal and an A05s with a layer flagged; optionally move the MACRO sediment sampler
onto the shared kernel with new captures.

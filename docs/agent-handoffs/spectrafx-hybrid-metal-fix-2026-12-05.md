# SpectraFX functional + gas hybrid on Metal: fix (2026-12-05)

Branch: `fix/spectrafx-hybrid-dec05`. Commits: `7c9ebd3b6c` (Metal pixel regression), `48086ed30a` (fix +
CPU regression), `bd1fff9d35` (regression bound corrected, `docs/agents/spectrafx.md` note).

## Symptom
Mac capture job 46: a graph made with `fx_graph_edit` `newFunctional fire` + `addVolume smoke` validated as
`hybrid: true` but its scene source drew nothing on Metal in every frame. Pure functional fire and magic drew.

## Root cause
`engine/fx/SpectraVolumeRenderShaders.h`: the shared HDR kernel body declared the ray-bin local `uint2 masks`.
The hybrid Metal variant (functional field + dense gas grid) also binds the kernel buffer parameter
`device const float4* masks [[buffer(3)]]`, so the local redeclared a kernel parameter and the MSL compile
failed. The Metal compiler, verbatim from job 84 A: `error: redefinition of 'masks' with a different type:
'uint2' ... vs 'const device float4 *'`. `GpuVolumeRenderer` never created the hybrid pipeline, so
`VolumeInstance::drawMixed` returned no texture. The error stayed inside `SceneVolumeWorld`/`StudioSpectraSources`
and nothing showed it. Pure functional/batch variants map the mask data to `solid` and GLSL only shadows the
global buffer, so those paths and Vulkan compiled.

## Fix
The local and the `rayWeight` parameter are renamed `rayMasks`; the change has no behavioural effect.
A source comment states the rule: kernel locals never reuse a resource parameter name.

## Tests (real Mac, Metal, Release)
- Job 84 A/B on tip `bd1fff9d35`, same tests, with only the shader header reverted to its pre-fix version for A:
  - A (pre-fix shader): `spectrafx_functional_volume` FAILED (`hybrid Metal kernel local redeclares parameter
    'masks'`); `spectrafx_metal_functional_hybrid` FAILED with the MSL errors above (functional batch lit=258,
    gas lit=314, hybrid produced no HDR output).
  - B (tip): both PASSED.
- Job 80 / job 82 focused step on `48086ed30a` (fix, older bound): the hybrid drew (lit 448, peak 0.412, compared
  with gas-only lit 314, peak 0.160). The first assertion compared the peak with the unoccluded functional
  reference (3.166) and failed. That was wrong because the smoke source sits over the fire, so `bd1fff9d35`
  compares with the gas-only branch instead.
- Job 82 Studio capture rerun (driver of job 46, `48086ed30a`, shader identical to tip): `spectra-hybrid.png`,
  `spectra-overview.png` and `spectra-hybrid-seq-*` now show the hybrid source: functional fire under the gas
  smoke column.
- Not run: Vulkan device pixels; any visual tuning.

## Notes / next
- Look: the `smoke` volume preset is dense (smoke 8, extinction 2, emission 0) and sits over the fire, so the
  hybrid looks like a grey column with dim fire. That is authoring, not this bug.
- Studio swallows `StudioSpectraSources::error()`. Surfacing it in a Studio status/MCP report would have made
  this bug visible immediately.
- MAIN: squash into main.

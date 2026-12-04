# NEREID governor presentation transitions — 2026-12-05

Base f70fce4394a5c570d6c86023ae0fed2333faece9; branch codex/nereid-water-governor-dec05.

## Implementation
- Host per-view 12-submitted-frame smoothstep ramp for geometry LOD distance thresholds and GLES wave/optics footprint. Retarget from current budget, reset to full on target FPS change or disable. GPU/CPU observations admitted only once target budget is fully applied; older revision evidence still rejected.
- Ripple caps increment/decrement progressively as integer budgets; existing near/unknown guard preserved. Reflection divisor switches once at ramp end with existing fresh-target and retirement behavior, no added simultaneous texture allocation.
- Exact 1/256 fractional GLSL marker preserves existing four tags and reflection/cascade thresholds, with piecewise scale reconstruction. No new shader path/automatic experimental approval.
- Same budget snapshot sent to scene residency and renderer; benchmark adds settled flag and marker diagnostics.
- New standalone regression checks monotonic ramp, endpoint parity, marker quantization, near guard, delayed resize, retarget and disable.

## Files
engine/render/NereidWaterGovernor.h, engine/render/Renderer3D.h, engine/render/Renderer3D.cpp, engine/render/Shaders.h, engine/world/NereidWaterScene.h, engine/world/NereidManifestHost.h, apps/renderbench/Bench.h, tests/render/nereid_water_governor.cpp, this handoff.

## Limitations and verification
Source review and committed regression tests only at time of implementation; no claim of executed native or standalone acceptance. LOD thresholds ramp, not actual mesh vertex morph; reflection resize remains discrete, not image crossfade; ripple counts change discretely and can still pop. Native frame captures and physical GPU profiling required. Existing Metal/unsupported shader paths unchanged. No merge to main.

## Next
Validate native GLES transition pixels and actual budget consumers, then investigate mesh geomorph and reflection crossfade only where memory budget permits.

# NEREID water governor ordered timing / interactive preview — 2026-12-05

Base: 5c2f6a413e3fa0807996e8a611c0a748e5718533; branch codex/nereid-water-governor-dec05.

## Changes
- Host-owned bounded sample queue preserves submission order across CPU-only and delayed GPU results, retaining per-camera identity and captured policy revision. Queue pressure falls back to CPU evidence; duplicate/late completions ignored. Existing benchmark timing timeout policy unchanged.
- Governor clears EWMA and dwell evidence on invalid/invisible samples while retaining applied tier.
- Interactive owned-frame preview now feeds CPU wall-time after warm-up; excludes offline video, prewarm and externally owned frames. Benchmark mode still combines matched CPU/GPU timings. Preview CPU measurements are not a physical GPU FPS guarantee.
- Benchmark filtered cost is captured with the applied tier, rather than after a CPU-only observation may change it.

## Files
engine/render/NereidWaterGovernor.h, apps/renderbench/Bench.h, tests/render/nereid_water_governor.cpp, this handoff.

## Verification
Added regression coverage for visibility gaps, mixed evidence order, camera identity, duplicate and late completion, queue capacity and fallback. Native renderer build and interactive visual/GPU measurements remain pending. No merge to main. No additional quality tier or shader behavior changes.

## Next
Run focused native GLES acceptance and standalone policy test; validate interactive camera movement, resource churn and physical GPU frame pacing before promotion.

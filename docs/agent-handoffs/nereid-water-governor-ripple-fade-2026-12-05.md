# NEREID fractional ripple budget — 2026-12-05

Base 00010241b318a879dc9702940b47d989a91aed7b; branch codex/nereid-water-governor-dec05.

Fractional rank capacity now follows the existing per-view transition. Ceiling determines packet count and smoothstep attenuates only the last selected rank before removal / after admission. The CPU packet's amplitude is weighted, so both foam and normal gradient inherit the fade through existing shader paths. Near and unknown bounds retain all 16 slots. Authored packet caps and simulation events are unchanged.

GPU selection returns unweighted source indices; fractional tiles deliberately bypass that selection and use the exact weighted CPU packet, then restore deferred selection at integer endpoints. No new uniform, texture or shader ABI. Candidate reorder due to event motion can still change individual identities; this is rank fade, not persistent event-ID blending. CPU selection overhead during transition must be measured.

Files: engine/render/NereidWaterGovernor.h, engine/world/NereidWaterScene.h, apps/renderbench/Bench.h, tests/render/nereid_water_governor.cpp, this handoff. Added standalone checks for fractional capacity, smooth endpoint, near guard, restoration and invalid input. Tests added, not executed here; native CI pending. No merge to main.

Geometry review: NereidSurfaceResident::uploadPrepared replaces mesh and tile ranges together; arbitrary LOD meshes have different topology. No unsafe vertex-index interpolation introduced. Reflection targets still resize discretely. Next: topology-aware geomorph for compatible finite grids and a fresh-frame reflection transition with explicit memory budget, then native capture.

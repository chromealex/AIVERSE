# NEREID opt-in disc geomorph — 2026-12-05

Base 990c259150850945e85148adfac1c30957cd2188; branch codex/nereid-water-governor-dec05.

Implemented actual radial geometry transition for ungraded finite Disc automatic Near↔Medium LODs (nested 64/32 segment fan). Eight smoothstep stages move odd fine boundary vertices to the coarse chord midpoint; even corners fixed, fine topology retained throughout; final coarsening replaces with the normal Medium index buffer. On refinement, first upload collapsed fine mesh, then expand. Stable local origin and source revision; advance only from actual published resident key, so failed/deferred upload never skips stages. Existing async preparation, staging and upload budgets apply. Reversal follows the resident step. Explicit renderbench config `nereidDiscGeomorph: true`, default false; scene/manifest host setter available. Counter nereidDiscGeomorphUploads. No new shaders, no ECS/physics mutations, no concurrent extra resident mesh ownership.

Scope/limitations: regular box grids are coplanar (no contour morph); authored polygon/river, graded disc, Far's nonnested 12-gon and ocean rings retain original behavior. Shore foam is recomputed from moving outline but vertex tint may still differ at topology commit. CPU builds and full VB/IB uploads per step can cost more than an eventual GPU morph; opt-in until profiled. Tests added for topology, winding, precise local origin, coarse endpoint, key and reverse/fallback; not executed here. No merge to main. Native CI and actual visual captures still required.

Changed: engine/world/nereid/NereidWaterSurfaceMesh.h, engine/render/NereidSurfaceResident.h, engine/world/NereidWaterScene.h, engine/world/NereidManifestHost.h, apps/renderbench/Bench.h, tests/ecs_nereid_renderer_contract_test.cpp, this handoff.

Next: validate capture and upload cost, then GPU-side morph or compatible coarse/fine vertex attribute reconstruction, nested Far and reflection transition under explicit memory budget.

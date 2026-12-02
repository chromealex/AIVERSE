# MACRO Stage 20P5b1 — logical cluster identity and strict history gate

Parent: `300aa5bc2fd1ddf7f2f14da34627ffd034b9f9e2`. Branch: `feature/macro-surface-graph-20261201`.

- Runtime STRATA temporal opt-in additionally requires paired point + triangle flags.
- An unmerged alias publishes bounded exact current draw ranges, including neighbours without an analytical face certificate; only a non-null immutable patch can authorize a history candidate. Material overrides are refused for this proof.
- STRATA logical cluster keys have a separate domain. For a certified cluster, the exact immutable patch owner replaces physical IB/range equality; actual buffer/base/count, source/material revision and graph generation checks otherwise remain mandatory. No exact-grid route. Any unselected provisional STRATA point mapping is vetoed before PRISMA resolves colour, even when runtime triangle resolve is disabled.
- Renderer producer not enabled in this commit. No new GPU allocations or ABI.
- Standalone C++20 policy test compiled with `-O2 -Wall -Wextra -Werror`: PASS 262144 combinations; exact tested blobs `9bc1f6733d12fd0ab9fa547e9d05a5f876d7926f` and `1cd2b205a6285b1a9e92f97f1dec215a76d0d04e`. Engine mapping assertions authored, not executed. Full build, GPU, catalog NOT RUN.
- Next: actual Renderer3D selected-command integration and host alias preparation; native fixture.

## Stage 20P5b2 — selected-command producer and GeometryScene

`ModelDraw::macroReceiverPersistentId` is separate from ordinary ECS/RT/static packet identity and only honored without persistentId/static cache. GeometryScene issues process-unique per-instance IDs and bypasses hash-shared alias/plan reuse for opted-in unmerged, noncompacted, nonpartial certified CPU sources. It replans after each residency epoch. GPU-selected packets, merged/compacted aliases, disk sources, and ordinary persistent caches remain unchanged.

Renderer3D admits the existing direct graph pipeline for live selected ranges in a complete native receiver inventory. It rechecks actual VB/IB/first/count/base, program, source proof and residency before emitting a stable logical cluster key and paired-only proof. Range-certified but analytically uncertified neighbours remain frame-local blockers. Actual owner changes, alias relocation and selected primitive ordinal shifts no longer invalidate an unchanged exact node. Unrelated uncertainty still vetoes local replay; portable uncertainty is applied to canonical/rigid fallback regardless of local replay success. One triangle source per view remains the limit. No extra GPU buffer or pass beyond the existing native replay/paired resolve. Full engine, native device/CTest and catalog NOT RUN. Native fixture next.

## Stage 20P5b3 — acceptance fixture and final handoff

### Stage 20P5b — strict paired temporal history on CPU-selected STRATA clusters

New runtime opt-in `AIVERSE_MACRO_SURFACE_RAY_STRATA_TEMPORAL=1` requires the existing STRATA upload/staging flag, paired point/triangle flags, native temporal graph/history, and complete native receiver replay. It does not activate ordinary motion or persistent GPU scene caches. `ModelDraw::macroReceiverPersistentId` is a separate stable instance identity; leave ordinary persistentId/static cache off for this route. GeometryScene issues process-unique per-instance IDs and freshly prepares unmerged, noncompacted, nonpartial certified CPU aliases instead of hash-sharing old plans. This is intentionally opt-in and may cost CPU preparation/batching performance. Existing merged/compacted, disk-backed, GPU-selected and indirect STRATA paths remain outside the new history contract.

PortableSource publishes exact selected resident ranges for all bounded alias records. Neighbours whose face inventory could not be certified are current-frame-only blockers, not history sources. Renderer3D revalidates the live device/source/residency epoch, actual command VB/IB/first/count/base and material binding before publishing immutable paired-only cluster proof. The logical receiver namespace is the exact shared-owned staged node patch, not alias address, draw ordinal, physical index handle or stream offset. Preserve graph generation, entity/node, original source/material revision, base vertex and count checks. Both current and previous proofs must refer to the same exact patch owner; a new cluster, stage, source generation or different instance never matches. Relocated resident index buffers may match only through this proof. No exact-grid or approximate history for this domain. PRISMA drops any provisional STRATA point row not selected by the strict triangle plan, including flag/PSO/page failure. Actual native owner, independent D32, same-face interior/edge gates, existing sparse global site cap and .25 history weight still apply. The canonical fallback stays vetoed even if native replay fails. At most one triangle source per view (existing limit), not simultaneous history for all clusters. No new GPU allocations or extra passes relative to the existing native replay and paired resolve.

Executed standalone C++20 range/ownership policy test: 262144 combinations PASS, including relocated buffers, copied patches and distinct shared owners at the same raw address. Exact tested blobs checked after commit. Authored engine CPU assertions for stable logical keys, relocation, different cluster/entity and unselected-row veto. Shared Metal/Vulkan native acceptance fixture builds a real two-root/four-triangle metric asset, stages actual streaming residency, promotes two children while retaining the other root, checks old alias revocation, actual IB replacement and ordinal shift, and requires positive bounded accumulation only for the unchanged root. Every changed native pixel must pass the independent CPU paired-root oracle and native HDR/D32 parity; separate instance and runtime disable must reject history. Native fixture and full engine compile, physical GPU, CTest, catalog and real performance NOT RUN.

### Reproduce isolated verified test

`c++ -std=c++20 -O2 -Wall -Wextra -Werror -Iengine/render tests/render/macro_strata_history_standalone.cpp -o /tmp/macro-strata-history && /tmp/macro-strata-history`

Expected: `PASS cases=262144 exact owner and physical-range policy`. Native acceptance must require `PASS STRATA stable cluster paired history` with nonzero blended pixels alongside all preceding MACRO fixtures. Run macro_material, macro_scene, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan, STRATA residency/portable tests, skill_catalog and skill_audit. No main merge.

### Changed paths (all substages)

- `engine/render/MacroSurfaceRayClusterHistory.h`
- `engine/render/MacroSurfaceRayHistory.h`
- `engine/render/MacroSurfaceRayPlanarModel.h`
- `engine/render/MacroSurfaceRayPlanarResolve.h`
- `engine/render/MacroSurfaceRayStrataProof.h`
- `engine/render/MacroTemporalReceivers.h`
- `engine/render/Prisma.cpp`
- `engine/render/StrataPortableRender.cpp`
- `engine/render/Renderer3D.h`
- `engine/render/Renderer3D.cpp`
- `engine/render/Renderer3DModels.cpp`
- `engine/render/GeometryScene.h`
- `engine/render/GeometryScene.cpp`
- `tests/render/macro_strata_history_standalone.cpp`
- `engine/render/MacroSurfaceRayTriangleReplay.h`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/handoffs/macro-stage20p5b-strata-paired-history-2026-12-02.md`

### Next

Native verification, bounded multi-cluster page dispatch and view-wide prioritization, then merged/compacted and exact disk/GPU selected provenance. Existing limits (32 native receiver sources and 128 certified faces per cluster page) remain. No claim of unrestricted geometry, continuous curvature, cross-face reuse or measured GPU speedup.

## Main integration and native fixture compile

Merge commit `b1d26cb2baea447109758104f4672c6ebf66e448` incorporates main `5d4240976f0546ab8ee77604c9492119b03c201e`. Reconciled Model image proof and alpha ownership, Renderer3D and Renderer3DModels MACRO and AO replay state, and the skill audit registration matcher. Standalone STRATA policy passed 262144 cases. CTest macro_scene passed. Skill catalog validated 310 entries, skill audit had zero errors and one unknown studio_metal_lighting warning. AppleClang syntax checks passed for both renderer translation units. Native fixture syntax check failed on six uses of missing declarations from the projected detail and triangle budget headers. Next step is to include those owners explicitly and execute the fixture.

### Native acceptance on Apple M3 Ultra

Tested commit `c8338e2c78d83ccb689143595b7f30ed3fb60fcd`. The two missing fixture declarations now come directly from MacroProjectedDetail.h and MacroSurfaceRayTriangleLargeBudget.h. The production shader preflight matched an existing ssrTrace call by substring. It now searches for its own generated function definition. The existing macro_material assertion reproduced the failure on the merged tree and passed after the change.

Release, Unix Makefiles, AIVERSE_MACRO_GPU_TESTS=ON. CTest macro_material, macro_scene, strata_portable and strata_index_residency all passed. Both macro_renderer_materials_metal and macro_renderer_materials_pooled_metal built, linked and ran on Apple M3 Ultra hardware. Both stopped at the perspective point-history case on the assertion requiring more than 32 full graph hits. Earlier native history reported 1579 full hits and 1342 blended pixels. The wide orthographic case had 1584 full hits, zero eligible and zero blended. The later stable cluster fixture was never reached. Vulkan and merged-tree quick gate not run. Next step: inspect perspective native owner/route/D32 captures in pointCase before any STRATA acceptance or budget extension.

### Perspective surface-ray interval verification

Commit `30e9fe73d` corrects the morphology enclosure in
`engine/render/MacroSurfaceRayProgram.h` and `MacroSurfaceRayGpu.h`.
The squared unit grain cap is Lipschitz, including supported min/max combinations.
Away from zero its midpoint value supplies a tighter proven range. At zero the
original square-root enclosure still applies. The CPU test in
`tests/render/macro_material.cpp` checks the enclosure over periodic boundaries
and two fade levels for each morphology.

The original 96x96 perspective camera produced 9,215 indeterminate rays and one
near contact on Apple M3 Ultra, with no full hits. The same perspective camera
now produces full hits on both native frames, reaching a separate native
point-history depth check. At pixel 3692 the selected prior/current owners,
graph hits and physical point check agreed, but expected prior depth differed
by three float ULPs. Next step is clip-space reprojection and unchanged native
D32/provenance checks. STRATA cluster accumulation remains unverified here.

### Native perspective point history

`b401d146f` fixes the prior-depth reprojection after `30e9fe73d`. Point rows
carry the difference between the relative clip transform and identity, prepared
in double precision. The CPU reference and PRISMA evaluate the small depth
change before adding native depth. The metric point guard, the two-ULP D32
gate and both independent full-hit/source checks are unchanged.

Apple M3 Ultra, native Metal, original 96x96 perspective camera, native D32:
1,079 full hits, 76 eligible, 74 accumulated. Every accumulated perspective
point changed depth relative to the prior frame. The independent planar CPU
pair reference matched 79 of 128 candidates. The wide orthographic case
admitted no accumulation. The macro_scene regression checked 199 D32 inputs
against independent double-precision projection. macro_material, macro_scene,
strata_portable, strata_index_residency and skill_catalog passed. skill_audit
--strict separately flags the existing studio_metal_lighting CTest name as an
unknown MCP tool. Full native CTest timed out after 240s when compiling the
subsequent paired fragment specialization. STRATA cluster native acceptance,
pooled fixture, Vulkan and merged-tree quick gate are not established here.

### Strict skill gate and pooled perspective

At `a8b98a222`, the skills auditor recognizes the existing native Studio Metal
lighting CTest in its non-tool list. Native pooled Metal reproduced the same
perspective history results as dedicated mode (1,079 full hits, 76 eligible,
74 accumulated, with changed depth on all 74; 79 of 128 independent CPU pairs).
All six CTest checks passed together: macro_material, macro_scene,
strata_portable, strata_index_residency, skill_catalog and skill_audit.
Strict audit reported zero warnings and errors.

### Paired Metal compilation

`df96b5f23` stores only position and uncertainty for the nine footprint taps
and keeps the full centre record separately. Metal reuses the bounded loop
and paired tracer; compact caps whose maximum support stays strictly inside
one cell skip the eight provably zero neighbours. The full CPU neighbourhood
remains the independent reference.

On M3 Ultra, the dedicated unbounded native invocation spent ten minutes in
MTLCompilerService without a paired warm frame. A one-second system sample
showed AGX machine code generation. Merely marking the ray functions noinline
still exceeded six minutes. With bounded footprint code generation, both
dedicated and pooled executables captured paired warm and cold frames. All
prior perspective checks passed. The independent paired-root oracle then
rejected a blended pixel at (46,94): both owner tags, both full hits and the
metric test passed, while CPU-vs-native prior D32 differed by three ULPs.
Next step is to verify conservative native paired-root depth authorization.

### First strict paired Metal acceptance

Production fix `f5e136151`, shader-source preflight `80671ea10`.
The paired specialization preserves evaluation order in Metal, explicitly
uses precise divisions during native-ray reconstruction and projection, and
requires each independently projected root to round to its own actual D32
before authorizing colour. CPU replay uses the same native texel-centre
normalization as the shader. Full-hit, owner, face, scheduled site and
physical distance checks stay active. No runtime opt-in flags changed.

Apple M3 Ultra, native pooled mode: 1,079 perspective full hits, 76 eligible,
74 actually accumulated with changed D32. Independent reference matched
78 of 128 sampled pairs. The first planar specialization accumulated
nonzero history and every changed HDR pixel passed its independent CPU
oracle. Camera cut invalidation passed. Adaptive planar passed with 19
accumulated pixels under the expanded schedule. Rebuilt macro_material and
macro_scene, then ran six CTest checks including both STRATA CPU tests,
skill_catalog and skill_audit: 6/6 PASS.

Next independent blocker: two different graph materials within one view
failed the positive accumulation requirement for both owners under one
shared view cap. The later triangle, virtual and stable STRATA cluster
fixtures were not reached; do not mark them accepted. Merged-tree Mac quick
and Vulkan not run. The separate demo integration owns its default policy.

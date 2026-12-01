# MACRO Stage 20I — adaptive view pressure and atomic ray replay budget

Parent: `1e9fa966ab65aedd517a0639bd0e474f9eed9bcf` (published Stage 20H). Branch: `feature/macro-surface-graph-20261201`.

### Stage 20I — completed-view GPU pressure and atomic graph tile admission

Optional `AIVERSE_MACRO_SURFACE_RAY_ADAPTIVE=1` or `Renderer3D::setMacroSurfaceRayAdaptive(true)` after beginScene, together with the existing graph opt-in. The ordinary fixed budget remains the default. PRISMA owns up to 16 independent CPU-only governors keyed by stable view ID, forwarded by PrismaScreenLighting. Reuses the existing host-fed completed scoped view GPU timing (sequence, read/completed fence, CPU frame freshness) and MACRO hysteresis; no CPU/FPS estimates, whole-frame substitution, blocking query or new timing owner. A new/cut/retired/changed-size/changed-cap/long-idle view baselines older timing; disabled or incompatible views release policy state. Missing/stale samples do not promote a previously reduced active view. Whole-view pressure is NOT isolated MACRO milliseconds. Medium halves the authored site/member limits, Low quarters them, Balanced/Burst never exceed the caller's cap. No timing at cold start or unsupported provider leaves the fixed cap. Renderer clamps any post-provider limit to the authored hard ceiling before the first main graph draw; all native, MDI/ICB and replay work consumes that same budget.

Before local tile scratch acquisition, sum the actual graph-pinned selected members' CPU index counts or certified GPU bounds once. A tile requires both native-centre and candidate graph work: (native pixels + supersampled sites) times total triangles, and twice the member count. Base is ordinary. A pure checked preflight refuses the WHOLE tile when the remaining budget cannot fit; never begin a known-partial replay, allocate its scratch, consume its draw attempts or publish it to scheduling history. Actual attempted binds still charge independently without refund, including runtime failures. Smaller subsequent tiles can fit. Stats distinguish requested/effective cap, member cap, pressure tier/freshness/sample sequence/whole-view milliseconds and budget-skipped tiles. No new GPU storage, graph/PSO/STRATA/ICB ABI or geometry.

Authored CPU oracle tests for slow/fast hysteresis, per-view independence, duplicate/stale/reset/cap/overflow and exact two-pass replay work; native fixture cases for a cold adaptive view and insufficient remaining graph tile budget preserving the original native HDR/D32 with no replay draws. Native build, shader compilation, physical GPU/CTest/Studio/catalog NOT RUN. The policy is opt-in and does not guarantee a frame-time target, measured throughput, visual continuity across budget fallback, or temporal/alpha/Luma receiver parity.

## Native API

- `setMacroSurfaceRayAdaptive(enabled)`: per-view opt-in, reset at beginScene from environment; separate from fixed graph opt-in.
- `PostProcess::macroSurfaceRayBudgetLimits(sites,width,height,adaptive)`: stateless default; PRISMA owns independent view governor and its lifetime. Only reduces the authored limit.
- `SurfaceRayBudgetGovernor::observe(...)`: CPU policy using completed scoped timings, not isolated ray timings.
- `SurfaceRayRasterBudget::begin(authored,limits)`: clamped effective site/member budget. `admitReplay(pixels,samples,indices,members)`: non-consuming whole-tile preflight.
- `macroSurfaceRayStats().limits / replayBudgetRejected`, `macroLocalTileStats().surfaceRayBudgetSkipped`: diagnostics, not GPU completion.

## Changed paths

- `engine/render/Renderer3D.h`
- `engine/render/Renderer3D.cpp`
- `engine/render/MacroSurfaceRayRasterBudget.h`
- `engine/render/Prisma.h`
- `engine/render/Prisma.cpp`
- `engine/render/PrismaScreenLighting.h`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/handoffs/macro-stage20i-view-pressure-budget-2026-12-01.md`

## Verification

Authored CPU and physical fixture assertions, NOT RUN. Existing focused tests: macro_material, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_icb_metal, Vulkan material fixture. Run actual scoped camera timing acceptance separately on hardware; synthetic CPU inputs are not GPU timing evidence. No merge to main.

## Next

Native acceptance and fixes, calibrated isolated shader/candidate GPU timing if available, smooth physical transition policy for real nonidentical simplified meshes, multiview/temporal receiver certification and alpha/thin surfaces/LumaWeave.

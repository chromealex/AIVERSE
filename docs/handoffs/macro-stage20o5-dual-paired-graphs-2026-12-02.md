# MACRO Stage 20O5 — dual paired graph sources

Parent: `7df9dc03110497274e50fb74150a1789554a1795`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20O5 — two independent paired planar graph sources, one view budget

Separate opt-in `AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_MULTI=1` selects up to two already certified point-history rows in a single native-resolution PRISMA pass. Candidates rank by the viewport-clipped projected base-chart AABB, tie-breaking by current owner. This is a ranking proxy, NOT measured visible/displaced coverage, and does not authorize history. Both graph slots consume the same fixed or rotating adaptive schedule; the shader's mutually exclusive current/prior owner branches permit at most ONE pair per scheduled native pixel. Visible materials therefore share work according to the actual labelled native pixels that pass the existing gates, not two independent caps. Occluded charts can still rank highly; no occlusion oracle, guaranteed per-material quota, or full-screen acceptance claim.

The two program closures can be distinct. A dual PSO shares graph-independent morphology functions, namespaces the second graph and planar helpers, and uses an exact length-prefixed ordered key. Canonical specialization order reduces PSO churn. The existing four-entry cache (including failed variants) and total 512 KiB source cap remain shared. Dual UBO is 3632 B (432 B more than single), still under 4096 B; if the device cannot support it, select only one chart. No extra pass, texture, history object, GPU readback, or timer. When multi mode is on, excess or uncertified point rows are current-only; exact-grid and ordinary rows retain their previous rules. Failed dual specialization disables both selected point rows, never approximate fallback. Fixed/adaptive candidate caps remain 2048/8192 globally, not per graph.

New CPU assertions cover rank/exclusion, shared schedules, excess-row veto, dual UBO field ordering and generated shader identifier isolation. The shared native Metal/Vulkan fixture uploads two distinct material graphs and adjacent rigid charts, requires positive accumulation for BOTH with an independently reconstructed prior/current D32 root oracle for every changed pixel, and checks their combined work against the single view cap. Native compilation, shader compilation, physical GPU, CTest, catalog, and real GPU timings NOT RUN.

## API and ownership

- `surfaceRayPlanarProjectedPixels`, optional rank and excluded owner on `makeSurfaceRayPlanarResolvePlan`, `restrictSurfaceRayPlanarPointRows`.
- `macroPlanarSecondSymbols`, `macroPlanarSecondGraph`, `macroPlanarReceiverResolveBody(dual)` and second named UBO field block.
- `Prisma::macroPlanarReceiverProgram(p,second)` shares existing bounded PSO cache; both source slots have one schedule.
- `PrismaStats::macroSurfaceRayReintersection{Multi,Owners,ProjectedPixels}` reports encoded selection and proxy only.

## Changed paths

- `engine/render/MacroSurfaceRayPlanarResolve.h`
- `engine/render/PrismaMacroPlanarResolveShaders.h`
- `engine/render/Prisma.h`
- `engine/render/Prisma.cpp`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/handoffs/macro-stage20o5-dual-paired-graphs-2026-12-02.md`

## Verification

Source anchors and JSON parsed; CPU/native regression assertions authored. Native compilation, shader compilation, Metal/Vulkan, catalog, and real GPU timings NOT RUN. Run macro_material, macro_scene, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan, texture_graph_metal_gpu, texture_graph_vulkan_gpu, skill_catalog and skill_audit. Require nonzero `PASS dual planar graph history` for BOTH graph slots alongside 20O2/O3/O4. No main merge.

Stage 20O5a hardening: validate 3/6-corner certificate bounds before projection/plan creation; multi-mode point-row veto also applies if the receiver permutation lacks native replay. CPU assertions additionally preserve ordinary/exact-grid rows and reject malformed chart corner counts.

Isolated C++20 schedule verification on the Linux container during Stage 20O5: the copied committed scheduler header was checked against Git blob `06e04bfb0dd46aa5ac4b198f82dd9bc723a31d2b`. Compiled and ran a standalone harness with `c++ -std=c++20 -O2 -Wall -Wextra`; PASS 4554 small extent/cap combinations, 227778 rotation phases, five Full-HD disjoint-owner schedule cases, plus basic freshness and view-isolation checks. Harness emitted a harmless misleading-indentation warning in its counting line. Each synthetic pixel has one owner; the sum of two selected owner partitions never exceeds the single global cap. This does not compile or exercise the production dual shader, actual GPU raster ownership, the full engine, or the native fixture.

## Next

Native verification, measured GPU timing, multi-source fairness and broader chart support. Thin/masked/transmitting surfaces and LumaWeave remain open.

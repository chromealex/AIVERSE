# MACRO Stage 20O4 — adaptive rotating paired sites

Parent: `adf3e9b6a51bfef627389666058b7c3c4b44b184`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20O4 — rotating adaptive paired planar site budget

Separate opt-in `AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_ADAPTIVE=1` extends the existing experimental paired resolve without changing fixed-mode behavior. The bounded schedule uses a row-wise cyclic shear (13 pixels per row) and rotates the residue modulo the current stride after an encoded paired resolve. Each phase has an exact CPU-computable upper bound; at constant stride the disjoint phases cover the whole native extent. This is coverage over repeated resolves, not guaranteed accepted history or full-resolution TAA. Unscheduled, rejected and fallback sites remain current-only. The phase uses reserved `pairN.w`; no new UBO bytes or textures. Existing chart, owner, depth and paired-root validation remain mandatory.

The camera-owned governor starts at 2048 candidates, with 512/1024/2048/4096/8192 caps. It consumes only distinct completed per-view timing samples from the existing host (nonzero fence, at most eight completed fences old). First observation/target change baselines the sequence; above 105% of the authored TemporalResolve target halves the cap; three distinct samples at or below 75% double it. Deadband clears the growth streak. Missing/stale timing revokes above-baseline capacity without increasing a previously reduced cap. Camera cut, history retirement/resize, or disabling the adaptive flag resets state. The independent receiver-replay pressure/memory veto still wins. The maximum is 8192 candidate sites, at most 2097152 paired interval visits assuming the existing 256-visit bound per pair, not measured GPU duration. One source and four PSOs remain the limits. No new GPU timing query, extra memory allocation, CPU/FPS proxy or resolve-only timing claim.

New stats expose the encoded cap, stride, phase code, adaptive flag and newly consumed whole-view GPU timing. CPU tests exercise exact per-phase inventory, disjoint full-cycle coverage, ceilings, stale/duplicate timing, independent view governors and target reset. The shared Metal/Vulkan fixture injects synthetic scoped pressure at real completed fences, requires baseline/expanded/reduced encoded caps, checks every changed expanded-history pixel against the rotating schedule and both native roots, and verifies camera-cut reset. Native compilation, GPU execution, measured timing and catalog NOT RUN.

## API and ownership

- `MacroSurfaceRayPlanarSchedule.h`: `makeSurfaceRayPlanarSchedule`, `surfaceRayPlanarScheduledSite`, `SurfaceRayPlanarBudgetGovernor`.
- `applySurfaceRayPlanarResolveSchedule` changes only scheduling fields of an already certified pair.
- `Prisma::TemporalView::planarBudget` owns CPU-only state; existing history lifecycle handles retirement.
- `PrismaStats::macroSurfaceRayReintersection{Cap,Stride,PhaseCode,Adaptive,TimingUsed,GpuMs}` describes encoded policy, not accepted pixels.

## Changed paths

- `engine/render/MacroSurfaceRayPlanarSchedule.h`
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
- `docs/handoffs/macro-stage20o4-adaptive-paired-sites-2026-12-02.md`

## Verification

Source anchors and JSON parsed; CPU/native regression assertions authored. Native compilation, shader compilation, Metal/Vulkan, catalog, and real GPU timings NOT RUN. Run macro_material, macro_scene, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan, texture_graph_metal_gpu, texture_graph_vulkan_gpu, skill_catalog and skill_audit. Require nonzero `PASS adaptive planar graph history` along with Stage 20O2/O3. Synthetic pressure does not prove real performance. No main merge.

Isolated CPU header verification PASS: copied the committed `MacroSurfaceRayPlanarSchedule.h`, verified exact Git blob `06e04bfb0dd46aa5ac4b198f82dd9bc723a31d2b`, compiled a standalone C++20 harness with `c++ -std=c++20 -O2 -Wall -Wextra` in the Linux container. Exhaustively enumerated every phase for 4554 small extent/cap combinations (width 1..33, height 1..23, caps 1/3/11/32/512/8192), compared exact counts and one visit per pixel, checked five Full-HD schedules, invalid extents and timing hysteresis/freshness/view isolation. This is not a full AIVERSE build, CTest result, native shader compile or GPU acceptance.

## Next

Native verification and measured GPU timings, then broader chart coverage and multiple graph source policy; thin/masked/transmitting surfaces and LumaWeave remain open.

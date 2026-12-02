# MACRO Stage 19B8b13 — PRISMA bokeh scoped GPU governor

Parent: `12a77ce9269af4b5c9b960d8733e7bc01d13cfa7`; branch `feature/macro-microgeometry-20261130`.

## Delivered
Stage 19B8b13: opt-in MACRO lens Automatic bokeh now consumes fresh distinct scoped whole-view GPU timings through existing Prisma::acceptViewGpuTiming, with authored bokehTargetGpuMs default 16.67 (0 disables, positive clamped 4..50). Native extent/quality ceiling remains authoritative. Lower one step 48->24->12 after three consecutive samples above 115% target; raise one step after twelve below 80%, four accepted-sample cooldown after either transition. Deadband clears streaks, duplicate tokens do not advance, gaps/stale/invalid samples clear streaks and hold current cap; cold seed baselines existing sequence, no timing initially retains extent budget. Explicit maximum/economy/legacy/uniform bypass; fixed-focus and autofocus share only the CPU policy, not history. Per-view state commits only on successful gather, invalidated on skip/cut/resize/policy change, retired with view. Freshness requires nonzero completed fence at host readout within 8 completed-fence increments; not actual query submission age. No CPU timing fallback, nested queries, new shader uniforms or GPU allocations. CPU hysteresis/guard tests and actual native renderer integration with injected synthetic timing values on real fences authored. Stats distinguish extent ceiling, effective cap, fresh consumed whole-view timing and pressure limitation, not measured bokeh cost. Native build, shader compilation, physical GPU and catalog NOT RUN.

## Architecture and API
- `MacroFocus.h`: pure `MacroBokehGovernor`/freshness helper, valid distinct query tokens only. Slow threshold >1.15 times target (3 samples), recovery <0.80 (12), cooldown 4 samples. Clamp to native extent/quality ceiling, floor 12; stale samples hold the cap and clear streaks, skipped sequences cannot prove continuous load. `bokehTargetGpuMs=0` is extent-only. Invalid authored target defaults to 16.67; positive values bounded 4..50 ms.
- `Prisma`: CPU state keyed by stable view ID, independent of autofocus allocation. Copy previous state, baseline current sample on cold seed; commit only after successful native HDR gather. Motion resets, failed/skipped lens, resize, changed ceiling or target and explicit overrides cold seed. Retire/unregistered/shutdown participate in normal view lifecycle. Existing scoped timing API is reused; no queries issued by the lens, no CPU/FPS/whole-frame substitute. Host fence at sample readout supplies bounded freshness, not actual query submission identity. Existing shader aperture and depth guards unchanged, no extra pass/texture/uniform ABI. Quality transitions remain discrete.
- Encoded policy stats report ceiling/effective cap, timing enabled/consumed/limited and newly consumed scoped whole-view milliseconds (zero if none). A lower cap reduces worst-case loop work, not a measured frame-time improvement. Explicit MaximumQuality and Economy do not respond to timing.

## Verification
Authored CPU checks for duplicate/invalid/stale/gapped sequences, cooldown, hysteretic 48->24->12 and recovery, ceiling, target sanitization and independent state. Native material fixture uses actual render/resolve and completed fences with deliberately injected timing values through the production API, verifies cap changes, no duplicate advancement, independent view, override, cut and unchanged raw HDR/D32. Strict evidence parser labels timing injection, not measured performance. Structural anchors and manifest checked; native compile/shader/GPU execution, skill catalog and actual FHD/UHD timing/visual review NOT RUN. No main merge.

## Next
Run all focused native MACRO tests including optional FHD/UHD review; profile real scoped timings on Apple GPU and inspect transitions. Remaining non-native/upscaled/transparent-depth cases and GPU LOD/cut identity remain open.

## Changed paths
- `engine/render/MacroFocus.h`
- `engine/render/Prisma.h`
- `engine/render/Prisma.cpp`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `tools/macro/verify_ctest.py`
- `tools/macro/test_verify_ctest.py`
- `docs/macro.md`
- `docs/prisma.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `skills/visuals/aiverse-prisma/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/handoffs/macro-stage19b8b13-prisma-bokeh-gpu-governor-2026-12-01.md`

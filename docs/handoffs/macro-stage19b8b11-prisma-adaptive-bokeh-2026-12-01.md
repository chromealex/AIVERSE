# MACRO Stage 19B8b11 — PRISMA adaptive disk bokeh

Parent: `74189f8f3b7708083a2a6b7484d68756c801ca01`; branch `feature/macro-microgeometry-20261130`.

## Delivered
Stage 19B8b11: deterministic equal-area golden-angle far bokeh in existing MACRO focus gather. MacroBokehMode LegacyRings=0 (24 taps), UniformDisk=1 (24 taps), AdaptiveDisk=2 (default, 24 to 48 taps). Second rotated 24-site group ramps by smoothstep at native CoC radius 8..16 px, not a hard weight switch; disk onset blends from the sharp copy at .25..1.25 px. Clipped disk rejects outside taps and renormalizes. Snap colour sample to the actual texel before sampling jitter-adjusted D32, use actual snapped pixel distance for disk footprint reach, preserve sharp foreground, alpha and canonical HDR/D32. Legacy rings available with corrected depth alignment. No new passes, textures or history; additional per-pixel cost bounded by 24 extra depth/colour taps at large radius. CPU disk area/moment/ramp checks and native matched checker, independent repeat, isolated far highlight and sharp foreground captures authored, strict evidence updated. Native compilation, shader compiler, physical GPU and catalog NOT RUN.

## Architecture and API
- `MacroFocus.h`: sanitized `MacroBokehMode` and CPU reference for deterministic 24-site equal-area disk, rotated second group, adaptive weight and subpixel onset. 24/48 site radial second moment 0.5; sample centroid and axis moments near symmetric. No stochastic frame index.
- `PrismaMacroFocusShaders.h`: consumes previously unused px.w for mode; same far HDR pass, same 24 px cap, protected plane and near-tap rejection. The adaptive group increases contribution continuously after 8 px and is fully weighted at 16 px. Off-screen disk taps rejected; accepted weights normalized. Depth lookup now uses exact selected colour texel centre plus native current jitter UV (not fractional tap); true temporal disocclusion ownership is still not proven by this adjustment. Source HDR copied exactly when no admitted radius; output alpha from centre. Legacy rings retained with depth fix.
- `Prisma`: reports encoded mode and upper-bound tap count, no additional history or RHI allocation. Actual GPU timing not measured. Bokeh is still a far-only gather with fixed finite samples, not a full energy-conserving aperture scatter or solution for transparent layers.

## Verification
Authored CPU checks for enum sanitation, equal-area radial moments, centroid, bounded disk radius, sample budget and continuous weights. JS numerical check of the specified 24/48-point kernel performed (mean r^2=.5, each centroid axis magnitude <.03, second-moment axis difference <.03); this is not compiled C++ or GPU evidence. Native material tests author matched fixed-focus A/B/C checker, independent repeat, preserved near and raw HDR/D32, real isolated bright patch spreading, strict evidence marker. Structural source anchors/manifest checked. Native C++ build, shader compilation, physical Metal/Vulkan, visual/performance review and catalog NOT RUN. No main merge.

## Next
Run focused CPU/material/ICB acceptance on Mac and Vulkan where supported, evidence reader and catalog. Review moving demo and compare native Full-HD image/actual GPU timings for UniformDisk vs AdaptiveDisk. Non-native upscaled/transparent depth and GPU LOD/cut identity remain open.

## Changed paths
- `engine/render/MacroFocus.h`
- `engine/render/PrismaMacroFocusShaders.h`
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
- `docs/handoffs/macro-stage19b8b11-prisma-adaptive-bokeh-2026-12-01.md`

# TerraWeave Geometry Clipmap — stage 6c7c

Branch: `integration/terraweave-macro-20261130`. Previous stage: `4a74d3766b92ee8a38592aef0e4fd5e7d1a5a896`. Core source: `9c942175a40ce2ed683b67e8806e1f8142d2260e`. Keep isolated from main.

## Implementation
- Generic StaticSurfaceHistory.h tracks exact weak immutable generation identities plus bounded exact CPU words. Four sources and 262144 words total per scene/view (1 MiB logical payload); order matters, duplicate keys and incomplete or repeated actual encodes poison the frame. Empty after nonempty is an explicit departure. No strong GPU ownership or prior geometry retained. Per-view state belongs to existing PRISMA MotionView, released with that view.
- Renderer3D checked static-surface registration records actual main-pass encoding. The exact registered post owner and HDR are required for success. Before object-motion rendering and post resolve it submits complete/empty/failed source sets; clear registrations on beginScene/discard/shutdown/resolve. Legacy post providers default to unsupported.
- PRISMA supports the initial HDR static camera route without an external DLSS owner. Changed or incomplete source sets invalidate current view's camera motion, object-motion epoch, canonical temporal colour and optional existing DLSS/MACRO scheduling histories; preserve normal exposure adaptation. Stable terrain uses PRISMA's existing scene-depth camera velocity, never a fake zero or new object-motion texture. Returning after a failed frame invalidates again.
- GeometryClipmapTemporalHistory.h keys exact owner/view/material generations, origin, morph width, coverage version/span, colour and shadow flag, selected suppression roster, blocks/bounds, seam vertices and indices. Reconstructed equal mask values reuse history. New height/plan/material generation, snapped rings, origin, mask/seam changes or coverage ownership transition reset that view. No hash collision acceptance. Exact direct/immutable Auto-direct material only; VT streaming and analytic MACRO fragment depth are excluded. Checked ordinary PBR StaticColour reuses the main geometry/atlas/pipeline, Metal/Vulkan only.
- Fourth mutually exclusive diagnostic scope opaqueSunAndStaticTemporalOnly uses the exact supported PostProcess and HDR format, no other auxiliary/receiver passes. Failed preflight keeps the existing terrain owner. Host must keep post/scene settings and coverage version consistent; explicit host camera-cut reset still required after skipped post frames. Failed actual draw after registration is a diagnostic frame failure, not production fallback. The main default remains unchanged.

## Verification
Repository mock fixtures authored for weak identity, per-view changes, exact mask rebuilds and actual checked static colour. No full repository compilation, CTest, real native GPU or visual/temporal acceptance performed here.

## Remaining
Local temporal reuse across snapped rings or edited heights, independent moving/deforming terrain object velocity, VT streaming history, full GI/receiver/auxiliary compatibility, analytic depth, local lights, water/probe/RT and production activation remain pending. Do not merge main.

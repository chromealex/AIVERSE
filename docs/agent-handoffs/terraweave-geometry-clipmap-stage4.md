# TerraWeave Geometry Clipmap — stage 4 handoff

Branch: feature/terraweave-geometry-clipmap-20261130

## Implementation commits

- 0c72f64f7b273d89e4009ea880f708b44982a9a0 — GeometryClipmapCoverage.h, whole-cell routing, cost counters and exact exterior boundary profiles.
- 8abc4fd924e11961b6fcc401677b234228b34704 — guarded TerrainMutationCoordinator visual filter.
- e837df9a37698c138703d6f149392308249a663f — TerraWeaveClipmapHybrid.h diagnostic bridge.
- 4b667c8a88ad54c007ef7936fcac81c370c06e06 and 3ca5bf4318e89580aa9696c75abe05a23d441386 — coverage regression source and CMake registration.
- 552db0227687e3a423efa70231a937c2650208a2, 37aee163f7b6dc5b7b4a7a7f786f41ad666e2cb5, b67d2696f946778bdfc1be945d23fdf4f3303837, ced1e6b80edd587f141162d2b2d02e27f6809738, 43333d1e315daf04e67f3613d41126f5860794fd — Earthworks source identity and canonical seam sampling.
- 1d0c1fa992b0d9a57e292808d1cccb01a6dab541 — foreign-world cache regression source.
- 819f2abeb4a6f7d42891e7d6c6da42219c3b2edf and 12ba9bdaab1765418e464caa1f75f6115a32abd8 — terrain API documentation and skill.

## Architecture / native API

planGeometryClipmapCoverage validates complete whole-tile occupancy, matching
atlas/soil stamps, protected surface types, exterior collar profiles and
exact topology counts. Auto uses host geometry cost counters, not measured
frame timing. PreferClipmap bypasses only cost checks. Any rejected route
has zero suppressed cells. A selected route is per observer.

drawTerraWeaveClipmapDiagnostic is an explicitly enabled native diagnostic
bridge into the existing Renderer3D and TerrainMutationCoordinator.
It verifies the same Earthworks instance, source revision, ready resident
tiles and explicit pass/owner scope. It retains grass, original colliders,
navmesh, global terrain replacement roster and other cameras. The host must
provide the actual occupancy roster and visual exterior edge profiles.
No new ECS, physics or terrain authority.

## Verification

Independent JS topology reconstruction: all 25 topology variants and
693408 emitted triangles matched the exact cost formula. Independent
piecewise-linear breakpoint oracle: 80 profile cases matched dense sampling.
These are mathematical checks, not C++ or GPU execution.

Native CMake, CTest geometry_clipmap_coverage and geometry_clipmap_height,
mock-RHI, Metal/Vulkan/GL/GLES shader and visual acceptance, catalog checks:
NOT RUN. Git access from the container failed DNS (github.com); changes
were made through the authenticated repository connector. No measured
performance claim, no production acceptance, no main merge.

## Limitations and next work

Whole rectangular coverage only. Protected or missing interior cells
retain the entire fallback. Exterior certified meshes can coexist;
native diagnostic bridge rejects active Caverns surface epochs.
Exact integer seam matching is not a GPU raster parity certificate.
Production PBR, shadow receiving, GI/RT/motion/capture parity, automatic
occupancy and edge extraction, and full native QA remain pending.
Next: stage 4b block/mask topology and exact transition ownership for
arbitrary excluded interior regions, with automatic canonical coverage
extraction. Then stage 5 Terrain Control Map and production material
integration. Keep default renderer unchanged until accepted.

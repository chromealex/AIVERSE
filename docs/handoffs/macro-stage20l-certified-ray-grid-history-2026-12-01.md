# MACRO Stage 20L — certified native ray-grid graph history

Parent: `93eb5f003012ea742650a1792ec13cb1ae220dc6`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20L — labelled graph history on the same native ray grid

Separate opt-in `AIVERSE_MACRO_SURFACE_RAY_HISTORY=1` or `Renderer3D::setMacroSurfaceRayHistory(true)`, together with the existing graph/temporal/receiver opt-ins. The canonical unlabelled history and generic rigid reprojection still reject graph members in both directions. The first graph-specific history route uses the bounded CPU native-centre receiver replay already implemented in Stage 20J. It pins the exact immutable SurfaceRayBinding owner (CPU-only program and weak chart generations), actual buffer/range identity, source revisions, current rigid world pose, physical ray direction/eye and projection/grid. No new texture, persistent GPU allocation or model/texture owner. PRISMA retains the existing bounded per-view receiver table and fenced history lifetime.

Graph metadata tag 3 is emitted only in the opt-in full-view replay U7.w lane for a full-weight certified direct graph hit. Miss, incomplete/uncertain/baked fallback and fractional presentation blend retain route 2 and cannot use graph history. Ordinary and local tile replay metadata are unchanged. Compact D32 history keeps the existing exact numeric FP16 11+11+10 depth packing and routes 1/2; route 3 occupies the disjoint exact owner tag range 129..160. Native MRT graph history is not enabled. Current metadata must agree with actual native D32; each previous graph tap must have the same mapped owner and full-hit tag, and native D32 agreement within two ULPs. No loose depth threshold for graph hits.

A graph mapping is allowed only with both history certificates, exact same immutable generation and geometry/material revisions/buffers/range, stable source key and revision, identical proper rigid pose and native dimensions, same ray direction (ortho) or eye (perspective), and unchanged depth/projection coefficients. The identical view maps to the identical texel. An orthographic pan may differ only by integer native-grid XY translation (0.0001 pixel numeric tolerance plus per-pixel D32 validation). Perspective motion, rotation, zoom, depth translation, subpixel pan, camera/object pose change, jitter in either frame, previous resampling, mixed graph/baked routes and camera cut remain current-only. The first graph row uses a negative previous low owner word and integer XY offset in the existing 80-byte mapping row; the shader selects one corresponding native texel rather than bilinear previous-ray guesses. Ordinary neighbours retain the existing receiver mapping and colour clamp. Diagnostics count admitted CPU graph rows, not GPU pixels.

This is a deliberately bounded first real accumulation route, not a previous-view reintersection of arbitrary moving perspective rays or TAA jitter reconstruction. No claim that all graph pixels are stable, that receiver replay equals a direct native graph MRT tag in every driver rounding case, or that performance improves. Existing budgets and source/replay guards still apply. The experiment is OFF by default.

Authored CPU checks for exact generation/pose/projection and integer pan, reject subpixel/zoom/rotation/depth/motion/generation changes, disjoint FP16 tag roundtrip, shader route and strict D32 checks. Native fixture checks actual raw and packed full-hit metadata, warm vs cold canonical HDR accumulation at unchanged native HDR/D32, independent cameras, integer pan, subpixel rejection/reseed and camera cut. Native build, shader compilation, physical GPU/CTest/Studio/catalog NOT RUN.

## Native API

- `setMacroSurfaceRayHistory(enabled)` / `AIVERSE_MACRO_SURFACE_RAY_HISTORY`: independent per-view opt-in, reset at beginScene/discard.
- `SurfaceRayHistoryProof`, `surfaceRayHistoryPixelShift`: exact immutable CPU generation/selected geometry/ray-grid checks, integer orthographic pan only. No raw Model pointer or GPU ownership retained.
- `TemporalReceiverSource::graphHistory` is an optional graph-specific certificate. `graphCurrentOnly` continues to deny the generic history mapping.
- `GraphReceiverMappingContext` admits graph-specific rows only with matching current/prior projections, dimensions and unjittered native history; existing ordinary mapping API defaults to no graph rows.
- `PrismaStats::macroSurfaceRayHistoryMappedSources`: encoded mapped CPU rows, not accepted GPU pixels.
- Compact receiver route 3 uses disjoint tags 129..160 in the existing RGBA16F history; routes 1/2 and local-tile ABI unchanged.

## Changed paths

- `engine/render/MacroTemporalReceivers.h`
- `engine/render/PrismaMacroReceiverShaders.h`
- `engine/render/MacroTileModelShaders.h`
- `engine/render/Renderer3D.h`
- `engine/render/Renderer3DModels.cpp`
- `engine/render/Renderer3D.cpp`
- `engine/render/Prisma.h`
- `engine/render/Prisma.cpp`
- `tests/render/macro_scene.cpp`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `engine/render/MacroSurfaceRayHistory.h`
- `engine/render/MacroTemporalStamp.h` (clarify canonical-vs-labelled history contract)
- `docs/handoffs/macro-stage20l-certified-ray-grid-history-2026-12-01.md`

## Verification

Authored CPU and native test assertions. No native compile, CTest, shader compiler, physical GPU, Studio or catalog run from this connector. Required focused tests: macro_scene, macro_material, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan, existing macro_renderer_icb_metal. Real device must emit PASS direct graph native history with nonzero full-hit/stored/blended counts. No main merge.

## Next

Real device acceptance/fixes. Extend graph history to jitter/subpixel/moving perspective only with previous-view intersection/material-point proof and bounded workload; do not broaden depth tolerance. Continue thin/masked/transmitting surfaces and LumaWeave.

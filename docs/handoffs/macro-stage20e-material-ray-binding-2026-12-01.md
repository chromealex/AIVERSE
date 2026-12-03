# MACRO Stage 20E — immutable material ray binding and standalone shader specialization

Parent: `45dab1015ed4b97d1759554efc27301e07b2a712`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20E — immutable surface source and standalone raster specialization

Embedded MACRO surface graphs retain a runtime-only immutable SurfaceRayBinding on the existing Material when the same validated Texture Graph lowers to SurfaceRayProgram. Paired baked charts remain mandatory ordinary Model images. Supported graphs transfer decoded bytes into the existing sharedRgba generation owner before upload; unsupported graphs remain baked-only. The binding holds weak height/normal generation identities (not bytes), physical metric, chart extent, and exact specialization key. Copying a material preserves the immutable binding; replacing a chart, changing the physical profile or normal scale, explicitly assigning an imported normal, incompatible optical state, borrowed/cache/portable alias or failed native format validation refuses the analytic candidate. Alpha Mask and transmission retain baked shading. No new graph asset format or GPU ownership.

SurfaceRayProgram::specializationKey encodes explicit opcodes, scalar/morphology fields and physical metric rather than hashing JSON or object padding. Equivalent closures with different bake resolutions reuse the same source; changed parameters cannot collide by hash. SurfaceRaySourceCache is a bounded owner-thread cache of generated MSL/GLSL FUNCTIONS (16 variants and 512 KiB total source+key bytes, fail closed, no implicit eviction). It is not a native pipeline cache; its owner must separately account for native phase/backend/render state and GPU fences. Renderer3D records a validated optional binding on actual selected CPU mode-3 opaque draw commands and checks retained binding identity on replay; this is candidate provenance only, not a new selected pipeline. The selected draw, geometry, baked mode, temporal receiver route and RHI ABI remain unchanged.

injectSurfaceRayModelShaders authors an atomic source-specialized standalone opaque PBR variant using the existing height-relief depth/UV/gradient/metric-chart machinery. A bracketed direct hit writes the projected depth and the analytical geometric normal without doubling the baked normal slope; a certified miss at a supported angle keeps base coverage. Invalid, NearContact, Indeterminate, out-of-range projection or incompatible metric/angle continue through the existing baked height kernel. No new sampler slot, buffer or mesh; the baked texture remains bound as fallback. This source adapter is NOT selected by production Renderer3D; native pipeline admission, compile/failure fallback, aggregate per-view work cap and matched HDR/D32 raster acceptance are still required. GPU/STRATA/ICB source certification and thin/alpha/Luma receivers are not activated. No native build, CTest, shader compiler, physical GPU, Studio or catalog run.

## Native API

- `surfaceRayMaterialBinding(model, material)`: validates graph against actual chart generations and physical/optical contract. CPU preparation is supported; `residentSurfaceRayBinding(device, model, material)` additionally verifies native textures.
- `SurfaceRayProgram::specializationKey()`: exact source specialization identity, not a serialized key or pipeline handle.
- `SurfaceRaySourceCache::acquire(program)`: bounded source-only cache. Null means use baked path.
- `injectSurfaceRayModelShaders(fs, msl, source)`: all-or-nothing injection into existing standalone height-relief model variant. Only the renderer may select and certify the actual PSO. Existing mode 3 remains baked in production.
- `SelectedOpaqueCommand::surfaceRay`: optional candidate binding from actual CPU mode-3 draw, never inferred from a tile or graph name.

## Changes

- `engine/render/MacroSurfaceGraphMetric.h`
- `engine/render/MacroSurfaceRayBinding.h`
- `engine/render/MacroSurfaceRayModelShaders.h`
- `engine/render/MacroSurfaceGraph.h`
- `engine/render/MacroSurfaceRayProgram.h`
- `engine/render/Model.h`
- `engine/render/MacroSelectedCommands.h`
- `engine/render/Renderer3DModels.cpp`
- `tests/render/macro_material.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/handoffs/macro-stage20e-material-ray-binding-2026-12-01.md`

## Verification

Authored CPU/source tests for same-byte generation replacement, material edit invalidation, optical fallback, resolution-independent specialization identity, bounded cache, atomic source injection, direct depth/normal anchors and unsupported closure retaining baked images. No execution: GitHub connector cannot compile the checkout or run native/physical GPU/Studio/catalog. Existing native Metal/Vulkan compute fixture is unexecuted. Focused test target `aiverse_macro_material_tests` / CTest `macro_material`; verify both native shader compilers and HDR/D32 on physical devices before enabling.

## Next

Create renderer-owned bounded native PSO specialization and an explicit selected-route receipt, with native compile failure fallback and a per-view budget charged before work. Wire main opaque and compatible replay as one transaction, including temporal receiver identity. Add matched HDR/D32 physical acceptance and footprint/LOD transitions; then extend selected STRATA and ICB, thin foliage and LumaWeave.

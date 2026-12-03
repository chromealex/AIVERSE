# MACRO Stage 20A — material microstructure foundation

Parent: `733a958666687c040c2f94b4e1838d18cec23a9e`; branch `feature/macro-microgeometry-20261130`.

## User goal
Different physical surfaces must not share one grain morphology: fibres in wood, particles in sand, relief in stone, smooth or brushed metal, transmitting glass. Retain the single generic MACRO pipeline and the existing PBR owner.

## Delivered
Stage 20A: material-family authoring defaults and real directional synthetic appearance. Nine explicit v1 presets (sand, stone, wood, brushedMetal, polishedMetal, glass, concrete, fabric, rust) expand into existing MaterialProfile geometry/appearance parameters, overridden by explicit authored fields. Smooth glass/polished metal default to Off; no transmission, metallic, roughness or other PBR override. Add Isotropic/FibresU/FibresV/BrushedU/BrushedV appearance patterns, 8x or 32x along the canonical metric chart axis, conservative shortest-axis footprint fade, stable seeds and unchanged legacy isotropic field. CPU, GLSL, MSL use identical power-of-two coordinate scaling; U6 keys.y low 8 bands, next 8 pattern, existing 48/112-byte ABI, analytic layout remains keys.w. Material equality/hash include pattern; receiver/temporal signatures consume the existing material hash. glTF extras and C++ material-library validators accept preset and appearance.pattern; actual normal/height/PBR admission remains. Wood gallery uses directed colour. This is colour morphology, not explicit fibres, pores, scratches, anisotropic BRDF, woven yarn geometry or glass micro-optics; Studio editor controls and those geometry/optical routes remain pending. CPU parser/preset/packing/coordinate/filter tests and native directional A/B/repeat/D32 oracle authored. Build, shader compiler, physical GPU and catalog NOT RUN.

## Architecture
- `MacroMaterialBlock.h`: preset factory is explicit and independent of optical material settings. Default v1 without preset still selects normal, default disabled MaterialProfile remains Off. Existing material owners still validate physical chart, normal sources and GPU resources. Preset scale values illustrative; no inference from image contents.
- `MacroMaterial.h`/`MacroMaterialAuthoring.h`: optional preset then authored overrides; existing texture path checks retained. No new persistent per-grain data. Off preset follows normal Off behavior (no MACRO geometry or shading). Explicit `mode` and `appearance.pattern` override the preset.
- `MacroAppearanceShared.h`: pattern encoded in previously unused high bits of bands word. All old isotropic packets retain exactly their original band/tier/layout values. Equality via defaulted AppearanceProfile operator and material hash prevent invalid instance grouping and stale receiver signature reuse. CPU and shared GLSL/MSL appearance scale the chosen chart axis by 1/8 or 1/32; fade by conservative unscaled footprint, so a long axis cannot re-enable unresolved narrow bands. Grain-local calls use the same local field. This is not a new BRDF or displaced fibre representation.
- Sand/concrete/rust use existing analytical grain layouts, wood/stone use existing height route. Glass/polished metal leave PBR unchanged, brushed metal/fabric currently colour-only. No separate shader pass or buffer layout change. Studio controls/schema expansion pending; do not claim Studio authoring acceptance yet.

## Verification
Authored CPU tests for presets, malformed authoring, library validation, packing/legacy, axis transform and footprint filtering. Native fixture compares actual U/V/brushed HDR with unchanged D32 and repeat identity; mandatory evidence marker. Wood gallery uses new directional field. Source anchors and manifest JSON validated. No native build, shader compilation, physical GPU, catalog, visual or performance acceptance executed. No main merge.

## Next
Studio authoring/validation parity; real analytic fibre/ridge geometry with bounded metric intersection and normal-derived substrate, then pores/crystalline fractures and roughness/normal anisotropy, followed by optical transmission-aware glass. Add matched directional geometry and HDR/D32 tests at each stage. Existing MACRO Focus non-native/upscaled and GPU LOD identity work still open.

## Changed paths
- `engine/render/MacroMaterialBlock.h`
- `engine/render/MacroMaterial.h`
- `engine/render/MacroMaterialAuthoring.h`
- `engine/render/MacroAppearanceShared.h`
- `engine/render/MacroAppearance.cpp`
- `engine/render/MacroAppearanceShaders.h`
- `engine/render/GpuMaterialState.h`
- `tests/render/macro_material.cpp`
- `tests/render/macro_appearance.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `tests/render/MacroMaterialGallery.h`
- `tools/macro/verify_ctest.py`
- `tools/macro/test_verify_ctest.py`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/handoffs/macro-stage20a-material-microstructure-2026-12-01.md`

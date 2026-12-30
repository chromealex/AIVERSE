# Subsurface scattering and translucency

G2. Diffuse transmission uses the material tint and exit Fresnel. The sun and local lights also use their directional phase. With fixed diffuse irradiance and a dark sun, rotating the sun leaves the transmitted hemisphere unchanged. This applies to raster lighting, dynamic GI and ray hits.

One material block for every surface that lets light in or through: leaves, grass, skin and ears, wax,
marble, jade, snow, ice, curtains and flags, paper, lampshades, plastic, fruit. The block belongs to the
material (`render::Material::subsurface`), not to a feature: TerraWeave trees and grass, VIVID skin, glTF
imports, Shader Graph materials and library materials only fill its fields or pick a preset.

Code: `engine/render/SubsurfaceBlock.h` (data), `engine/render/Subsurface.h` (parameter catalog, presets,
JSON, GPU rows), `engine/render/MaterialSubsurface.h` (material resolution), `engine/render/SubsurfaceShaders.h`
(shader). Presets: `engine/assets/materials/subsurface-presets.json`.

## Model

| mode | what it does | typical use |
|---|---|---|
| `none` | no scattering; the material keeps the ordinary shader | everything else |
| `wrap` | wrapped diffuse (light reaches past the terminator) + an artistic backlight lobe | skin, soft plastic |
| `thin` | a thin sheet: `thinTransmission` of the diffuse light leaves through the far side | leaves, grass, paper, cloth, lampshades |
| `volume` | wrap + light transmitted through the object; the path length comes from the sun shadow map and attenuates per channel with the mean free path (Beer-Lambert) | wax, marble, jade, snow, ice, fruit |

Every mode may also carry a thin fraction, a phase function and a Fresnel loss. Lighting covered:

- **Sun**: thin split `diffuse * ((1 - thin) N.L + thin * back-N.L * through) * shadow` (the shadow is looked
  up with the normal facing the light, so the far side of a double-sided leaf is shadowed correctly);
  wrapped diffuse `max((N.L + wrap) / (1 + wrap) - N.L, 0)`; backlight `back-N.L ^ falloff * backlight`,
  attenuated in `volume` mode by `exp(-path / mfp)` with the path measured in the sun shadow map
  (no light beyond `thickness`).
- **Local lights**: point and spot lights (per-pixel) and the static light grid with its baked cube shadows,
  through the same lobe; the path is half the thickness (thickness texture or constant).
- **Ambient / probes / environment / dynamic GI**: thin sheets pass the far hemisphere's light, split like
  the direct light (`ambientTransmission`).
- `through = transmissionTint * phase * Fresnel loss`. The phase is Henyey-Greenstein normalised so `g = 0`
  is exactly 1 (`anisotropy > 0`: forward scattering, bright when looking towards the light through the
  object); the Fresnel loss uses `ior` at the view side (`ior = 1`: none).
- Double-sided materials shade the side facing the camera; the far side's light is found with the
  opposite normal.

## Parameters

Material JSON key `subsurface`: a preset name, `"none"`, or an object. In an object `preset` is applied
first and the other keys override it. The same keys work in `materials.json`, `material_set`,
`material_apply`, model view blocks, the Modeling document format and `extras.aiverseSubsurface` of glTF.

| key | range | default | meaning |
|---|---|---|---|
| `preset` | catalog name | - | starting values |
| `mode` | none, wrap, thin, volume | none | scattering model |
| `color` | [r,g,b] 0..4 | 1,1,1 | tint of the scattered light (wrap and backlight) |
| `mfp` | metres or [r,g,b] 0.0001..10 | 0.1 | mean free path (volume attenuation) |
| `strength` | 0..4 | 0 | wrapped-diffuse scatter |
| `backlight` | 0..8 | 0 | backlight relative to strength |
| `backlightFalloff` | 0..64 | 0 | backlight lobe exponent, 0 = from wrap (`mix(8, 2, wrap)`) |
| `wrap` | 0..1 | 0.5 | wrap width |
| `thinTransmission` | 0..1 | 0 | fraction of diffuse light leaving through the far side |
| `transmissionTint` | [r,g,b] 0..4 | 1,1,1 | tint of transmitted light |
| `thickness` | metres 0..100 | 0 | volume: maximum path; local lights: path = thickness / 2 |
| `thicknessMap` | texture path | - | its channel scales thickness (see below) |
| `thicknessChannel` | r, g, b, a | g | channel of `thicknessMap` |
| `anisotropy` | -0.95..0.95 | 0 | phase g |
| `ior` | 1..3 | 1 | Fresnel loss of transmitted light |
| `localLights` | bool | true | lamps and the light grid transmit too |
| `ambientTransmission` | bool | true | thin sheets pass ambient / GI from the far side |
| `occlusionAffectsScatter` | bool | false | ambient occlusion also darkens the sun scatter |

`thicknessMap` uses no new texture slot: it must be the material's occlusion or metallic-roughness image,
or it takes the occlusion slot when the material has none (ambient occlusion is then 1). Otherwise the
constant thickness is used (glTF import warns).

MCP `material_subsurface_catalog` returns this table (keys, types, ranges, defaults) and every preset's
values. Studio's Materials panel edits the block with `subsurface.<key>` fields (no texture paths from Studio).

## Presets

`foliage`, `grass`, `skin`, `wax`, `marble`, `jade`, `snow`, `ice`, `cloth_thin`, `paper`, `lampshade`,
`plastic`, `fruit` (values in `engine/assets/materials/subsurface-presets.json`). After editing the JSON run
`python3 tools/render/gen_subsurface_presets.py` (the engine embeds the file; `subsurface_tests` fails when
the embedded copy is stale). `scaledSubsurface(block, amount)` scales strength and wrap for parameterised
sources (VIVID uses `skin` scaled by the authored scattering distance / 6 mm).

## Apply to any material

```json
// materials.json
"leaf":    {"color": [0.3, 0.6, 0.2], "doubleSided": true, "subsurface": "foliage"},
"candle":  {"color": [0.95, 0.9, 0.8], "subsurface": {"preset": "wax", "thickness": 0.05}},
"shoji":   {"color": [0.9, 0.88, 0.8], "doubleSided": true,
            "subsurface": {"mode": "thin", "thinTransmission": 0.5, "transmissionTint": [1, 0.95, 0.85]}}
```

C++: `material.subsurface = render::subsurfacePreset("jade");` then override fields.

glTF: `KHR_materials_diffuse_transmission` -> `thin` (factor, colour factor); with `KHR_materials_volume`
(thickness > 0) -> `volume` (thickness, attenuation distance/colour -> per-channel mfp, thickness texture G);
`KHR_materials_transmission` -> its diffuse part (`transmissionFactor * roughness`, refraction is dropped with a
warning); `extras.aiverseSubsurface` (object or preset, `thicknessTexture: {"index": n}`) overrides. The
Modeling exporter writes `extras.aiverseSubsurface`.

Shader Graph (material domain): outputs `subsurfaceColor` (rgb), `thickness` (r, 0..1 scale of the block
thickness) and `transmission` (r, thin fraction). A graph with these outputs on a material without a block
gets a thin sheet.

## Older fields

`thinTransmission`, `sssStrength`, `sssColor`, `sssScale`, `sssThickness` (and the Skin `humanProfile.x`
scattering) still work: with `mode: none` the renderer derives the block from them
(`legacySubsurface`, `effectiveSubsurface`) with no lamps, no ambient transmission and occlusion on the sun
scatter, exactly what they did. The derived rows reproduce the former packing (thin quantised to 1/255, the
depth read back from the same float, ratio thickness/mfp = 3) and the frames are byte-identical to the
previous main on GLES3 and Vulkan (`subsurface_frame` with `AIVERSE_SSS_BASELINE_DIR`).

## Cost

- Materials without a block compile the former shader source (no added `#if` in `ModelShaders.h`; the
  SUBSURFACE text is injected only into the subsurface permutation) and upload the former 160-byte U2.
- Subsurface materials: one extra shader permutation per existing variant, U2 grows by 80 bytes, and per
  pixel the wrap/backlight terms, one sun shadow-map depth read in `volume` mode, one lobe per local light
  (per-pixel lights up to 8, or the grid cell's lights with one cube-shadow tap each) and, for thin sheets
  with ambient transmission, one more dynamic-GI lookup when dynamic GI is on. They stay on regular draws
  (not the experimental Metal GPU ICB path).
- No frame-time measurements were taken on devices; profile with `aiverse_renderbench` before relying on
  dense subsurface foliage on phones.

## Ray tracing

RT reflection hits evaluate the same block: `RtMaterialGpu` (176 bytes) carries the five rows after the PBR
fields, `RtSurface::sss` holds them at the hit, and the hit shading (`RtHitShading.h`, `RtReflectionShaders.h`,
`RtReflectionShadersMetal.h`) calls the shared core of `SubsurfaceShaders.h` (`AIVERSE_GLSL/MSL_SUBSURFACE_CORE`
and `_LOCAL`, the functions the model shader uses):

- sun: thin split with the far side's visibility from a shadow ray started below the surface (shadowRays on),
  wrap + backlight; there is no sun shadow map at a hit, so `volume` uses the constant path thickness / 2;
- local lights: `aiverseSssLocal` with the hit's light block (per-pixel lights or the static grid);
- ambient: the far hemisphere / environment band for thin sheets.

The thickness texture is not read at hits (constant thickness). Materials without a block have all-zero rows
and skip the code (one branch per hit).

## Tests

- `subsurface` (`aiverse_subsurface_tests <repo>`): presets, JSON, legacy packing, material resolution,
  batching keys, glTF extensions, graph outputs, injection anchors and every SUBSURFACE permutation compiled
  as GLSL ES 3.00, GLSL 3.30 and Vulkan SPIR-V. The MSL twin is checked as text (Metal compiler: Mac only).
- `rt_material_tables` (ABI 176 B, rows), `rt_shader_compile` (RT kernel with the core).
- `subsurface_frame_gles3`, `subsurface_frame_vulkan`: back-lit leaf in the tint colour, lamp behind the leaf
  (per-pixel lights and static light grid), wax thin vs thick, former frames byte-identical; on Vulkan with ray
  query, a back-lit leaf seen in a ray-traced mirror floor glows like the leaf itself.
  `AIVERSE_SSS_EVIDENCE_DIR=<dir>` writes the preset comparison captures.

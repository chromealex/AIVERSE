# Handoff: universal subsurface / translucency (render/subsurface, 2026-11-29)

Feature manifest: `docs/features/render-subsurface.json`. Design and usage: `docs/subsurface.md`.

## Stage 1-2 — block, one shader path (commit 65aa2206a)

Tested SHA: 65aa2206a (branch `render/subsurface`, from origin/main ba614af6a).

Code
- `engine/render/SubsurfaceBlock.h`: `Subsurface` stored in every `Material` (mode none / wrap / thin / volume,
  color, mfp RGB, strength, backlight, backlightFalloff, wrap, thinTransmission, transmissionTint, thickness,
  thicknessTex + channel, anisotropy g, ior, localLights, ambientTransmission, occlusionAffectsScatter).
- `engine/render/Subsurface.h`: parameter catalog, data presets (`engine/assets/materials/subsurface-presets.json`,
  embedded as generated `SubsurfacePresetsData.h`, `tools/render/gen_subsurface_presets.py`), JSON, GPU rows,
  `legacySubsurface()` (old fields -> block, numerically the former packing).
- `engine/render/MaterialSubsurface.h`: `effectiveSubsurface()` (explicit block, old PBR fields, old Skin
  humanProfile, graph outputs), thickness slot rules.
- `engine/render/SubsurfaceShaders.h`: SUBSURFACE permutation injected at build time into the model colour shaders
  (GLSL + MSL); `ModelShaders.h` is untouched, so every non-subsurface program is the former source.
- `Renderer3DModels.cpp`: `ModelShaderKey::subsurface`, U2 rows 11..15 uploaded only for active blocks,
  thickness image in the free occlusion slot, subsurface materials kept off the Metal GPU ICB.

Tests (Linux, llvmpipe / lavapipe)
- `aiverse_subsurface_tests <repo>`: 191 checks, 0 failures; 33 SUBSURFACE permutations compiled as GLSL ES 3.00,
  GLSL 3.30 core and Vulkan SPIR-V (LDR + HDR).
- `aiverse_subsurface_frame gles3|vulkan` with `AIVERSE_SSS_BASELINE_DIR` = captures of a build of origin/main
  ba614af6a: none-* and legacy-* (thin, wrap, volume, combined) frames max delta 0 on both backends; VIVID skin
  sphere (front/back sun) max delta 0; tinted back-lit leaf (0.424, 0.278, 0.106) vs opaque 0.020; foliage leaf
  with a lamp behind 0.860 vs 0.379 (per-pixel lights) and 0.749 vs 0.0065 (static light grid, HDR);
  wax 0.1 m slab +0.71, 0.8 m slab +0.055.
- Not run: MSL (no Metal compiler here), Mac, RT (stage 4 waits for rt/shading-complete in main).

Next: stage 3 (catalog in Studio/MCP checks, VIVID/TerraWeave tests), stage 5 regressions, docs.

## Stage 3 — data and tools (commits 9b4051dd8, 5ee706046)

- Presets in data: `engine/assets/materials/subsurface-presets.json` (foliage, grass, skin, wax, marble, jade, snow,
  ice, cloth_thin, paper, lampshade, plastic, fruit); material key `subsurface` (preset name or `{preset, ...}`)
  in materials.json / material_set / material_apply / view blocks / Modeling documents / glTF extras.
- glTF: KHR_materials_diffuse_transmission -> thin, + KHR_materials_volume -> volume (attenuation -> RGB mfp,
  thickness texture G), KHR_materials_transmission -> diffuse part (factor x roughness, warned),
  extras.aiverseSubsurface. Modeling exporter writes extras.aiverseSubsurface.
- Shader Graph outputs subsurfaceColor / thickness / transmission (material domain).
- Catalog: `subsurfaceParameters()`; MCP `material_subsurface_catalog`; Studio `subsurface.<field>` keys
  (web schema + native studio.materialPatch, no texture paths from Studio); PBR preview reads the block.
- Hardcoded numbers replaced by presets: TerraWeave Arbor foliage (0.35 -> "foliage"), grass (0.42 -> "grass"),
  VIVID skin (lobe constants -> "skin" scaled by scatteringMm / 6).
- Evidence: `docs/evidence/subsurface-20261129/` presets-{vulkan,gles3}.png (sphere / leaf / box, sun or lamp
  behind; volume presets scaled to the object), cases-*.png, perf logs.

## Stage 4 — RT (commit 191cd7e93, after rt/shading-complete 7a66806fd in main)

- One core for raster and RT: `AIVERSE_GLSL/MSL_SUBSURFACE_CORE` + `_LOCAL` in SubsurfaceShaders.h; the raster
  permutation calls the same functions (former frames still byte-identical).
- `RtMaterialGpu` 96 -> 176 B (five rows), `RtSurface::sss`, rtShadeHit, rtrShadeHit / rtrShadeHitParts and
  rtrLocalLights (GLSL and Metal) add the block: far-side sun shadow ray, constant path thickness / 2, far
  hemisphere / environment, lamps and light grid. Thickness texture not read at hits.

## Stage 5 — tests (gate on e62fd36f2, `docs/evidence/subsurface-linux-gate-20261130.json`)

- 102 selected ctest PASS on Linux (GLES3 llvmpipe, Vulkan lavapipe): subsurface (193 checks, 33 permutations
  ES 3.00 / 3.30 / SPIR-V), subsurface_frame_gles3/vulkan, all VIVID (vivid_human_appearance, creator, face, ...),
  TerraWeave (model, grass meadow, arbor, flora, forest gles3/vulkan), model/material/appearance tests, every
  `*_vulkan` and rt_* test (incl. rt_shading_complete_vulkan, rt_hit_lighting_vulkan).
- Former main (ba614af6a) frames: none-* and legacy-* (thin, wrap, volume, combined) and VIVID skin spheres
  max delta 0 on both backends.
- RT: back-lit foliage leaf in a ray-traced mirror floor 0.059 vs opaque 0.0078 (raster floor 0.0080 / 0.0080).
- MCP audit of the built aiversemcp registers material_subsurface_catalog; live call returns 13 presets.
- By hand (Linux, outside ctest because studio-native is not configured here): StudioMaterialValidationTests
  and StudioPbrMaterialPreviewTests PASS.
- NOT RUN: Metal (MSL raster permutation + RT kernel), Mac quick gate, Studio window, Android, web.

## Stage 6 — docs

`docs/subsurface.md`, `docs/models.md`, `docs/shader-graph.md`, skills aiverse-look / aiverse-shader-graph,
manifest `docs/features/render-subsurface.json`, `docs/capability-status.json` area G2, roadmap entry.

## Found elsewhere (not changed)

- VIVID HumanMaterials skin Shader Graph adds a hemoglobin tint through albedo (fresnel x blood x scattering):
  colour shaping, kept. Imported human skin (Human Creator look on imported models) is PBR with no block.
- Sculpt GPU passes (id/mask) do not shade; PRISMA and SpectraFX have no surface SSS (volumetric phase only);
  NEREID underwater scattering is a medium, not a surface; StrataModelAdapter has no SSS.
- Vegetation PBR packs bake an optional translucency map (tools/vegetation/bake_pbr_pack.py) that could feed
  `thicknessMap` / a graph `transmission` output.

## Check on the Mac

Metal compile of the SUBSURFACE permutation (any material with "subsurface": "foliage" in a scene) and of the RT
reflection kernel (rayTracedReflections with a back-lit leaf); Studio Materials panel subsurface fields;
quick gate on the merged tree.

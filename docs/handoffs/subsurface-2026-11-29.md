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

# MACRO Stage 20N1 — native hit projection and prior-depth oracle

Parent: `b92e0b2c8177843e907de04cf80b640939eadf06`. Branch: `feature/macro-surface-graph-20261201`. Preserve concurrently published Stage 20N; no force push.

### Stage 20N1 — native hit projection and prior-depth oracle

Use the direct previous clip projection of the current native depth hit for the optional point-history lookup, not the ordinary reconstructed colour coordinate minus motion. The existing exact integer-grid and ordinary receiver routes remain unchanged. The shader independently vetoes point history under jitter. Retain the strict two-ULP projected prior D32, nearest prior native texel, full-hit/owner and physical uncertainty tests.

`SurfaceRayPointCandidate` / `surfaceRayHistoryPointCandidate` provide a bounded CPU reference of native hit unprojection, previous clip projection, nearest texel selection, viewport/behind-camera/invalid-depth rejection and expected prior D32 in either clip convention. Use this in the physical fixture: for every changed accumulated pixel, inspect the predicted prior texel and its actual labelled hit/depth, not merely the same array index or current-frame D32. The small orthographic pan is 1/128 native pixel. CPU coverage uses a real perspective projection with independent camera translation and verifies that expected prior depth changes. This is still approximate near-point matching; not general perspective/jitter GPU acceptance or a true previous-ray reintersection. Compile, CTest, native shader/GPU/Studio/catalog NOT RUN.

## Changed paths

- `engine/render/MacroSurfaceRayHistory.h`
- `engine/render/PrismaMacroReceiverShaders.h`
- `tests/render/macro_scene.cpp`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/handoffs/macro-stage20n1-native-point-projection-2026-12-01.md`

## Verification

Source anchors and JSON structure checked; CPU, native Metal/Vulkan and shader assertions authored, not executed. Run macro_scene, macro_material, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan, macro_renderer_icb_metal, skill_catalog and skill_audit. Require real nonzero `PASS bounded graph point history` evidence. No main merge.

## Next

Native acceptance/fixes; moving perspective fixture and true bounded previous-view intersection/material provenance for more general motion and jitter. Thin/masked/transmitting and LumaWeave integration remain open.

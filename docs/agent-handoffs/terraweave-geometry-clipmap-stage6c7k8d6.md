# TerraWeave — mixed alpha host binding

Parent: `fb49277db6d1e4bd8e8dbf3cc8f3a524b55eb963`. Branch: `integration/terraweave-macro-20261130`.

Stage 6c7k8d6: actual TerraWeave mixed host explicitly opts into alpha visibility; strict renderer proof rechecked, legacy paged cache refused, public request hides alpha-blind CPU spans. Authored recording regression; full build/CTest/catalog/native GPU NOT RUN.

The trailing `TerraWeaveMixedLumaEmbeddedOwners::alphaVisibility` switch is false by default. The actual host sets the checked demand before any refusal, enables the mode on the fresh roster, checks the renderer policy at admission and in its live proof, and reports `alphaVisibilityBound` only when the roster has been bound. It does not imply publication, dispatch or pixel acceptance. Embedded grass/forest still use the existing named ModelDraw captures and pre-upload retention contracts. No implicit alpha-blind fallback, new geometry owner or scene traversal. The request keeps public casters empty/incomplete for alpha mode; only its checked publication can borrow the private CPU span. Tampered legacy completeness and over-budget sidecar growth are refused.

## Files
- engine/render/GeometryClipmapLumaPublication.h
- engine/world/TerraWeaveMixedLumaScene.h
- tests/render/rt_deform_visibility_caster.cpp
- docs/features/terraweave-geometry-clipmap.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md
- docs/terrain/AGENT_HANDOFF.md

## Verification
Source edits and recording test authored. Full build, CTest, catalog, native Metal/Vulkan shader compile and real scene GPU comparison NOT RUN. Production remains opt-in.

## Remaining
Horizon active/cached/transition model retention, atlas and mutable wind vertex write provenance must be handled together. GPU-only filtered geometry remains unsupported; opaque suffix refit is separate. Caverns, analytical MACRO, production activation and native acceptance remain open.

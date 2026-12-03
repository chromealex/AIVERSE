# TerraWeave Geometry Clipmap — stage 6c7k9

Parent: `a2e215ef681ef442c410143ad7dbabc45c296de1`. Branch: `integration/terraweave-macro-20261130`.


### Stage 6c7k9 — retained Horizon and real Arbor impostor caster integration

The existing Horizon runtime gains a pre-stream `lumaForestCasters` policy. Only its real forest cards become shadow casters; distant ground stays a non-caster. The actual worker model requests explicit alpha-coverage mips, preserves original vertex/index arrays and the uploaded alpha generation; active/cache/transition ownership moves the same Model. The opt-in disables the legacy unchecked atlas/terrain in-place patch, using the existing full region upload instead. Checked sparse wind writes mirror EACH accepted range into the retained Model, including partial refusal, with geometry revision advancement and mirror preflight. The ordinary patch/streaming/crossfade behaviour remains unchanged when disabled; existing blended transition draws remain non-casters (no invented opaque shadow). No duplicate GPU mesh/atlas. A separate `terraweaveForest.lumaImpostorCasters` option requires retained geometry and enables real bark/leaf mask casters in every authored azimuth override before upload; seasonal blended leaf noncasters remain unchanged. The actual WorldScene and masked host gain a trailing `embedded.horizon` switch and live revision/mirror checks; enabled Horizon/impostor casters require the actual embedded owner and alpha route. Missing or stale mip/geometry proof refuses checked lighting, preserving ordinary raster. Existing finite triangle and alpha atlas budgets still apply, and card shadows represent authored proxies, not original near tree volumes. Recording fixtures authored for real generated Horizon and trimmed Arbor impostor sources, uploaded mip receipt, partial wind retry, native packet build, and noncaster policy. Full build, CTest, catalog, native Metal/Vulkan and actual visual/performance acceptance NOT RUN. Production remains opt-in.

## Files
- engine/render/TerraWeaveHorizonModel.h
- engine/render/TerraWeaveHorizonScene.h
- engine/render/TerraWeaveHorizonWindPatch.h
- engine/render/TerraWeaveImpostorAtlas.h
- engine/render/TerraWeaveForestAdapter.h
- engine/world/TerraWeaveForestScene.h
- engine/world/TerraWeaveForestManifest.h
- engine/world/TerraWeaveHorizonManifest.h
- engine/world/WorldScene.h
- engine/world/WorldScene.cpp
- engine/world/TerraWeaveLumaWorldCasters.h
- engine/world/TerraWeaveMixedLumaScene.h
- tests/render/rt_deform_visibility_caster.cpp
- tests/terraweave_horizon_test.cpp
- docs/features/terraweave-geometry-clipmap.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md
- docs/terrain/AGENT_HANDOFF.md
- docs/agent-handoffs/terraweave-geometry-clipmap-stage6c7k9.md

## Native usage
World manifest: `retainLumaCasterGeometry: true`, `terraweaveForest: {retainLumaCasterGeometry:true, explicitRigidLod:true, lumaImpostorCasters:true, ...}`, `terraweaveHorizon: {lumaForestCasters:true, ...}`. Call the existing mixed host with embedded forest, alphaVisibility and horizon enabled. These flags do not enable production; all normal exact view, owner, terrain and shader admission gates still apply.

## Verification
Authored recording/CPU regressions; no full checkout build, CTest, skill catalog or native GPU acceptance performed. In checked Horizon mode, full region rebuild is an intentional conservative tradeoff instead of uncertified mutable atlas mip writes. GPU-only filtered geometry and alpha-budget/performance scaling remain open. Crossfade draws retain existing non-caster semantics; no promise of continuous shadows through region fades.

## Next
Integrate actual Caverns exposed/cut surfaces and mask-specific ownership; analytical MACRO visibility, production/temporal/receiver parity and native QA follow. Revisit mutable atlas and filtered GPU-only sources if required by the final acceptance workload.

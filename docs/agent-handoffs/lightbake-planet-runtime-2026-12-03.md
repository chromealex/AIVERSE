# Planet lighting · 2026-12-03

Implementation head `fca2b9d683feff199fcbb6d5584a2ce4843bdea7` on `codex/lightbake-dec03`.

## Verification

- Built Release targets aiverse_bake_tests, aiverse_bake_metal_variants, aiverse_studio_terrain_tests and aiverse_studio_metal_lighting_tests. Final CTest filter `^(bake_tests|bake_metal_variants|studio_terrain_geometry|studio_metal_lighting)$` passed 4/4.
- 178 CPU checks, 48 Metal variants on Apple M3 Ultra, StudioTerrainGeometry PASS. Replay evidence under docs/evidence/lightbake-planets-20261203.
- Native Studio Metal fixture baked a static column and terrain, published the directional mask, recovered the UV sidecar, loaded two mapped receivers and one probed receiver, then cleared on map change. The 160 by 160 captures differed by more than six blue-channel values in 8140 pixels. This is a flat map test.
- Exported model and planet GLSL sources with the renderer colour prefix for desktop 330 and ES 300 and linked with glslangValidator -l. First pass failed on 12 ordinary ES variants due to an undefined PLANET_AO_REPLAY. Added the default and reran all 96 combinations, zero failures.
- Rebuilt nine site languages and checked 833 HTML, search and devlog files, no listed leaks. Russian anchor and exported metadata checks passed.

## Compatibility and next steps

Studio and streamed terrain share the 3 by 2 cube layout. Missing maps use the existing path. Live edits invalidate a body's bake, cave cuts bypass it and oceans stay dynamic. No simulation changes. Verify actual streamed planet screenshots, external Full HDR scenes, interactive inspector and MCP round trip, platform and performance, visual examples, readiness and merged-tree Mac quick before integration. No main merge or site release.

## Files

- `apps/studio-native/StudioPlanetPreview.h`
- `apps/studio-native/tests/StudioMetalLightingTests.mm`
- `docs/features/lightbake-extensions.json`
- `docs/lightbake.md`
- `docs/ru/lightbake.md`
- `engine/render/BakedLighting.h`
- `engine/render/LightmapUv.h`
- `engine/render/Renderer3DBaked.cpp`
- `engine/view/game/GamePlanetRender.cpp`
- `engine/view/game/GamePlanetRender.h`
- `engine/view/game/GamePlanetShaders.h`
- `tests/bake/metal_variants.mm`

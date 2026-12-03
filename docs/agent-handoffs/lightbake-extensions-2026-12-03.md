# LightBake extensions · 2026-12-03

Implementation head `1ae1ccd639079a8c511862bdc5532ddf11aea1fc` on `codex/lightbake-dec03`.

## Results

- Release CTest bake_tests and bake_metal_variants both passed. Evidence replay on this head recorded 178 CPU checks with zero failures and 24 compiled shader variants on Apple M3 Ultra. Initial Metal fixture lacked the HDR prefix, corrected to use the renderer prefix.
- StudioHost.cpp and StudioScene.cpp passed syntax checks after adding the required include paths to the check command. Native Studio Metal build still running. Planet UV test added to studio_terrain_geometry, not yet run.
- Studio web test:web passed (319 tests). Typecheck and Vite build passed after providing the declared jsonc-parser dependency and the editor data and branding assets in the isolated copy. Vite reports large chunks.
- Unity 6.3 editor Roslyn compilation passed. Synthetic importer fixtures passed. No actual Bakery or Unity scene round trip.
- Site check passed for 110 entries. Full output built for nine languages, 720 pages and 228 media. The first expanded scan caught author fields and translated import guides. After correction, 833 generated HTML and search/devlog JSON files passed, including the Russian anchor and workflow-field exclusions.
- Structural feature and partial compliance checks passed. No main integration or publication.

## Compatibility and follow-up

Optional directional and daylight controls default off. Existing version 1 bakes remain readable. A static surface needs CPU geometry and stable UVs. The Studio globe is a fixed preview, not streamed gameplay terrain. Flat terrain uses scalar irradiance. External colour maps need explicit destination bindings. Check native Studio geometry and Metal output, a real exported scene, platform and performance checks, visual examples, readiness and merged-tree Mac quick before integration.

## Changed files

- `CMakeLists.txt`
- `apps/editor/core/LightBakeCapture.h`
- `apps/editor/core/LightBakeOps.cpp`
- `apps/editor/windows/LightBakeWindow.cpp`
- `apps/studio-native/StudioHost.cpp`
- `apps/studio-native/StudioPlanetPreview.h`
- `apps/studio-native/StudioScene.cpp`
- `apps/studio-native/StudioScene.h`
- `apps/studio-native/tests/StudioTerrainGeometryTests.cpp`
- `apps/studio-web/src/panels/LightBakePanel.tsx`
- `docs/agents/feature-policy.json`
- `docs/de/engine-import.md`
- `docs/de/overview.md`
- `docs/engine-import.md`
- `docs/es/engine-import.md`
- `docs/es/overview.md`
- `docs/features/lightbake-extensions.json`
- `docs/fr/engine-import.md`
- `docs/fr/overview.md`
- `docs/game-format.md`
- `docs/ja/engine-import.md`
- `docs/ja/overview.md`
- `docs/ko/engine-import.md`
- `docs/ko/overview.md`
- `docs/lightbake.md`
- `docs/motionweave.md`
- `docs/overview.md`
- `docs/pt-BR/engine-import.md`
- `docs/pt-BR/overview.md`
- `docs/ru/engine-import.md`
- `docs/ru/game-format.md`
- `docs/ru/lightbake.md`
- `docs/ru/overview.md`
- `docs/strata.md`
- `docs/zh-CN/engine-import.md`
- `docs/zh-CN/overview.md`
- `engine/bake/BakeScene.cpp`
- `engine/bake/BakeScene.h`
- `engine/bake/Baker.cpp`
- `engine/bake/BakerInternal.h`
- `engine/bake/CapturedBake.cpp`
- `engine/bake/CapturedBake.h`
- `engine/bake/LightmapData.cpp`
- `engine/bake/LightmapData.h`
- `engine/bake/LightmapWrite.cpp`
- `engine/bake/SceneBuilder.h`
- `engine/bake/StaticSurface.h`
- `engine/render/BakedShaders.h`
- `engine/render/LightmapUv.h`
- `engine/render/ModelShaders.h`
- `engine/render/Renderer3DBaked.cpp`
- `engine/view/game/GameShapes.cpp`
- `skills/visuals/aiverse-lighting/SKILL.md`
- `tests/bake/bake_tests.cpp`
- `tests/bake/metal_variants.mm`
- `tools/importers/unity_project/editor/AiverseLightmapExport.cs`
- `tools/site/build.py`

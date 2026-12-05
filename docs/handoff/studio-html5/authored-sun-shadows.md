# Authored sunlight and receiver diffusion

Source 925d081383c6ef6ea7cce12a13e3f53f1651eefc on feature/studio-plugin-dependencies.

- engine/render/ModelGltf.cpp accepts numeric material extras.aiverseShadowDiffusion in [0,1] world units. Missing metadata preserves the prior zero radius. The material already supports this property on Medium and High. docs/models.md describes authoring.
- engine/render/SunDirection.h shares the existing day arc between engine/view/game/GameLightsData.cpp and apps/studio-native/StudioAuthoredLights.h. Map lighting.sunDir now affects Studio. Absent directions retain the previous Studio default. Studio still approximates the sky and weather.
- macOS arm64 Metal. Rebuilt aiverse_studio and AiverseGame. Compiled tests/render/gltf_shadow_diffusion.cpp and apps/studio-native/tests/StudioAuthoredLightsTests.cpp against the cached libraries. Both standalone executables passed. The first standalone Studio link lacked editor dependencies. Relinking with the Studio target libraries succeeded. The build cache has CTest targets disabled, so the new CMake registration has not been run through CTest.
- [Scene and player evidence](https://github.com/chromealex/AIVERSE-SDK-Hospital/tree/feature/foundation/docs/screenshots/h01/contacts). Compare a light surface supporting a small rigid object. Direct sun diffusion and glTF ambient occlusion are separate. No changes to global SSAO defaults.
- Next verify additional GPU backends and run the merged-tree Mac quick gate before integration. No release or main change.

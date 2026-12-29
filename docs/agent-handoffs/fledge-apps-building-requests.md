# Fledge, apps: stage 79, requests for buildings and bridges of Studio

- `apps/editor/fledge/building_requests.fdg`: what a request for a building or a bridge may say, the start of the recipe that is saved beside a
  building, the keys that such a recipe may bring back, how materials of a project replace those of a style, the families of styles and the names of
  the kinds of bridges.
- `fledge::buildingStep` (`apps/editor/fledge/EditorOps.h`) has an entry of its own (`building_step`), so that a program without an editor, such
  as `examples/world/building-caverns-web`, links only this part.
- `apps/studio-native/StudioBuildingGeneration.h` (1234 lines, now 1036) and `StudioBuildingRegeneration.h` read files, resolve textures and run the
  generators of `engine/toolkit`.

Compared outside of the tree with the C++ from before: 40,000 requests for buildings and as many for bridges, 60,000 sets of materials, 700 generated
buildings with their recipes, and the catalog give the same. With two mistakes in one request another of the two may be named. A stopped change of
materials leaves the material that is wrong as it was; before, a part of it was set (the building is thrown away in both cases).

A request takes 6.5 us, before 1.3; generating a building takes milliseconds. The catalog takes 3.1 ms as before.

`StudioBuildingTopologyTests` pass when built by hand. `tests/studio/BuildingGenerationTests.cpp` stops at the same checks with the old and the
new code: the material that is rolled back, and counts of triangles for other styles; what follows the last of them did not run, and its step in `building-style-focused.yml` does not link
since before the port (`resolveMaterialLibraryIndex`).

Not run: the full build with this stage, the web example, Windows, macOS.

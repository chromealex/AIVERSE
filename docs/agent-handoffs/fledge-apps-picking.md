# fledge-apps, stage 13: picking with the pointer in Studio

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-old-names.md, target `6.0.0`.

- `apps/editor/fledge/picking.fdg` behind `apps/editor/fledge/Picking.h`: the first triangle or turned box that a ray meets. For the
  ground, objects without a model and the globe of a planet (`StudioVisualPicking.h`, `StudioPlanetGlobe.h`).
- Models with textures stay on `engine/render/ModelSurfacePicking.h`: that is the render area.
- `apps/editor/EditorTransformGizmo.h` is not moved: only its own tests call it.

Results (Linux container, GCC, -O2): 329881 random rays, 44930 of them hits, also with numbers that are not finite: 0 differences
from the C++ before. 216000 triangles: 1.3 to 1.6 ms before, 1.6 to 2.1 ms now, for one click. `StudioVisualPickingTests` and
`StudioModelPickingTests` pass, linked by hand. `fledge test` 1 of 1.

NOT RUN: a Studio build, `StudioTerrainGeometryTests`, WebAssembly, MSVC, macOS, iOS, Android.

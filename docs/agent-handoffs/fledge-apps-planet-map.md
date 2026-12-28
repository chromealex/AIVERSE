# fledge-apps, stage 15: the small map of planets

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-handles.md, target `6.0.0`.

- `engine/fledge/planet_map.fdg` behind `engine/fledge/PlanetMap.h`: the globe with ground, fog, units and the frame of the view, the
  star system from above, and what a click on either means. It is in the library of the engine, because games draw it.
- `apps/client/MinimapPlanet.cpp` keeps the texture, what is remembered between frames, and reading of the scene. The cell for a way
  still comes from `PlanetSurface::faceFromDir` through a callback, until the cube sphere of `engine/spatial` moves.
- The flat map (`engine/view/game/PlanarMinimap.h`) belongs to the render area and is not touched.

Results (Linux container, GCC, -O2), the C++ before against Fledge: 4000 random systems with 80000 clicks, 3000 random planets with
44275 units and 60000 clicks: 0 differences, bit for bit. `tests/fledge/planet_map.cpp` passes, linked by hand. `fledge test` 2 of 2.
`MinimapPlanet.cpp` compiles with the flags of `nemi_client` (syntax only).

NOT RUN: a planet game with real frames, WebAssembly, MSVC, macOS, iOS, Android.

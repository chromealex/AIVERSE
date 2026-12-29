# fledge-view, stage 17: the ground of planets

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/view_planet.fdg`; the C++ side is `engine/view/fledge/ViewPlanet.cpp`. `GamePlanetDetail.cpp` is gone, `PlanetSurface` only keeps memory.
- `smooth_noise.fdg` has the noise in space too; the shader of the terrain brush did not change by it.
- `planet_map.fdg` finds cells itself: `mapGlobe` takes the side of a face instead of a function.
- Types of `ViewGround.h` are now called `ViewArea`, `ViewBox`, `ViewSpan` and `ViewRows`: the editor has others with the old names.

Not run at this commit: the full build and its tests, Clang, Metal, a phone. Measurements: docs/fledge/view.md.

Next: reading of the block "world" (`loadPlanetWorld`), snow and caves in `GamePlanetRender.cpp`, then planets' plants, shores and effects on the ground.

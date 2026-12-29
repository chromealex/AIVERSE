# Fledge render: materials that look the same, models in one buffer

Moved: `GpuMaterialState.h` to `engine/fledge/material_match.fdg`, `GlobalGeometryPool.cpp` and `GeometryPoolEligibility.h` to `pool_page.fdg`.
C++ keeps the calls of `gfx::Device`, the texts of graphs and the rows that it fills from a `Material`.

Results: `tests/fledge/{material_match,pool_page}.cpp` give the same digests with the old and the new code (GCC and Clang), the second one also with
`NEMI_GEOMETRY_POOL_RECYCLE=1`. The files that include the headers pass the syntax check. Slower places are in `docs/fledge/render.md`.
Not run: a build of the engine, `nemi_tests`, tests on a graphics card, Studio, MSVC, macOS, iOS, Android, WebAssembly.

Next: clipmaps of the shadows of the sun, casters, rosters of LUMA, replay of MACRO.

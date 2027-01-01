# fledge-render — rays through the relief of graphs

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-texture-graphs.md.

- `relief_graph.fdg`: whether a texture graph can be relief, its steps, the height at a place with how much it may differ around it, one ray, two rays
  from different frames, how much of it is shown, the lines for `macro_trace.fdg`, the name of its shader.
- C++ that is left: `engine/render/MacroSurfaceRays.cpp` hands the numbers over; `SurfaceRayProgram` keeps the steps.
- Next: the flat pieces and triangles that rays of the frame before are looked up on (`MacroSurfaceRayPlanar*.h`, `MacroSurfaceRayTriangle*.h`), the
  budgets (`MacroSurfaceRayRasterBudget.h`), then the scene of moving things (`GeometryScene.cpp`) and `Lights.cpp`.

Compared with the C++ before on 6000 graphs, some of them spoiled: 4953 became steps, each with 12 heights, 12 rays and 12 pairs of rays, and
20000 weights: equal bit for bit with Clang. Digests: tests/fledge/relief_graphs.cpp. Speeds: docs/fledge/render.md.

Checks on Linux with GCC (Release): the 85 other tests of the changed parts (graphs, relief, PRISMA, models, materials, software OpenGL and Vulkan)
passed in one run; `fledge_relief_graphs` failed there because its generator asked for two random numbers in one expression, whose order GCC and
Clang choose differently: the test is changed and passes. `nemi_tests` (280962 checks) and `nemi_gameplay_tests` pass, `nemi_editor_core` builds.
NOT RUN: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.

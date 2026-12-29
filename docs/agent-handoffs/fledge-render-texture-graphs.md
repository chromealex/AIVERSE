# fledge-render — graphs of textures

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-post-effects.md.

- `texture_ops.fdg`: the 53 operations, their inputs and what they give; `texture_fields.fdg`: how properties are read.
- `texture_graphs.fdg`: a document with parameters and functions becomes a list of places, checked; the catalogue for the editor.
- `texture_formulas.fdg`: the short and the long formulas. `texture_images.fdg`: pictures in a graph, their levels and how they are read.
- `texture_draw.fdg`: every operation for all points at once. `texture_shaders.fdg`: the Metal and GLSL of the same, for a whole graph, for single
  places and for places made together, with the shaders that pack the result.
- `graph_plan.fdg`: how long values are needed, which places one shader makes, stores, the order of passes, what has to run again, names of results.
- `macro_fields.fdg`: the settings of fine structure; it works with `engine/render/shaders/macro_morph.fdg` itself (four `float` types were written
  out there, the shaders made of it are the same).
- C++ that is left: `engine/render/graph/TextureGraph.cpp` and `engine/render/fledge/{GraphPlan,TextureGraphKernels}.cpp` hand the numbers over.
  `TextureGraphCustomCompute.h` is gone; its cases are in the tests of `texture_formulas.fdg` and in tests/fledge/texture_graphs.cpp.
- Next: the rays of MACRO to the ground (`MacroSurfaceRay*.h`), which still write shader text in C++, then the passes of the renderer.

Compared with the C++ before: 3000 plans, 3000 settings of fine structure, 1200 graphs with all their pictures and shaders, about 4000 spoiled graphs.
With Clang everything is equal. With GCC the old shader text of long colour formulas that read an input had the reads in another order (48 graphs);
the new text is the one of Clang with both. Digests: tests/fledge/texture_graphs.cpp. Speeds: docs/fledge/render.md.

Checks on Linux with GCC (Release): the 85 other tests of the changed parts (graphs, relief, PRISMA, models, materials, software OpenGL and Vulkan)
passed in one run; `fledge_relief_graphs` failed there because its generator asked for two random numbers in one expression, whose order GCC and
Clang choose differently: the test is changed and passes. `nemi_tests` (280962 checks) and `nemi_gameplay_tests` pass, `nemi_editor_core` builds.
NOT RUN: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly; the shaders on a graphics card only as far as the tests above say.

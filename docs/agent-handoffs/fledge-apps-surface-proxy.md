# fledge-apps, stage 10: flat pictures of distant models

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-relief.md, target `6.0.0`.

- `apps/editor/fledge/surface_proxy.fdg` behind `apps/editor/fledge/SurfaceSides.h`: draws the triangles from one side with their
  textures into colour, normals and occlusion with roughness and metal, and gives the colours to the pixels next to them.
- `tools/modeling/SurfaceProxy.cpp` keeps the options, the model, the choice of sides, the quads and the report. The textures of the
  source are copied into one array for the call.

Results (Linux container, GCC, -O2): 300 random models with random materials, textures and options through the C++ before and through
Fledge. 194 results (pictures, vertices, triangles, report) are equal byte for byte, 106 models are refused with the same text. The time is the
same. `fledge test` 1 of 1. `tests/geometry/surface_proxy.cpp`, compiled by hand, passes.

NOT RUN: the limit of the work (100000000 pixels), CTest `surface_proxy`, a build in float mode, WebAssembly, MSVC, macOS, iOS, Android.

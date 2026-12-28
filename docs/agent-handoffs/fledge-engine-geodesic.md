# fledge-engine — stage 18: sphere of cells, the first shader

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-rounding.md.

The owner decided on 28 December 2026 that all of the engine and its shaders move to Fledge before 6.0.0 comes out.
docs/fledge-in-engine.md has the order.

- `engine/fledge/geodesic.fdg` builds `GeodesicSphere` and gives the lengths of `bakeSphereSteps`. The search for the cell of a
  direction stays in `SphereTopology.h` for now, next to its GPU twin.
- `engine/render/shaders/sky_dome.fdg` is the first shader. `tools/fledge/shaders.py` makes its GLSL and MSL.
  `SkyDomeShaders.h` is gone.

Results (Linux container):

- Spheres of frequency 1 to 130 and 5 cube spheres: the same tables as the C++ to the bit, in 0.40 of the time.
- `tests/fledge/geodesic.cpp`: OK with GCC and Clang (also ASan and UBSan), under Wine and in WebAssembly.
- The sky on OpenGL ES (Mesa, software): 300 random views, LDR and HDR, 160 x 90: all 34560000 numbers the same to the bit
  as with the GLSL before.
- The GLSL also compiles to SPIR-V through the Vulkan backend's translator, LDR and HDR.
- CTest: 24 of 25 passed (`fledge_*`, `nav_sphere*`, `spatium_topology49`, `nav_gpu_gles`, `spatium_gpu_gles`, `physis_sky`). `nereid_sea_renderer`, which draws
  this sky in a whole frame, was skipped: it finds no GPU here. `nemi_headless` builds.

CI: no run since stage 7; the disk of the Mac runner is full.

NOT RUN: the MSL of the sky on a Mac, the sky in Vulkan, WebGPU and desktop OpenGL, the whole suite, Studio, and stages 8 to 18 with
MSVC, on macOS, iOS and Android.

Next: shaders with textures, compute shaders in tools/fledge/shaders.py, then the rest of docs/fledge-in-engine.md, Order.

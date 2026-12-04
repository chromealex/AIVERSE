# Stage 3B.2 — Hybrid Volumes

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: cef625f3d68325ee7ff47c3b0c939cd22416dd83.
Paths: engine/fx/SpectraFunctionalGpuData.h, SpectraFunctionalRenderShaders.h,
SpectraVolumeRenderShaders.h, SpectraGpuVolumeRenderer.h;
tests/spectrafx_functional_volume_test.cpp; feature manifest and roadmap.

Shared drawHybrid combines existing gas density/emission with analytic
fields before ray integration. Independent gains, optional thermal gate,
bounded velocity backtrace, anchored masks, conservative union bounds.
No new physical solver, no writeback into the gas grid, no extra HDR renderer.
Pure and gas variants preserved. Three slots, maximum 27216 logical bytes
for functional storage; grid/target overhead separate. No GLES path yet.

Verification: eight source-level consistency checks passed, checking
Metal/Vulkan slots, header base, mask coordinates, bounds and parameter
validation source. Independent local preview: Python 48^3 gas grid,
semi-Lagrangian advection, 12 pressure iterations, 93 ticks at .045s;
C++ standalone ray marcher compiled with g++ -std=c++17 -O3 -fopenmp,
13 frames at 260x340 and two views; repeated 13 frames with bounded velocity
influence. This approximate prototype is not the full engine source,
uses separate preview gas solver and density/lighting tuning; no real GPU
render or performance claim. Full native compile, CTest, MSL/GLSL compilation,
Metal/Vulkan device execution, Studio/scene/graph, GLES/A05s NOT RUN.
Visual quality still soft and unaccepted. No merge or publication.

Next: validate exact source and native shader variants, integrate into
existing graph/scene system, improve flame contrast and sampling quality,
then measured mobile policy. Do not claim cinematic acceptance.

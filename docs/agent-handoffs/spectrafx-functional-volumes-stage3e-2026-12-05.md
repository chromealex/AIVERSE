# Stage 3E — localized vortices and variable front thickness

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: 9c6c5c2642408f6f2d4fb35bf397aa7a9a1075cd.
Paths: engine/fx/SpectraFunctionalSheet.h, SpectraFunctionalVolume.h,
SpectraFunctionalGpuData.h, SpectraFunctionalRenderShaders.h;
examples/spectrafx/functional_fire.h; tests/spectrafx_functional_volume_test.cpp;
feature manifest and roadmap.

Existing sheet warp control enables local angular deformation and thickness
modulation; zero warp and detail zero preserve old sheet support. All
rotations are covered by the conservative disk and thickness does not grow.
Existing 128-byte part packing remains; motion.z is shape-specific warp.
No new physical solver, texture, asset frame history or renderer.

Verification: standalone preview compiled exact branch Field, sheet, preset
and preview blobs against minimal math/volume-helper subset, not full checkout.
g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror; separate probe built -O2.
1179780 support samples, 57561 occupied, five twist values x three warp
strengths x four tiers; finite bounded support, preset, invalid twist and
ground mask PASS. Native C++ fixture source updated, not run. Two 160x200
stills at t=2.1 and six 96x120 frames from actual Field::march, same camera
and exposure as earlier stages, delivered in chat. Not native GPU or hybrid
simulation output; bright base and smooth smoke persist. Full build/CTest,
Metal/Vulkan shader compile/execution, Studio, GLES and A05s NOT RUN.
No merge/publish.

Next: improve connected plume and thermal contrast, evaluate thin-sheet
sampling convergence, native shared GPU validation, graph/scene/editor
integration and mobile performance. No cinematic acceptance claimed.

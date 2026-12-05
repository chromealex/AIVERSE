# Stage 3H — animated plume silhouette

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: b456822adf8b5014128c1ee67d0bd62f5d797a96.
Changed: engine/fx/SpectraFunctionalOptics.h, SpectraFunctionalVolume.h,
SpectraFunctionalGpuData.h, SpectraFunctionalRenderShaders.h;
examples/spectrafx/functional_fire.h; tests/spectrafx_functional_volume_test.cpp;
feature manifest and roadmap.

Optional plumeEdge moves the outer support radius, not just its density.
Seam-free angular noise, advected lobes, smooth root/centerline fades.
Maximum radius scale 1.65; normalized horizontal bound 1+bend+.65*edge
for detail > 0. GPU sheet0.z is shape-specific; 128-byte stride unchanged.
Zero edge or tier zero retains previous support. Existing masks and shared
renderer/gas solver retained. Visual approximation, not physical vorticity.

Verified exact changed CPU Git blobs. Standalone preview with minimal
dependency subset, g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror.
Independent -O2 probe: 4252500 samples, 78194 changed, 7861 newly occupied;
finite/conservative support, legacy zero controls, invalid edit, preset and
ground mask PASS. Native fixture source updated but NOT RUN.
Two 128x160 stills and six 96x120 animation frames produced from Field::march
with previous side-lit camera/exposure. Smoke still soft, flame stylized.
No native GPU capture. Full build/CTest, MSL/GLSL compile, GPU, GLES/A05s
and Studio NOT RUN. No merge or publication.

Next: evaluate native shader compilation and GPU parity, improve coherent
flame/smoke optical structure and sampling convergence, graph/scene/editor
integration and mobile performance. No cinematic acceptance claimed.

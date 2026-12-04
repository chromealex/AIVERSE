# Stage 3D — clustered fire and twisting reaction fronts

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: 81f9246674778df768a86d0bf134c145fcc480f2.
Paths: engine/fx/SpectraFunctionalSheet.h, SpectraFunctionalGpuData.h,
SpectraFunctionalRenderShaders.h; examples/spectrafx/functional_fire.h;
tests/spectrafx_functional_volume_test.cpp; feature manifest and roadmap.

Signed local twist, continuous in time and height, defaults to zero.
GPU motion.y is shape-specific, unchanged part stride. Conservative
circumscribed horizontal bound for twisting sheets; old oriented bounds
for zero twist. No duplicated renderer, gas solver or gameplay authority.
Example: four asynchronous roots, twelve sheets, twelve overlapping
billow functions, one ground mask. No textures or baked animation.

Verification: standalone CPU exact-source sheet/preset/Field/preview
headers against minimal math/volume-helper subset, not full checkout;
Git blobs checked. g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror
preview, -O2 assertion probe. 393260 support samples over 5 signed twist
values and 4 tiers, 21495 occupied; conservative bounds, finite support,
invalid edit, preset and ground mask passed. Two 256x320 stills at
t=2.1, yaw .3 and 1.65; 8 128x160 frames t=1.8+i*.105, yaw .3.
Actual CPU Field::march; unchanged preview optics. Full native fixture,
CMake/CTest, MSL/GLSL, GPU, Studio, GLES/A05s NOT RUN. Visual limitations:
bright base and smooth smoke remain. No merge or publication.

Next: improve front contrast and plume structure, native GPU validation
and existing graph/scene integration, mobile budget measurement.

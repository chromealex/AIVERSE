# Stage 3C — functional optics and direct CPU Field preview

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: 78525a5a563381b8914ad836645d951ba13b5329.
Changes: SpectraFunctionalOptics.h, SpectraFunctionalVolume.h,
SpectraFunctionalGpuData.h, SpectraFunctionalRenderShaders.h (engine/fx);
examples/spectrafx/functional_fire.h and functional_fire_preview.cpp;
tests/spectrafx_functional_volume_test.cpp; feature manifest and roadmap.

Optional support-dependent thermal contrast (default zero) and ellipsoid
billow erosion (warp, tier-gated). No expansion outside analytic support.
GPU stride remains 128 bytes, flags.w stores contrast. Existing gas solver
and shared HDR renderer ownership unchanged. No external dependencies,
no flipbooks, no new texture or simulation history requirements.

Verification: exact branch Git blob hashes compared for six preview source
files. Local standalone build of exact Field/preset/optics/sheet/lighting
and preview headers with minimal math/volume-helper subset, not full repo:
g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror.
Separate assertions built -O2: 62500 billow positions across four tiers,
contrast, preset compile, invalid edit atomicity and ground mask PASS.
Two 256x320 stills, 12 144x180 frames at t=1.7 + i*0.085 seconds.
Actual Field::march output, not native GPU or hybrid grid. Preview uses
192 steps, simple display mapping, fixed camera and single light.
Full CMake, CTest, MSL/GLSL compile, GPU lifecycle/readback, native studio,
GLES/A05s and performance NOT RUN. Realism not accepted; bright flat root
remains. No main merge or publication.

Next: improve local root variation, smoke plume and contrast, verify
native shared shader variants, integrate asset/graph/scene paths and
measure mobile budget. Keep preview reproducible.

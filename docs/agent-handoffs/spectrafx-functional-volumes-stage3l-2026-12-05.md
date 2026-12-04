# Stage 3L — turbulent scalar iso-fronts

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: 686bf41a05911f8ae6f97bdeddb203c3e8ac6866.
Paths: engine/fx/SpectraFunctionalOptics.h, SpectraFunctionalVolume.h,
SpectraFunctionalGpuData.h, SpectraFunctionalRenderShaders.h;
examples/spectrafx/functional_fire.h and functional_fire_preview.cpp;
tests/spectrafx_functional_volume_test.cpp; feature manifest and roadmap.

IsoFront samples a compact band around an advected scalar level surface,
with tapered radial envelope and bounded bend. Not a signed distance
field, mesh, physical chemistry or topology solver. Existing shared
renderer, masks and transport retained. 128-byte part stride unchanged;
feature scale is heuristic. New fireIso preset 13 parts, five IsoFront;
old 20-part fire() retained. Preview argument 7 selects old preset (0).
Alternative includes authored tuning, not shape-only A/B.

Verified four changed CPU blob hashes. Standalone C++ preview with minimal
dependency subset, g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror.
Independent -O2 probe: 9001692 support samples, 92891 occupied, 92769
changed from zero warp, 86700 full Field samples; finite bounds,
density/scatter bounds, ground mask, valid preset, atomic edit PASS.
Three 128x160 stills and six 96x120 frames actual Field::march.
Visual result remains overly smooth. Native fixture updated not run.
Full checkout/build/CTest, shader compilation, GPU, Studio, GLES/A05s
NOT RUN. Camera-adaptive detail not implemented. No merge/publish.

Next: validate native shared shader variants and GPU parity, assess
thin-front sampling convergence, improve reaction surface irregularity,
connect graph/scene/editor and measure mobile performance.

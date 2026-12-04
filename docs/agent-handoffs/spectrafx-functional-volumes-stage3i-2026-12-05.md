# Stage 3I — shared transport and thermal-to-smoke transition

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: 0ce953d0c408cc49943b5dad5a17aea28142f66e.
Paths: engine/fx/SpectraFunctionalTransport.h, SpectraFunctionalVolume.h,
SpectraFunctionalGpuData.h, SpectraFunctionalRenderShaders.h,
SpectraVolumeRenderShaders.h, SpectraGpuVolumeRenderer.h;
examples/spectrafx/functional_fire.h; tests/spectrafx_functional_volume_test.cpp;
feature manifest and roadmap.

Shared local bounded horizontal warp, anchored masks, height/noise-dependent
thermal-to-density transition and common hot-zone attenuation of dark parts.
Explicit RGB emission unchanged. Opt-in controls; no conserved chemical or
soot absorption model, no actual time-integrated transport. Gas solver and
common renderer retained. Adds 48 bytes to the GPU header, unchanged 128-byte
part stride. Pure/hybrid headers 5/10 float4s; three 9120-byte storage slots.
Conservative bounds include world-scale displacement.

Local exact hashes checked for three changed CPU blobs. Standalone preview
built with g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror, previous minimal
math/volume helper subset, not full checkout. Separate -O2 probe:
1968624 transport samples, burn/displacement bounds and zero-control parity;
thermal emission attenuation and density increase, 100 anchored mask
checks, atomic invalid edit and preset passed. Two 128x160 stills and six
96x120 frames rendered by Field::march with previous camera/exposure/lighting.
Native C++ fixture updated, not executed. Full engine build/CTest, MSL/GLSL,
GPU, Studio, GLES and A05s measurement NOT RUN. No visual acceptance.
No merge/publish.

Next: validate native shader variants and GPU parity, separate soot absorption
from scattering, improve flame coherence, graph/scene/editor and measured
mobile performance.

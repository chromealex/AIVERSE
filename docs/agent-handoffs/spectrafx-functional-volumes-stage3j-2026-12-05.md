# Stage 3J — independent scattering and soot absorption

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: 6fd89c45218b826da07108712ff7377131522ba7.
Paths: SpectraFunctionalTransport.h, SpectraFunctionalVolume.h,
SpectraFunctionalGpuData.h, SpectraFunctionalRenderShaders.h,
SpectraVolumeRenderShaders.h (engine/fx); functional_fire.h and
functional_fire_preview.cpp (examples/spectrafx); native fixture,
feature manifest and roadmap.

Optional sootAbsorption reallocates a fraction of nonemissive/generated
density from scattering to absorption at unchanged extinction. CPU
scatteringDensity and GPU MediumField::scatter. Hybrid combines both
fields before integration; gas legacy treatment remains. Shadow rays
use total density. Grey artistic model; not measured soot spectrum.
TransportReaction.w reserved lane, no GPU storage stride increase.
Default zero retains legacy treatment. Fire .72 and A/B override.

Exact four changed CPU blobs verified. Standalone C++ preview with minimal
dependency subset, g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror.
Separate -O2 assertion probe: 93636 samples, 13696 affected; invariant
density/temperature/emission, absorption-only zero scattering, unchanged
nonzero opacity, legacy zero and invalid settings PASS. A/B 96x120 stills,
second angle, six 80x100 frames using actual Field::march. Native fixture
updated but not run. No full checkout/build, CTest, GPU shader compilation,
GPU execution, Studio, GLES or A05s measurement. Visual result remains
stylized. No merge or publication.

Next: validate actual GPU pipeline and shared shader variants; improve
coherent flame structure and sampling convergence, connect asset/graph/
scene and measure mobile performance. Do not equate CPU checks with
native acceptance.

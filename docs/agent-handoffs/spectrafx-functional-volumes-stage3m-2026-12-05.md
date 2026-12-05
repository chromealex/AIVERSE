# Stage 3M — reaction network and CPU convergence diagnostic

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: ea7b8c00b71bee19e102004096d1b1bce9723c98.
Changed engine/fx/SpectraFunctionalOptics.h, SpectraFunctionalVolume.h,
SpectraFunctionalGpuData.h, SpectraFunctionalRenderShaders.h;
examples/spectrafx/functional_fire.h, functional_fire_preview.cpp,
functional_fire_convergence.cpp; tests/spectrafx_functional_volume_test.cpp;
feature manifest and roadmap.

Optional isoNetwork blends scalar ridge and cavity erosion inside compact
IsoFront support. Zero control/tier zero preserve prior formula. No new
GPU record bytes, existing shape-specific sheet0.x. 13-part network
preset changes only network strength versus previous IsoFront preset.
Preview mode and step count are configurable.

Four modified CPU blob hashes verified. Standalone preview compiled with
minimal dependency subset (-O3 -fopenmp -Wall -Wextra -Werror).
Independent -O2 probe: 2322432 samples, 28625 occupied, 30672 changed,
finite/bounds, tier-zero parity, preset, mask, invalid edit PASS.
Two 96x120 A/B stills and six 80x100 frames actual Field::march.
Convergence diagnostic compiled and run: 3840 rays, three times,
256-step comparison, emission/absorption only. At 32/64/128/192:
relative RGB-sum L1 .436337/.260661/.132354/.072920,
alpha L1 .021932/.008746/.003294/.001603,
missed bright rays 20/5/1/0. 256 steps is not ground truth.
Native fixture updated not run. Shader compilation, full CMake/CTest,
GPU, Studio, GLES/A05s NOT RUN. Camera-adaptive detail not implemented.
No main merge or visual acceptance. Next: higher-step reference and
per-ray occupied intervals or improved quadrature, GPU verification,
graph/scene integration and mobile measurement.

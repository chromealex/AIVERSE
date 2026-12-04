# Stage 3K — bounded bifurcating reaction sheets

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: 4a3885dc6631892b79fe430eeb4ef72bcb38ee44.
Paths: engine/fx/SpectraFunctionalSheet.h, SpectraFunctionalVolume.h,
SpectraFunctionalGpuData.h, SpectraFunctionalRenderShaders.h;
examples/spectrafx/functional_fire.h; tests/spectrafx_functional_volume_test.cpp;
feature manifest and roadmap.

BranchSheet adds common-stem max-union of two diverging sheet supports,
bounded temporal stretch and secondary neck visibility attenuation.
Tier zero uses primary only. No physical topology or persistent detached
fragment solver. Existing masks/transport/optical separation and shared
gas/functional/hybrid renderer retained. Existing 128-byte part stride,
shape-specific packing and conservative disk + .48 bound. Fire preset 20
parts including eight forks, also taller with adjusted root fade/gain.

Verified exact changed CPU Git hashes for Sheet, Field and fire preset.
Standalone CPU preview built g++ -std=c++17 -O3 -fopenmp -Wall -Wextra
-Werror against existing minimal math/volume-helper subset, not full repo.
Independent -O2 probe: 6787368 samples, 59114 occupied, 36529 tier-dependent
above fork; finite bounded support, stem equivalence, preset, ground mask
and invalid edit atomicity PASS. Native fixture updated not run.
Old/new 128x160 stills same camera/light/exposure, additional side view,
eight 96x120 animation frames via Field::march. Visual result remains
ribbon-like; comparison includes preset tuning, not isolated branch A/B.
Full build/CTest, shader compilation, GPU, Studio, GLES/A05s NOT RUN.
Camera-driven adaptive microdetail still pending. No main merge/publish.

Next: native shader and GPU verification, thin-front sampling convergence,
more coherent reaction geometry, camera-adaptive detail, graph/scene
integration and mobile performance. No cinematic acceptance claimed.

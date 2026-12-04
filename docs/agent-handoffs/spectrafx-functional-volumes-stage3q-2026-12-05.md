# Stage 3Q — continuous optical LOD

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: 1c576ad03761216190aed85ffc0ca6aceb06f048.
Updated engine/fx/SpectraFunctionalVolume.h, SpectraFunctionalGpuData.h,
SpectraFunctionalRenderShaders.h, SpectraFunctionalScreenQuality.h,
SpectraFunctionalRayPlan.h, SpectraGpuVolumeRenderer.h;
examples/spectrafx/functional_fire_preview.cpp; new
tests/spectrafx_functional_continuous_quality_test.h, registered in
existing functional fixture; feature manifest and roadmap.

Optional stateless smooth screen ramps; default discrete behavior remains.
CPU and shared GPU sampler blend adjacent optical fields before integration;
integer levels evaluate once. Higher-tier parts fade in. Packed upper-tier
bounds; minDetail bits 16..17 of flags.x, masks remain low 16 bits.
Fractional detail in existing header x; unchanged GPU record and uniform
sizes. Hybrid gas remains separate unchanged contribution. CPU shadow
detail capped at 1, GPU shadow path uses blended analytic coefficients.
Fractional detail can double evaluation cost; no cheap per-octave filter
or actual timing controller. Continuous mobile remains opt-in.
Sample budget and bin changes can still introduce visual differences.

Verified exact six changed local CPU/test Git blobs. Standalone C++17
minimal math/volume-helper subset compiled -O2/-O3 -Wall -Wextra -Werror.
154226 continuous assertions PASS over 36504 sampled position/time/tier
combinations plus policy/mask/packing/budget checks. Previous screen
8212 and ray planners 11443 PASS. Native fixture not run. Three 96x120
CPU stills forced 0/.5/1, 57 primary/2 shadow; 7 80x100 frames ramp
0..1 and reverse, 64 primary/5 shadow, fixed t=2.1 and yaw .3.
Final log-only change reproduced mid-frame bytes. Source HEAD showed
no push/PR workflow runs. No native build/CTest, shader compile, GPU
execution, GLES/A05s measurement or Studio validation. No merge/publish.

Next: validate shared shaders on actual GPU, implement measured GPU timing
quality control, optimize continuous detail cost, graph/scene integration.

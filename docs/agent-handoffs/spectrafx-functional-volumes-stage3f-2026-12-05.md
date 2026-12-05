# Stage 3F — connected plumes and localized thermal emission

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: 4307ff5e83a7892ba47b309c8362cf2c596e8e64.
Paths: engine/fx/SpectraFunctionalOptics.h, SpectraFunctionalVolume.h,
SpectraFunctionalGpuData.h, SpectraFunctionalRenderShaders.h;
examples/spectrafx/functional_fire.h; tests/spectrafx_functional_volume_test.cpp;
feature manifest and roadmap.

Generic continuous Plume support reuses taper, bend, warp and rise; compact
bounds, advected lobes and connected backbone. Root fade modifies thermal
emission only; old default zero unchanged. GPU optical.y repurposed from
unused render temperature lane; CPU temperature unchanged. 128-byte part
stride, 20-function fire preset instead of 28. No new renderer, texture or
gameplay authority. Existing gas and hybrid routes unchanged.

Verified exact branch blob hashes of functional optics, Field, sheet,
lighting, preset and preview source. Standalone C++ preview with minimal
math/volume-helper subset, g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror.
Probe built -O2 -Wall -Wextra -Werror: 3000564 samples, 130140 occupied,
3 bends x 3 warp strengths x 4 tiers; finite/bounded support, density and
temperature unchanged by root fade, invalid edit atomicity, 20-part preset
and ground mask PASS. Native fixture source updated, not executed.
Two 160x200 stills, eight 112x140 animation frames from actual Field::march,
same camera/exposure as previous stage. Visual quality remains stylized;
smoke and flame need further work. Full native build/CTest, shader compile,
Metal/Vulkan execution, GLES/A05s and Studio NOT RUN. No main merge/publish.

Next: improve coherent turbulent density and scattering contrast, evaluate
thin-front sampling convergence, validate native shaders and connect
graph/scene/editor and measured mobile path.

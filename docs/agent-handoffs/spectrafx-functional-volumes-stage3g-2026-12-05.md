# Stage 3G — rolling density and optical fill

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: 7b0ed746f7501525ad4f8a501a81ecd08ddcbd1e.
Paths: SpectraFunctionalOptics.h, SpectraFunctionalVolume.h,
SpectraFunctionalGpuData.h, SpectraFunctionalRenderShaders.h,
SpectraFunctionalLighting.h, SpectraGpuVolumeRenderer.h,
SpectraVolumeRenderShaders.h (engine/fx); examples/spectrafx/functional_fire.h
and functional_fire_preview.cpp; tests/spectrafx_functional_volume_test.cpp;
feature manifest and roadmap.

Signed plume roll modulates internal advected density without expanding
support. GPU sheet0.x shape-specific roll, stride unchanged. Optional CPU
directional lighting and scatterFill remap T to mix(T,T^0.25,fill);
existing GPU camera.w used only for volume lighting, receiver shadows
unchanged. Defaults preserve old formulas. Artistic approximation, not
physical multiple scattering or solved vortices. Same renderer/solver.

Verified local exact changed C++ blob hashes against branch; standalone
preview built g++ -std=c++17 -O3 -fopenmp -Wall -Wextra -Werror with minimal
math/volume-helper subset, not full checkout. -O2 probe: 15002820 samples,
649320 occupied, 259368 affected by roll, finite support/bounds and
zero-roll/warp/tier parity, light visibility bounds, directional light,
preset and ground mask passed. Three 160x200 stills with old/new lighting
and two views, six 96x120 frames actual Field::march. Images in chat.
Visual result remains stylized/soft. Native fixture updated not run.
No MSL/GLSL compiler installed; full build/CTest/GPU/Studio/GLES/A05s
NOT RUN. No merge or publication.

Next: improve smoke silhouette and reaction-front coherence, native
shader validation, shared graph/scene integration and mobile performance.

# Functional Volumes stage 2C — partial

Branch: feature/spectrafx-functional-volumes-20261204.
Source and CTest registration head: 9502c7de036ce983216c78dd462aeae1d2b3783f.
Changes: SpectraFunctionalSheet.h torn fronts, SpectraFunctionalLighting.h
bounded CPU single scattering, SpectraFunctionalVolume.h optional lighting,
functional_fire.h exposure and density, fixture and CMake registration.
Manifest and roadmap updated. Existing GPU volume renderer, gas solver
and scene integration unchanged. Next: reuse GpuVolumeRenderer and shared
volume shaders with alternative functional sampler; no duplicate GPU renderer.
Exact-source build, CTest and native/device visual acceptance not verified.
No merge or release. No claim of realistic final image or measured FPS.

# Functional Volumes stage 2B — corrugated flame sheets

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: 09b2f2bfb73bb5de06a78796b460fb4cfb5df835.
Paths: engine/fx/SpectraFunctionalSheet.h, engine/fx/SpectraFunctionalVolume.h,
examples/spectrafx/functional_fire.h, tests/spectrafx_functional_volume_test.cpp,
docs/spectrafx-functional-volumes.md and feature manifest.

Generic thin finite-thickness Sheet supports orientation, taper, advected
coherent noise at multiple scales and breakup. Field integrates this with
existing timeline, masks and thermal emission. Fire example uses nine
oriented sheets and a reduced root gain. No atlas, volume frame sequence or
genre-specific path. No new dependency. CPU-only reference; no fluid-solver claim.

Actual local checks: standalone copy of the sheet helper compiled with
g++ -std=c++17 -O2 and passed seven assertions for finite support, orientation,
and invalid thickness. A separate C++ preview using the same helper compiled
with g++ -std=c++17 -O3 and rendered two 256x304 frames at different angles;
the preview uses approximate preset composition and omits the full Field
noise/mask processing and smoke. Images delivered in chat, not repository
evidence. Full native target build, CTest, GPU, Studio, Android device and
performance acceptance NOT RUN. The preview is still too bright at the root
and lacks realistic smoke lighting and torn flame tongues. Do not mark ready.

Next: coherent reaction-front breakup, sampling/aliasing control, scattering
and self-shadowing, actual full Field renderer, versioned asset/graph, GPU
budget policy and real A05s measurement. No merge or publication.

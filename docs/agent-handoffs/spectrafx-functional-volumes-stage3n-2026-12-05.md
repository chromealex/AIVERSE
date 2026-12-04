# Stage 3N — occupied-interval CPU reference

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: 754250f9f608249c2be72b796451b01748a6ca99.
New engine/fx/SpectraFunctionalRayPlan.h,
examples/spectrafx/functional_fire_adaptive.cpp,
tests/spectrafx_functional_ray_plan_test.h; updated preview, existing
functional fixture, feature manifest and roadmap.

CPU planner uses existing compiled conservative packed part bounds,
sorts ray endpoints, merges overlaps, skips gaps, allocates a fixed primary
sample budget weighted toward hot parts. Falls back to covering interval
if budget below segment count. Reuses Field::march; caller must use matching
definition/time/tier/ray. No GPU pipeline changes, camera-adaptive detail
or actual error guarantee. No new GPU storage.

Local exact planner, GPU data, Field, benchmark and preview blob hashes
matched GitHub. Standalone build using minimal math/volume-helper subset
with g++ -std=c++17 -O3 -Wall -Wextra -Werror (preview -fopenmp).
18 contract checks passed locally using helper with isolated main.
3840 rays vs 1024-step reference, no scattering, 245 empty, occupied
fraction .909412. Relative RGB-sum L1 fixed vs weighted 4:
32 .427144/.364481; 64 .255168/.186548; 128 .112515/.076503;
256 .039246/.020296. Missed bright rays 21/15, 6/3, 2/0, 0/0.
No FPS measurement; target 64 vs 256 parity not achieved. Four 128x160
stills and six 96x120 frames via actual CPU Field::march, same optics.
Native full fixture, CMake/CTest, shaders, GPU, Studio, GLES/A05s NOT RUN.
No merge/publish. Next: tighter support estimates, GPU-friendly bounded
sampling policy, native GPU parity and measured mobile performance.

# Stage 3O — fixed-bin GPU-oriented scheduling

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: 129e3014d3269d1ef20b82955efe5fa384126983.
New engine/fx/SpectraFunctionalRayBins.h,
examples/spectrafx/functional_fire_bins.cpp,
tests/spectrafx_functional_ray_bins_test.h; updated common volume shader,
GpuVolumeRenderer, preview, native fixture, feature manifest and roadmap.

Fixed 16-bin conservative occupied/hot masks and equal-weight runs;
integer allocation with bounded primary sample count, uniform fallback.
RenderSettings::adaptiveHotWeight=0 legacy, 1..8 opt-in. Existing
functional/hybrid shader source uses the same scheduling structure;
gas/backtrace and common transport bounds accounted for. No new GPU
storage or uniform bytes. Gas-only behavior stays nonadaptive. CPU
mirror is pure functional only. GPU shader compile/parity not verified.

Standalone exact planner/benchmark/preview blobs matched; minimal
dependency subset, g++ -std=c++17 -O3 -Wall -Wextra -Werror.
11425 local assertions over 2772 ray plans PASS. Native fixture registered
but not run. 3840 rays vs 1024-step reference, no scattering:
fixed/clipped vs bins4 RGB-sum L1 32 .427144/.294340,
64 .255168/.156661, 128 .112515/.066580, 256 .039246/.015653.
Missed rays 21/12, 6/2, 2/0, 0/0. Occupied fraction .689437;
245 empty rays. Same global clipped and full baseline in this sample.
Three 96x120 stills, six 80x100 animation frames actual Field::march.
No GPU FPS or 64/256 parity claim. Full engine, CTest, shader compilation,
native GPU, Studio, GLES/A05s NOT RUN. No merge or publication.
Next: compile and execute native GPU variants, validate hybrid bounds
and parity with jitter, measure cost, add screen-space detail selection.

# Stage 3R — completed GPU scope adaptive quality

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: 9a5481bcb4ca7b41050cfec2a7eaa55c406159f8.
New engine/fx/SpectraFunctionalTimingQuality.h,
SpectraFunctionalScopeQuality.h; updated SpectraGpuVolumeRenderer.h.
New tests/spectrafx_functional_timing_quality_test.h, registered in
existing functional fixture; examples/spectrafx/functional_timing_quality_trace.cpp,
updated functional_fire_preview.cpp; skill, manifest and roadmap updated.

Opt-in stable per-effect/view timingQualityKey; existing routed GPU scope
timing around volume compute only. Max 8 contexts, one outstanding
scope each; cancel failed/expired queries, no waits or fake timing.
Five rungs reduce steps, shadows and detail; EWMA and asymmetric
2-over/6-under evidence, completed fresh unique fence only. Respect
screen floor/selected ceiling and authored minimum active tier for pure
effects. Gas-only draw unchanged. No GPU bytes added. Release key
outside active draw, reset on shutdown. Default target 2 ms per pass;
no guarantee. Continuous LOD still uses potentially double evaluation.

Verification: exact local blobs for controller, scope client, existing
Device router and test header match GitHub (4bfb2929,36fca11a,5d94a79b,1a6e7895).
Standalone C++20 -O2 -Wall -Wextra -Werror with deterministic fake
backend, real router: 8126 assertions PASS. Native fixture source
registered not run. Exact trace (31a4f7ca) compiled and run, 48 synthetic
frames, 2-frame assumed latency, budgets 64->16 and back to 64.
Exact preview (1a5f1a57) C++20 -O3 -fopenmp -Wall -Wextra -Werror
against previous minimal math/volume-helper subset. Three 96x120
CPU stills fixed t=2.1, yaw=.3, manually chosen 3/64/2,2/32/2,0/16/0
(detail/primary/shadows); rung0 final log-only change matched bytes.
Neither trace nor images are GPU evidence. Source HEAD showed no
push/PR CI runs. Full CMake/CTest, shaders, actual GPU scope availability,
native Metal/Vulkan, Studio, GLES/A05s and skill catalog NOT RUN.
No main merge/publish. Next: native shader/timing validation and
cost reduction for continuous LOD; real mobile measurement and scene
integration. No visual acceptance.

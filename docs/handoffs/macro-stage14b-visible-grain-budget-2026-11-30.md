# MACRO Stage 14b — footprint-visible grain candidate budget

Branch: `feature/macro-microgeometry-20261130`.
Base: `d66fb851244d275b98231f27d4ff48b5213e7f39` (Stage 14 handoff).
Changes through `3af764ed943b14a91de23d911e19500d8d30afb0`.

## Delivered
The Stage 14 union is retained: one nearest positive hit between continuous
substrate and anchored grains, with grain tops clipped by the material's total
displacement. The old swept rectangle was conservatively sized from the full
authored displacement even when the height field faded out. A coarse footprint
could still resolve grains while losing them to an unnecessarily large window.
CPU and GLSL/MSL now compute the reachable positive height in cell units as
min(total, total * substrateFade + visibleGrainHeight). The swept ray remains
expanded by half a cell and limited to 64 candidates. No change to stable IDs,
resource ownership, U6 layout, or the complete-substrate fallback.
The internal intersectAnalyticGrainsAnchored API adds substrateFade; standalone
grain and composite call sites are updated.

## Commits
- `9ed96e758838bb19f2ac70cad01cb41bafddccda`: CPU bound, MacroAnalytic.h.
- `cb4e0358aa1d31a9b269b6ea6c32fff09c559b1a`: MacroComposite.h propagation.
- `5c92e1e16e7e208dee39f5984eac15c636915391`: MacroAnalyticShaders.h GLSL/MSL.
- `37505087f9a2b049ac3463fca98555b2cc9813ae`: macro_scene.cpp regression, fine
  height texels fully faded while an obliquely viewed grain remains resolved.
- `6dd0f75c30ef7784d0da452647549fc4273d005c`, `487f96f8852f72ddb32ac1b9ce5e815ed8cc93d4`:
  documentation and registered skill.
- `3af764ed943b14a91de23d911e19500d8d30afb0`: feature manifest.

## Actual checks
At `37505087f9a2b049ac3463fca98555b2cc9813ae`, checked the updated source
expressions and both shader implementations; 200000 deterministic synthetic
double-precision mathematical trials in JS yielded zero envelope/containment
failures. Across that distribution, 63338 windows fit the existing candidate
limit, versus 22619 with the previous full displacement bound. This is a
mathematical check, not a representative workload, measured performance,
native CPU test or hardware shader validation.
The prior Stage 14 isolated C++ window harness was also rerun locally:
200000 windows (109493 accepted, 90507 rejected), 3503776 swept containment
samples PASS. Full checkout is unavailable (git ls-remote DNS failure).
Full CMake/CTest, integrated shaders, actual Metal/Vulkan, catalog check,
feature gate, visual captures, timing and merged-tree Mac quick gate NOT RUN.
No merge to main.

## Next
Stage 15: integrate actual screen-sample coverage and depth resolve into the
existing visibility pipeline. Keep composite hit identity and existing resource
ownership; no new meshes or persistent point buffers. Real device parity,
silhouette, STRATA/auxiliary passes, dynamic rebake and material presets remain
open. Do not mark the feature ready based on isolated tests.

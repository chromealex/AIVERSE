# Stage 3U — bounded multi-effect functional batch

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture/preview head: 4a1f7463f78badb265890bf49a2b6d1eca5bc4dc.
New engine/fx/SpectraFunctionalBatch.h; updated
SpectraFunctionalRenderShaders.h, SpectraVolumeRenderShaders.h,
SpectraGpuVolumeRenderer.h; tests/spectrafx_functional_batch_test.h,
registered existing fixture; examples/spectrafx/functional_batch_preview.cpp;
skill, manifest and roadmap updated.

BatchSource specifies independent definition/time/LOD/filter. Compile
packs at most 8 sources, 128 active parts and 64 masks, three directory
rows per source, embedded pure headers with part/mask offsets. Reject
invalid or overflow atomically. Padded world effect bounds, shared
sampler and single HDR integral, optional effect-box adaptive ray bins.
Same material/lights, shared primary budget; optional scope feedback
caps sample counts only. No new resource binding. Separate lazily
allocated fence-gated slots, 20512 logical bytes each, max 61536.
Existing single slots unchanged. Screen quality/spatial index/global
filter requests rejected; explicit source LOD required. Scene/tile
admission, automatic per-effect quality, multi-gas/hybrid batch and
Studio pending. No new solver.

Exact local Batch/test/preview/Field/GpuData/preset hashes verified.
C++17 -O3 -Wall -Wextra -Werror with previous minimal Math3D/VolumeGrid
subset, 44608 standalone assertions PASS. Includes offset/mask and
time/LOD independence, optical sum, conservative effect bounds,
coincident integral equivalence and atomic invalid/overflow rejection.
Native fixture registered but not run. C++17 OpenMP CPU preview three
overlapping sources, 39 parts, 3 masks, 5792 packed used bytes,
144x108, 128 midpoint steps, ambient only. Common 1990656 primary
steps vs 5971968 independent. Opposite composite orders differ on
1139 pixels (max channel 85/255); no GPU speed inference. Common
samples may evaluate multiple effects. CPU batch shadow detail differs
from single-field CPU cap. Visual result remains stylized.

Full engine CMake/CTest, MSL/GLSL compile, native GPU, timing, Studio,
GLES/A05s and catalog NOT RUN. No merge/publish. Next: native shader
validation, screen-space tile culling and camera batch scheduling.

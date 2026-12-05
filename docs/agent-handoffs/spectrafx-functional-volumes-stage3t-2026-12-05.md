# Stage 3T — spatial function culling

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture/diagnostic head: 8bd1fdb5fddfe7e183317a9c62f842ef824966d6.
New engine/fx/SpectraFunctionalSpatialIndex.h; updated
SpectraFunctionalRenderShaders.h and SpectraGpuVolumeRenderer.h.
New tests/spectrafx_functional_spatial_index_test.h registered in
existing fixture; examples/spectrafx/functional_spatial_index_benchmark.cpp
and functional_spatial_index_preview.cpp; skill, manifest and roadmap.

Optional 4x4x4 packed-part bitmask broad phase, post-transport lookup
and ascending index iteration. Original normalized bounds, masks and
optical accumulation remain authoritative. Out-of-domain uncertainty
falls back to full list. Numeric 16-bit lanes avoid uint64 GPU requirement.
Flag bit17, existing low16 masks and bit16 filtered LOD preserved.
1056 extra bytes reserved per persistent slot, 3168 across three;
table uploaded only when indexed. No additional resource binding.
Default disabled; opt-in normal gate >=24 active and <=50% mean
occupancy. Force option for diagnostic A/B, not production advice.

Exact index, GPU packing, test, benchmark, preview and existing CPU
Field/preset blob hashes checked. Local C++17 -O3 -Wall -Wextra -Werror
against minimal math/volume-helper subset. Final 2023611 assertions PASS.
Benchmark 262144 points per configuration, exact hit masks equal,
five alternating runs median. First fire13 full/index 6.274/9.938 ms
(13->3 mean candidates); sparse64 21.224/6.133 ms (64->1); dense64
57.318/87.709 ms (64->64). Repeat 5.785/9.464,20.490/6.060,
55.590/86.473 ms. CPU prefilter only, not GPU speed.
Diagnostic CPU per-cell Field subsets: 1043786 optical sample
comparisons exact, 96x120 display bytes identical, 737280 primary
samples avg 4.034835 candidates, includes fallback. Fixed t2.1 yaw .3
filtered LOD2.5, 64 primary/2 shadow. Workload map output diagnostic.
Native GPU parity not established. Source head had no CI runs.
Full checkout/engine CMake/CTest, native fixture, shader compile,
GPU timing, hybrid device parity, Studio, GLES/A05s and catalog NOT RUN.
No merge/publish. Next: native shader acceptance, GPU performance
calibration, hybrid/LOD validation and graph/scene/editor integration.

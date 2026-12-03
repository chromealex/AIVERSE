# TerraWeave Geometry Clipmap — stage 6c7k3

Branch: `integration/terraweave-macro-20261130`. Parent: `b230bdf8d93e18b114456e46663228caff582f72`. Keep isolated from main.

## Implementation
- Shared complete/error status contract. The last root-refit encoder sets the complete bit. The Metal PBR variant checks the exact status before any traversal; invalid or incomplete packets write zero RGBA, including depth, so denoise/composite cannot invent direct light.
- Existing two paged geometry slots own GPU candidate triangle/node/status buffers; allocate before replacing inactive storage, quarantine failed/partial writes with the real submission fence, preserve active packet, invalidate CPU sparse mirror and force full CPU repair on later reuse.
- Existing Luma producer owns optional expansion/refit/status-gated PBR pipelines. Only explicit same-frame, same-fence, same-scene, fresh-revision publication through the checked post is supported; exact range receipts are verified. No diffuse fallback, prior output or temporal confirmation for a GPU-produced caster packet.
- Optional four-byte asynchronous status readback reports success only for the exact complete bit. A completion fence without accepted/readable status reports unknown/failure, never successful geometry. Same-frame HDR draw is recorded separately as GPU-gated encoding, not confirmed composition.
- Mask publication reserves GPU ranges from the same complete 65536-triangle limit, includes the actual Clipmap/other CPU casters as prefix, and requires explicit disjoint complete host certification. No simultaneous CPU paged-cache publication or second selection.

## Limitations
Non-skinned dedicated override streams only; host must freeze actual selected buffers/transforms/materials and provide a complete off-camera caster roster. No automatic producer enumeration, hardware RT, Vulkan, GPU-only skin/baked geometry, GPU-selected STRATA conservative frontier, analytic MACRO depth, indirect GI or production switch. No proof of native Metal execution or image parity. No main merge.

## Tests
Added status/scene stamp and shader ordering checks, two-slot GPU candidate refusal, partial-write quarantine, same-slot CPU mirror repair and cleanup cases to existing gi_gpu_bvh_sparse_upload. Repository CTest, catalog, native Metal/Vulkan, image/performance tests NOT RUN.

Executed isolated clang++ C++20 -Wall -Wextra -Werror -O2 with exact repository GiGpuCasterStatus.h (811 bytes, FNV-1a 925938065) and LumaWeavePagedGeometryUpload.h (10016 bytes, FNV-1a 231778297), narrow BVH/RHI/sparse-planner stand-ins: 131072 status words, 390625 exact frame/fence/scene/revision combinations, 63 owner transaction groups spanning 1..65536 triangles, allocation refusal, partial-write refusal/exception, in-flight quarantine, backend/frame rejection, CPU mirror recovery and cleanup PASS. 38/38 source-level integration checks PASS. Neither isolated tests nor source checks prove full repository or native GPU correctness. Build-container git ls-remote failed DNS: Could not resolve host github.com.

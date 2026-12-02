# TerraWeave Geometry Clipmap — stage 6c7k6c

Branch: `integration/terraweave-macro-20261130`. Parent: `95cb45f2dab8108a92ca0701f04d362b22dcfb12`. Keep isolated from main.

## Implementation
- Shared dedicated override gate for actual Renderer3D, raw and posed GPU casters, and VIVID. Vulkan validates typed immutable storage vertex output and original index source, real byte extents, current submission, original ModelVertex/index space. No new mesh or writable binding of dedicated index data. Existing draw exclusions prohibit static, baked+override, pooled and independent GPU indexed packets.
- VIVID existing CSR gather and 48B-to-60B packing shader bodies use Vulkan BufferPushConstants specialization. Checked immutable weight transfers and dispatch acceptance gate current-frame output, with shared immutable assets and per-actor output ownership retained.
- Opt-in ComputeDesc.writesVertexInput adds a Vulkan vertex-input read-to-compute-write execution dependency for a reused stream; existing compute-to-vertex barriers retained. Other compute pipelines do not get this additional barrier.
- Same actual raster source used by Vulkan mixed raw/skin-after-override caster expansion, existing checked RtDeform, common refit and status tail. CPU/native compatibility APIs retained.
- No automatic LOD or whole-scene admission implied. Host freezes disjoint model, stream and deformer owners through the actual submission.

## Tests
Extended existing recording RHI fixtures for typed buffers, Vulkan override and skinned override mixed publications; added real Vulkan shader compile and VIVID actor -> Renderer3D main provenance -> mixed BVH diagnostic (actual triangle coordinates/status). These fixtures are authored, not executed. No native pixel, shadow or performance evidence.

## Remaining
Whole-scene roster, pooled/streamed posed geometry, automatic LOD and complete raster pass parity, indirect GI, analytical MACRO, final acceptance. Main untouched. No production switch.

Executed isolated clang++ C++20 -O2 -Wall -Wextra -Werror -pedantic with exact candidate ModelVertexStreamOverride.h (3971 bytes, FNV-1a 2656013765) and VividComputePipeline.h (2719 bytes, FNV-1a 800737197), narrow RHI/Model declarations stubbed: 341474 contract cases PASS (typed vertex/index extents, capabilities, frame/fence, geometry exclusion, specialization and checked weight/alloc refusal). 46/46 structural integration checks PASS. Full repository clone unavailable here (git ls-remote: Could not resolve host github.com); glslangValidator/glslc not installed. Repository build, recording CTest, native shader compile and GPU raster/lighting tests, catalog NOT RUN. The native fixture checks main submission provenance and actual BVH coordinates, not full shadow/pixel parity.

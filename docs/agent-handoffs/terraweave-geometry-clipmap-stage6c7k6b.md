# TerraWeave Geometry Clipmap — stage 6c7k6b

Branch: `integration/terraweave-macro-20261130`. Parent: `9fea89a6778893e993782e10011cff6be0f418ff`. Keep isolated from main.

## Implementation
- Dedicated Vulkan Vertex/Index buffers carry storage usage, with explicit immutable geometry-read binding and real descriptor-range checks. Normal writable compute binding remains unchanged for these buffers. The readonly guarantee is the trusted shader declaration, not SPIR-V access reflection. No duplicate geometry buffer or buffer-device-address requirement.
- Checked RtDeform GLSL specialization of existing algorithm: original source in TextureResources slot 2, candidate status slot 3, GPU slot validation before palette reads, nonfinite position refusal, checked CPU texture and parameter spans. Existing hardware RT and Metal paths retained. One grow-only pose scratch, immediately consumed by existing indexed caster expansion (new GLSL twin).
- Sealed deformed packets can enter the existing Vulkan mixed BVH publication; same triangle/work limits, source checks, inactive slot, final refit, status mirror and history rules.
- Admitted Vulkan dedicated ordinary raster draws include skin+morph, baked+morph, and copy. Vulkan raw ModelDraw.vertexOverride remains deliberately rejected because current Renderer3D only accepts that stream on Metal. Do not mistake a successfully encoded software pose for raster override support.

## Tests
Extended recording fixture for Vulkan checked binds, pose publication, backend refusal, and partial-slot fence. Added independent shader compile/native Vulkan test for real posed triangle coordinates and invalid GPU palette index. Full build, GLSL compilation, CTest, catalog and native GPU execution NOT RUN.

## Remaining
Vulkan raster Vertex Override (including VIVID) acceptance, pooled posed sources/auto LOD, complete scene roster, indirect GI, analytical MACRO and native PBR receiver parity. No production activation or main merge.

Executed isolated clang++ C++20 -Wall -Wextra -Werror -O2 on the exact modified RtDeformVisibilityValidation.h (4493 bytes, FNV-1a 2586411095; narrow RHI/Model/RtDeform declarations stubbed): 528422 CPU admission cases PASS, including backend/immutable source capability, byte range and offset, joint parameter spans, baked rows/joints and sparse morph channels. 55/55 structural checks passed on candidate source and final edits. Fixed checked scratch retirement on actual completed fence and kept normal writable bind refusal. Repository clone blocked by DNS (Could not resolve host github.com); no glslangValidator/glslc or Vulkan headers in this environment. Full build, repository recording tests, GLSL compiler fixtures, native GPU, catalog NOT RUN.

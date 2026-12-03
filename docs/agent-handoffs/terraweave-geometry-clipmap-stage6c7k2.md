# TerraWeave Geometry Clipmap — stage 6c7k2

Branch: `integration/terraweave-macro-20261130`. Parent: `ecf7421e3411d3ce2a8523339c00534892b151d9`. Keep isolated from main.

## Implementation
- Adds deterministic fixed-topology BVH for up to 65536 triangles, breadth-first nodes and bottom-up level ranges; leaf count <=4, original triangle order, same existing GI ABI. CPU refit reference validates the complete packet and supplies a ray oracle. Unrefitted topology is not a renderable packet.
- Adds opt-in Metal GPU-only caster range capture for dedicated non-skinned ModelDraw vertexOverride streams, reading current actual 60B vertex and GPU index buffers. Reuses modelVertexOverrideStatus, validates buffer extents, source revisions, current frame/fence/scene token, exact primitive ranges, transform/material admission and aggregate budget. No base CPU vertex dependency.
- Encodes MSL triangle expansion (invalid indices/nonfinite positions set GPU status and zero the bad record), then per-level bottom-up bound refit. Optional CPU prefix combines ordinary static/terrain triangles. Uses existing 64B triangles/48B nodes and caller-owned inactive buffer/pipeline handles. No second GPU mesh owner, CPU readback or new ECS state. Failure does not return an encoded receipt; partial candidate writes still require caller fence quarantine.
- This is an explicit standalone GPU candidate, NOT integrated into live checked Luma composition. A receipt proves encoding only. The future GPU-aware publication/lighting shader must consume the status word and reject invalid GPU geometry without treating missing geometry as sunlight. No production activation or claims of native MSL execution.
- GPU-only skinned/baked streams and Vulkan require the existing RtDeform and backend-safe buffer bindings. Actual GPU STRATA main-view selection has frustumCull=true and independent pass frontiers; it is not a complete offscreen shadow caster roster. Need a GPU conservative complete frontier contract and actual indirect command extraction, not stale async CPU readback.

## Verification
Added CPU topology and ray oracle, max capacity, GPU override source preflight, mock encoded expansion/refit order, stale frame/token, buffer alias refusal and failed transfer cases to gi_gpu_bvh_sparse_upload. Source-level integration checks only; build, CTest, catalog, native Metal/Vulkan and performance NOT RUN.

## Remaining
Status-aware GPU Luma publication and native parity, GPU-authored STRATA complete frontier, GPU-only skin/baked deformation, Vulkan expansion, automatic ordinary LOD, indirect GI, hardware RT and analytical MACRO parity, production routing. Do not merge main.

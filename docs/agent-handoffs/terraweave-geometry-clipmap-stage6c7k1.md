# TerraWeave Geometry Clipmap — stage 6c7k1

Branch: `integration/terraweave-macro-20261130`. Parent: `0933b0f82f4668872b3a6bd91e74adc5550d07a0`. Keep isolated from main.

## Implementation
- Shared header-only ModelCpuPosePrimitive computes current CPU-retained vertex positions using sparse morph weights first, then normalized blended joint rows, then the actual instance transform. Raster paletteMatrices and the evaluator share modelSkinJointMatrix. Existing offline GI model extraction uses the same position evaluator with pre-upload CPU morphs explicitly admitted.
- Strict source checks: finite affine transforms, valid palette/skin/joint and vertex indices, finite weights, exact retained morph payload and matching uploaded morph range (renderer-facing), index-only alias resolution, budget, current pose size and existing material admission. A malformed last vertex cannot publish a partial caster roster.
- appendLumaModelDrawCasters / captureLumaModelDraws add the opt-in CPU-posed route to the existing synchronous Renderer3D packet tap. The original rigid APIs remain strict wrappers. No second ECS traversal, pose resampling, GPU owner or mesh. Host must retain matching uploaded CPU position/delta data and freeze source through draw.
- GPU-authored STRATA, compute-only vertex streams, baked-only animation, automatic ordinary LOD chains, and unsupported coverage remain refused. Current-frame CPU BVH cannot use a delayed GPU readback as exact current geometry; the future GPU-only path must consume actual selected/deformed buffers before Luma execution.

## Verification
Added CPU contract cases in geometry_clipmap_gpu_contract for two-joint normalization, morph-before-skin, ignored mesh-node transform, moving pose, strict rigid refusal, missing active morph data, NaN, late invalid joint, zero morph and exact alias range. Existing lighting_model_geometry tests now use the shared evaluator. Source-level integration checks only; repository compilation, CTest, catalog, native Metal/Vulkan and performance NOT RUN.

## Remaining
GPU-only geometry/selection publication, native GPU parity, actual ordinary LOD capture, baked-only animation, world-scale streamed BVH, indirect GI, hardware RT integration, analytical MACRO parity and production activation. Do not merge main.

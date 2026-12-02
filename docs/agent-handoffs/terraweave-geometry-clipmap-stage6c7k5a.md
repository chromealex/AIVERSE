# TerraWeave Geometry Clipmap — stage 6c7k5a

Branch: `integration/terraweave-macro-20261130`. Parent: `187713a8a1aeea9131cbef0c53c01b10dcf0df41`. Keep isolated from main.

## Implementation
- Opt-in checked software visibility purpose of existing RtDeform. No hardware RT dependency for the Metal path, no new animation algorithm. Ordinary hardware path and default construction retain behavior.
- Common MSL kernel uses checked specialization with status buffer. Validate CPU source offsets, parameters, joint counts, baked rows, texture dimensions, morph slots and texture extent; reject per-vertex invalid joint slots before reads and nonfinite/oversized posed positions on GPU. Error bit survives later refit.
- Existing pose allocator owns one grow-only scratch pose (max 262144 vertices). The synchronous primitive adapter captures actual ModelDraw source, joint palette, sparse morph weights or baked row selection, material filters, model-space transform and frame/fence/scene/revision. VIVID override disables a second morph but retains skinning. Pose is immediately expanded using the existing GPU indexed triangle kernel; no stale overlapping primitive range, no readback.
- Explicit inactive candidate only; status initialized by caller once and never marked complete here. Host must keep source/owner resources alive and release checked RtDeform after GPU idle. No live Luma integration yet.

## Remaining
Integrate checked deformed primitive batches into the common mixed BVH budget and producer-owned publication/refit, native Metal acceptance, GPU/Vulkan parity, pooled/streamed/automatic LOD deformation, whole-scene enumeration, indirect GI and analytical MACRO. No main merge.

## Tests
Added recording RHI fixture for morph+skin, VIVID+skin, baked+morph, invalid palette, stale scene and failed parameter transfer, shared scratch and shader guards. Fixture authored but not executed; native GPU and full repository build/CTest/catalog NOT RUN.

Source-level validation: 35/35 structural checks passed on candidate source and final edits. Added explicit actual-fence release gating, bounded scratch identity, source/index alias refusal and precise baked float rounding limits. No C++ compilation or shader execution was performed in this check. Recording fixture, full build, CTest, catalog and native GPU remain NOT RUN.

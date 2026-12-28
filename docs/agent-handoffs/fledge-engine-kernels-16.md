# fledge-engine — stage 38: the ambient shade of LumaWeave

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-15.md.

New, one text for all backends. The `LumaWeaveHybridAo*.h` headers run them now:

- `ao_tree.fdg`: triangles from vertices, boxes, order, places, copies and joins of the tree, and its quality.
- `ao_trace.fdg`: a ray of the shade, with 7 sets of features: holes, copies, light that goes through, a hint of the last hit.
- `ao_screen.fdg`: which rays to ask for, sums, less noise over time, motion of solid bodies, adding the shade to the picture.
- `ao_hardware.fdg`: what is around the rays of the hardware. The ray queries themselves are still the old text
  (`hybridAoNativeOpaqueQuery*`); they wait for ray tracing in Fledge.

What changed around them:

- `tools/fledge/shaders.py` takes a buffer out of the MSL when the features of a kernel do not use it.
- The trace has its buffers without gaps. The gather of triangles always gets the 176 bytes of the gather with holes.
- `createPortablePicturePipeline` in `engine/compute/Pipeline.h`: kernels with textures that GLES runs too.
- Deleted: `engine/render/LumaWeaveHybridAoAlphaTrace.h`, `engine/spatial/MortonKeyMergeShader.h`.
- Checks that looked for words in the old texts went with the texts (`lumaweave_hybrid_ao_gpu_layout`, `spatium_morton_bvh`,
  `shader_source_storage`).

Found: the old texts of the receivers, of the motion of solid bodies and of the adding began with `#version` in a layout where the
Vulkan device writes that line itself. They never compiled on Vulkan. The new ones do.

Results (Linux container, Vulkan of Mesa in software), old and new with the same input: tree and rays 384 cases, screen and hardware
150 cases, no difference in any word.
CTest (Linux Release): 11 of 11 passed: lumaweave_hybrid_ao_{geometry_cooker,gpu_layout,alpha_registry,transmission_math,spatial_mips},
spatium_morton_bvh, lumaweave_gles_{compute,pbr}, shader_source_storage, compute_twin_catalog, hybrid_ao_scene_policy.
lumaweave_hybrid_ao_gpu_layout failed at first: its recording device expected the gap in the buffers and the old size of the gather.

Begun, distances of LumaWeave: `field_make.fdg`, `field_words.fdg`, `field_trace.fdg`, `field_sparse.fdg`, 19 kernels. 109 cases: 18 kernels
have no difference in any word, `field_sparse` 2.8e-7 at most; 12 of the cases rightly write nothing. The engine does not run them yet.
Old texts that did not compile on Vulkan, and were repaired in the comparison only: the trace through levels and the hit of a surface
(`layout` and `input` as names), the sparse trace (`all` and `any` of a comparison of vectors).

Note for writers: `@workgroup(64) a, b: [float]` makes only `a` memory of the group, `b` becomes a buffer without a word of warning.
Write the attribute for each.

NOT RUN: MSL on a Mac, a real GPU, GLES on a device, WebGPU, MSVC, the whole suite, Studio.

Next: connect the distances, then DDGI and the other `LumaWeaveHybrid*` headers.

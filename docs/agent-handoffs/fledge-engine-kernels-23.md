# fledge-engine — stage 45: velocity and reactive coverage of models

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-22.md.

`object_motion` (rigid, group, posed, clip, masked) and `object_cover` (plain, cutout, posed, clip) are in Fledge, and `Renderer3DMotionShaders.h`
and `Renderer3DReactiveShaders.h` are gone. The coverage of animated models was made at run time by replacing lines in the text of the motion
shaders; both use the library `model_pose` now. `model_cover` has what a model leaves out. The model shader will use both.

Repair on the way: `kFS` read `params.z` as "the picture is upside down", but the posed and clip programs put "has bones" and "has targets" there. So
outside of Metal a model with bones was tested against the depth of the mirrored row. The height is below 0 now where the first row is the upper one.

`tools/fledge/shaders.py`:

- `// shaders.py: bytes NAME` for a vertex input of the format UByte4, which Metal reads as whole numbers only.
- Functions that a program does not use are taken out of the Metal text too. They stayed there because of a wrong name in a pattern. The generated
  headers are 16,000 lines shorter.

Results (Linux container, OpenGL ES 3 of Mesa in software), old text and new text, with that repair in the old one: 9 programs, 4 scenes each with
other matrices, bones, targets, clips, covers and depths: the same to the bit.

Tests (same container, Release): PASSED `prisma_graph`, `ssr_shader_compile` (compiles the nine programs now), `rt_gbuffer_vulkan`,
`rt_reflection_chain_vulkan`, `sun_vsm_receiver_feedback`, `nereid_sea_renderer`; `nemi_game_view` builds.

NOT RUN: MSL on a Mac (all Metal texts changed by the removal of unused functions), a real GPU, WebGPU, MSVC, the whole suite, Studio.

Next: the shaders of lit meshes and models.

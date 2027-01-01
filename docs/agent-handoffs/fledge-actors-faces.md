# fledge-actors — stage 15: faces that the graphics card moves

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/actors.md.

- `face_card.fdg` holds both kernels of a face: what is made once for all people with the same face, what each one has alone, uploads of weights (Vulkan
  writes in the order of the commands), when a face counts as another one, whether the vertices are those of this frame.
- `FaceCard.h` is the row of numbers that `GpuActorStream`, `GpuMorphDeformer`, `GpuMorphMeshStream` and `GpuMorphSharedAsset` keep instead of handles.
  `VividComputePipeline.h` and `GpuMorphMeshParams` are gone, their content is in Fledge.
- `tests/fledge/Card.h` is the card that only writes down what it is told, shared by `sculpt_ids.cpp` and `face_card.cpp`.
- `face_stream.cpp` no longer digests the texts of errors, only whether there is one; its constant comes from the C++ before.

Checked on Linux, gcc: `tests/fledge/face_card.cpp` and `face_stream.cpp` give the digests of the C++ before; `tests/vivid/gpu_contract.cpp` and
`actor_retirement.cpp` pass; the new `tests/vivid/vulkan_face.cpp` moves a face on Mesa lavapipe and is within 1.2e-7 of the processor.

NOT RUN: `tests/vivid/metal_gpu.mm`, `vulkan_vertex_override.cpp` (needs the whole renderer), a full build and the tests of the merged tree (main port
thread), WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: `engine/buildings`, first the calculations that do not need the ECS World.

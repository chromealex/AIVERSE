# fledge-render — stage 2: files of models, glTF

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-models-dae.md.

glTF is read in `engine/fledge/model_gltf.fdg` with `gltf_data.fdg`, `gltf_looks.fdg`, `gltf_shape.fdg` and `gltf_scene.fdg`; `engine/render/ModelGltf.cpp`
is gone. `model_draft.fdg` now has lights, variants, shapes to bend to, simpler meshes and the numbers of materials that only glTF gives. They cross
to `engine/render/ModelFiles.cpp` as bytes (`More` in `exports/render.fdg`). `engine/render/GltfDress.cpp` is the part of the old reader for
subsurface and MACRO materials, unchanged; it goes when those two are ported.

- 4000 random files, two thirds of them good: models, messages and warnings are the same as those of the C++, which ran with the address and undefined
  behaviour sanitizers. `tests/fledge/model_gltf.cpp` records the result.
- Fault of the C++, not kept: for a skinned mesh without normals it read the joints of its vertices outside of its memory. For the comparison the old
  code was corrected.
- Speed: docs/fledge/render.md. Meshes without a skin take 1.8 times as long as before, with one a quarter.

NOT RUN: real files, a frame, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.

Next: the calculations of the CPU. FBX comes later: it stands on third_party/ufbx (33000 lines of C, of which the reader needs a part).
`engine/render/GltfRead.h` stays for `engine/render/splat/SplatGltf.cpp`.

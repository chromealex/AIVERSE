# fledge-render — stage 3: calculations, first part

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-models-gltf.md.

- `engine/fledge/texture_gen.fdg`: pictures from a description. `engine/render/TextureGen.cpp` only calls it.
- `engine/fledge/macro_relief.fdg`: heights from a map of normals. `engine/render/MacroNormal.cpp` only calls it.
- `engine/fledge/strata.fdg`: clusters, levels of detail, the check of edges. `engine/render/StrataBuilder.cpp` only calls it;
  `StrataSeamTopology.cpp` is gone.
- `engine/fledge/strata_seams.fdg`: borders between parts. `engine/render/StrataSourceSeams.cpp` only calls it.
- `engine/fledge/json_values.fdg`: values of JSON with another one for what is missing, taken out of `gltf_data.fdg`.

Old against new on random input, the results are the same: 6000 descriptions and 20000 places of noise, 1200 maps of normals, 500 meshes, 1500 models
of several parts.
Tests: `tests/fledge/texture_gen.cpp`, `macro_relief.cpp`, `strata.cpp`,
`strata_seams.cpp`. Speed: docs/fledge/render.md.

NOT RUN: a frame, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.

Next: subsurface and MACRO materials (`GltfDress.cpp` goes with them), animation.

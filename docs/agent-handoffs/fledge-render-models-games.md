# fledge-render — stage 2: files of models, games

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-models.md.

VOX, VXL, MDX, MDL, 3DO with its GAF pictures and W3D are read in `engine/fledge` (`model_vox`, `model_vxl`, `model_mdx`, `model_3do`, `model_w3d` and what they use);
`engine/render/ModelVox.cpp`, `ModelMdx.cpp`, `ModelMdl.cpp`, `ModelMdxData.h`, `Model3do.cpp` and `ModelW3d.cpp` are gone. `model_draft.fdg` now has skins, channels with
steps, lines and curves, colours of teams and calls that change pictures. Parts, differences and times: `docs/fledge/render.md`.

- 3000 random files of each of the first five formats and 6000 of W3D with trees and movements beside them, a third of them spoiled: models with their pictures, skins and movements, messages and warnings
  are the same as those of the C++, which ran with the address and undefined behaviour sanitizers. `tests/fledge/model_games.cpp` , `model_mdx.cpp`
  and `model_w3d.cpp` record the results.
- `fledge test` of the parts passes.

All formats now have one export, `nemi_fdg_model_file`.

The comparison found faults of the C++: a VOX shape without models read an empty array, and an MDL with a byte 0 never came to an end, a W3D object on
bone 4294967295 wrote outside its memory. A table of sines is calculated in f64: `sinf` differs between C libraries in the last bit.

NOT RUN: real files of these games, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly, the whole suite.

Found in Fledge: writing an element of a local mat4 with an index that comes from an array stops the compiler ("stores of `_where` were compiled
without the arena").

Next: BSP, DAE, then FBX and glTF.

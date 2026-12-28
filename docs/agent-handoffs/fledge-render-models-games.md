# fledge-render — stage 2: files of models, games

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-models.md.

VOX, VXL, MDX, MDL and 3DO with its GAF pictures are read in `engine/fledge` (`model_vox`, `model_vxl`, `model_mdx`, `model_3do` and what they use);
`engine/render/ModelVox.cpp`, `ModelMdx.cpp`, `ModelMdl.cpp`, `ModelMdxData.h` and `Model3do.cpp` are gone. `model_draft.fdg` now has skins, channels with
steps, lines and curves, colours of teams and calls that change pictures. Parts, differences and times: `docs/fledge/render.md`.

- 3000 random files of each of the five formats, a third of them spoiled: models with their pictures, skins and movements, messages and warnings
  are the same as those of the C++, which ran with the address and undefined behaviour sanitizers. `tests/fledge/model_games.cpp` and
  `model_mdx.cpp` record the results.
- `fledge test` of the parts passes.

The comparison found two faults of the C++: a VOX shape without models read an empty array, and an MDL with a byte 0 never came to an end.

NOT RUN: real files of these games, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly, the whole suite.

Found in Fledge: writing an element of a local mat4 with an index that comes from an array stops the compiler ("stores of `_where` were compiled
without the arena").

Next: W3D, BSP, DAE, then FBX and glTF.

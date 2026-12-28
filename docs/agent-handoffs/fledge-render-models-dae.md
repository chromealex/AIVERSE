# fledge-render — stage 2: files of models, Collada

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-models-maps.md.

DAE is read in `engine/fledge/model_dae.fdg` with `dae_data.fdg`, `dae_shape.fdg`, `dae_nodes.fdg`, `dae_motion.fdg` and a reader of XML,
`xml.fdg`; `engine/render/ModelDae.cpp` is gone. `engine/render/Xml.h` stays: `apps/studio-native/StudioModelRepairBytes.h`,
`StudioTextResourceRepair.h` and `StudioAssetReferences.h` use it.

- 4000 random files (shapes of all kinds, skins, movements, clips, materials, UTF-16), a seventh of them spoiled: models, messages and warnings
  are the same as those of the C++, which ran with the address and undefined behaviour sanitizers. `tests/fledge/model_dae.cpp` records the result.
- 9 MB, 160801 places: 236 ms before, 96 ms now (Linux container, GCC, other work on the machine).

NOT RUN: real files, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.

Next: glTF, then FBX (33000 lines of third_party/ufbx, of which the reader needs a part).

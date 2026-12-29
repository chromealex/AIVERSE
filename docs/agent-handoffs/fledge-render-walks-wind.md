# fledge-render — baked light places, parts put together, walks, wind

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-strata-room.md.

- `lightmap_uv.fdg`, `mesh_merge.fdg`, `pose_cut.fdg`: `LightmapUv.cpp`, `ModelMerge.cpp`, `AutoLodRuntime.cpp` and `ModelClips.cpp` only hand lists over.
- `motion_capture.fdg`, `walk_loop.fdg`, `walk_maker.fdg`, `walk_measure.fdg`: walks. The four headers only declare; `Walks.cpp` calls.
- `wind_rig.fdg`, `wind_settings.fdg`: parts that sway. `WindRig.h` and `WindRigModel.h` only declare; `WindRig.cpp` calls. Fields of `WindNode` have the
  order of `SwayPart`. `parseWindSpec` takes the text of a file, and `WindMaskLibrary::loadText` is new.
- Programs that include these headers link `nemi_models`. The headers no longer bring `<cmath>`, `<mutex>` or `<stdexcept>` along.

Compared with the C++ before, on random and spoiled inputs: the same bits (walks and wind with GCC, wind with Clang too). Digests: tests/fledge/lightmap_uv.cpp,
model_merge.cpp, walks.cpp, wind_rig.cpp. Speeds and differences: docs/fledge/render.md.

What was learned: a number below 0 cannot be stored into a `u32`: put the halves together as `long`. Arguments of a C++ call are evaluated in another
order by Clang, so tests must not take two random numbers in one call.

- Linux, GCC, before the merge of the shared branch: `nemi_tests` 280,963 checks, 0 failed.
- `ctest` for wind, walks, animation, merging, lightmaps, forests, the clipmap and `fledge_*` (252 tests): 196 passed, 51 not run because programs of
  other areas were not built, 5 failed because they start such programs: `unity_materials`, `animation_video_mocap_ops`, `animation_video_mocap_hands`,
  `studio_animation_preview`, `planet_forest_mcp_stdio`. For the last two this was not looked into.
- Not run: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.
NOT RUN: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly. Next: pictures of trees, the horizon, virtual shadows of the sun.

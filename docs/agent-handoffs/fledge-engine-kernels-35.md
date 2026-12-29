# Fledge port, shaders and render, stage 57: headers that nobody used

The owner chose (28 December) to move the headers of the renderer that no part of the engine includes to Fledge, not only to delete them.

- Nine modules in `engine/fledge`: `distance_volume`, `distance_ground`, `distance_bricks`, `distance_surface`, `probes`, `lamp_light`,
  `screen_trace`, `double_buffer`, `page_wishes`. They replace 169 headers `engine/render/LumaWeave*.h`, which are deleted. What each one has:
  `docs/fledge/render.md`.
- About half of the headers bound buffers to shaders that are in Fledge since the stages before. They have no new text.
- Nothing calls the modules yet, as nothing called the headers. They are not in the C library, which would grow by 15 000 lines: `engine/fledge/not_called.fdg` names them for their tests.

Not moved, because the document of textures or a skill tells games to use them; they move with `Renderer3D`:
`ModelVirtualTextureArchiveBinding.h`, `TerraWeaveVirtualAtlas{Archive,Domains}.h`, `TerraWeaveVirtualTextureFeedback.h`,
`VirtualTextureDeformedFeedback.h`, `TerraWeaveCavernsEditedSceneTransaction.h`. Headers of `world`, `buildings`, `fx`, `sim`, `view`,
`markup`, `core` and `grpc` that nobody includes belong to the sessions of those areas.

After the merge with the shared branch and 6.0.0 (47f6b085a, 76e0795ad) the Vulkan backend is in Fledge. `bindComputeGeometryRead` with its
parameter `current` (stage 55, handoff 33) moved there: `engine/gfx/fledge/vulkan/{compute,calls,open,state}.fdg`, `VulkanDevice.cpp`. That is
code of the area `gfx`.

Results (Linux container, Mesa in software):

- `fledge test not_called.fdg`: 54 passed. Distances, 2000 edits and 20 000 rays on the screen give the numbers of the C++; the times are in
  `docs/fledge/render.md`.
- After the merge, before the headers were deleted: `rt_dynamic_geometry_vulkan` 105 checks (section D failed before `current`),
  `rt_reflections_vulkan` 115, `rt_scene_contract` 144, `rt_vulkan_accel` 73, `rt_shading_complete_vulkan` 57, `rt_reflections_params` 49,
  `rt_reflection_chain_vulkan` 37, `rt_renderer_vulkan` 25, `rt_hit_lighting_vulkan` 23, `rt_terrain_vulkan` 21, `fledge_kernels` 904 kernels,
  `lumaweave_hybrid_ao_gpu_layout` 12439, `rt_deform_visibility_{caster,vulkan}`, `rt_denoise_vulkan`, `rt_gbuffer_vulkan`,
  `rt_gbuffer_shader_compile`, `rt_shader_compile`, `rt_material_tables`, `vivid_gpu_contract`, `light_shaders_glsl`, `shader_source_storage`:
  no failures.
- `fledge test nemi_fdg.fdg`: 1 failure that is not from here, the test `addresses` in `net_web.fdg` (area `media`): `http://h:0` is taken as
  port 80. It fails on the shared branch too.

- On 621896549, without the headers and with 16 newer commits of the shared branch: `nemi_tests` 280963 checks, all 111 `nemi_fledge_*` test
  programs, `macro_renderer_materials_vulkan` (110 PASS lines, no FAIL) and the tests of rays above: no failures. The generators, the
  contracts, the numeric mode and the manifest have no errors. `check_layers.py` reports 29 inversions of tiers in files `engine/fledge/*` of
  other areas.

NOT RUN: Metal, WebGPU, a real GPU, Studio, Windows, Android.

The first run on GitHub (52427190207, cf5aab5b5) failed everywhere for two reasons outside of render, both repaired after the next merge:

- `engine/fledge/Combat.cpp` narrowed a number in a list (repaired on the shared branch).
- With MSVC, `nemi_fledge_deploy` added a command to a target of another folder, which CMake refuses since games have libraries of their own.
  Each library has a target `<name>_dll_deploy` now. Checked with MinGW and `NEMI_FLEDGE_DLL=ON`: the configuration and `nemi_bunker_wars_fdg.dll`.
- MinGW with warnings as errors refused copies of memory in `Liquid.cpp`, `Weather.cpp`, `TreeFoliage.cpp`; those and the same in
  `NereidRasterImport.h`, `VehicleControllers.h` say `static_cast<void*>` now. An unused function in `RoadView.cpp` is gone.

The second run (52434924332, 9333969c1) got further. Repaired since:

- An exported engine has no `tools/nemibuild`, so `Fledge.cmake` adds the libraries of the editor and of the build only where the folder exists.
- `Arguments.h` takes `nullptr` in rows of arguments with MSVC. `NetSecure.h`, `CaveHoles.cpp`, `CaveSeams.cpp` and eight tests of parts build
  without warnings of GCC and Clang. An unused colour in `tools/art2d/UiControls.cpp` is gone.
- `windows.h` has macros `near` and `far`. Fields with these names in headers of `Traffic`, `Encounters`, `MotionDirector`, `RaceDriver` and
  `SpaceWays` have other names now: `dead`, `around`, `lengths` and `off`, `distances`, `within`.
- "Plugins (Android SDKs)" failed because the repository of RuStore did not serve its files. Nothing here to repair.

All 170 tests of parts in Fledge passed on Linux after merge 5fd9743a6. After the later merges only the tests of changed parts ran.

The third run (52445481950, 72cb3e09f) found, repaired since:

- `takeAll` in `CardGame.cpp` that nobody calls and a list without `slots` in `CaveBodies.cpp`: warnings, which are errors there.
- `Call.h` for Windows: `SmallMemory` is another name of `ThreadMemory` there and may not also be named as a friend.
- `GpuVolumeMesh.h` gave its own field to `gpuCaveCompact`, which took only caves since ce8e0f781. Both ways exist again
  (`nemi_fdg_cave_edges_by`).
- Found by the way: the list of kernels in `SpectraGpuParticles.cpp` could outlive its memory. It is a plain loop now.
- "Plugins (Android SDKs)" failed again because the repository of RuStore did not serve its files.

"Layer dependencies": about 80 C++ files of parts lie in `engine/<folder>/fledge` of the folder that owns their headers now
(docs/architecture-layers.md#tiers-inside-the-engine). `check_layers.py` finds no inversions. No branch on GitHub had changes in these
files that were not merged. The other sessions of the port were not told: they could not be reached.

After the merges with the other sessions (2341d8070):

- All 212 tests of parts in Fledge pass on Linux.
- `nemi_compute_gpu_vulkan` did not link: it lacked `nemi_video` and `nemi_fx`. It does now and passes on lavapipe, with the meshes of volumes
  from `nemi_fdg_cave_edges_by` equal to those of the CPU.
- Every `.cpp` that calls Fledge was checked with a compiler for 32 bits (`i686-w64-mingw32-g++-posix -fsyntax-only`), which finds the faults of
  the web build in minutes: `GeometryClipmapHeightUpload`, `Minds.cpp`, `Plans.cpp` are repaired.
- NOT RUN: builds for macOS, iOS, Android, Emscripten and MSVC with these repairs. The fourth run on GitHub is 52458559344.

The fourth run (52458559344, 2341d8070): "Layer dependencies" passed for the first time. Repaired since, not yet confirmed by GitHub:

- Android: `posix_spawn` and others of a newer system are weak names now (`Fledge.cmake`). MSVC: the library `nemi_gfx` has its own bridge to
  glslang (`engine/gfx/fledge/GlslangHost.c`). iOS: functions of `VideoCodecPlatform.h` lie in `engine/video/VideoPlanes.cpp`, because `Size`
  and `Style` of Apple collide with `nemi_fdg.h`. macOS: the Metal tests link `nemi_fx` and `nemi_materials`.
- Narrowing in `ClientFx.cpp`, an unused constant in `GenWorld.cpp`, lists with missing fields in the parts merged later.
- "Plugins (Android SDKs)" failed because of the repository of RuStore again. "Genre" was cancelled.

A real fault of the port, found by a warning about narrowing: ecadd02db gave `MacroFocusFrame` a new order of fields, but
`Renderer3DMotion.cpp` still filled it by the old one, so the focus of MACRO got the tier as its distance. Repaired. 65 structs whose fields
have a new order since 6.0.0 were compared with the places that fill them by position (a search over text, not a compiler): no other fault.

After the merges with 2390ca5833 (compiler 004810e0fb): `HeardKeys.cpp` of the editor used `JsonRows::texts` as a `std::string`, while another
branch had made it a `JsonRoom`; the shared branch did not build. `VideoPlanes.h` has what `CameraAndroid.cpp` needs, and the codecs of Android
and Windows include `Call.h` themselves: `VideoCodecPlatform.h` does so no longer. 32 bits: `ThreadEnd.h` (a lambda is not a `__stdcall`
function for MinGW) and `StructureDestruction.h`. `engine/system` stood twice in its tier.

Sent as f72c32dda. The tree before the last two merges had 265 tests of parts in Fledge: 263 passed, `lamp_frame` did not link and
`build_platforms` crashed; both pass after the merge of d59242049b, which changed them. The last merge (23 commits) was checked with compilers only
before it was sent. The fifth run on GitHub is 52504715266.

f72c32dda built here on Linux: 283 of 283 tests of parts passed. The fifth run found, repaired since:

- MSVC: `SpineSkeleton.cpp` declared a function where a list was meant. Clang, web, Android: `SceneTree.cpp` had functions that nobody calls.
- "Layer dependencies": the list of flags was old. New inversions: web requests of Android, Apple and the browser lie in `engine/system/http` now.
- MinGW: only the test of reports did not compile (`%zu`). ARM: only a test of SpectraFX, which was mended on the shared branch in the meantime.
- Steam: `plugins/steam/test/run.sh` links `nemi_fledge` too; it passes here against the false client. The separate tree of libraries has no `nemi_engine`.
- The Android SDKs of the plugins passed.

The generated C on the shared branch was older than its sources (maps from a seed did not compile). It was made again with 90dc4d3cc0.

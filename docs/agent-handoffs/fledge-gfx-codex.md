# Graphics backends, compute and models: handoff to Codex, 29 December 2026

Area of this thread: `engine/gfx`, C++ of `engine/compute`, and of `engine/render` GI, MACRO, shadow owners, cameras, models, trees. All that is written is in the shared
branch `claude/project-thread-85kgdi`; `claude/project-thread-js72uj` has nothing more. No part is half written. Counted with `python3 tools/fledge/progress.py` after
the trees: 31.4 % of the engine moved, 54.3 % written.

## Rules of the owner

- All C++ and Lua becomes Fledge, shaders too. 6.0.0 is released only after the whole move. No bridges to C++ that will not stay: write Fledge that Fledge calls. The old
  C++ stays until its callers move; name such files under "Ready, waits for its callers" of `docs/fledge/<area>.md`, exact form there, `progress.py` reads it.
- "Nothing is deleted": code that nobody calls moves too. Copies of algorithms that Fledge has in std or `packages/` are not kept: use those, extend them by a pull request
  to chromealex/fledge. Merge own pull requests there when checks are green.
- Move first, tune speed at the end, before 6.0.0: then nothing may be slower than the C++. Slower places with numbers go into `docs/fledge/<area>.md`.
- Every stage has a handoff, pushed with it. Reports to the owner say how many percent have moved.

## Done

- Backends: Vulkan, Direct3D 11 and 9, CPU, OpenGL ES and WebGL, WebGPU, Metal; streaming and virtual textures; reports of compute. C++ that is left there is glue for
  callers in C++ (`Gfx.h`, `*/fledge/*Device.cpp`, `DeviceDoor.*`, `TextureStreams.*`, `VirtualPages.cpp`, `PageFeedback.cpp`) and goes with them.
- `Gi*.h`, all `Macro*`, owners and asks of shadows, cameras, walks, surface history, programs of GLES built by threads, ORCA on the card, navigation mesh.
- The whole model, merging, far cards (`fledge-render-whole-model.md`), trees and their cards (`fledge-render-trees.md`).

## Left, in this order

1. `engine/render/WindRig.cpp`, `WindRig.h`, `WindRigModel.h`, `TerraWeaveArborWind.h`. Nothing is written. Calculations and reading of files are ready in `wind_rig.fdg`
   and `wind_settings.fdg` (`SwayHost` is how the reader asks and answers). Missing: the store of masks by name (same curve, same row; at most 256; 32 samples each;
   atlas 64 pixels wide), profiles with their four default levels, the check of a wish against masks with the old error texts, binding to a `whole_model.Whole`
   (two pictures named `wind-rig#key` and `wind-masks#key`, a graph on each material that is used, vertex colours off, `wishes.merge` off), a rig out of the nodes of
   a model, nearest parts, finding the rig of a model again, project files `wind/masks.json` and `wind/profiles.json`, the file `<model>.wind.json`.
2. `ModelFiles.cpp`: a model with its pictures beside the file, in the file or in it as text. The formats are Fledge already and give a `model_draft.Draft`;
   `whole_model.take` makes a model of it.
3. `Model.cpp`, `Model.h`, `ModelTextureCache.h`: files beside a model (`.lmuv`, `.clips.json`, `.batching.json`, `.wind.json`), a model from parts, the store of
   textures, preparing and sending to the card, releasing. `model_upload.fdg`, `model_batching.fdg` have parts of it.
4. `ArborLifeResident` in `TerraWeaveArborLifeModel.h`: sends a growing tree to the card, after 3.
5. Then the neighbours in `engine/render` that no "Ready" list has: `ModelResourceCache.h`, `ModelVirtualTexture*.h`, `ModelImageUploadTransaction.h`,
   `ModelAssetProvider.h`, `ModelTextureBudget.*` and the small `Model*.h`. Look first whether another thread's handoff has them.
6. Switch the callers and remove the glue of the backends.

## Fledge

The engine is pinned to daf7494932 (`engine/fledge/generated/VERSION`). Pull requests 88 (libraries for Emscripten) and 125 (threads in them, a GL context for a task) of
chromealex/fledge are open, 125 stands on 88. On 29 December, 18:20 UTC, no check of 125 had failed, but `windows-arm64`, `linux-x86-64` and `windows-x64` were not
done, and 88 was in conflict with main. `windows-x64-graphics` failed on 88 alone (head b2571a09dd) and is green on 125, which has all
commits of 88. When all of 125 are green merge 125, 88 is in it. The C of the engine compiles for the web only with 125.

## How a part is checked

`tests/fledge/compare/README.md`: old C++ against new Fledge on random input, without a full build. Then `$FLEDGE test <module>.fdg` for its own tests,
`python3 tools/agents/check_feature.py docs/features/fledge-render.json`, and land. Generated files of `engine/fledge/generated` are remade by
`tools/fledge/generate.py` after a merge and were pushed only by the main port thread; `land.sh` leaves them out.

## Not checked

- The whole engine after GLES threads, whole models and trees; these were tested as modules, and GLES on a software driver.
- A phone (Android, iPhone), Direct3D on real Windows and with MSVC, the web on a real graphics card, a game linked for the web since GLES programs are built by threads.
- `tests/fledge/light_card.cpp` was not built again after the last change of `GiCard.cpp`; expected: hash f7fbbbec6da8f0f3, 37747 calls, 7903 good.
- Speed of everything since GI. Known slower: reports of compute; a device without a list 20.5 instead of 5.8 ns for each call; small streaming calls; opening the
  feedback; small `updateBuffer` and an empty frame of Direct3D under Wine; an empty Vulkan frame 0.4 %; shader texts 13.0 instead of 12.7 ms; Metal 0.003 to 0.046 ms
  of processor for a frame; ground passes 0.2 microseconds; sprigs are painted without threads.
- `examples/world/building-caverns-web/CMakeLists.txt` has too few files for the glue of `Model.cpp`. `GiModelGeometry.cpp` still walks a C++ model.

## Traps

- Fledge: errors go on with a postfix `?`; `if let x = f() {} else e {}` gives the text of the error; arrays and vectors have no `==`; `xs[a..b]` copies; `u32` is only for
  stored data; numbers in a conditional inside `vec3(...)` need a typed `let`; two `let _` in one block are refused; a plain function with the name of a generic one in
  another file breaks that one; two modules that are used together must not have the same public name.
- Normalise a quaternion once: a second time changes the last bit. Values of `f32` must be calculated in the order of the C++.
- Exports: names of functions and types are unique over all exports; a result lives until the call after next on its thread; a library keeps no globals, state lives in
  a struct that a function value holds; memory is freed at once only by functions that return numbers and call no function value.
- MinGW: a call into Fledge costs about 210 ns because of thread-local variables, so hot paths go through `engine/gfx/fledge/Commands.h`. The layout of its list is
  written twice: there and in `gpu_list.fdg`.
- `load_device` of std/vk serves one device in a process. `lock` of a mutex copies its whole value.
- Tests without a graphics card: `EGL_PLATFORM=surfaceless` for GLES, `VK_ICD_FILENAMES` to `lvp_icd.json` of Mesa for Vulkan, `NEMI_WEBGPU_SWIFTSHADER=1` with
  `tools/webgpu/smoke.mjs` for WebGPU. Direct3D: Wine with MinGW and a clean environment; its shader compiler fails the Direct3D 11 test with the old C++ too.
- Web demos with their own list of sources in `build.sh` need every new glue file added.
- Never use Apple's headers on Linux; `metal_mock` and `tools/fledge/metal_stand_in.h` do without them.

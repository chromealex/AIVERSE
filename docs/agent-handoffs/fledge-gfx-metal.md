# fledge-gfx — stage 5: Metal

Owner: render. Branch `claude/project-thread-js72uj`, target `6.0.0`.

The Metal device is Fledge code, `engine/gfx/metal/fledge/metal/*.fdg` over the `objc` module (library `nemi_metal_fdg`).
`MetalDevice.mm` is the `gfx::Device`, `MetalIndirectEncoder` and `MetalOrderedRuns` for callers in C++. `GfxMetal.mm` and `MetalRayTracing.h`
are gone. The messages of Metal are in `messages.txt`; `bind.py` makes `metal/api.fdg` and `metal/api.c` from it. Programs link the
objects of the CMake target `nemi_metal` where they took `GfxMetal.mm` as a source; `tests/pulse/ios_metal.py` compiles the same files.

Run on Linux x86-64, with a pretended Metal (every message is checked: life of objects, state of encoders, ranges of buffers):

- `tests/fledge/gfx_metal.cpp`, all but the comparison of pictures: no error, nothing left over at the end.
- Frames on the screen, late drawable, clip, captures, indirect draws from the CPU and the GPU, ordered runs, mesh shaders, times, a GPU
  that fails, macOS 10 to 13, every environment variable of the device: no error.
- `MetalDevice.mm` compiles with Clang against small stand-in headers.
- `tools/fledge/generate.py nemi_metal_fdg`.

Run on a Mac (Apple silicon, 29 December), next to 8e5291dae7 with the old C++: 137 of 145 tests with Metal passed, 6 were skipped (four of
them pass when they are switched on; `quake3_bsp_frame` needs a map, `markup_opaque_metal` does nothing in Release). A frame of Sponza is the
same to the pixel, frames of the game differ no more than two runs of one build. iOS: built for a phone, run in the simulator. Milliseconds,
three rounds in turn on a machine that was in use:

| | New | Old |
| --- | --- | --- |
| Game, CPU | 2.32, 2.36, 3.37 | 2.39, 2.18, 2.34 |
| Sponza, CPU | 0.829, 0.765, 0.810 | 0.783, 0.736, 0.807 |
| Sponza, GPU | 68.0, 75.4, 73.6 | 74.0, 77.5, 68.8 |

Found and mended there:

- The runtime had no Metal objects: an object library does not pass on those of another one, so `nemi_fledge_add_metal(target)` adds them.
- `beginFrame` did not tell `gfx::Device` the size of the frame, so games drew their world into 1x1 targets.
- The address modes of samplers were in another order than `gfx::SamplerAddressMode`: Repeat clamped (`nereid_sea_renderer`).
- Autorelease pools that loops over objects open stayed until the device ended, and closing them then stopped the process. Every operation has
  a pool of its own now (`_pooled` in `calls.fdg`), and `open` has no such loop.
- Not of the backend: entry names of `prisma_composite` and `macro_chart` in MSL, so effects of PRISMA were off on Metal.

Failed there: `fledge_metal_texts` refuses `sin(tw_phase*2.13)`, which the compiler of Metal takes, before the port too. `lighting_native_host_gl`
(OpenGL) once took more than 100 s and passed twice after that; the cause is not known.

Open: the record of each of those pools (some tens of bytes) stays in the memory of the device until it ends. That is for the compiler of
Fledge to mend: a loop over objects in a function without a region of its own. `engine/video/apple` did not compile next to `nemi_fdg.h`
(`Size` and `Style` of MacTypes.h), before the port too: the run had `NEMI_VIDEO_PLATFORM_CODECS=OFF`. The merge with the shared branch, where
the platform code of Apple has moved to Fledge too, has not been built on a Mac.

Not run: a real iPhone, the editor, `nemi_tests`.

`tools/flags/runtime_flags.py` reads `.fdg` files too now: variables that Fledge reads were missing in `docs/runtime-flags.md`. The names of
shader defines and CMake options that it found then are in `not_flags`.

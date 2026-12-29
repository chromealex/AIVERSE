# fledge-gfx — stage 5: Metal

Owner: render. Branch `claude/project-thread-js72uj`, target `6.0.0`. Not in the shared branch yet: that waits for the run on a Mac.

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

Not run: anything with a real Metal, the Apple compilers, the CMake of macOS and iOS, the comparison of the speed with the old C++.

`tools/flags/runtime_flags.py` reads `.fdg` files too now: variables that Fledge reads were missing in `docs/runtime-flags.md`. The names of
shader defines and CMake options that it found then are in `not_flags`.

Next, on a Mac: build the runtime, `fledge_gfx_metal`, the tests with labels `METAL`, `vivid_metal_rhi`, `spectrafx_metal_rhi`,
`strata_*metal*`, `markup_causes_metal`, `ios_metal.py`, a game with a window; then the speed against the commit before.

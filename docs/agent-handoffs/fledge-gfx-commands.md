# fledge-gfx — stage 9: draws from Fledge without a call of C++ each

Owner: render. Branch `claude/project-thread-js72uj`, into `claude/project-thread-85kgdi`, target `6.0.0`.

`engine/fledge/gpu_list.fdg` writes what a pass sets and draws straight into the list of commands of a backend
(`engine/gfx/fledge/Commands.h`), which `Device::commandList()` gives to `DeviceDoor`. `gpu_draw.fdg` uses it and asks the device in C++
only if the list is full or the backend keeps the command for itself, so modules that draw stay as they are. Vulkan takes all nine commands,
Direct3D all but indexed draws. The numbers of the Direct3D list are those of Vulkan now. A device without a list works as before.

Four operations take 12 to 13.7 ns from Fledge and 13.0 to 13.5 ns from C++; 17.7 ns before. On a device without a list, such as the GL one in C++, it is
20.5 against 5.8 ns, until that backend is in Fledge too.

Run on Linux x64, GCC 13, Release, software Vulkan: `fledge_gpu_door`, `fledge_gfx_vulkan`, `vulkan_backend` and `fledge_gpu_shares` pass.
300 random passes of `tests/fledge/gpu_door.cpp` leave the same commands and bytes as the C++ calls. Under Wine: `direct3d_rhi` and
`direct3d_device` with Direct3D 9 and 11, and 200 random scenes give the same pictures and messages as the C++ before the port;
`direct3d_device` with Direct3D 11 fails as with the old C++, for want of a shader compiler in Wine that takes its shader.
Not run: macOS, Windows, Android, the whole suite.

Metal on this branch gives its list too, without uniforms: it keeps the address of those in the first slot. Not run, it needs a Mac.

Next: the lists of GLES/WebGL and WebGPU when they land.

Later, after the C of the library was cut into units: with GCC the units were slower and larger, as GCC takes no `noinline` beside
`gnu_inline` and put the text of a panic into every function with a check. `tools/fledge/units.py` writes that line so that each unit has
one copy (Fledge 114 does the same in the compiler). All units together: 30.3 to 22.2 MB of code; four operations 15.4 to 13.5 ns. Clang was
not affected. `demos/liqua-optics` and `demos/physical-sky-mobile` compile the units through `tools/fledge/object.sh`.

## Passes of Vulkan in the list

- The end of a pass is command `END_PASS` of the list; the begin of a pass and the end of a frame take the list along in their own
  call. Pictures that were read are only asked for if somebody waits for one.
- Checked on lavapipe with Fledge 004810e0fb: `fledge_gpu_door`, `fledge_gpu_shares`, `fledge_gfx_vulkan`, `vulkan_backend` pass. Instructions per
  change of the target: 59459, C++ 59651; per empty frame: 127720, C++ 127160. Not run on a real GPU or a phone.
- Speeding up what is still slower comes at the end of the port (decision of the owner, 2026-12-29); the measurements stay in docs/fledge/gfx.md.

## Memory functions of C on the web

`extern fn … = "memcpy"` with a size of type `long` is another function type than that of C on 32 bits. ARM does not mind, but WebAssembly
stops at such a call: glTF files, archives of the horizon and meshes of houses would have. `tools/fledge/generate.py` now writes the right type.
Checked with Emscripten 6.0.13: the linker has no more warnings about it. Not run: a whole game in a browser.

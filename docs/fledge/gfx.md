# Fledge in the engine: gfx

Code: `engine/gfx` and the C++ of `engine/compute`; the shaders are with [render](render.md). Rules: [Fledge in the engine](../fledge-in-engine.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| Shaders of the engine as text for Vulkan and WebGPU: bindings, `main()` with the depth of Vulkan, inputs of four bytes, the hash | `engine/fledge/glsl_text.fdg` | C++ of `engine/gfx/vulkan/VkGlslText.cpp` |
| Vulkan device: instance, device, window, memory, buffers, textures, pipelines, draws, compute, ray tracing, reads, times | `engine/gfx/fledge/vulkan/*.fdg` over `vk` of Fledge | C++ of `engine/gfx/vulkan/` (12 files) |
| GLSL to SPIR-V with glslang: programs, compute shaders, files of compiled ones, recordings | `engine/gfx/fledge/vulkan/shaders.fdg` over the C interface of glslang | C++ of `engine/gfx/vulkan/VkShaderCompiler.cpp` |
| Virtual textures: slots of the atlas and the page table, mip levels of a page, which pages to load, reading what the GPU asks for, archives of pages on disk and their manifests; levels of a streamed texture | `engine/fledge/{virtual_pages,page_mips,virtual_prefetch,page_archive,page_store,texture_residency}.fdg` | C++ in 9 headers `engine/gfx/VirtualTexture*.h`, `TextureMipResidency.h` |
| Direct3D 11 and 9: device, window, target, resources, draws, reads | `engine/gfx/d3d/fledge/direct3d/*.fdg` over `com` of Fledge | C++ of `engine/gfx/d3d/` |
| OpenGL: GLES 3, WebGL 2 and desktop OpenGL 3.3: resources, programs and their builds, draws, compute, reads, times | `engine/gfx/gl/fledge/opengl/*.fdg` over `gl` of Fledge | C++ of `engine/gfx/gl/{GfxGL.cpp,GlesComputeRuntime.h}` |
| Streaming of textures and pages: what waits, budgets of a frame, files that threads read, prefetching; pictures to draw into and what the GPU asks for | `engine/fledge/{texture_stream,texture_levels,texture_layout,page_stream,page_files,page_loader,page_places,stream_object,page_feedback,feedback_object,gpu_targets}.fdg` | C++ in `engine/gfx/{TextureStreaming,TextureResidentStreamer,RenderTargetSet}.h` and `VirtualTexture{Streamer,FileStreamer,DiskQueue,FeedbackPass,FeedbackRuntime,PrefetchAdapter}.h` |
| WebGPU for the web build: device, pack of WGSL shaders, resources, pipelines, draws, compute, reads, times | `engine/gfx/webgpu/fledge/web/*.fdg` over `webgpu` of Fledge, `engine/fledge/wgsl_pack.fdg` | C++ of `engine/gfx/webgpu/{GfxWebGPU.cpp,WgslPack.h}` |
| Metal device: window, buffers, textures, pipelines, draws, indirect draws from the CPU and the GPU, mesh shaders, compute, ray tracing, reads, times | `engine/gfx/metal/fledge/metal/*.fdg` over `objc` of Fledge | `engine/gfx/metal/GfxMetal.mm`, `MetalRayTracing.h` |
| Backend without a GPU: triangles, texture filters, blending, depth | `engine/gfx/cpu/fledge/*.fdg` | C++ of `engine/gfx/cpu/` |
| Where algorithms run, on the CPU or the GPU: budgets, switches, averages of the profiler | `engine/fledge/compute_policy.fdg` | C++ in `engine/compute/{ComputePolicy,ComputeProfile,ComputeRuntime}.h` |
| What the users of one device share: memory that is waited for, work in the background and for a picture, GPU times for each client | `engine/fledge/{gpu_budget,gpu_times}.fdg` | C++ of `engine/gfx/{GpuAllocationBudget,GpuBackgroundWorkBudget,GpuPresentationWorkBudget,GpuTimingRouter}.h` |
| Which GPU to draw on, what the name of a GPU says, the reports of the twin bench and of the compute profiler | `engine/fledge/{gpu_choice,twin_report,compute_report}.fdg` | C++ of `engine/gfx/{GpuPreference,GpuTier}.h`, `engine/compute/{TwinBench,ComputeReport}.h`, `apps/twinbench/TwinBenchReport.h` |
| Radix sort on the GPU: its plan and its passes | `engine/fledge/gpu_sort.fdg` | C++ of `engine/spatial/GpuRadixSort.h` |

`engine/gfx/fledge` is a Fledge library of its own, `nemi_gfx_fdg`: its state lives as long as the device, not as long as a call. One call
opens the device and gives back a function; every operation goes through it with a number of `GfxOp`. `VulkanDevice.cpp` is the
`gfx::Device` for callers in C++ and goes when they do. Direct3D (`nemi_d3d_fdg`, `Direct3DDevice.cpp`) and the CPU backend
(`nemi_cpu_fdg`, `CpuDevice.cpp`) are made the same way, and so is OpenGL (`nemi_gl_fdg`, `OpenGLDevice.cpp`, CMake target `nemi_gfx_gl`),
which also exists for 32 bits and WebAssembly, and WebGPU (`nemi_webgpu_fdg`,
`WebGPUDevice.cpp`, target `nemi_gfx_webgpu`), which exists only for WebAssembly. The names of the Windows SDK for Direct3D come from `bind.sh` in its directory.
Metal (`nemi_metal_fdg`, `MetalDevice.mm`) sends its messages with `metal/api.c`, which `bind.py` makes from `messages.txt`: a call of
`objc_msgSend` with fixed types for each message. `metal/assets.fdg` has the shaders and the archive of pipelines that were compiled before. It writes pipelines, textures, uniforms, buffers and draws into a list and sends
that with one call, before any other operation or when the list is full: a call into Fledge costs more than most of them.
`shaders.fdg` is a function for the whole program, as programs are compiled by threads: what these share is memory of C behind a mutex.

## A graphics device for code in Fledge

`engine/fledge/gpu.fdg` (buffers, computing, reads, frames, facts about the device, times), `gpu_draw.fdg` (textures, samplers, shaders,
pipelines, passes, draws), `gpu_rays.fdg` (ray tracing, tables of textures) and `gpu_trace.fdg` (times of passes, counters, the native
Vulkan) have every operation of `gfx::Device` under its name. What an operation does is written at the class in `engine/gfx/Gfx.h`.

- An export takes `door: ptr`; the C++ that calls it has `gfx::DeviceDoor door(device);` (`engine/compute/fledge/DeviceDoor.h`) and gives
  `door.door()`. Keep the object as long as reads that take some frames are open: their tickets belong to it.
- `engine/fledge/gpu_sort.fdg` is an example with computing, `gpu_check.fdg` one with a target, a texture, a pipeline and a read.
- Do not name a parameter or a variable `gpu` in a file with `use gpu`.
- What a pass sets and draws (viewport, scissor, pipeline, buffers, textures, uniforms, draws) goes straight into the list of the backend
  (`gpu_list.fdg`), without a call of C++. A backend gives its list with `Device::commandList()` and says with bits which commands may go
  there; for all others, and when the list is full, the door calls the device. The layout of the list stands in `Commands.h` and in
  `gpu_list.fdg`: change both. Vulkan, Direct3D and Metal give theirs; Direct3D keeps
  indexed draws, as it looks at their instances first, and Metal uniforms, of which it keeps an address.

## Measurements and differences

Milliseconds on one core of an x64 Linux machine, `-O2` for the C++ and the release C of Fledge, the best of three.

| Part | C++ | Fledge |
| --- | --- | --- |
| Text of 72 files with shaders, 4.5 MB, to GLSL 4.50 | 12.7 | 13.0 |
| Hash of the same text | 5.9 | 5.8 |
| 173 compute shaders that were compiled before, from their files | 414 (compiled again) | 17 |
| 40 programs from their files | 3.0 | 3.1 |

Vulkan, instructions per operation with those of the driver (lavapipe, callgrind; times of so short calls are noise on a shared machine):

| Operation | C++ | Fledge |
| --- | --- | --- |
| Empty frame | 127160 | 127720 |
| Change of the render target with an empty pass | 59651 | 59459 |

These need `vk.reset` of [Fledge 81](https://github.com/chromealex/fledge/pull/81); before it a call that fills structs clears 64 KB more.
Nanoseconds per operation, two runs each on a machine with other work:

| Operation | C++ | Fledge |
| --- | --- | --- |
| Draw | 280, 298 | 229, 236 |
| Draw with new uniforms of 64 bytes | 429, 506 | 249, 274 |
| Draw with new uniforms and another texture | 4857, 6306 | 5740, 5785 |
| Draw with everything new | 6054, 7070 | 5881, 6141 |
| Scissor and viewport | 1593, 1619 | 391, 459 |
| `setUniforms` alone | 25, 28 | 8 |
| `setTexture` alone | 3 | 3 |
| `updateBuffer` of 64 bytes, one after another in a buffer | 12 | 9 |
| `updateBuffer` of 64 bytes, anywhere | 12 | 12 |

Sets and draws go into a list (`engine/gfx/fledge/Commands.h`); a texture or uniforms set again before a draw take the place of the ones
before. Up to 4 KB of `updateBuffer` go into the list too, and a write that goes on where the one before ended becomes part of it.

Direct3D, MinGW build under Wine, nanoseconds unless it says something else. There a call into Fledge costs 0.2 microseconds, since GCC
for Windows looks up every variable of a thread with a function, so sets, draws and small writes go through the list too:

| Operation | 11, C++ | 11, Fledge | 9, C++ | 9, Fledge |
| --- | --- | --- | --- | --- |
| Draw | 166 | 154 | 352 | 296 |
| `setTexture` alone | 245 | 3 | 130 | 2 |
| `setUniforms` alone | 850 | 19 | 75 | 18 |
| `setPipeline` | 255 | 255 | 320 | 147 |
| Draw with everything new | 1580 | 1400 | 1600 | 1300 |
| `updateBuffer`, small | 10 | 17 | 10 | 18 |
| The same and a draw | | | 41000 | 18800 |
| Empty frame | 600 | 700 | 700 | 800 |
| Read of 1024x1024, ms | 3.7 | 2.3 | | |

Metal, nanoseconds of the CPU per operation with a pretended Metal that does nothing, on an x64 Linux machine. The old C++ does not build
there; both are to be compared on a Mac:

| Operation | Fledge |
| --- | --- |
| Draw | 9.8 |
| Draw with new uniforms of 256 bytes | 27 |
| Draw with another pipeline, two textures and two sets of uniforms | 68 |
| `updateBuffer` of 64 bytes | 6 |
| Empty frame | 162 |
| Pass on another target | 160 |

Backend without a GPU, one core of an x64 Linux machine:

| Operation | C++ | Fledge |
| --- | --- | --- |
| Clear 1280x720, ms | 0.535 | 0.352 |
| Clear 1280x720 and read the picture, ms | 0.92 | 0.93 |
| 20000 small triangles, ms | 17.2 | 14.0 |
| 300 large triangles, ms | 82.5 | 46.4 |
| The same with blending, ms | 158 | 95 |
| The same with a texture, ms | 190 | 167 |
| `setViewport`, ns | 6.7 | 2.0 |

OpenGL ES 3.2, microseconds of the CPU per draw on llvmpipe (`NEMI_GL_BENCH=20000`, best of 5, four runs in turn):

| Draw | C++ | Fledge |
| --- | --- | --- |
| The same uniforms every time | 0.46 | 0.46 |
| Other uniforms every time | 9.0 to 9.9 | 8.8 to 9.0 |

Virtual textures, microseconds, with the calls of Fledge 89 (before it a call costs 12 ns more):

| Operation | C++ | Fledge |
| --- | --- | --- |
| The slot of a tile that is there | 0.037 | 0.016 |
| The slot of a tile or of a coarser one | 0.103 | 0.056 |
| Reserve and complete a page | 0.868 | 0.881 |
| Table after one new page | 7.0 | 3.0 |
| Whole table | 1706 | 232 |
| Mip levels of a page, sRGB | 915 | 213 |
| Mip levels of a page, linear | 228 | 85 |
| File of pages of a picture 1024x1024 | 22640 | 18047 |
| Pages for 64 regions | 2587 | 279 |
| Reading what the GPU asks for, 320x180 | 2430 | 113 |

Streaming, nanoseconds:

| Operation | C++ | Fledge |
| --- | --- | --- |
| 32 parts of 128x128, all uploaded | 167600 | 68600 |
| 32 parts of 8x8, all uploaded | 2420 to 2810 | 3000 |
| 16 new pages of 136x136 into the atlas | 107600 | 55700 |
| Files: 8 rectangles ahead of use | 57500 | 27200 |
| Files: a frame with nothing to do | 1190 | 241 |
| Marking a page as used | 31 | 42 |
| Whether a page is on its way | 1.4 | 11.7 |
| Opening and closing a queue | 97 | 250 |

Computing, with the whole catalogue of algorithms in the policy; and four operations (pipeline, vertices, uniforms, draw):

| Operation | C++ | Fledge |
| --- | --- | --- |
| `ComputeRuntime::frame`, microseconds | 16.9 | 4.3 |
| Four operations into the list of a backend, nanoseconds | 13.1 | 13.4 |
| The same on a device without a list | 5.8 | 20.5 |

What the users of a device share, nanoseconds, with the calls of the pinned version and of Fledge 89. Each is called a few times in a frame, and
nearly all of it is the call from C++, which goes when the callers are in Fledge:

| Operation | C++ | Fledge | Fledge 89 |
| --- | --- | --- | --- |
| GPU times of a frame for two clients | 117 | 255 | 150 |
| GPU times of two parts of a frame | 77 to 100 | 250 | 128 |
| Memory of two buffers, taken and given back | 34 | 147 | 67 |
| Work in the background | 0.3 | 24 | 11 |
| Work for a picture | 0.8 | 24 | 11 |

A call through the door costs 4 ns more than a virtual call in C++. A backend needs 230 ns and more for the same draw.

- Shader text: a declaration inside the brackets of a `layout(...)` that stands before `uniform`, which no compiler takes, made the C++
  repeat a piece of the text; now it is left alone. Inputs of bytes at both locations 1 and 1x are filled: the C++ took the name of the
  first for a part of the other. Everything else is the same byte for byte, so the packs of WebGPU stay valid.
- Vulkan on 32-bit processors: `vk` and `process` of Fledge are for 64 bits, so 32-bit Android opens no Vulkan device and takes OpenGL ES.
- Vulkan asks for version 1.2 of the API where the loader has it. Ray tracing needs a device of 1.2, which `VK_KHR_ray_query` devices are.
- Virtual textures: the results are the same, bit for bit, on random work (`tests/fledge/virtual_pages.cpp` has the hashes of the C++).
- Direct3D and the CPU backend: pictures and texts of errors are the same, bit for bit, on random frames (`tests/render/direct3d_random.cpp`
  and `tests/fledge/gfx_cpu.cpp` have the hashes of the C++). A texture, pipeline or render state that is set already is not set again.
- Metal: `tests/fledge/gfx_metal.cpp` reads pictures and buffers back from the GPU. A run of it needs a Mac.
- Direct3D is in Fledge for 64-bit Windows only, as `com` is; there is no build of the engine for 32-bit Windows.

- OpenGL: the 29 checks of GLES in the build give the same answers and pictures as with the C++. WebGL maps no buffers, so
  `OpenGLDevice.cpp` has empty `glMapBufferRange` and `glUnmapBuffer` for Emscripten, which has its own only with `-sFULL_ES3`.
- Archives of virtual textures: the names, manifests, pages and texts of errors are those of the C++, also for spoiled manifests; only the text for
  JSON that cannot be read and for errors of the disk says it in the words of Fledge.
- What the users of a device share gives the same as the C++ on 1500 random runs (`tests/fledge/gpu_shares.cpp` has its hashes). Counts of 2^63
  bytes and more are held at 2^63-1.
- The choice of a GPU and the twin bench give the same as the C++ on 20000 names with lists of GPUs and 400 reports (`tests/fledge/gpu_choice.cpp`).
  Numbers in the JSON have the same six digits but no exponent. Whether a name is of a weak phone: 74 ns, 120 before, a few times a frame.
- The report of the compute profiler is the same in 46 states of 12 random runs, and so are its errors. It takes 1.05 ms, 0.77 before, when the
  panel of Studio asks for it: half of that is reading the text again into `Json`, which goes when Studio takes the text.
- The policy of `engine/compute` chooses the same on 60 random runs of 1500 frames as the C++ did, 3840 switches among them.

GPU-TWIN: the CPU backend is itself the twin of what the GPU backends draw. For the rest none; text and calls of the driver run once per shader or draw and not over data that a shader could take. The table of pages is
what shaders read; the policy goes over the few hundred algorithms of the catalogue once per frame; who gets a slot depends on the order of the requests, and the levels of a page are made where the page is loaded.
SIMD: the search for words and the copies of text use the vector code of Fledge itself (`split`, slices). The CPU
backend has no vector code of its own, as before: its rows are plain loops over flat arrays, faster than those of the C++.

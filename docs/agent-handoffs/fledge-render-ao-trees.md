# fledge-render — trees for shadows in corners

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-shadow-pages.md and fledge-render-lamps-ao-memory.md.

- `ao_build.fdg`: rows and dispatches of the kernels. `ao_scratch.fdg`: three rooms to sort in, three readings of how good trees are.
  `ao_meshes.fdg`: `HybridAoGpuGeometryOwner`. `ao_regions.fdg`: `HybridAoRegionalOwner`.
- `engine/render/fledge/AoTrees.cpp` is what is left between the headers and Fledge; the state lives in arrays of C++ there.
- A slice `xs[a..b]` is a copy in Fledge: the three lists of free pieces are three arrays for that reason.
- Next: the rest of LUMA for corners (`LumaWeaveHybridAoGeometryRing.h`, `SoftwareTrace`, `Composite`, `Temporal`, `NativeOpaque*`), then `LumaWeavePostProcess.h`.

Compared with the C++ before, on random scenes: the same calls of the device and the same answers, with GCC and with Clang. Digests: tests/fledge/ao_trees.cpp.
tests/render/lumaweave_hybrid_ao_gpu_layout.cpp, unchanged: 12439 of 12439 checks. Slower by 20 to 25 % on the processor: docs/fledge/render.md.

RUN: cloud Linux x64, the two tests above against a partial build, syntax check of the files that use the changed headers.
NOT RUN: the full build of the engine, a real graphics card, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.

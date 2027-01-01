# fledge-render — light that comes back from walls while it changes

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-baked-light.md.

- `gi_lattice.fdg`: which probes are worked out next, moving the grid, what a change of the world touches.
- `gi_bounce.fdg`: rays of a probe, lamps and sky, what a point gets, the layers of light put together.
- `gi_tree.fdg`: trees over pieces of a world and for the card, rays through them, their checks, boxes level by level, what the grid can reach.
- `gi_pages.fdg`: where the pieces of a world lie in the buffers of the card and what of them changed.
- C++ that is left: `engine/render/fledge/{GiLattice,GiBounce,GiTree,GiPages}.cpp` hand the numbers over.
- Not here yet: `GiMain{Cpu,Gpu}Bridge.h`, `GiGpuSmallScene.h`, `GiDynamicProbeTexture.h`, `GiGpuCasterRefitMetal.h` (calls of the graphics device);
  `GiModelGeometry.h`, `GiCpuAlphaVisibility.h` and `GiGpu*Batch.h`, which go together with LUMA.
- Next: LUMA (`Luma*.h`).

Compared with the C++ before: equal bit for bit on 316 MB of numbers with Clang and GCC; digests: tests/fledge/probe_light.cpp. Speeds:
docs/fledge/render.md.

Linux, GCC, software drivers (GLES and Vulkan): 66 tests of light, GI, LUMA and the render passes pass; two of them open a window and were run with a
virtual display. `nemi_tests`: 280951 checks, 0 failed. `nemi_gameplay_tests` passed. Layers: 0 inversions.
What is slower than before stands in docs/fledge/render.md; it is made faster after the port and before 6.0.0 (decision of the owner, 2026-12-29).
NOT RUN: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly; a picture of the renderbench with a graphics card.

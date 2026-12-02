# TerraWeave Geometry Clipmap — stage 3 handoff

Branch: feature/terraweave-geometry-clipmap-20261130

## Implementation commits

- c3502436b493bb15e1673b50b627be765ea2c9fa — GeometryClipmapDrawData.h, draw ABI and morph reference.
- cb662d4442789f9935ab39ee1858fc7b31805163 — GeometryClipmapGpuShaders.h, GLSL/MSL displacement and depth.
- 9d993cf329334128a5daaa2bf4ab148a6d482cb5 — GeometryClipmapGpuRenderer.h, immutable buffers and bounded fence-safe atlas owner.
- 82ba9a9af6d04dfe1ea08b7e725c91ba767f3ce1 and e684793235062f6977cf40b39d564dabd1cc2aae — integer rebased seam coordinates and validated plan topology.
- 31186655c4f61990822fee415fb6cde67a02f906 — GPU lease validation.
- 34b9fc32f9e3b7ae74e9865a431b7602da421c2e — GeometryClipmapRenderer3DBridge.h, native diagnostic callbacks.
- 46fc186f3fe0f6bb9decbd9a66cba183d848f427 — tests/geometry_clipmap_gpu_test.cpp.
- b50914b8cef6606321af1a439d658e8c61959616 — CMake test registration.
- fd050d2dc9aa04cf1d35146a700159db57f10f02 and daf93cb669aa0f5b5e4efc15595bc24e496a590a — API docs and skill.

## Scope

Opt-in diagnostic native RHI draws: shared immutable topology, R32F
height texture arrays, camera-relative integer centimetre coordinates,
spatial outer-band coarse-triangle morph, same vertex displacement for
colour and depth, opaque/sun depth Renderer3D callbacks. Atlas reuse is
guarded by actual submission/completion fences and retained CPU leases;
the existing Device allocation ledger is used. No new terrain authority,
physics change, default switch or production PBR/GI/RT/motion parity.
Temporal snap continuity, all LENS capture/replay paths and shader platform
compatibility need validation. Explicit shutdown is required.

## Verification

Independent JS reference checked 270 camera/configuration combinations
and 273,240 shared boundary samples, including negative camera snaps and
inner/outer morph rules. This does not execute the C++ or GPU shaders.
Native CMake/CTest, Metal/Vulkan/GL/GLES shader compile, mock RHI CTest,
real GPU frames, catalog and feature gates: NOT RUN.
No performance measurements or hardware acceptance. No main merge.

## Next

Stage 4: conservative per-view coverage routing. A full clipmap rectangle
may replace only an exactly covered, regular heightfield domain; keep
flat quads, holes/cave-cut surfaces, STRATA and authored geometry with
their original owners. No overlapping draws, uncertified boundary seams
or silent loss of other passes. Existing renderer remains default until
production parity. For actual mixed coverage inside a clipmap ring,
introduce mask/transition topology with explicit seam validation later.

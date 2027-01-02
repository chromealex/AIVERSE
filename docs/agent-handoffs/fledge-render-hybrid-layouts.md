# LumaWeave hybrid buffer layouts · 2026-12-29

Implementation 6d4a2bedfd.

Started from `43bfdc4150`. The branch tracker previously reported 31.3% switched and 55.4% written.
Removed the unused record declarations in three headers under `engine/render`,
`LumaWeaveHybridLightingResolver.h`, `LumaWeaveHybridSdfLightingResolve.h` and
`LumaWeaveHybridSdfGpuVolumeTrace.h`. The only outside include was in
`LumaWeaveHybridLightingDispatch.h`. No functions or dispatch code were removed.
The active definitions are in `engine/compute/shaders/{field_trace,mixed_rays}.fdg`.

## Reference

Before removal a small C++ probe included the original chain and measured sizeof, alignof and
offsetof with the configured mixed-light flags. All alignments were 16. The following rows
give each old record, its actual shader counterpart, byte width and member offsets.

| C++ | Fledge | Bytes | Offsets |
| --- | --- | ---: | --- |
| HybridLightingInput | mixed_rays.Lit | 64 | 0, 16, 32, 48 |
| HybridLightingOutput | mixed_rays.LitOut | 32 | 0, 16 |
| SdfLightingEvidence | field_trace.Answer | 32 | 0, 16 |
| SdfVolumeGpuRay | field_trace.Ray | 32 | 0, 16 |
| SdfVolumeGpuHit | field_trace.Hit | 32 | 0, 16 |
| SdfVolumeGpuTraceParams | field_trace.Volume | 64 | 0, 16, 32, 48 |

## Checks

* `python3 tests/render/luma_hybrid_layouts.py` checked six declarations in the pinned
  compiler's Metal output. Every member is a full four-lane vector.
* `python3 tools/fledge/kernel_tests.py --check hybrid_layouts` passed 6/6 including imports.
  `tests/fledge/kernels/hybrid_layouts.fdg` checks that an unrefined hit stays unknown
  through evidence conversion and lighting falls back to the cache. Recorded CPU results
  in `tests/fledge/kernels/recorded/hybrid_layouts.txt` for the existing GPU runner.
* After removing the include, 17 translation units passed Clang syntax checking with
  the existing CMake target flags. The compilation database only had Box3D C files.
  Used the C++ compiler, defines, includes and flags from build.make and flags.make.
  Checked AoFrames, AoHardware, AoPolicy, AoRanges, AoSources, AoTrees, MixedRays,
  AoCapture, Renderer3DRayTracing, the six mixed-light and AO Fledge tests, the AO
  geometry cooker and GPU layout tests. No shared CMake invocation.
* The existing f32 rounding warning in mixed_rays remains. No shader code changed.
  Next run the recorded cases on GPU and the full merged build. Neither ran here.

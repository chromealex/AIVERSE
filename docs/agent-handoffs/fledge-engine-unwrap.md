# fledge-engine — stage 2: the unwrap

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-initial.md.

- `engine/fledge/MeshUnwrap.h` lays meshes flat with Fledge's package `unwrap`. The light baker
  (`engine/bake/LightmapUnwrap.cpp`) and the `unwrap` modifier (`libraries/modeling/MeshOps.cpp`) use it.
  `third_party/xatlas` and `nemi_xatlas` are gone.
- `unwrap` in modeling no longer depends on the build options.

Results (Linux container):

- 240 runs on random meshes, with the options of the baker and of the modifier: the same bits as xatlas, once -0.0 in the
  input is 0.0; xatlas does not join such points, the port does. The port took about 0.6 of the time.
- xatlas gives other last bits for bent charts with another C library. The package now computes these functions in f64;
  then glibc, musl, MinGW (Wine) and WebAssembly give the same numbers, which differ from xatlas on Linux in the last bits.
- `nemi_mesh_reduce_tests` and `nemi_mesh_unwrap_tests`: OK as Windows programs with the DLL under Wine and as
  WebAssembly with the SDK and flags of the engine (6.0.13, LTO, SIMD).
- Tests of STRATA, modeling and the light baker on this commit: NOT RUN yet, the build is under way.

Next: fonts, zstd, navigation, spatial indexes.

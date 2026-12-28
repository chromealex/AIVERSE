# fledge-engine — stage 41: noise from the package

Owner: engine. Branch `claude/project-thread-85kgdi`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-packages.md. Stage 39
of `feature/aiv600_fledge_engine` (distances and light probes of LumaWeave) and `6.0.0` at a9a3b3ab are merged in.

- Package `noise` of Fledge took the place of `Noise.h`, `NoiseBatch.h` and `NoiseSimd.h`. C++ callers (displacement and noise
  fields of the modeling library, the GPU twin with its checks, the twin bench) use `engine/fledge/Noise.h`.
- `tests/libraries/noise_tests.cpp`, `noise_simd_tests.inc` and `noise_benchmark.cpp` went with the code. The batch interface with
  separate axes and its SIMD had no caller but those tests.
- One difference: simplex noise with periods has no result now. The C++ ignored the periods in a direct call and rejected them
  in a batch.
- A second type `Vec` renamed the one of `unwrap` in the generated header (`unwrap_Vec`).

Results (Linux container):

- The C++ before and the package on the same input: nine kinds with 960000 points each and the plain call with as many, no difference
  but the one above. `tests/fledge/noise.cpp` records 7200 points of each, the same on x64 and in WebAssembly.
- Nanoseconds before and now: one value 69 and 153, four octaves in space 823 and 1050.
- GPU twins on lavapipe (software Vulkan): all pass, noise bit-identical; twin bench exit 0.
- CTest 13 of 13: `fledge_noise`, `fledge_grid`, `fledge_mesh_unwrap`, `compute_policy`, `compute_profile`, `nemi_library_tests`
  and the modeling tests mesh_ops, parts, surface, sculpt, texture_bake, fur, authoring. The other modeling tests were not built.

NOT RUN: the whole suite, GLES, Metal, Studio, the engine in WebAssembly, MSVC, macOS, iOS, Android.

Next: `bignum` for `strategy/BigNumber.h`, then `spatial` and `navigation`.

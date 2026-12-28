# fledge-sim — stage 2: destruction

Owner: engine. Branch `claude/project-thread-gwrynk`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/sim.md.

- In Fledge now: the tick of debris and the damage of a blast (`rubble.fdg`), loads and bending (`bearing.fdg`), the split of a part and the
  solids of its pieces (`splinters.fdg`). The C++ of these is deleted; `Debris.h`, `Load.h`, `Split.h` and `Shards.h` hold the types and call
  `engine/fledge/Rubble.h`.
- The load stage of `Destruction.h` asks once for all shares of a graph (`loadShares`) instead of once for each pair of chunks.
- Still C++, as they stand on the ECS: the systems in `Destruction.h`, `Asset.h`, `Adapters.h`, `Net.h`, `Preview.h`, `DestructionDebris.h`, `Gpu*.h`.

Results (Linux container, x64, GCC):

- Old against new side by side with random input, three seeds, equal to the bit: about 9300 ticks of debris for each seed, blasts, loads, shares, bending,
  splits, about 19000 faces of solids for each seed. `tests/fledge/rubble.cpp` keeps digests of the old C++.
- CTest passes, after a merge with the shared branch: 47 `fledge_*` tests and all destruction tests (10). Not built here: the 6 tests of texture and model files, which are of another area.
- `nemi_compute_gpu_vulkan` (Lavapipe) and `nemi_compute_gpu_gles` (Mesa): all twins pass, destruction to the bit.

NOT RUN: the whole suite, Metal, WebAssembly, MSVC, macOS, iOS, Android.

For the next one: an error inside Fledge that was called from C++ leaves the outputs as they were and says nothing. Register
`nemi_fdg_on_error` while you look for one.

Next: PHYSIS (climate, snow, disasters, storms), then mechanics.

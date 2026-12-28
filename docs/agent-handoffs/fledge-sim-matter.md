# fledge-sim — stage 1: heat, soft ground, liquids and cloth

Owner: engine. Branch `claude/project-thread-gwrynk`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/sim.md.

- In Fledge now: heat with phases, soft ground, soft bodies, LIQUA (particles, lattice with smoke, FLIP and APIC, surface) and the cloth
  solver. Their C++ and the SIMD kernels for them are deleted. Saved games open as before.
- `engine/fledge/space.fdg` is new: vectors in space over `real.Real`. `real.fdg` got `minus`.
- `tools/fledge/generate.py` marks the condition of the fast copy of a loop as likely, else GCC makes no SIMD of it. This changes the C
  of all areas, not what it computes.

Results (Linux container, x64, GCC):

- Old against new C++ side by side with random input, equal to the bit: heat 32000 steps, ground, soft bodies, particles, lattice, FLIP and
  APIC with both numbers, 580 surfaces, cloth 10800 steps. `tests/fledge/{heat,soft_ground,liquid,cloth}.cpp` keep digests of the old C++.
- CTest passes: `fledge_heat`, `fledge_soft_ground`, `fledge_liquid`, `fledge_cloth`, `heat_field`, `heat_map`, `melting_demo`, `soft_ground`,
  `soft_body`, `soft_ground_demo`, `ground_map`, `liqua_cpu`, `liqua_mesh`, `liqua_lattice`, `liqua_flip`, `liqua_ecs`, `liqua_nereid`, `liqua_data`,
  `liqua_render_vulkan`, `liqua_render_gles`, `liqua_gamecore`.
- The five programs in `tests/cloth` (`tests`, `sleep`, `lod`, `gpu`, `render`) pass, built by hand without CMake.
- `nemi_compute_gpu_vulkan` (Lavapipe) and `nemi_compute_gpu_gles` (Mesa): all twins pass.

NOT RUN: `cloth_gpu_parity_*`, `liqua_game_view`, `liqua_mcp`, `heat_mcp`, the LIQUA test with Box3D (not in this build), the whole suite, Metal,
WebAssembly, MSVC, macOS, iOS, Android.

Speed, second round (2026-12-28): heat is faster than the C++ now (conduct 0.83 ms against 0.95, settle 0.6 against 1.23 on 96x32x96 cells), the
ground is equal to its SSE2 code (0.55 ms against 0.59 on 512x512 cells). The loops had no SIMD (too many arrays in one loop, reads inside of
`unchecked`), large work arrays came from the system at every call, and cells were looked at one by one where whole rows do. The old AVX2 code of the
ground took 0.28 ms: that needs `fledge build --wide` (https://github.com/chromealex/fledge/pull/77), with which the new code takes 0.30 ms.
Checked against the C++ with random fields: 18000 steps of heat, 21000 steps of the ground, equal to the bit.

Third round: FLIP and APIC are as fast as before or faster, soft bodies 1.1 times slower (1.05 with https://github.com/chromealex/fledge/pull/80).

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

Slower than before: conduction of heat (1.6 to 2 times), a step of the ground (1.4 to 3), FLIP and APIC (1.2 to 1.7).

Seen: `engine/cloth/Volume.{h,cpp}` with its two `.inc` files and the Metal header has no caller, test or document here. Not touched;
the owner decides whether it is moved or deleted.

Next: destruction (`Split.h`, `Load.h`, `Debris.h`, `Shards.h`), then mechanics and PHYSIS. What stands on the ECS (`LiquaZone.h`,
`LiquaFlood.h`, `LiquaNereid.h`, batches and far cloths) waits for the core of the simulation.

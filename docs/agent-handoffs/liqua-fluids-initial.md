# liqua-fluids — F0/F1 handoff

Owner: physics/liqua (thread "Объёмные жидкости")
Branch: claude/project-thread-tf8bqe
Roadmap: physics/liqua-volumetric-liquids in-progress, target 4.2.0 (landed in main e4aee726).

## F1: CPU reference solver (stage commit 68ed51c2)
- `engine/fluid/Liqua.h`: `BasicLiquaSolver<S>` (Fixed or FloatReal), `LiquaSolver = BasicLiquaSolver<Real>`;
  Position Based Fluids in kernel units, neighbour lists from SPATIUM `gpuNeighborReference`.
- `engine/fluid/CMakeLists.txt`: INTERFACE target `aiverse_fluid`, CTest `liqua_cpu`.
- `docs/agents/liqua.md` area rules, routed from AGENTS.md.

Tests: `ninja aiverse_liqua_tests && ctest -R liqua_cpu` on Linux x86_64 GCC, Release: passed (2.2 s). Output
(fixed): rest n=288 maxSpeed 1.58 maxDensity 1.015; dam n=320 meanY 2.50->0.44 maxX 1.75->7.75. Float numbers
within 1% of fixed. Mac/Android NOT RUN.

Next: F2 GPU twin `engine/fluid/GpuLiqua.h` (one shader body, shared real scalar helper), catalog row,
compute runner parity.

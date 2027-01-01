# Recompute LIQUA availability when the match device changes
Simulation, claude/project-thread-85kgdi.
Implementation 71858147fd.


Compared GameCore::setCompute in engine/game/Avoidance.cpp and setLiquaCompute in GameCore.cpp with game/avoidance.fdg and game/game_core.fdg. LiquaGpuStep.h delegates to GpuLiqua.h and GpuNeighborGrid.h. Both check synchronous gpuKernelSupported(device, 4), which engine/spatial/fledge/BoxGpu.cpp implements through box_gpu.supported. Reuse that predicate once in liquid_gpu.fdg. The render device can serve resident ORCA without enabling synchronous liquid readback. The serial policy update has no SIMD work or simulation state.

Both new tests in match_compute_device_test.fdg failed before the change. The policy missed initial attachment and a renewal on the same device. Afterward python3 tools/fledge/module_tests.py match_compute_device passed. Fledge test including imports passed 155/155 fixed and 155/155 float with the existing pretended_gpu device. No hardware backend, rendering or performance claim. No new work per tick.

31.3% switched, 58.0% written. GameCore.h remains outside Ready. Next wire the live volume stepper and shutdown into the host and verify GPU batch readback and retry against CPU substeps.

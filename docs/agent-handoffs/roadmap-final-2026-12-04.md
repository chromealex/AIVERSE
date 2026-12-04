
## Regression scenarios • 2026-12-04

Head 9f6ffaf45d1864f3baff38fd9e305430b5ae8135

- tests/render/camera_behavior.cpp
- tests/terraweave_streaming_test.cpp
- tests/tools/test_warcraft3_native_world.py

Mac Debug builds of aiverse_tests, planar mirror, camera behavior, TerraWeave streaming and SpectraFX CPU/GPU parity completed. CTest camera_behavior and terraweave_streaming 2/2 passed with new scenarios, Metal validation spectrafx_cpu_gpu_parity and original terraweave_streaming 2/2 passed. Metal mirror on/off matched the two earlier Adreno captures at p99 (max byte difference 167). Studio npm run build and npm run test:web passed 323 tests. Python unittest discovery test_warcraft3*.py passed 29 tests including four synthetic native grids. No runtime change in this commit. Next run Mac quick and sanitized Studio, verify remaining hosts separately.

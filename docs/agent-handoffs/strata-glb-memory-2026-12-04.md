# GLB import memory · 2026-12-04

Code 09e3a3a0f3e6e73d449e901ec3cc7cf9b4929dec in engine/render/ModelGltf.cpp and tests/tests.cpp. No view outlives the caller's bytes. External and data URI buffers retain ownership. Earlier samplers copy independent mutable pixels and the last takes the original. No API, shader, format, asset, cooked key or resolution change at this stage.

Mac Debug aiverse_tests models_gl passed 44 checks across 6 cases, including mixed GLB buffer lifetime and sampler independence. CTest strata_cooked passed 1/1. Android Release built offline. SM-A057F with the same Loarre pack, prepared hierarchy and 1200x540 GLES path. Instrumented runs sampled getrusage at decode, mesh and upload boundaries plus Android VmHWM. Peak RSS 1379524 KiB before and 1167076 after. The maximum appeared at upload. The two clean runs used 1253332 and 1251820 KiB peak RSS, with 33.8 and 34.3 fps over 1200 frames after initial windows of 30.1 and 28.6. All four runs had 4 cooked observations, no fallbacks or failures. Temporary test package removed after checksum verification. See docs/evidence/strata-glb-device-20261204.json.

Next update measured roadmap, run broader model tests, shader and site checks and full Mac gate. No claim of sustained 30 fps or memory acceptance on every device.

---
name: nemi-cloth
description: Add Nemi XPBD visual cloth (flags, capes, curtains, sails) with the optional `NEMI::cloth` CPU solver and `NEMI::cloth_render` RHI view - pins, colliders, wind, sleep and LOD, CPU or GPU - without touching the simulation.
---

# Visual cloth (XPBD)

Use for presentation-only cloth. It never changes RTS/FPS simulation, checksums or saves, does not depend on Box3D
(`skills/gameplay/nemi-physics`) and is not wired into the client, editor, Lua or clothing import automatically -
the host (a native module or app) creates and steps it.

Authority: `docs/cloth.md`. Code: `engine/cloth/Cloth.h` (solver), `engine/cloth/ClothRender.h` (view),
`engine/cloth/ClothGpu.h` (GPU path: one kernel on Metal, Vulkan and GLES 3.1; checked against the CPU solver by
`cloth_gpu_parity_*`).

1. Configure with `-DNEMI_ENABLE_CLOTH=ON` in your own build tree (never the shared `build/`).
2. Link `NEMI::cloth` (+ `NEMI::cloth_render` for drawing); create cloths with pins and plane / sphere /
   capsule colliders, step them on the view clock, read positions for the mesh.
3. Use sleep and LOD for many objects; the persistent thread pool distributes whole cloths, results are bit-equal
   across worker counts.
4. Check: `ctest -R '^cloth_'` (pins, no penetration, no drift at rest, wind, stretch limit, thread equality),
   the demo `nemi_cloth_demo --objects 256 --cells 16 --workers 8`, `examples/cloth/run_bench.py`.

Verified: macOS arm64 CPU and GPU (previous Metal kernel); Linux GPU path on lavapipe (Vulkan) and llvmpipe (GLES).
Not verified: Windows, Android, iOS, web runtime (WebGL2 has no compute: CPU path).

Workflow recipe over an existing engine module; no new library.

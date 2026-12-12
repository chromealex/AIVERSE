# Caverns GPU mesh for mobile GPUs, bit-identical (4.1.0) — handoff

Branch `claude/project-thread-cj6lt0` (after the 4.0 fallback squash, main 76fcc921). Lands in main after the 4.0
tag and an A05s run (user: GPU cave fix goes to 4.1).

- `engine/render/TerraWeaveCavernsGpuMesh.h` rebuilt:
  - `cavField`: int32 paths for the chance roll (2^32 % 1000 = 296), jitter, floor division, the Q16 projection
    (16-step division) and the final division by 2r; int64 fallback otherwise. Shared coordinate mixes per cell.
  - Kernels: Points, Grid (window), Count, EdgeMask (per node, 7 directions), EdgeVerts (per crossing edge,
    window; position, tie flag, integer gradient), Emit (per cube, references only). Max 4 buffers (GLES).
  - Host: `gpuCaveEdgeTable`, `gpuCaveCompact(field|settings, key, resolution, spacing, edges, tris, total, &ties)`,
    `kGridPassSamples` 8192, `kEdgePassVertices` 2048, `passCount`. `meshSupported` = `supported` again (no Adreno
    exclusion) — confirm on the A05s before landing.
- `engine/world/TerraWeaveCavernsMesh.h`: `kCaveCorners`, `kCaveTetra`, `caveMeshVertex`, `caveEdgeVertex`,
  `caveFacetDegenerate` extracted from `generateCaveMeshSampled` (no behaviour change).
- `tests/render/compute_gpu_cave_fixture.h`: mesh compared with memcmp per vertex; windows exercised; one-dispatch
  32^3 chunk added; point field also beyond int32 on x / z; per-chunk timing printed.
- Catalog `caverns.mesh` BitExact; docs/compute-gpu.md, docs/agents/caverns.md, caverns skill, feature manifest note.

Tests (real, Linux):
- `aiverse_compute_gpu_vulkan` lavapipe PASS (all twins). Cave part alone: old 101.7 s, new 4.5 s (one more chunk).
  Every sample, vertex and normal identical; 8,534 tie vertices finished on the CPU.
- `aiverse_compute_gpu_gles` llvmpipe (EGL_PLATFORM=surfaceless) PASS, whole runner 8.1 s.
- `terraweave_caverns_mesh_test`, `terraweave_caverns_entrances_test` PASS; FNV hash of 14 CPU chunks equal before
  and after the CPU extraction. `check_twin_catalog.py` OK, `check_feature.py` 0 errors.
NOT RUN: `compute_gpu_metal` (Mac; MSL never compiled here), Android A05s `compute_gpu_vulkan`.

Next: Mac Metal + A05s via coordinator; tune the window sizes from the phone timings; squash to main after 4.0 tag;
flip roadmap `terraweave/caverns-gpu-mobile` to done with a devlog entry.

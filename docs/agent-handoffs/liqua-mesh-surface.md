# LIQUA meshed surface

## F19 · plan · 2026-12-16
Branch claude/project-thread-tf8bqe at 3363bd11d4d14cfdd3bcfbf8a909afca459e58e2.
Implement opt-in anisotropic particle density and a bounded marching cubes
extractor. Compare CPU against Metal, validate Vulkan and GLES shaders.
Reuse render::MeshBuilder for mesh assembly. Keep existing splats until pass
integration is verified. Tests NOT RUN. See feature manifest for paths.

## F19 · 2026-12-16 · bounded mesh preview

Plan 1bad6a23e117d8040ea19a9cb085d4cc43a488e1.
Implementation 4f544f0cc1217a501560b3e6fcabb44cb9f81f96.
All paths in `docs/features/liqua-mesh-surface.json`. The two new native
headers are `engine/fluid/LiquaMesh.h` and `engine/fluid/GpuLiquaMesh.h`.
The velocity-dependent density kernel and marching cubes programs output
one shared vertex per crossed edge plus per-cell index lists. The table
is generated from outward-oriented cube faces. The mesh can be added to
the existing renderer via `LiquaMesh::append`. No simulation writeback.

- `tests/fluid/liqua_mesh_test.cpp` checked all 256 masks, rejected
  invalid budgets, verified one closed surface with outward normals and
  winding (350 vertices, 696 triangles, aspect 1.595), material selection
  and clearing after an empty frame. Standalone and CMake builds passed.
- `tests/render/compute_gpu_liqua_mesh_fixture.h` on Metal produced identical
  indices and 184 active vertices. Maximum sum of position and unit-normal
  errors 5.621e-6, below 2e-4. Two SPIR-V and two GLES 3.1 syntax checks
  passed. The combined fixture and CPU test compiled with strict warnings
  under both Real modes. No Vulkan or GLES device execution.
- `docs/evidence/liqua-mesh-f19-mac.json` ties seven CTests, narrow Metal
  fixtures, existing native StudioSession and MCP regressions and repository
  audits to this code commit. The shared catalog and fixture changed, so
  the FLIP/APIC, lattice and shallow-water manifests now use this run as
  their current report. Earlier stage evidence remains in history.

No Studio or MCP mesh setting, renderer pass changes, frame captures,
full Mac suite, CI or publication in this stage. Existing splats stay
the default. Next bin particles for large grids, integrate the device
buffers with scene submission and the water material, then verify colour,
depth, refraction, shadow and reflection passes on real devices.

## F20 · plan · Windows constexpr portability

Branch `claude/project-thread-tf8bqe` at
`8dc8e212b1404abc71fd94ae588134fe17670570` includes main `3835d6acd6`.
MSVC C2131 in `engine/fluid/LiquaMesh.h` on run 49693348833,
job 153072640209, commit `a161f04800`. Evaluate each of the 256 cases
independently, preserve the CPU and GPU table and check all rows against
the original output with a low Clang constexpr step budget and MinGW.
Internal portability correction only. Roadmap `liqua-mesh-surface`
remains in progress. No shader, compiler flag or public API changes.

## F20 · Windows constexpr portability

Plan `a92d3cbe336d81a301e05551d2851fa213095ed1`.
Implementation `4cda693e442d39b71536b48647b4e299fc9f6845`.
`engine/fluid/LiquaMesh.h` now evaluates each case independently before
assembling the unchanged array with an index sequence. No shader, project
flag or geometry changes. `tests/fluid/liqua_mesh_test.cpp` compares each
public table row with direct triangulation of the same mask.

Clang with `-fconstexpr-steps=10000` rejected the original initializer at
case 31. The original table compiled at the default budget provided 256
reference rows. Each row, including unused entries, was emitted as an
independent static assertion against the new table. Clang at 10000 steps
and MinGW x86_64 passed all 256 comparisons and the layout check in both
numeric modes. Both MinGW CPU test objects compiled. Both Mac CPU tests
passed with 350 vertices, 696 triangles, closed and aspect 1.595.
See `docs/evidence/liqua-mesh-f20-constexpr.json` and its log.
`docs/features/liqua-mesh-surface.json` remains partial.
No Windows execution, GPU rerun, full Mac gate or publication here.
Next rerun the failing MSVC job on the integration commit.

## F21 · plan · MSVC failure after F20

Branch `claude/project-thread-tf8bqe` at
`46e56c4689ea97f8ca282dfaf2cb1928fa310669` includes main `1bd874ccf6`.
MSVC run 49713610776 job 153139880268 failed on `5e741cf615` with C2131
at the first case. F20 addressed a Clang step limit but did not solve
the Windows failure. Remove required constant evaluation. Reuse a single
immutable function-local table for CPU and GPU uploads and verify the
full table with an independent F19 digest. Existing extraction algorithm,
GPU code, flags and in-progress roadmap status remain unchanged.

## F21 · one shared topology table

Plan `108ddc241b4f95331715ea193d0ca921b4616cd6`.
Implementation `8bd31fa32aeedec22edee46933b87c4244155ef6`.
`engine/fluid/LiquaMesh.h` initializes the immutable local static once
in `liquaMeshCases()`. CPU extraction takes the reference outside the
node loop. GPU upload already uses the same accessor. The generator no
longer requires constant evaluation and the F20 templates were removed.

`tests/fluid/liqua_mesh_test.cpp` uses FNV-1a 64 over the 256 rows in
mask order, including all 11 words per row in little-endian byte order.
The digest `0x1b98dd534e406d66` was generated separately from F19
`4f544f0cc1217a501560b3e6fcabb44cb9f81f96`. In both numeric modes a
two-translation-unit check with the GPU fixture saw one table address
and all 2816 values matched a direct dump of the original exactly.
Clang at 10000 constexpr steps ran both CPU tests, 350 vertices and
696 triangles, closed and aspect 1.595. MinGW compiled both CPU test
objects and checked the GPU fixture syntax in each mode.
See `docs/evidence/liqua-mesh-f21-portability.json` and its log.
`docs/features/liqua-mesh-surface.json` remains partial.
No Windows execution, GPU rerun, full Mac gate or publication here.
Next rerun the failing MSVC job on the integration commit.

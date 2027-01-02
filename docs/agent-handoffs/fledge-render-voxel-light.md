# Resident voxel light, 2026-12-30

Implementation 0cd655f255.

Base `2721912676`. The Fledge world calls `voxel_light.resident` for one arrival or edit and returns fresh `piece` views from its chunk lookup. Each view shares 4096 block IDs and 4096 packed sky and lamp bytes. The view owns the temporary neighbour links and dirty mask. The host calls `arrive` with chunk coordinates or `change` with block coordinates and then `done` to mark resident meshes. The existing native lookup still reads packed bytes and writes back light. Both use the same queues.

## Verification

Built the original header-only `engine/toolkit/voxellight/VoxelLight.h` from `a45b1ab2a8` with its voxel headers. The fixture in `tests/fledge/modules/voxel_light_test.fdg` inserts chunks A (-1,0,0), B (0,0,0) and C (-1,1,0). Air is transparent, block 1 is opaque and block 257 emits 15 without absorbing light. C has an opaque bottom layer. Each operation starts with a clear mesh set. The digest covers all resident light bytes in insertion order, FNV-1a 64. Mask bits 0 through 2 identify A through C.

| Operation | Visits | Mask | Digest |
| --- | ---: | ---: | ---: |
| A with lamp at (-1,8,8) | 2949 | 1 | 2495479125375635157 |
| B | 3197 | 3 | 162777100545074744 |
| C | 287806 | 7 | 2160779827669343800 |
| Remove lamp | 3438 | 7 | 14116840849486504741 |
| Open roof at (-1,16,8) | 243 | 7 | 8271076164190730229 |
| Restore lamp | 5250 | 7 | 6136749168426516533 |

The isolated static export from `exports/sim.fdg` matched all six C++ rows through find and tell callbacks. Its declaration matched `generated/nemi_fdg.h` after normalizing line endings. Direct Fledge tests passed 2/2 in both default and float modes, including missing chunks and checking the shared light bytes before `done`. The first declaration comparison included CRLF. The first test draft used a statement closure and explicit byte casts, corrected to a named function and typed arrays.

Next integrate the resident lookup and dirty sets in `game/voxel_world.fdg`. Full engine regeneration and landing run separately. Port progress 31.3% replaced, 55.4% written.

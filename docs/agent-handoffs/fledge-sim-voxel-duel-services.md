# GameCore voxel owner and direct duel registration

Implementation be0acbe1da.

Based on 834b60483e. Last measurement 31.3% switched, 57.7% written.

## Native comparison

- `games/voxel-sandbox/native/VoxelHostRegistration.cpp` and `VoxelGame.cpp::makeVoxelHost` bind VoxelHost under GameCore. Grid sharing remains unsupported. `voxel_match` exposes the live host through `nested_binding`. VoxelSystems only names the interface variant to keep it distinct from the actor's Host. The voxel host fields still belong to one mutable instance. Its archive keeps the existing minimum version 9 and its existing wire format.
- `apps/battle/BattleLoad.cpp::HeroDuelGame` creates a simulation with HeroDuelModule as the concrete owner. `battle_duel` binds that Duel directly, without a nested host or disk archive.
- Both installers use `match_run.register_module`. As in `HeroDuel.h::applyCommand` and `VoxelGame.cpp::applyCommand`, the existing handlers validate the command type. There is no duplicate type dispatch table for them. Shared simulation handlers keep their priority. The service and owner references are outside the hashed and archived state.

## Test coverage

The voxel test checks the nested host's clock against every step and again after loading the saved match into a different simulation. Its native checksums cover ticks 1, 20, 50 and 100. A duel test modifies each seat through a retrieved owner on either side of rewind. The existing native duel fixture checks fixed-point steering, bullets and results in two 80-match streams of 1,200 ticks. This reference is fixed-only. Hosted lockstep also runs in fixed mode only. Both modes exercise local rewind and control continuity after reattachment.

## Results

Staged the two installers and their tests separately on the build volume before writing engine sources during the parallel CMake build. Compared all four files with the tested copies after stripping the test filter prefix. The pinned compiler fetched 13 locked packages from cache. The combined module_services, voxel_match, battle_duel and battle_duel_host tests passed 9/9 fixed and 9/9 float. Fixed hosted playback finished two matches with both results agreed, 529 rollbacks and zero desyncs. The existing fixed-only gates remain in place. No native binary was rebuilt for this stage. No additional Ready entries.

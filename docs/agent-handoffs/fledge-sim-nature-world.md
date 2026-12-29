# Fledge, simulation: PHYSIS on a world of Fledge

Branch `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. Not connected: the C++ in `engine/physis` stays until its callers move.

## What there is
- `nature_parts.fdg`: components, state and saves (same names, versions and bytes as `PhysisIntegration.h`).
- `nature_air.fdg`: wind, storms, pull, banks, lightning at a place. `nature_world.fdg`: options, `begin`, `tick` with the systems in the old order.
- `nature_tornadoes.fdg`: tornadoes with debris, embers and scoured ground. `Host` is the game: its things, places, damage and water depth.
- `nature_map.fdg`: a map's "physis" block, `install` and `tick` with its fires. `nature_index.fdg`: fields in tiles, pictures of layers.
- `archive.fdg` (owned by the game logic thread): `number` writes -0 as +0, as `FloatReal::bits()` does; one more assertion.

## Checked
- One lab program ran the old simulation and the new world on the same random input and compared saved bytes, places, damage and answers after each tick:
  about 700 worlds in both number modes, some 180 of them with the reader of maps, tiles and pictures in the mix. No difference. Refused options, unsound maps and an error during a tick
  gave the same texts.
- Found on the way: a tile index must be flat (a box with height filled more tiles than before).
- `fledge test`: `nature_map.fdg` (digests of fifty ticks in both modes), `nature_index.fdg` (tiles against the whole world), `archive.fdg`.

## Not done
- Not run: the engine's own tests on this code (nothing calls it), speed, Metal, WebAssembly, MSVC, macOS, iOS, Android.
- Left of PHYSIS: snow under bodies on the ECS (`PhysisSnowContacts*`, `PhysisPlanarSnowContacts.h`, `PhysisAreaSnowpack.h`), journal and runtime fields (free parts), `engine/world/Physis*.h`.

## Next
`engine/world/FractureEcs.h` on the same world.

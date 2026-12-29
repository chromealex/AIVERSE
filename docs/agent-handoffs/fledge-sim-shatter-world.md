# Fledge, simulation: FRACTURE and SHATTER on a world of Fledge

Branch `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. Not connected: the C++ stays until its callers move.

## What there is
- `fracture.fdg`: members, bonds, notes of what came loose; `advance`, `pending`, `told`, `mended`, saves.
- `shatter_world.fdg`: things, chunks, bonds, inbox of hits and blasts, splitting, weights, falling bodies; `tick` runs the old systems in the old order.
- `world_saves.fdg`: parts of a save (pool, resource), taken out of `nature_parts.fdg` for all worlds.

## Checked
- A lab program ran the old simulation and the new world on the same random calls: 230 worlds in both number modes, about 9,000 ticks. All 17 parts of a save after every
  tick and all answers were equal, also whether a part with broken bytes is taken.
- `fledge test`: `fracture.fdg`, `shatter_world.fdg` (digest of a wall under a blast in both modes, saves back and forth). PHYSIS was compared again after the move of the saves.

## Not done
- Not run: the engine's own tests on this code (nothing calls it), speed, Metal, WebAssembly, MSVC, macOS, iOS, Android.
- `Adapters.h`, `Preview.h`, `Net.h`, `GpuDestruction*.h`, `DestructionDebris.h` stand in the list of free parts. `shatter.WIDE` can shrink to 6 once C++ no longer lends its columns.
- Fledge: a long stored into a `u16` field of a value struct stopped `fledge test` with an internal error; `int(...)` goes round it, a repair is on its way there.

## Next
Snow under bodies and the rest of `engine/physis`, then `engine/mechanics`.

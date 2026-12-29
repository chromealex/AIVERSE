# Fledge, simulation: snow under bodies and snow of planets on a world of Fledge

Branch `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. Not connected: the C++ stays until its callers move.

## What there is
- `snow_prints.fdg`: loads on parts of a column, the tracks they leave, `plan` and `take` for a tick, footprints, `publish` for whoever moves feet and wheels, saves
  and the check of a save. It does not know who owns the columns.
- `nature_prints.fdg`: the columns are the cells of the flat map of PHYSIS.
- `game/planet_snow_world.fdg`: snow on named cells of planets, its weather, drift and saves, and the tracks in it. It works with `game/surface.fdg`, so its numbers are `num.Num`.
- `nature_world.fdg`: `sound_column` and `is_awake` are open to other files.

## Mended on the way (files of the game logic)
- `game/cube_sphere.fdg`: a ball made in Fledge had no edges of its cells, so the cell under a place could not be found. Until now C++ lent all balls.
- `cube_sphere.next_to`: a body with one cell on a face has neighbours, as in C++; `beside` refuses every step there.

## Checked
- A lab program ran the old simulation and the new world on the same random calls: 320 worlds in fixed point and 320 with floating point, about 7,300 ticks. All parts of a save
  after every tick and all answers were equal, also what is refused. About a fifth of these worlds is refused at the start, by both.
- `fledge test`: `snow_prints.fdg`, `nature_prints.fdg`, `game/planet_snow_world.fdg`, `cube_sphere.fdg`.

## Not done
- Not run: the engine's own tests on this code (nothing calls it), speed, Metal, WebAssembly, MSVC, macOS, iOS, Android.
- `PhysisSnowBox3D.h` waits for the Box3D of Fledge.

## Next
The rest of `engine/world/Physis*.h`: falling trees, sounds, effects and hosts of nature. Then `engine/mechanics`.

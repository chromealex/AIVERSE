# Fledge, simulation: hits, weapons, shots, bags and motion on a world of Fledge

Branch `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. Not connected: the C++ stays until its callers move.

## What there is
- `hit_points.fdg`: health, the queue of hits with its save and its sum, hits handed on along links (NEXUS), health that grows back.
- `flying_shots.fdg`: magazines, the gate while one is changed, shots that are asked for and come into the world, flight against `world_solids.fdg`, things that roll,
  shots without physics, energy, lifetimes.
- `hitscan.fdg`: the nearest that a ray meets, the first that a moving box meets, shots that hit at once.
- `shooting_range.fdg`: plates, points and the weapon on its stand.
- `impact_queue.fdg`: impacts with numbers that a game answers one after the other, with saves and sums.
- `carried.fdg`: bags, what is worn, a queue of steps.
- `motion_world.fdg`: from a wish and the ground to the speed of a body; a body may follow the wish of another.
- `homing_shots.fdg` has the step of one shot as a function of its own (`aimed`); the old entry for rows calls it.

## How to connect
Make one `hit_points.harms(world)`, give it to `flying_shots.arms`, and that to `shooting_range.range_of`: so all share the same pools. Call the systems in the order that
the C++ registered them, and `ecs_world.flush` after `fly`, `home` and `expire`. A pool that exists from the start replaces the question whether the C++ ever made it:
`launch` cools weapons down also when nobody ever had a wish to shoot, the C++ did nothing then.

## Checked
- A lab program ran the old simulation and the new world on the same random matches: 1,800 in fixed point and 1,800 with floating point, about 55,000 ticks in each mode.
  Components, order of rows, queues, saves, sums, results and calls were equal after every tick. Damaged saves, numbers of shots at the end of their range and entities that
  die in a callback were in it.
- `fledge test` of the eight modules, with the old and the new compiler.

## Not done
- Not run: the engine's own tests on this code (nothing calls it), the C++ tests of kinematic shots with the changed `homing_shots.fdg`, speed, Metal, WebAssembly, MSVC,
  macOS, iOS, Android.
- `fly_by` with a rule of a game instead of `flown` has only the check through `fly`.

## Next
The rest of `engine/mechanics` (transmute, combat actions, statuses, structures, squads), then World Processes and planets.

# Vehicle controller rows and typed state

Base d93f15bf88. Implementation 9cc50e3f53. Shared progress before
integration was 31.4% switched and 58.6% written.

## Scope and comparison

engine/mechanics/VehicleControllers.h defines Rows, StateRows and
stepVehicle. The two exports in engine/fledge/exports/sim.fdg keep their
signatures and the native callers supply independent input, state and
telemetry spans. Both native and standalone adapters now enter the same
vehicle.step_ride with a private Ride. State is published only on success.

game/vehicle_controllers.fdg allocates the exact definition and contact
spans, using the constants of vehicle.fdg. The typed path constructs the
Ride, Pedals, Under and Health values directly. game/actor_vehicles.fdg
also uses that Ride conversion for validation. game/vehicle_files.fdg
delegates definition validation to the same owner. No limits or per-step
checks were removed.

game/vehicle_step.fdg keeps neutral performance in the current batch.
Both hosts create a fresh batch for every tick. Only consecutive cars of
one type in an immutable rule table share prepared rows. A tick change
also triggers repacking. Restores and rule changes begin a new batch,
even if the tick and type id repeat. Inputs, contact samples, vehicle
state, event lists and telemetry remain independent.

## JIT checks

The initial extraction left a reference to the old touch parameter.
Using the contact record fixed the failed check.

- tests/fledge/modules/vehicle_batch_test.fdg passed 2/2 in fixed and
  float. Over 120 ticks per vehicle kind, the flat Fix or Float entry
  agreed with typed state, inputs, events and telemetry. The test also
  checks both validation paths, a changed definition, failed steps and
  a fresh batch after restoring the same tick.
- A separate paired driver loaded the base solver and packing routines
  from Git and compared rows and old flat results against the new typed
  path for all four kinds. Both modes passed 2/2. Another temporary test
  called the two original export declarations directly in JIT, 2/2 per
  mode. No native binary was regenerated here.
- vehicle_forces_test passed 2/2 in both modes. actor_match_test matched
  all 32 C++ matches over 2,147 fixed ticks.

## Repeated ticks

A temporary JIT driver ran both versions in one process. It measured
1,200 ticks at 60 Hz with four usual wheeled vehicles per tick. The batch
was new on every tick. Steering varied over 91 ticks with 100 ticks of
throttle followed by 20 of braking. Eight paired runs alternated order.

| Median microseconds | Base | New | Reduction |
| --- | ---: | ---: | ---: |
| Fixed | 11686.5 | 11103.5 | 5.0% |
| Float | 10767.5 | 10164 | 5.6% |

Regenerate exports and verify C++ calls and integrated racing performance
during landing. The timings above measure the batch including all four
steps, excluding the rest of the racing game.

## Release integration at 381af12e1b

Apple arm64 Release, workers 0, seed 1, 120 seconds, rotating program
order, one warmup plus 15 samples. Median simulation milliseconds in
original C++ (257968fad3), Fledge fixed and Fledge float respectively:

- racing 56 / 53 / 51. Fixed checksum 8736642723110005139.
- road_race 24 / 22 / 20. Fixed checksum 06bbb4b8f58a824c.

Both fixed runs matched the original. Each float checksum remained stable.
With seed 3 road_race verified 600 ticks each for snapshot, serialized
and fresh serialized restores in both modes. Racing printed the result
and checksum only, so this run does not establish per-tick restoration.
All 13 selected modules passed, as did 23 fixed and 13 float headless
CTest cases. After regeneration ecs_vehicle_systems and
library_vehicles_sports both passed against the rebuilt native library.
Progress remains 31.4% switched and 58.6% written.

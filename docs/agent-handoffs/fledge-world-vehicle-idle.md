# Vehicle seats without requests

Base ab51321c5f. Implementation and regression tests 34a30d4d96.
Shared progress 31.4% switched and 58.4% written.

## Native contract

engine/actor/ActorVehicles.cpp collects forced ejections in seat-id order
after queued requests. The driver is refreshed even when the report has no
events. engine/mechanics/VehicleSeats.h validates the controller, definition,
occupants and tick for empty queues too. A successful quiet tick advances
the clock without a change of team, lock, last accepted request or occupants.

engine/fledge/game/actor_vehicles.fdg takes the idle branch only after the
forced exits have been collected. It checks each current seat and exit
directly, without a cache, request/geometry packing, exit scratch space or
a report allocation in the actor loop. A nonempty occupancy map is still
checked against definition order. Controller state uses the existing Ride
validator directly. Pending requests are detached and processed by the
original ordered step. Only reports with events can rewrite occupants.
Driver and player bindings are updated after either path.

engine/fledge/vehicle_seats.fdg owns the common bounds, ordering and
occupancy predicates. Its flat protocol returns the normal single zero
word after validation for an empty request list. Invalid input still returns
an empty report.

## JIT checks

- The vehicle idle filter in tests/fledge/modules/vehicle_idle_test.fdg
  passed 3/3 in both deterministic and float on both ab51321c5f and the
  optimized implementation. Covers stale ticks, duplicate, zero, negative
  and unknown occupants, invalid definitions and controller, the flat
  report, driver refresh, downing, previous lock request and wreck ejection.
- The matches go as in C++ filter in actor_match_test.fdg matched the
  unchanged 32 native records over 2,147 ticks. The shared cars filter in
  shared_cars_test.fdg passed 4/4. Both used the default numeric mode.
- git diff --check passed. No generated libraries changed. The integration
  owner will time the merged build. This check made no Release speed claim.

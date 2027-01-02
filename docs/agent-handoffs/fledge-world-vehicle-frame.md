# Racing host frame and seat dispatch

Base 3e9d8475e2. Implementation 63a673edec. Progress before integration
31.4% switched and 58.5% written.

## Native comparison

The racing example has one driver seat per car and no pair collision
setting. Its hot path is the normal vehicle tick. ActorModule.cpp orders
actor vehicles by car id. ActorVehicles.cpp collects forced ejections
after queued requests and refreshes the driver before stepping the cars.
VehicleSystems.h consumes race pedals only for the current entity generation,
refreshes contacts after preceding sweeps and computes standings afterwards.

In engine/fledge/game/actor_vehicles.fdg a race tick creates one Binding
for pedals, vehicles and standings. Its callbacks still consult the live
host. No state persists across ticks or restores. Already ordered actor
rows go directly to the seat update after a complete order check. The
existing sorted traversal handles any inversion. Reuse the known row at
seat dispatch and placement. Vehicle motion still runs in entity order.

Only a singleton occupancy at the sole declared seat can avoid sorting in
ejection and carry. The idle validator checks the same seat id and positive
occupant, as well as definitions, state and clock. Other occupancy maps use
the original validation. Requests and forced exits retain their order.
In engine/fledge/game/vehicle_host.fdg each race frame receives its input
directly with independent initial contacts. Race bot logic is unchanged.

## JIT verification

Temporary staging first failed for lack of disk space. After space became
available the normal JIT mode ran from the build volume.

- tests/fledge/modules/vehicle_frame_test.fdg, filter vehicle frame, passed
  3/3 in both fixed and float. A two-car race with a bot compares 24 ticks
  against explicit native phase ordering, checks movement, independent
  contacts and stale generation rejection. A second layout exercises an
  inverted car id order, downed driver ejection and invalid occupants.
- vehicle_idle_test.fdg, filter vehicle idle, passed 3/3 fixed.
- actor_match_test.fdg, filter matches go as in C++, matched 32 original
  matches and 2,147 ticks in fixed. shared_cars_test.fdg, filter shared cars,
  passed 4/4 fixed.

The integrated Release timing and final racing checksums remain with the
integrator. No new C++ build or generation in this worktree.

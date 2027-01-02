# Vehicle snapshots and ordered contacts

Implementation 076b529fb1.

Base 1acf50761a. Progress at the preceding predictor commit was 31.4% switched, 58.6% written.

The C++ vehicleEntities query returns an independent snapshot in ascending entity-index order. The shared Fledge query now copies the complete owner column and sorts only when an inversion is present. ActorVehicles.cpp resolves contacts before its damage callback. In that read-only traversal the actor can borrow the ordered owners. Row movement only marks region state. A packed swap removal still requires an independent sorted copy. Health reads now skip absent actor rows, and missing peer types are ignored as in C++.

The actor and the native people_cars_meet adapter use the same nine circle comparisons in people_places.fdg. The actor passes scalar coordinates and reuses a three-number result for each sweep. No separate collision solver or persistent cache.

vehicle_order_test.fdg covers removal, generation reuse, snapshot ownership, coincident cars, exact edge contact and the two-metre ramp rule. JIT passed 155/155 including imports in each mode. A temporary paired test compared 20000 traversals of four ordered cars against the original vehicle_entities function from git. Ten alternating rounds took 2.218–2.249 ms before and 0.169–0.173 ms after in fixed, 2.174–2.277 ms before and 0.165–0.179 ms after in float. This measures only the read-only traversal. Check the combined simulation time on both racing templates. Initial standalone regeneration ran out of temporary storage while producing the native reference.

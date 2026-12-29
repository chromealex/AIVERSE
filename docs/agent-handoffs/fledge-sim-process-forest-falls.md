# Natural falls and spent planetary wood

Implementation 7859e97fb2.

Branch `codex/nemi-dec29-port`, starting revision `4555732467`.
The engine is 31.3% switched and 55.9% written at handoff.

`engine/fledge/game/process_forest_falls.fdg` follows
EvolvePlanetNaturalFalls.h, PlanetForestPendingDelivery.h and
EvolvePlanetForestRetirement.h. Call `step` after decay and before
nutrient transport on the staged forest state. The first implementation
covers runs without physical bodies. A live log with an authored capsule
that requires physical delivery rejects this transaction until a
consequence owner is linked.

The ecology history confirms death. The ledger supplies the remaining
mass and the root resource supplies the original placement. Falling
uses `planet_sites.spent`, `planet_sites.leans`, PHYSIS gravity and
the existing root event builder. Events carry the next plant revision.
The current receipt must be the latest at the same planted position.
An empty ledger entry and a missing entry are different. Only a
confirmed zero at the same address can close the receipt. Keep the
acknowledgement and the depleted log after completion.

`retire` takes a read-only list of consequence keys and motion ticks.
Its output lists removal indices for the physical owner. It validates
the whole candidate set with `planet_steps.rows_of` and `used_up`.
It leaves structural consequences and all resource records intact.

The first check rejected a predicate passed to the scalar find helper.
A direct first-match scan fixed this. The direct check then passed.
The filtered interpreter test in
`tests/fledge/modules/process_forest_falls_test.fdg` passed 4/4
in fixed and 4/4 in float. It reproduces checkPlanetNaturalFalls
from tests/world_processes_gamecore_native_test.cpp using the native
tree, cell, gravity, half-mass threshold and retirement ticks.
Additional cases cover superseded receipts, stale placements, grass,
revision overflow, duplicate event rollback and missing physical owner.
Comparison used source review and the Fledge rendition of the fixture.
No native build, CTest or full module suite in this stage. Next connect
the consequence owner and ARBOR capsule recipe. The integrator owns
the final SHA and suite registration.

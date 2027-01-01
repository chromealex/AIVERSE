# Delivering and retiring planetary forest capsules

Implementation 2820541bd5.

Branch `codex/nemi-dec29-port`, starting revision `b9a93bbf4e`.
The engine is 31.3% switched and 55.9% written at handoff.

`engine/fledge/game/process_forest_falls.fdg` now accepts the existing
`process_consequences.Resource` in `step_with`. The no-body `step`
entry remains available. In the staged forest transaction call
`step_with` after decay and before nutrient transport. Pass the same
consequence owner used by the rest of the world. The owner validates
and stages capsule recipes and holds the durable body list.

Following WorldProcessesPlanetForestPipeline.h, first validate and
remove spent plant bodies. Then reconcile natural deaths and drain
due receipts from any source, including previous terrain events.
A configured ARBOR trunk uses the body's flora scale and the actual
remaining mass. A missing scale, failed delivery or conflicting body
on a spent pending receipt aborts the whole operation. Only after
success publish the root changes, acknowledgements and bodies together.
Retirement uses the same keys as PlanetConsequenceOwner.h and preserves
structures, acknowledged fall records and the mass ledger.

The direct check passed. The filtered interpreter tests in
`tests/fledge/modules/process_forest_falls_test.fdg` passed 6/6 in
fixed and 6/6 in float. This extends the checkPlanetNaturalFalls
comparison with an invalid recipe, delayed delivery, an unrelated
structure, retirement and replay on a saved copy. Additional cases
exercise a missing ARBOR scale, derived capsule dimensions and an
unacknowledged spent receipt with a conflicting body.

The comparison used C++ source review and the Fledge rendition of the
fixture. The stage covers authoritative records. Native Box3D publishing,
a C++ build and CTest were not run. Next verify cross-language saves in
a scheduled host with an authored capsule. The integrator owns final SHA.

# EVOLVE root support on planets

Implementation 12130e4202.

Base 790e57135a. Migration before landing stood at 31.3% switched and 55.8% written.

## Scope

Compared engine/world/EvolvePlanetRootSupport.h, TerraWeaveRootEvents.h, TerraWeaveVegetationSoil.h and the fixture checkPlanetRootSupport in tests/world_processes_gamecore_native_test.cpp.

engine/fledge/game/process_roots.fdg uses the host's nature_falls.Land and Rooted records. install registers only evolve.planet_root_delivery v1. The resource stores spherical placements and sorted delivery receipts, including acknowledged events. set_bindings checks complete population membership and body identity. reconcile can also evaluate a selected subset. Historic planting height comes from the original position, and plant_soil.hold samples the eight tangent directions over the new surface. The original plant coordinates are retained in the event. Symmetric losses use plant_soil.falls_to. process_gravity.at supplies gravity at the crown.

The returned Outcome gives changed plants, new falls and the resulting land revision. The candidate plant array and event queue replace previous arrays only after validation. For an enclosing bank transaction, retain the previous land.plants, land.revision and delivery.events until commit. A host receiving a fall must stage its physical changes in that transaction. commit passes a copy of the stored event and checks the receipt again after the callback. Failure restores the arrays replaced by delivery operations. No physical body owner or second TerraWeave store was introduced.

## Checks

fledge check passed. Five tests in tests/fledge/modules/process_roots_test.fdg passed with filter "planet roots" separately in fixed and float. Temporary package links were removed.

Lowering terra by 32 height steps detaches plant 10 with zero remaining support while plant 11 on the moon remains standing. Repeating the operation keeps revision 1. The tests cover restore and retry, invalid mapping and height, revision overflow, rejection of duplicate events, live grass, persistent fallen state after terrain recovery, staged rejection and insertion of an earlier receipt during delivery. The v1 schema fixture checks the 245-byte payload including the presence marker, two placements and one fall, reload and malformed archives.

The comparison used native source assertions. No new C++ build or full physical delivery run was performed. Next connect the bank transaction to the active TerraWeave owner and exercise the full project save and rollback sequence.

# EVOLVE planetary deadwood and nutrients

Implementation 36eb2d7d99.

Base d91d3ffd14. Migration before landing stood at 31.3% switched and 55.8% written.

## Scope

Compared engine/world/EvolvePlanetDeadwood.h, TerraWeaveForestDeadwood.h, TerraWeaveForestNutrientCycle.h, fledge/Forest.cpp and libraries/include/nemilib/world/EvolvePlanetNutrients.h. The native source fixtures are checkPlanetDeadwood and checkPlanetNutrients in tests/world_processes_gamecore_native_test.cpp.

engine/fledge/game/process_deadwood.fdg registers evolve.planet_deadwood v1 and initializes the nested v3 ledger with process_forest_placement.topology. It accepts both legacy ledger versions on read. Old v1 logs acquire their surviving mass as the initial visual amount. The v2 water reservoir stays coarse. The planet resource rejects micro-water rows and uses Surface cell columns and stacked rows throughout.

seed uses the recorded crown position from process_roots and the plant's full species and key. A death followed by a fall cannot produce a second log, including when the first is spent. The soil, water, logs and cumulative counters use dead_wood.check, matter, fertile, rot and feed. region_places.drift routes water to an adjacent cell of the same body using the live NEREID flow from process_water. Multiple live seas at one body center reject the cycle. No spherical water or plant simulation is duplicated.

The host passes the land, delivery, lives and tick in Context. decay and nutrients stage their own changes. The enclosing forest transaction should call them on a cloned Resource and publish the result only after the remaining owners succeed. Optional climate and harvest callbacks are inputs from those owners. The pipeline defaults use bounded slices of 256. decay_with and nutrients_with accept alternate budgets.

## Checks

fledge check passed. All four tests in tests/fledge/modules/process_deadwood_test.fdg passed with filter "planet deadwood" separately in fixed and float. Temporary package links were removed.

The 4320-unit tree loses 400 units after 10000 neutral ticks, giving 120 to soil and 280 to air. Fertility reaches 530 on terra and stays at 500 on the moon. A replay yields the same amount. The native sea fixture absorbs 2 units, leaches 64 and moves 64 across the face boundary on the second tick. A duplicate sea refuses the next step. Other checks cover invalid climate, catch-up limits, topology, grass, harvest, spent IDs, both legacy formats, the 220-byte single-log persistent payload, invalid mass, micro-water rejection and restoration.

No fresh native build or integrated planet-forest replay was performed. Next verify ecology, decay and nutrient cadence together at the project system barrier.

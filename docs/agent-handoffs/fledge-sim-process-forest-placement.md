# Planetary forest placement in standalone Fledge

Implementation dc49c4130b.

Branch `codex/nemi-dec29-port`, implementation base `9020d3fdb0`.
Engine progress is 31.3% switched and 55.8% written.

## Native comparison

`engine/fledge/game/process_forest_placement.fdg` follows
WorldProcessesPlanetForestPipeline.h::installPlanetForestPipeline from
the authored map identity check through TerraWeave authority setup and
the installation of root bindings. Use `process_forest_config.parse`
on the effective document. Pass the original map and placement list
to `prepare`. The resulting Places belongs to that setup pass.

Call `point` on each weather mapping before registering resources.
The same resolver projects an explicit body, face and coordinate pair
or a live entity marker with Transform onto the canonical Surface.
Face coordinates include both endpoints. A placement specifying both
forms fails, as do ambiguous authored IDs.

Call `install(r,places,document,cfg,existing)` with the bank pipeline's
root runtime when present. Binding checks run on a staged delivery
before either resource is published. Existing fall records stay with
the owner. The loaded policy supplies the age default, maturity and
lifespan. Each new tree, shrub or grass clump gets a native root
profile, rounded planting altitude, baseline nutrients and a support
sample from `process_roots.evaluate`. The shared authority orders the
roots by species and key. The terrain recipe uses the exact body list,
grid dimensions, radii and row offsets from EvolvePlanetDeadwood.h.

## Verification

The module and test passed direct Fledge checks. The filtered
interpreter test in `tests/fledge/modules/process_forest_placement_test.fdg`
passed 2/2 in fixed and 2/2 in float. It uses the actual planet-demo
map and rules with the heightfield setting and the local_slot tree and
weather marker from checkScheduledPlanetForest in
tests/world_processes_gamecore_native_test.cpp. A second setup checks
the moon's far face edge, grass, duplicate identity, malformed points,
budget-independent ordering and shared bank delivery. Independent
little-endian packing and FNV-1a using the Hash.h field order gave
2269898492633724036 in fixed and 190167649504862964 in float.
Both recipe suffixes matched.

Comparison was by source review and reproduction of the setup fixture.
No native build, CTest or full module suite in this stage. The integrator
owns the final SHA, weather cell validation, deadwood and ecology
registration and connection to the suite dispatcher.

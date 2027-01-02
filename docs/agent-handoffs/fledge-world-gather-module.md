# Gather Lab orders

Implementation e56ca2ab8d.

Baseline 7874739ec8. Progress before integration was 31.3% migrated and 55.5% written. This stage depends on the shared authored plans and ai_orders extraction. The project dispatcher and community systems are separate changes.

## Source comparison

- engine/fledge/game/gather_slots.fdg follows GatherModule.h, BehaviorEnvironmentEcs.h and BehaviorInteractionEcs.h. The one-unit stock book is the capacity owner. The lease index persists the ticket, generations, object, action, revision and exclusive expiration. Dead owners, rewritten targets and return trips release the reservation. The load validator checks authored slot keys, actors and capacity.
- engine/fledge/game/gather_module.fdg follows GatherModule.cpp, BehaviorGameInteractions.h and BehaviorOwnerEvents.h. It preserves sorted worker ordinals, visible observations via sightings, path lengths from map_grid.find_path, smart_places ranking, single-trip orders, the retry deadline and the deposit cursor. Only EV_GATHERED at the configured own base can advance delivery. An accepted command opens a trip. It does not award resources. Hooks connect community systems without adding a separate tick or event bus.
- The match owns the actors, planner budget, dispatch stamps and the five project schemas. No C++ adapter or changes to the dispatcher.

## Validation

The focused Fledge check of tests/fledge/modules/gather_module_test.fdg and both module imports passed after fixing callback syntax, action widths and repeated allocation of a shared struct in the oversized event fixture. A later source review aligned the smart-place object ID with the native packed handle plus one. No compiler build, match execution or C++ oracle was run during this stage.

After the quiet window run the test in both modes. Its bare Gather Lab fixture removes only community and changes the first actor's definition to 1, keeping the shipped worker types, map and all definitions. Compare the same native configuration at seed 29, rate 20, zero delay. The test allows 2400 ticks to reach three deposits per worker, restores a save with active leases, and checks interruptions, event filtering, capacity, archival order and invalid config. Record actual checksums before declaring parity.

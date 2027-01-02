# Heat and soft ground in map setup

Implementation b46c79a3fd.

Compared against `7d9a014b68` on `codex/nemi-dec29-port`. The two headers declare one entry point each. Their native implementations and callers remain in place.

- `GameCore.cpp` calls `setupHeat` then `setupGround`. `game/match_setup.fdg` follows that order through `game/matter_setup.fdg`. Both C++ owners skip missing and explicit null sections. Fledge previously treated explicit null as an empty object, registering systems and archive components. Both now check the section's value. Empty objects still opt in.
- Compared `HeatMap.cpp` and `HeatEcs.cpp` with `heat_world`, the existing climate lookup in `nature_setup`, and the flat-grid wall test. The original ground-relative heights, strict one-third threshold, planet exclusion, initial update and volume version guard are unchanged. `heat.step` and `heat.walls` now declare their component and resource access.
- Compared `GroundMap.cpp` and `GroundEcs.cpp` with `ground_world`. The walker system adds only missing components. Ground movers default to 80 kg, other units leave no prints unless overridden. Unknown load types report the first sorted name. Added the original access declarations for `ground.walkers` and `ground.step`, including the explicit walker stage. The five component IDs retain version 1.

Initially 1/3 tests passed. Explicit null and undeclared access failed. The new walker test also needed explicit `move.speed` values because the older fixture has top-level speed fields. The original fixture and checksum expectations are unchanged. Final `Matter setup` interpreter filter passed 3/3 fixed and 3/3 float. The existing `a match with matter` filter passed in both modes with checksums 433308118526272052 and 16137395712086727853 and 40 system updates. The new test compares saves byte-for-byte for missing versus null sections. No native build or full gate was run. Next verify the integrated tree before switching the callers.

# fledge-clients, stage 26: the settings of a place

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `place_config.fdg` (`PlaceSettings.h`): `place` and `network` of a scene, with limits and the texts of faults. Only these two members cross.
- `PlaceConfig::read` and `deliveryOptions` of `apps/place/PlaceServer.cpp` put the numbers where the server keeps them.

Results (Linux container, x64): 60 000 random scenes, 25 326 of them with a fault, read by the old and the new code: the same numbers to the bit and
the same texts; 4.23 us before, 4.32 us now. `fledge_place_settings` keeps defaults, limits and 15 faults.

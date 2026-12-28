# fledge-sim — stage 4: vehicles and streets

Owner: engine. Branch `claude/project-thread-gwrynk`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/sim.md.

- In Fledge now: the step of every kind of vehicle with its springs and the checks of what is given (`vehicle.fdg`), the net of streets from a
  map, places along curved roads, the driver, the bends, the ways on foot (`traffic.fdg`). `VehicleControllers.h` and `Traffic.h` keep the
  types, turn them into rows and call `engine/fledge/Vehicle.h` and `engine/fledge/Traffic.h`.
- `TrafficWalkSearch` has no `heap` any more and its `seen` is signed. `vehicleDetail::curve`, `wheeled`, `suspensionLoads` and the like are gone.
- Still C++ in these files: small accessors of lanes and sides, phases of the lights, `vehicleResolveCollision` and `vehicleResolvePair`. They
  go with their callers in `engine/game` and `engine/actor`, as a call into Fledge costs more than they do.

Results (Linux container, x64, GCC):

- Old against new side by side with random input, equal to the bit with both numbers of the simulation: 240 thousand steps of vehicles for each
  of two seeds with bad input among them, 60 maps of streets, 400 curved roads, 60 thousand decisions of drivers, 600 ways on foot.
  `tests/fledge/streets.cpp` keeps digests of the old C++ for both.
- CTest: the 16 programs of vehicles, traffic, haptics and shared matches pass, `nemi_tests vehicle` (9103 checks) and `nemi_tests traffic`
  (31774 checks) too.
NOT RUN: the whole suite, Metal, WebAssembly, MSVC, macOS, iOS, Android.

Next: the other mechanics (senses, locomotion, perks), tornadoes and tracks in snow.

# Vehicle and sports library demo

Implementation c3a7fe9e29 from cf3db29a52. The last project measurement was 31.4% switched and 58.6% written.

- `engine/fledge/game/library_vehicles.fdg` follows `examples/native/libraries/VehiclesSportsConsumer.cpp`. It reads both inline fixtures through the rule rows, seats the driver, applies bot input, damage and standings, then runs the sports coach and kickoff. Settings and all records must succeed before publishing to the projection.
- Car definition encoding follows `VehiclePersistence.h` for the supplied default controller, single zone and penalty. The track has unit normals and zero grid yaw. Sports definitions follow `SportsPersistence.h` for one slot. These helpers are specific to those fixtures.
- `tests/fledge/modules/library_vehicles_test.fdg` passed 2/2 on each of fixed and float. A line continuation was corrected during check.
- `python3 -B tests/tools/fledge_library_vehicles.py "$BUILD"` compiled the actual C++ consumer against each existing macOS arm64 build and ran the same documents through Fledge. Both modes matched all 24 output rows including every stored byte, all hashes and four refusals. The two valid inputs exercised default and tuned settings. No CMake, engine rebuild or whole-project suite ran here.

Next integrate `initialize` in the project installer alongside progression. No changes to the native consumer.

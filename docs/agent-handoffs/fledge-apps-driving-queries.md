# project driving query parity

Plan 2f49b376b0, implementation 041cd76890 on the commerce stage.
DrivingApi.cpp validates the player integer even without an enabled driver,
but tolerates invalid entity arguments. twin_units uses rule_api.lives for
the native live unit and transform check and delegates to direct_control
and driving for vehicle_of, driver, is_vehicle and signed speed. Only the
project VM exposes the four queries. Lexical shadowing is preserved.

The initial two-bot version of tests/tests_driving.inc raceMap had no
player-driven hero. Set player one to human for the actual comparison.
The bot car stays driverless. The human car is occupied and stationary at
tick 1 and moving at tick 18. The invalid player disables its handler.
project_driving_test.fdg and project_commerce passed 380 checks per mode.
Native and standalone script logs matched. Checksums e252906016583ea5
and 27b413e9b433756e, invalid player 897c7b4fdec8fe50 and a0308347ff7b0e2f.

Fixed loop 17 to 14 ms, step 6.287 to 4.640 us. Float loop 16 to 13 ms,
step 5.589 to 4.366 us. Both p95 values dropped from 7 to 6 us. Next
check this fixture after changing vehicle damage and track loading.

Run tests/tools/fledge_headless_raid.py with the original C++ runner from
257968fad3, the corresponding AUTO standalone binary and the template root,
plus --benchmark. Repeat with the float pair and --float. Timings are Mac
arm64 Release medians over eight alternating pairs after warmup, seed 7,
120 game seconds, 2400 ticks. These measure the complete simulation loop.

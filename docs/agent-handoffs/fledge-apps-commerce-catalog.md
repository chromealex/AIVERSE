# compiled commerce comparisons

Plan ce7d9367d9, implementation 29676ec024 after db5edadd73.
Default.cmake tracks twin_commerce. The binary comparison covers SOURCE,
BAD and PACK from project_commerce_test.fdg. All script output and the
six checksums in fledge-world-project-commerce.md matched. The combined
commerce, career, cold archive and actor archive run passed 385 checks
per mode. Cross-binary actor restores and shared saves also passed.

Fixed and float loop times dropped from 4 to 3 ms, p95 step from 2 to
1 us. Compare services next. No change to native twin dispatch.

Run tests/tools/fledge_headless_raid.py with the original C++ runner from
257968fad3, the corresponding AUTO standalone binary and the template root,
plus --benchmark. Repeat with the float pair and --float. Timings are Mac
arm64 Release medians over eight alternating pairs after warmup, seed 7,
120 game seconds, 2400 ticks. These measure the complete simulation loop.

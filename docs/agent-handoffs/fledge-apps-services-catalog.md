# compiled traffic service comparisons

Plan f4ee23f7b9, implementation a0005b5f6c after 5d05c9d362.
Preserve the project-only driving, prompt and services branches when
merging the VM. Track twin_services in Default.cmake. The three service
fixtures include the actual terrain file. SERVICE overrides (SOURCE),
release at tick 2 (FREE) and six argument errors (BAD) matched the script
messages and native checksums from fledge-world-project-services.md.
The direct populated ledger unit test remains Fledge-only.

Fixed 14 to 10 ms, step 4.760 to 3.304 us and p95 9 to 6 us. Float 13
to 10 ms, step 4.395 to 3.192 us and p95 8 to 6 us. No slower step,
p95 or loop across seven workloads in each numeric mode. Shared actor save
exchange passed both ways. Both the initial build and the combined build
including service calls, the region controller and vehicle loader passed
32/32 CTests and matched 108 native rows. Final Income loop 17 to 8 ms
for 11000 ticks. Six float project hook comparisons passed. Next exercise
the populated ledger through a long-running town fixture in both binaries.

Run tests/tools/fledge_headless_raid.py with the original C++ runner from
257968fad3, the corresponding AUTO standalone binary and the template root,
plus --benchmark. Repeat with the float pair and --float. Timings are Mac
arm64 Release medians over eight alternating pairs after warmup, seed 7,
120 game seconds, 2400 ticks. These measure the complete simulation loop.

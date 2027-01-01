# compiled prompt callbacks

Plan fde97b0165 and implementation b1e1c96396 after f5a684ab2c.
Default.cmake tracks twin_prompts. Merged the driving and prompt query
allowlists, lexical shadowing and dispatch together. All eight native
checksums and script messages in fledge-world-project-prompts.md matched
the two standalone runners. This covers interaction, menu choice, invalid
handlers, clipping, protected conversion and conversion errors. Values
without a conversion can still format as a type name instead of a Lua
address. Keep that case outside the parity claim.

Loop 4 to 3 ms, p95 step 2 us in both versions in both modes. The full
fixed run matched 108 native rows and Income took 15.5 to 7 ms for
11000 ticks. Next check the traffic services with the same dispatch.

Run tests/tools/fledge_headless_raid.py with the original C++ runner from
257968fad3, the corresponding AUTO standalone binary and the template root,
plus --benchmark. Repeat with the float pair and --float. Timings are Mac
arm64 Release medians over eight alternating pairs after warmup, seed 7,
120 game seconds, 2400 ticks. These measure the complete simulation loop.

# grid path and segment comparisons

Plan c28d9991ae, implementation 75d295ff5f with optimizations c19b91cea4,
4cca934cc1 and 97695f2d89. ScriptGrid.cpp uses integer zero-based keys
and accepts true only for unlabelled masks. Labelled cells must be Lua
integers. The two project-only calls delegate to game/rule_grid.fdg. Keep
the explicit sample-limit error separate from a blocked line. Skip the
frontier only for an unobstructed axial path, falling back on walls. The
line check skips duplicate centre probes, never margin probes. Integer
axial lines with density at least two visit each sampled cell in order.

The original empty map ended too soon for timing. The new two-player
fixture runs the changing mask on every tick for 2400 ticks. C++ and
Fledge match the first 20 ticks (a058d8a7214640dc and 42158c18e2e37760)
and all six error diagnostics (4430c1254b4cf3c5 and 2a9b8145ea96b329).
Initial loop 9 to 10 ms in each mode was a regression. The first path
change alone still missed step parity. After argument and table changes,
fixed loop 8 to 8 ms, float 9 to 8 ms. An extra 24 pairs gave 9 to 8 ms
fixed and 8 to 8 ms float. Mean tick medians in us 2.856 to 2.806 and
2.866 to 2.850 respectively. Treat these small differences as parity.
Next measure large masks separately before drawing conclusions about them.

Run tests/tools/fledge_headless_raid.py with the original C++ runner from
257968fad3, the corresponding AUTO standalone binary and the template root,
plus --benchmark. Repeat with the float pair and --float. Timings are Mac
arm64 Release medians over eight alternating pairs after warmup, seed 7,
120 game seconds, 2400 ticks. These measure the complete simulation loop.

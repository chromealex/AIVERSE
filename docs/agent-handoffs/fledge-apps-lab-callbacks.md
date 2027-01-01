# Lab callback order and minute reports

Base 3773d576e5. Registration d3e0d64276, implementation 58262fcaac, AUTO input reader 068d85618a.

The original Lua rewind and bounty timers include restored, respawned, paid, expired and tracked counts. The previous compiled handlers omitted those fields despite equal checksums. The general VM handled reordered chunks but regressed at p95 (437.5 to 613.5 microseconds). Register the six verified handlers in project order after checking both imported libraries as well. Keep explicitly bound lists strict. Reordered edited sources still go through the project reader.

## Mac arm64 Release

- headless_lab module passed, including missing and modified imports, duplicate entries and nonzero counters.
- Compared against native 257968fad3. The plain, composed and mapped AUTO tests passed with cross-replay and resume, identical logs, save and AI bytes, seed 1, 1220 ticks, 51 commands, 2290a2b443187496. Swapping the last pair also reversed the two report lines. Edited fire logged its own message and unsupported code was rejected.
- Eight paired runs on reordered Lab with one worker measured median loop 256 to 62 ms and p95 tick 439 to 123.5 microseconds. Income over 11000 ticks measured 16 to 8 ms. All 108 deterministic checksum rows matched.
- Desktop selection passed 31 of 32 tests initially. AUTO Lab parsed the old inline list and rejected an unchanged copy. Read the shared files definition instead. The failed test passed on rerun including stale input rejection.
- Float headless-only passed six hook comparisons with eight runs each. Normal Lab minute output and checksum 5305b7dd0bce251e matched native float.
- Progress remained 31.4% switched and 59.3% written. This stage improves already ported code.

Next check additional edited script patterns on the ordinary reader against native. Keep native selection for unsupported inputs.

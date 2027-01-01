# Static Income with an ECS owner

Base 6d8ca86741. Registration 3c44c66b58 and 7030a05e40. Implementation d7b53b53bc.

Compared examples/native/income/Income.cpp, tests/game/native_system.cpp and the C++ runner. The generic Income owner matched the static checksum but accepted a Lua twin. The static owner must refuse. Use game/income_typed.fdg as the staged installer for the exact typed directory with or without the shipped twin. Reuse resource_goal for configuration and grants. Keep the two pinned v1 fields in an encoded typed resource and reject incompatible settings before publishing a restore. No generic kit substitution.

Mac arm64 Release, deterministic:

- Linked a createTypedIncomeModule registration from the original Income.cpp with the flags, runner objects and libraries of 257968fad3. The linker warned about common-section alignment.
- The income_typed module test passed tick zero, subsequent credit, absent Lua owner and transactional rejection of changed resource or amount.
- Built NEMI_HEADLESS_ONLY AUTO. tests/tools/fledge_typed_income.py passed against that native reference and via CTest. Seed 7, 200 ticks, e3bc4c0d6b1da5e9, matching logs, saves, AI bytes, replay and cross-resume. Missing twin originally expected exit 0 in the new test. Both programs return 1, missing income and 21 ticks. A discovered twin instead returns refused and zero ticks.
- headless_speed.py over 11000 ticks, seed 7, one worker and eight pairs gave 17.5 to 8 ms median loop and 2 to 1 microseconds p95. Checksum d47cecc1ef89e6c0.
- fledge_headless_copies.py passed for both static directory shapes, mutated Lua, original LivePatch and other project selections. Float runtime and nonstandard typed factories still need separate comparisons. Last progress 31.4% switched, 59.4% written.

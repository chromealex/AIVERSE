# Prompt decisions and native snapshot checks

2026-12-29. Base `a69bfb15fc`, compiler `daf7494932`. `python3 tools/fledge/progress.py` reports 31.2% moved and 55.4% written. Tests do not count toward the port.

The C++ fixture called the removed consumePrompt. Its selection sequence now goes through match_run's real queue and prompts.consume_prompt. The callback checks that the choice closes before it opens the next menu. The native fixture still checks declared component and resource access, deep and copy-on-write snapshots, and serialized restores using the remaining showPrompt operation.

- Reference on macOS x86_64 Debug. Inserted the body of consumePrompt from `d5df4972c4^:engine/game/Prompts.cpp` into a temporary copy of the pre-change fixture. Printed hashPrompts immediately after choosing option 2. Both snapshot modes passed and gave `10423704044346571879`. Compiled that fixture and the revised one with the prompt target flags, Prompts.cpp.o and the engine, Fledge and native registry archives. Both returned zero.
- `python3 tools/fledge/module_tests.py prompt_ecs` passed. After recording the native value, `fledge test prompt_ecs_test.fdg` and `fledge test --feature float prompt_ecs_test.fdg` each passed 146/146 including imports via a temporary link in engine/fledge. Both first pick and replay check the C++ value.
- Next run the regular CTest target after the independent MatchCrossing build failure is fixed. No C++ prompt dispatcher was added back.

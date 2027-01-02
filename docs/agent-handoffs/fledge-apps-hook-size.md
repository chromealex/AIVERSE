# Larger imported Lua hook bodies
Apps, claude/project-thread-85kgdi.

Implementation 4cdeac7500.

The C++ Income module accepted both literal test blocks from twin_ieee_test
together with the 20,000-pair sweep. Fledge previously refused that input
at tick zero. Allow 4,096 tokens for extended imports while retaining the
1,024 limit for the old grammar, 16 KiB source cap, depth and execution
checks. This remains a bounded subset of the native Lua VM.

lua_tokens passed 7/7 in each numeric mode, including exact limits,
overflow and execution of 300 assignments. Rebuilt deterministic
nemi_headless and compared the combined script against C++ on seed 37.
Both completed 42 ticks with firstDivergence -1 and the same 40-line
digest as the standalone sweep in fledge_headless_income.py.
Next check diagnostic source locations for failures in long hooks.

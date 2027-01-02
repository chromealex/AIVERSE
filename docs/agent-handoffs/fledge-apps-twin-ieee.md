# Bit arithmetic in native module hooks
Apps, claude/project-thread-85kgdi.
Implementation 84ec13747c.


Compared ScriptIeee.cpp, Script.cpp and NativeLua.cpp with the compiled
rule kernels. Imported hooks originally rejected assert and treated f32
as a field. Hook dispatch now covers 18 binary32 and 10 binary64 operations,
including environment checks, two-result sincos, zero-based grids, blockers
and raw owner identity. The Lua VM and its C registration still have callers.

The three twin_ieee tests passed in fixed and float. C++ and the rebuilt
Fledge headless both ran the literal assertion blocks for 42 Income ticks
without divergence. The independent 20,000-pair arithmetic sweep reproduced
the native digest in tests/tools/fledge_headless_income.py. All 15 headless
CTest cases passed. Combining both probes in one script exceeded the
importer's 1,024-token limit on Fledge. Follow up with a bounded extension
and retest the combined script. General Lua helpers and pcall remain outside
the supported subset.

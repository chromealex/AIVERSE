# Project callbacks and match tables

Base 77e24276b5. Registered in d1c1648ef5 and cbde23e1cf. Implementation
0ff1cce0bb, alias correction and tests ac01f0651c. Last coordinated
progress.py reading was 31.4% switched and 59.1% written.

- game/project_tables.fdg converts a match table to a VM record with load,
  and a scalar or group with value. Both use game/twin_map.fdg, now including
  boolean keys. A separate 1,048,576-slot conversion budget bounds expansion
  of shared graphs. Errors roll back arena growth and restore the instruction
  allowance. This budget is a VM guard, independent of Lua memory accounting.
- store replaces the contents of the match root. It follows ScriptEngine.cpp
  restoreState for child identity. The first implementation reused old children
  through tables.restore and failed the two-key alias case with 2,2 in place of
  1,2. A fresh set of maps now preserves only root identity. Invalid child values
  are omitted in Script.cpp order with the first diagnostic returned. strict
  rejects invalid timer arguments. The caller handles an absent timer argument.
- The old serializer follows cycles to depth 32. The native harness first
  crashed with exit 139 on a self edge without Lua stack reservation. The
  committed standalone oracle calls lua_checkstack(L,128) before the traversal.
  The production Lua stack handling remains unchanged.

## Verification

Run tests/fledge/compare/old_sums/project_tables.cpp with the C++ game and Lua
libraries, using the link dependencies of nemi_livepatch_object_tests. The fixed
C++ output matched all archive lengths, FNV64 values and diagnostic paths in
tests/fledge/modules/project_tables_test.fdg. Mixed keys with embedded zeros
produced 209 bytes and 7197855555933334466, the bad function 85 bytes and
7975617680391055307, the cycle 1340 bytes and 60893987424107623. Native
strict validation and deserialize/serialize round trips passed. The fixed fx
golden only applies to fixed builds. Float checks the fx bits after conversion.

Fledge check passed. The interpreter passed 5/5 project_tables_test and 5/5
twin_map_test in each of fixed and float. Five batches of 1,000 checked mixed
archive round trips took median 4.41 ms in Fledge run (read, value, strict,
strict_bytes, then clear the record arena) and 17.62 ms with the existing
x86_64 native libraries. Different machine targets and build settings preclude
a speedup claim. This measures serialization, not whole match time.

Next integrate the callback cache at the host boundary before clearing the VM
arena, and test rollback across multiple callbacks. The converters themselves
retain no handles between invocations. No CLI switch or C++ removal here.

# Spatial world publication and streaming

Base `e3cb7407f8`, registration `7a2edc4935`, implementation and tests `fa0ce83fcd`.
Last integrated progress before this change was 31.4% switched and 59.7% including Ready.

## Contract

`engine/fledge/game/spatial_world.fdg` covers the host contract of
`engine/mechanics/world/SpatialWorld.h` against `engine/world/fledge/SpatialWorld.cpp`.
A process host must create **one** `sequence()` shared by all worlds, including temporary worlds.
It supplies the native static atomic counter explicitly. The host excludes changes during reads.
Keep these identities out of match state. A failed geometry update still reserves its numbers.
A copy preserves box and face generations. Successful publication consumes the candidate data
and advances the live version. Rejected publications keep both worlds intact.

Use `world_solids` on `w.data` for `born`, `query`, `blocked`, `cast` and `cast_one`.
The same module owns `bounds` for triangle validity, `against_box` and `overlap`.
Use the host operations for writes. For enumeration take one ordered `rows` snapshot
and reuse it for `lower` searches. Point lookup uses `find` or fallible `at` without sorting.
The stream uses `cell_loads.Place` ordering and preserves old residency through retries.

The header is Ready for callers. Existing C++ consumers and generated exports are unchanged.
The next integration should supply a single shared sequence when moving a caller that
stages spatial edits, then measure its iteration pattern before replacing the native owner.
Fresh enumerations currently allocate independent lists instead of caching a mutable view.

## Checks

Built `tests/fledge/compare/old_sums/spatial_world.cpp` twice on macOS ARM64 with clang++
C++20, -O2 and NEMI_NUMERIC_FLOAT 0 and 1 against matching prebuilt Release
nemi_world, nemi_engine and nemi_fledge archives. Both versions use the same spatial header
and host implementation as `257968fad3`. The current kernel also has an early exit for
`any_hit` outside this trace. The linker warned about common-section alignment.
The two probe outputs matched byte for byte.

```
 0 1 1 4 4 8 10 11 12 14 L-1 L7 L1 L1 L3 U-1 U7 U1 U3
256 pairs 783
```

`tests/fledge/modules/spatial_world_test.fdg` checks the same transitions and callback order.
Its shared-sequence case checks disjoint ranges and the final counter independent of scheduling.
The native probe uses four threads. Fledge chooses the worker count.
Fixed a syntax issue with an inline increment and replaced the test's rejected repeated
struct initializer with an explicit map. Fledge check passed. All three filtered tests
passed under JIT and interpreter in fixed and float. Unfiltered JIT passed 26/26 in each mode.
No full build, generated changes or land run in this branch.

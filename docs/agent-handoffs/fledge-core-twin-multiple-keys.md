# NativeLua multiple assignment key checks

Base `36e10fd8aa`, registration `5aa5aa317e`, test changes `e789224f86`.
Shared port measurement 31.4% switched, 59.1% written.

The fixed interpreter reproduced the combined suite failure at
`tests/fledge/modules/twin_multiple_test.fdg:98` (6/7). After `832c3ff5f7`
the extended hook loader accepts a dotted 129-byte field and reports the error
at the write. The old negative test still expected a load failure.

## Native comparison

Built and ran `tests/fledge/compare/old_sums/twin_state_proxy.cpp` with the
x86_64 livepatch test flags and engine libraries. The real `makeLuaTwin`
loaded both scripts. In `engine/game/NativeLua.cpp`, `valuesNewIndex` calls
`keyArg` on assignment. Both ticks reported
`tick: meter.twin.lua:1: s.v: key must have 1..128 characters`.
For a long key on the left the right-hand destination already held 2.
For a long key on the right neither destination changed. The executable exited 0.

## Regression checks

The extended loader and named module now both check the error count,
diagnostic and partial state in both write orders. The strict single-tick
parser still rejects the oversized key. No runtime changes.
Pinned interpreter filters on the targeted modules passed:

- `twin multiple` 8/8 fixed and 8/8 float
- `twin syntax` 12/12 fixed
- `twin state proxy` 5/5 fixed

Next run the full module matrix in the integration tree. Only targeted
filters and the native reference ran here.

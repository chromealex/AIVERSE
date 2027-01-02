# Dynamic module keys in match snapshots

Implementation 3ed5547ba1.

Branch `codex/nemi-dec29-port`, starting revision `c53f619ef4`.
Engine progress is 31.3% switched and 56.0% written at handoff.
This stage uses the companion NativeModules.legacy map and its archive
and hash support.

`engine/sim/NativeState.h` defines two independent maps per legacy
module. In `engine/sim/Simulation.cpp`, saveState and loadState copy
the World, including the NativeStore resource. The set of scalar keys,
array keys, vector lengths and contents therefore all follow the
snapshot. The old Fledge snapshot used the current scalar keys during
restore and had no way to recover deleted keys or arrays.

`game/match_run.fdg` now writes both maps in sorted key order only for
registered legacy entries. The counts delimit them before the next
entry or persistent ECS payload. Restore repopulates the same maps so
callbacks keep seeing the module state. It reconstructs each vector
from snapshot words. Direct writers still call before_write before
mutating a shared world. Fixed projections and command snapshots keep
their existing representation. This change only affects in-memory
moments.

The first two new tests failed on the old snapshot path. Replacing a
key broke the first assertion and growing the number of fields shifted
the reader into the following ECS data. After the change, all three
`native moment` tests in `tests/fledge/modules/native_moment_test.fdg`
passed under the interpreter in both numeric modes. They cover mixed
typed and legacy modules, empty tables and vectors, a key common to
both maps, repeated rollback, shared moments with distinct pending
commands, reuse of a shared holder, a following project pool, and
rollback after a late failure while loading a different set of keys.
The same archive also loaded successfully without the truncation.

No native build, external network or full suite was run. Next verify
the generated game and cross-runtime checkpoints through land.sh.

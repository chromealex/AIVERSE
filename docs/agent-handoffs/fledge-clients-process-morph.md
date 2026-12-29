# Ordinary MORPH constraints

Implementation f25eb6f605.

Base `8ba40de43d` on `codex/nemi-dec29-port`. The last integration
measurement with `python3 tools/fledge/progress.py` was 31.3% switched
and 55.7% written.

Compared `engine/world/MorphEcs.h` and `engine/world/fledge/Processes.cpp`
with `engine/fledge/game/process_morph.fdg`. The map bindings follow
`WorldProcessesExtendedAuthoring.h` and `WorldProcessesExtendedLinks.h`.
As in `WorldProcessesSuite.h`, call `install(r,items)` when the suite
enables ordinary MORPH, even without authored components. A host that
also supplies quantized contacts can instead use `bind(r,items)` and
pass its runtime to `enqueue_impact` at the contact barrier.

Nodes start at the authored rest position. The v1 component payloads
are 86 bytes per node, 49 per spring, 33 per force and 29 per impact,
excluding the entity and pool count. The existing `morph.ready` and
`morph.advance` operate on staged node and impact data. The adapter
marks both ECS pools changed only on success. A pending contact can
combine with another on its tick, with saturation on each axis.

The initial check caught an immutable local copy of a value struct in
the impact merge. After making that local mutable, pinned `fledge check`
passed. `fledge test --interpret --filter "process morph"` on
`tests/fledge/modules/process_morph_test.fdg` passed 5/5 fixed and
5/5 with `--feature float`, 162 filtered each. The fixture takes the
anchored pair, authored force and tick-8 impact from
`tests/world_processes_gamecore_native_test.cpp` and omits the gravity
bindings and other bodies. With ordinary constraints the spring adds
-20 on X, drag leaves velocity 4 and the new point is (142,18,25).
The test replays this value after restoring a pending contact.
Other checks cover tick refusal without partial consumption, stale
handles, damaged archives, empty maps and refusal of gravity bindings.

This was a source comparison. No native build or full simulation run.
Next compare saves and COW rollback through the integrated
world_processes module after the build pause. PHYSIS gravity, physical
contact capture and rendering remain with their separate owners.

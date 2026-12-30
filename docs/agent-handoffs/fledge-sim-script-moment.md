# Script state in match snapshots

Implementation 4324de3af2.

Branch `codex/nemi-dec29-port`, starting revision `ebe187ddd8`.
Last tracker 31.3% switched and 56.0% written.

Compared the world copy in `engine/sim/Simulation.cpp` with
`engine/game/Script.h` and `ScriptEngine.cpp`. The user script store
holds canonical state, the start flag and disabled handlers/functions.
Timers keep queue order and the next sequence. Area membership retains
sorted unsigned handles. Each entity can have its own ScriptData.

In standalone Fledge the matching fields live on rule_scripts.Scripts.
The ScriptStore and ScriptCooldowns holders already in crossing carry
no fields. Keep the existing cooldown matrix once, followed by user
state and the entity table pool in hash order. The latter is independent
of user handler registration. Native module fields, project parts and
the extra module payload still follow the script section. This changes
only moments. Save and replay formats are unchanged.

Canonical table bytes use the existing save codec. The restore updates
surviving groups at the same keys in place. Pool rows retain their table
by full entity handle across dense row moves. Removed groups and deleted
entity data are recreated from their bytes. As with disk saves, persistent
data is a tree of values. Cross-key object identity is outside the format.
Callbacks, diagnostics, transient recursion guards and the current step's
effect queue are outside the C++ world copy and this tick-boundary snapshot.

Before the change both initial probes failed after rollback. In isolated
staging the interpreter passed both in fixed mode and all three including
the additional entity-only case in float mode. Tests cover start and
timer replay, handler metadata, high-bit handles, nested tables, entity
row moves and shared moment reuse. No full build or full suite.

Integrated on `30fef9b20d`. The filtered interpreter check
`--filter moment` across script_moment_test, headless_cow_test,
native_moment_test and twin_orders_test passed 8/8 in both fixed and
float modes, including all three new cases. Next run the complete module
gate together with the other changes to the match host.

# Owner access diagnostics and ECS world exchange

Base a02abb8cbf, registration 82526a134c, implementation 0307da6ec5.
Last shared progress was 31.4% switched and 59.3% written.

## Scope

engine/fledge/ecs_world.fdg records component and resource reads and writes,
structural activity and type names. Adjacent accesses to the same ID in
one channel collapse. Clearing a report retains names. Destruction reports
tracked components in ID order even when their pools were installed in
reverse order. Direct slot lookup is internal. Use read_row for observation
through the world, write_row for mutation and changes before in-place edits.

engine/fledge/ecs_registry.fdg binds diagnostics to registered storage.
set_audit accepts none to detach. Copying, restoring or clearing the world
keeps the recipient's recorder. Snapshot operations do not log gameplay
writes. swap exchanges two quiescent registry slots by reference, preserving
the entire storage including deferred destruction, existing snapshot targets
and active access bindings. Use slots for the current owners after exchange.

Resolve prepare_write on the owner before parallel updates. Lanes access
disjoint raw rows and report touched indices at the owner barrier. This
avoids any worker writes to diagnostic vectors. The Fledge API relies on
the owner contract and parallel-loop restrictions. It does not expose a
thread ID check for arbitrary foreign callbacks. The separate match probes
in game/system_access.fdg still check actual changes to borrowed data.

## Verification

Built tests/fledge/compare/old_sums/ecs_audit.cpp with Clang C++20 -O2,
NEMI_NUMERIC_FLOAT=0 and 1. Outputs agreed byte for byte. The first trace
was 1021/12/010/10/1/3 (component writes, reads, resource writes, reads,
structural flag, distinct names). Removing both tracked components gave
01////1/3. After the exchange only the world with queued destruction
lost its entity. The original owner kept resource value 5. The native
probe called the recorder directly from a worker, whose reports were
ignored. The managed parallel write produced the same owner trace
010/1///0/3 and row value 21.

tests/fledge/modules/ecs_audit_test.fdg passed 8/8 per mode in both normal
and interpreted runs. ecs_copy_test.fdg passed 10/10 per mode in both.
ecs_registry_test.fdg passed 11/11 and ecs_journal_test.fdg 9/9 per mode
in normal runs. Counts include dependencies. The initial checker found
a clash with the local has function. The name lookup now uses get.
The compiler also checked anim_world.fdg. No full builds or speed claims.

No Ready entry for the whole engine/core/ECS.h. The generic API still has
differences in exception-safe conversion when user copy constructors fail,
lazy packed-world ownership diagnostics and direct calls from foreign
threads. Verify these and the full generated consumers before retiring C++.

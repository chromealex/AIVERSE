# Garrison collector allocation

Implementation 1f8d51780e.

Branch `codex/nemi-dec29-port`, starting revision `bb5934aa92`.
Engine progress is 31.3% switched and 56.0% written at handoff.

Compared `game/economy.fdg` with `sysGarrison` in
`d5df4972c4^:engine/game/Economy.cpp`. The C++ vector holds 256 pairs
of entity and status pointer. The Fledge port created 256 separate
pairs and cloned each one on every tick, including maps with no
garrisons. The rule matching the greatest expiry and then highest
entity index still transfers balances into the original status.

An empty garrison pool skips growth and releases. Route groups still
run last, so removing the final garrison retires stale send groups.
The collector table is built only when a matching status exists.
The empty pair is shared since selection replaces an entire slot.
The winning pair comes from the candidate list. Removed its unused
shallow clone helper in `game/clones.fdg`.

Three tests in `tests/fledge/modules/garrison_test.fdg` passed under
`--interpret --filter garrison` in fixed and float modes, both with
the old economy and clones files and with the new files. They cover
stale groups, both growth paths, rules with no receiver, cap, refund,
tie-breaking, status identity and balance transfer. One intermediate
check was blocked while a parallel edit was adding CoreScratch.separation.
It passed after that field landed in the shared working copy.

The integrating agent measured garrison's contribution to peak RSS
growth via getrusage over 5000 Lua Lab ticks at seed 2. It fell from
52736 KiB to 0 KiB. This measures new high-water marks inside the
system. It does not measure total allocator traffic or live heap.

Next regenerate game C through land.sh, rerun the match checksum
suite and measure the remaining systems. No standalone build or
full catalog was run for this isolated change.

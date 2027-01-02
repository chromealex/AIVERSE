# Restore checksums for small simulation values

Branch `codex/nemi-planet-headless-physics`, base `08b7a2b890`, implementation
`fe9a36a018`. Last shared progress.py reading was 31.3% switched and 58.3% written.

## Scope and comparison

At Skirmish tick 40 the Release timing probe measured about 0.36 ms for
an eager snapshot, 0.74 ms to read a save and 5.8 ms for 100 checksums.
A restore check compares every requested tick in four worlds including the
original run. Skipping verification or skipping the read rollback guard
would lose coverage. Both remain intact.

`game/digest.fdg` handles u32 and u64 primitive values fitting in two bytes
by processing the two low bytes and combining the multiplications from the
remaining zero bytes. This keeps the exact little-endian FNV-1a value of
`engine/core/Hash.h`, including modular overflow. Section traces still
record each original primitive and kind. Raw and text handling did not change.

An independent native Hasher run alternating u32 and u64 over 0 through
65535 returned 6720924447283092261. Appending the signed and unsigned
boundary sequence gave 1082573046354818397. Both are pinned in
`tests/fledge/modules/restore_digest_test.fdg`. The first test build
needed an explicit u64 for the high bit literal. The staged restore,
project, CLI, lab, desync and digest tests then passed 363 cases together,
and the focused float run passed both new cases.

## Release verification on macOS ARM64

Median runner sim time in ms for C++ `257968fad3`, previous Fledge
`f1394fec91` and this change. Rotated order, seed 1 and one worker.
Skirmish ran ten seconds with verification from second 2. Lua Lab ran
three seconds from second 1. Timings use 21 warm runs for the main pairs
and 15 for the extended and single-check cases.

| Project and checks | C++ | Before | After |
| --- | ---: | ---: | ---: |
| Skirmish, disabled | 14 | 14 | 14 |
| Skirmish, 1 | 18 | 20 | 20 |
| Skirmish, 50 | 35 | 37 | 33 |
| Skirmish, 50 COW | 36 | 37 | 33 |
| Skirmish, 150 | 78 | 82 | 72 |
| Skirmish, 150 COW | 80 | 81 | 72 |
| Lua Lab, 20 | 23 | 24 | 24 |
| Lua Lab, 20 COW | 24 | 25 | 24 |

Skirmish wall time for 50 checks was 53.2 / 44.9 / 41.3 ms and COW
54.5 / 44.7 / 41.2 ms. Startup on the build volume varied substantially,
particularly for Lua Lab with individual wall times ranging from 32 to
637 ms. No startup improvement is inferred from those runs.

All CLI results matched after normalizing the timer. Tick-40 archives and
AI sidecars matched byte for byte between both languages and both snapshot
modes. Skirmish used 142369 bytes, Lua Lab 148332 and the AI files 14988.
Loaded COW saves in both directions and verified another 20 ticks.

The measured Skirmish gap for 50 checks is closed. Lua Lab eager verification
still has a 1 ms gap, and a single Skirmish check retains a 2 ms fixed cost.
Next isolate fresh world setup for short intervals and run the merged gate.

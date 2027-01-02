# Shard journal

Base bd7a3aecb6, implementation 1dfc25a679, native comparison 0958dbe8a9.
Latest shared progress.py result was 31.4% switched and 58.9% written.

The new engine/fledge/shard_journal.fdg uses the existing world_wal frame
codec, recovery and writer and the kept_file world-session.lock mechanism.
It covers leases, journal ownership changes, stopping before or after memory
writes, packed length-prefixed records, split snapshots, atomic publication,
torn tails, damaged inputs and cleanup of stale generations. The caller must
close each file-backed journal when finished. Ownership of the directory is
exclusive. Unlike the native wildcard cleanup, unrelated world.* filenames
are left alone. macOS and Linux publish from an exclusively created temporary
through the opened directory and refuse to truncate another staging file.

## Checks

* With Fledge 7e23e18aa9 the new shard_journal_test passed 3/3 in both
  numeric modes. Lock competition, stale leases, damaged snapshots, invalid
  record lengths, recovery and failure before publishing are covered.
* Ran python3 -B tests/tools/fledge_shard_journal.py on the arm64 native
  reference. The probe compiled the actual ShardJournal.cpp, then Fledge
  Release opened and recovered the C++ files. C++ then opened and recovered
  the Fledge files. The 8 MiB + 3 snapshot and packed records, including
  empty and binary data across a frame boundary, matched byte for byte.
* Median elapsed time across eight measured runs after warmup for 10,000
  four-record appends and 312 replacements was 0.822 ms native and
  0.420 ms Fledge. This measures the in-memory journal only.

Marked the two journal files ready for consumers. No source was removed.
The live check ran on Darwin only. Exercise other platforms independently.
Next connect the same memory journal to WorldShard and ShardTrial.

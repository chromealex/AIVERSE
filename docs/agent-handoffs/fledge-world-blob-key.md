# Script blob key lookup

Base `e00e9b4c43`, implementation `6d8eece2b7`. Last shared progress was
31.3% switched and 58.4% written.

The native `engine/game/Script.cpp` lookup now passes two read-only views to
the Fledge scanner. The full Lua deserializer still needs its own `getU64`.
The shared scan in `engine/fledge/game/tables.fdg` handles both string calls
and borrowed arrays. It reads only top-level keys, returns before reading a
matched value, rejects a missing earlier value, and enforces depth 40 for
skipped tags. Malformed nested counts preserve the old unsigned wrapping
of twice the pair count. This applies only to lookup, never to loading state.

The shared library owner must add the generated header include to Script.cpp,
import game/tables and expose the following alongside the other game exports
before a native build.

```fdg
@export(nemi_game_fdg_blob_has_key) fn blob_has_key(blob,key:[u8]) -> bool = tables.blob_has_key_bytes(blob,key)
```

The pinned compiler copies incoming str data through tn_mk. The isolated
Release export for two byte arrays used tn_lib_view_in instead. On the fast
path the runtime advances its arena cursor for two array headers pointing
directly at the caller's buffers. The scanner uses a static accessor, integer
offsets and bounded recursion. It makes no table, reader, slice or heap copy.
The ABI is limited to signed 32-bit array lengths.

## Checks

- `tests/fledge/modules/script_blob_test.fdg`, interpreter filter
  `script blob`, passed 5/5 deterministic and 5/5 float. The first staging
  attempt missed the existing gpu.c link. Restoring it in the external test
  directory allowed both suites to run. The new vectors check all truncations
  through 42 levels, missing values, invalid tags, wrapped counts and empty keys.
- Compiled an isolated Release library with just the export above. Linked it
  with the new C++ caller and the original getU64, skipValue and blobHasKey
  extracted from the base. For 2,000 seed-7 mixed binary tables, prefix cuts,
  byte mutations and explicit depth/count edge cases, 288,532 results matched
  (108,200 true, 180,332 false).
- `git diff --check` passed. No shared generated files changed. The integration
  owner still needs the full library regeneration and native script tests.

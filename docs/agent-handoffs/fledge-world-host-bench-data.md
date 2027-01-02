# Entity script tables in mixed bench matches

Base `e8e6570f2c`, target `6.0.0`. Plan `8dcbf6b7ed`, implementation `fcba05c8db`, generated game library `1fdd0c57d8`, ECS audit `c771ce88e3`.

## Contract

`engine/fledge/game/host_rules.fdg` admits the standalone bench registration to native GameCore. A bench session receives entity handles and canonical script table bytes from the ECS. Bind rejects dead or duplicate entities. Before the native host takes back the match, snapshot the list of touched entities before flushing script diagnostics. Emit surviving rows once, in first-access order. This preserves preexisting table keys, the dense ScriptData order used by saves and each blob's hash. Other hosts retain the previous wire format.

`engine/game/fledge/MatchSession.cpp` uses the native hash and only requests a COW write for changed blobs. The little-endian fast path compares bytes in the transfer buffer. Serial is a Lua cache stamp and is excluded from save and hash. The current path still decodes every existing table when borrowing a bench match.

## Checks

- `tests/fledge/modules/host_rules_test.fdg` compiled and interpreted, fixed and float, 365 checks each. Covers extra keys, duplicate rejection and empty second transfer.
- `tests/game/script_data.cpp` compares mode 6 with real Lua on existing units, including a pre-seeded second entity, health changes, individual blob bytes, FNV, whole-match checksum, deep/COW rewind, fresh load and access audit. Release CTest passed script_data, script_query_access, native_system and livepatch_lua_twin. Feature manifest passed. Client linked and bundled without an interactive run.
- `tests/tools/fledge_direct_rules.py RUNNER --bench-only --compare REFERENCE` ran all 21 original bench maps including 5000 units. Both mixed and standalone builds agreed with their respective Lua references on logs and replay. The 100-unit data map also passed snapshot, serialized and fresh serialized restore, load and replay at 200 ticks with final checksum `ab8ea07c17c48b2c`.
- Mac arm64 deterministic Release, one worker, medians of 11 alternating pairs in ms. The first mixed run overlapped compilation (791.677 → 785.312 ticks, 958.717 → 961.036 wall). A separate run after compilation compared the mixed host at `e8e6570f2c` with the new mixed bench path (789.897 → 773.232 ticks, 954.539 → 936.586 wall). Original native `257968fad3` versus standalone Fledge measured 22.349 → 4.080 ticks, 45.691 → 16.005 wall. The native session transfer still dominates the mixed path.

- Full standalone checksum output matched the saved native reference byte for byte (108/108).

## Next

Lab needs grid threshold binding across session refresh, pending effects and preservation of script arguments. Verify those before accepting lab. Existing Lua projects still select Lua. This stage does not migrate client presentation or remove the native interpreter. Progress is 31.4% switched and 59.8% written.

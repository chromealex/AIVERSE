# Bunker Wars AI state

Implementation e9fd6f908c.

Base `8c0fb8252f`. Before landing, the port was 31.3% switched and 56.0% written.

Compared `games/bunker-wars/native/bw-ai/BwAI.cpp` (`archiveBwAI` and constructor), `BwAI.h`, `engine/core/Archive.h` and `engine/fledge/game/computer_player_host.fdg`. The new `game/bw_ai_state.fdg` exposes `create(player,seed)` and `through(archive,state,player)`. The host owns the v4 envelope and candidate lifetime. Discard the candidate on failure. The codec reads v1 and v2, writes v2 and leaves following records untouched. The version 1 read clears multiscreen timers. Point records interleave each row of units, statistics and times. The ordered trigger maps retain the first entry for a duplicate key. Counts are bounded using minimum record widths.

The byte-vector helper initially used an invalid explicit byte conversion. Returning the archive value directly passed the pinned compiler check. The filtered interpreter tests in `tests/fledge/modules/bw_ai_state_test.fdg` passed 4/4 in fixed and 4/4 with `--feature float`. The test uses an independent little-endian 778-byte synthetic v2 record packed with Python struct, then checks the fixed bytes and the two encodings with `fnv_sum.of_bytes` (includes the 32-bit length). Expected sums are `a24381142c4a98a7` fixed and `6389b58d3cf39f31` float. Additional checks cover a fresh save, ordering, v1 followed by another byte, player mismatch, invalid versions, oversized counts and truncation.

No native binary or Unity run was performed. Next implement update and registration, rebuild derived routes and Bishop scan scratch outside the archive, and verify cross-loading full bot saves with C++.

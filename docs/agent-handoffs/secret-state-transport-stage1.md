# secret-state-transport — stage 1 (K2-1, K2-2, K2-3)

Owner: gameplay. Branch: feature/k2-cards-dec05. SHA: see the commit that adds this file (stage 1 commit).

Done:
- `libraries/include/aiverselib/mechanics/SecretState.h` (secret-state 0.2.0):
  - transport through engine/net snapshot-delta: `seatViewRecords` / `seatViewFromRecords`,
    `SecretSeatSender` (one DeltaSender per seat; `packet`, `acknowledge`, `reconnect`, `lastWasFull`),
    `SecretSeatReceiver` (rejects other seats' packets, older versions, malformed records);
  - SHA-256 zone commitments (engine/pack/Sha256): every hidden zone in a seat view carries `commitment`;
    `revealZone`, `zoneCommitment`, `verifyZoneReveal`; salt derived from the server secret per (zone, epoch, version);
  - `SecureCommitRound` (kind 224) with `sha256Commit(round, seat, value, salt32)`; FNV `CommitRound` unchanged.
- Test `secretTransport` in `tests/libraries/policy_mechanics_batch4.inc` (CTest `library_policy_mechanics`).
- K2 -> `core` in docs/capability-status.json; catalog, skill, mechanics-packages and generator updated.

Tests: local C++ compile stopped by owner instruction (builds run on the Mac). A syntax-only g++ check of
tests/libraries/policy_mechanics_tests.cpp passed with no diagnostics from the changed files. CTest NOT RUN yet;
Mac job queued (`library_policy_mechanics|strategy_libraries|library_cards_turns|genre_registry`).

Next: record the Mac result as evidence; update manifest tests/persistence/headless/platforms.

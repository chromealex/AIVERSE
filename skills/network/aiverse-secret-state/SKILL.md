---
name: aiverse-secret-state
description: Hidden information for authoritative servers: zones with visibility rules, per-seat opaque handles re-keyed on shuffle, reveal events, SHA-256 zone commitments, per-seat delta transport and reconnect snapshots over engine/net, and FNV or SHA-256 commit/reveal rounds.
---

# Secret state and commit/reveal

Header: `<aiverselib/mechanics/SecretState.h>`. Library catalog id `secret-state`, CMake target `AIVERSE::lib_secret_state`.
Capability area K2 in `docs/capability-status.json`. Tests: `tests/libraries/policy_mechanics_tests.cpp`.

Deterministic policy: Fixed/integer math, ascending ids, strictly increasing ticks; repeated or invalid input returns nullopt and leaves state untouched. Works in any project: the owner reports facts and applies outputs.

## Use

1. Server: `addZone`, `placeObject` (collect RevealEvents), `shuffleZone`; each seat only ever receives `projectForSeat(state, seat)`.
2. Clients refer to hidden objects by handle; the server maps them with `resolveHandle`.
3. Transport: `SecretSeatSender::packet(state, seat)` encodes that seat's view as an engine/net snapshot-delta packet (send it over `Conn::sendLatest`); the client decodes with `SecretSeatReceiver::receive` and acks the sequence, the server calls `acknowledge(seat, sequence)`.
4. Reconnect: server `reconnect(seat)` and client `reconnect()`; the next packet is the full `snapshotForSeat`. Projections never modify SecretState, so RNG input, deck order and version stay unchanged.
5. Hidden zones carry a SHA-256 `commitment` in each seat view. Keep the `revealZone(state, zone)` opening (e.g. right after a shuffle) and publish it at match end; clients check it with `verifyZoneReveal`.
6. Simultaneous decisions: `CommitRound` (FNV, trusted server) or `SecureCommitRound` (SHA-256 bound to round id and seat, 32-byte client salt from engine/net `secureRandom`) with `submitCommit`, `submitReveal`, `resolveRound`.
7. Persist SecretState (kind 222, server only; set `secret` from a cryptographic source), CommitRound (kind 223) and SecureCommitRound (kind 224).

## Limits

Connection encryption belongs to engine/net (SecureUdp); the default FNV CommitRound and the 64-bit handle key are not cryptographic, use SecureCommitRound and zone commitments when the server is not trusted.

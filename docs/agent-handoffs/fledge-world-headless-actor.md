# Headless actor matches

Port `bca48afce1`, base `c29e38ad70`. Before integration `python3 tools/fledge/progress.py` reports 31.3% moved and 55.4% written.

`engine/fledge/game/headless_actor.fdg` follows `apps/headless/ActorRunner.h`. Read the actor project, apply a map override, reject recording and generation, attach a content reader, wait for collision readiness with the 30 second deadline, and optionally load a match. Check restore and save after the first eligible tick. Verification steps a fresh deserialized match beside the original, compares checksums after every step and returns the original to its snapshot. The result prints the unsigned checksum. The host supplies file callbacks.

The ordinary single-file save uses `engine/fledge/game/match_run.fdg` with optional module serialization. `engine/fledge/game/actor_run.fdg` attaches the existing actor archive, minimum save version, rollback, result and checksum. Modules without a serializer still reject disk saves. The keeper retains its separate persistent world and crash recovery protocol.

`tests/fledge/modules/headless_actor_test.fdg` checks the first-tick save, fresh continuation beyond the main time limit, an uninterrupted reference, rollback on a damaged checksum, unsupported modes and file errors. Fixed and float each passed 181/181 on the final sources. Direct runs also checked the C++ records in actor_match (176/176) and actor_keeper (182/182), plus battle_duel_host (243/243), headless_restore (209/209) and match_client (241/241). These were targeted module tests. No complete engine build ran.

The next step is registration of the native persistent ECS schemas for region ownership. The standalone runner explicitly rejects those maps at this stage. Collision loading uses the synchronous reader. The headless host must dispatch actor projects before grid setup. Keep the C++ runner until integration and whole-build checks.

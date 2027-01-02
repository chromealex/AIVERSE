# Headless restore verification

Port `3e9dc0ddab`, base `3c1d2062f8`. Before integration `python3 tools/fledge/progress.py` reports 31.3% moved and 55.4% written.

The new `engine/fledge/game/headless_restore.fdg` follows the normal loop and `verifyRestore` in `apps/headless/main.cpp`. Begin after load to validate the absolute interval. Capture before the bots act. Collect hashes after each step through the requested tick count or an earlier match result. Replay the snapshot, the serialized match with bot memory, and the same bytes in a fresh match. Each must preserve all ticks, executed commands and final bot states. Finish checks for missing intervals and script errors. The caller supplies the fresh match factory and handles stdout and exit codes.

A small C++20 harness ran the original verifyRestore function with a deterministic tick counter and two seats. Its three success lines for ten checks from tick 20, initial checksum failure and tick 1 desync matched the assertions in `tests/fledge/modules/headless_restore_test.fdg`. The Fledge test used real matches with two AI seats and commands on both sides of the snapshot. It also checked the following tick against an uninterrupted match, broken saves, invalid bot memory, failed fresh setup and interval handling. No native engine build ran.

Direct tests with the pinned compiler passed 209/209 in fixed mode. All three new tests passed in float mode, 207/209 overall. The two existing fixed checksum expectations for matter and flood in `game/match_setup.fdg` failed in float mode.

Next integrate the CLI calls. Registered bot archives still require a host serializer. Leave `--cow-snapshots` on native until game pools track writes and crossing can share clean pages. The existing ECS paged pool is separate from the game pools. Packing a completed match snapshot into pages would add a copy and save no memory for this single checkpoint.

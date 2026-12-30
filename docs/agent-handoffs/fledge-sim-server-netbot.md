# Loopback match across two transports

Implementation 65b7b20ec9.

Branch `codex/nemi-dec29-port`, base `062f52001c`. Last reported port progress 31.3% moved, 57.4% written.

The ordinary player listener in `apps/server/main.cpp` ignores `--loopback`. The Fledge entry in `apps/server/fledge/main.fdg` now passes this explicit restriction to `match_ports.listen` for both UDP and WebSocket. The no-flag default, secure battle port and separate control policy stay as before.

Run `python3 -B tests/tools/fledge_server_netbot.py "$SERVER" "$NETBOT"` with rebuilt standalone Fledge binaries on macOS or Linux. Use a temporary script-free project with one surviving team and a one-second victory deadline. The UDP creator must announce a room. A separate WebSocket peer joins that exact id. Both must report Island, their respective slots and a team-one victory, then exit cleanly. The test sends SIGTERM to its own server child and requires a clean shutdown message and status zero. Startup and match waits are bounded. Cleanup after failure is limited to children started by the test. Port selection has a short release-to-bind race. The harness requires its own startup announcement before connecting.

Checks before rebuild

- Staged `fledge check main.fdg` for the server passed.
- A temporary interpreter probe of the same JSON via `server_data.load/create` initially hit the lockstep admission guard without a session. With session admission enabled the peer stayed live for 15 steps at 20 Hz and reached team-one victory by step 25. One filtered test passed.
- Python help and mock subprocess checks passed for successful consensus and inconsistent winners, with one server SIGTERM in each case.
- No sockets or actual hosts were exercised in these checks. Next run the command above after rebuilding and register the test for the standalone network configuration.

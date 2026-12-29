# Network bot CLI and sessions

Implementation 568fa522b7.

Branch `codex/nemi-dec29-port`, starting revision `52032ec2ea`.
Engine progress at handoff is 31.3% switched and 56.0% written.

## Comparison

Compared `apps/netbot/main.cpp`, `engine/net/NetClient.cpp` simConfig
and `engine/i18n/GameLanguage.cpp` with `game/netbot.fdg`.
The parser retains the default 1v1 queue, request priority, one-based
multi-client names, room setup starting at seat two, and waiting for
every other human to be ready. Only requested and started reset on a
result. Each client handles its events before issuing requests. A
disconnect retires that client and sets exit code 1. Desync sets 3.
The last such event wins. Quiet suppresses output from sessions.

The bot uses `match_client`, `server_data`, LockstepPeer and the existing
computer player state on the simulation. A change to the ordered seat
list releases lost seats before replacing controllers. Confirmed
results suppress further AI updates. The frame delta comes from a
single monotonic clock shared by the clients. The status timer uses
the original strict 30 second boundary.

`apps/netbot/fledge/main.fdg` supplies the transport, console, random
keys and language preferences. It uses the battle socket adapters.
The desktop locale sources are NEMI_LANG followed by CoreFoundation,
Windows preferred UI languages or the POSIX environment. The shared
`game/standalone_templates.fdg` is the old headless lookup moved intact.

## Verification and limits

Both standalone entry points passed Fledge check with staged sources.
The headless check used a placeholder build prefix. Four filtered
`netbot` tests passed under the interpreter in each numeric mode.
The fixed run exercised a virtual server, queue, room with a bot,
readiness, spectators, controller changes and status output.
The original float test expected a room before refusal. As in
`match_client_test.fdg`, the server closes this in-memory connection
at the handshake. The corrected test checks disconnect, no room and
exit 1. The multi-room test only runs in deterministic mode.

Keys and AI seeds use system random bytes per draw. The native CLI
seeds a local MT generator and has no reproducible seed option.
MatchStart reads are confined to the resolved project directory.
Bad numeric arguments or match data return 2 with diagnostics.
Game modules and embedded rule support are those of `server_data`.
Mobile locale sources and web hosts were outside this desktop stage.
No native build, live server, platform locale runtime or CTest was
run. Next, build the standalone target and compare the two entry
points against a local test server before changing CMake defaults.

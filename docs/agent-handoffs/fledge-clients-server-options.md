# Dedicated server startup options

Implementation dc75deb7a4.

Base `52032ec2ea` on `codex/nemi-dec29-port`. The last integration
measurement with `python3 tools/fledge/progress.py` was 31.3% switched
and 56.0% written.

Compared `apps/server/main.cpp`, `engine/net/server/Server.cpp`,
`Server.h` and `BattleControl.h` with `engine/fledge/server_options.fdg`.
Call `parse(args,read,random)` without argv[0]. A first pass finds the last
complete `--config` pair. A trailing `--config` is ignored as in C++.
Only the chosen file goes through `match_host.load`. An empty list gets
the default 1v1 queue with standard room settings, even if the file had
different queue defaults. A zero surrender command becomes the RTS command.
CLI flags override the loaded values in argument order.

Extension arguments retain order and split only at the first equals sign.
After the secure port is known, `control(a,secure_port)` gives the address,
capacity, clock tolerance and listen flags for `engine/system/fledge/match_ports.fdg`.
The control desk requires both ports. It uses the existing `battle_control`
owner. Plain UDP and WebSocket listeners do not inherit the battle loopback flag.

On parse failure use code 2. Print `USAGE` unchanged on stdout for unknown
flags and other diagnostics on stderr with a newline. Integer parsing uses
the existing signed decimal prefix and narrowing rules from headless options.
Malformed or overflowing integers produce an explicit error instead of
allowing a C++ exception from std::stoi to escape main.

Pinned `fledge check` passed. `fledge test --interpret --filter "server options"`
on `tests/fledge/modules/server_options_test.fdg` passed 4/4 fixed and
4/4 with `--feature float`. The tests read the five shipped queues in
`apps/server/server.json`. A separate literal comparison verified exact
usage bytes against main.cpp. No key material, sockets, builds or live
extensions were used.

Next install the project arbiter using the game folder mapping, configure
extensions in order and pass the resolved settings to the server host.
The server executable remains on C++ pending integration and runtime tests.

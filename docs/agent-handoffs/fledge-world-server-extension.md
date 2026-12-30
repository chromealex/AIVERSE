# Dedicated server startup and registered extensions

Implementation cef740f17b.

Previous world implementation f27a9556da. Shared progress was 31.3%
switched and 57.7% written.

## Native comparison

- engine/net/server/ServerExtension.h and ServerExtension.cpp register
  by name, replace existing entries, return no instance for a missing
  or disabled constructor and enumerate the names in map order.
  game/server_session now exposes register, make and names on a registry
  local to the host. Existing project_server factories populate it.
  Each occurrence gets its own configuration and extension instance.
- apps/server/main.cpp parses config before CLI overrides, configures
  extensions before creating the server, opens the player and battle
  listeners, starts the extensions, then samples lastStats. The previous
  Fledge clock started before setup. open_registered now samples the
  monotonic clock after startup. Control runs before the server, then
  the extensions update. Server shutdown stops outstanding judgments
  before releasing the callbacks they use, as the C++ extension vector
  outlives the Server object. Listeners close once.
- apps/server/GameData.h and GameData.cpp correspond to game/server_data,
  game/headless_project and game/match_judge. Composed rules, raw map
  hashing, tiles, embedded sources, copied game directories, unknown
  module and mismatch order, command injection, the first divergent
  checkpoint and the first result are covered by server_data_test.
  See [native comparison](fledge-sim-server-parity.md), [host selection](fledge-world-server-hosts.md)
  and [network replay](fledge-apps-network-replay.md).

## Checks and boundaries

Pinned interpreter server_extension passed 2/2 fixed and 2/2 float.
The tests cover unavailable constructors before config I/O, replacement,
sorted diagnostics, independent repeated extensions, ordering, the
60000 ms boundary and a pending judge on close. Additional fixed checks
passed server_session 2/2, Server parity 4/4, server_data 5/5 and
server_options 4/4. Staged fledge check passed both the stock server
and examples/native/universal_ai_gather/native/project_server.fdg.
No sockets, credentials or CMake builds in this stage. Rerun the
existing fledge_server_netbot and fledge_server_replay integration
tests after rebuilding.

Ready covers the Fledge desktop host and linked project extensions.
The native branch remains for other platforms, unported projects and
C++ tests. Fledge confines ordinary UDP and WebSocket listeners to
localhost as well when --loopback is explicit. The native main only
passes that restriction to the secure and control ports. This narrower
binding is intentional. Signals use the POSIX main thread polling path.

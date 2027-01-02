# Standalone server and bot comparison

Implementation 4afc836b1d.

Compared the standalone programs on `codex/nemi-dec29-port` against `59bdc53484`.

- `apps/server/main.cpp` uses config then CLI overrides, ordered extension setup, key files, listeners, control before server update, extension updates, 60-second statistics and termination. The Fledge owners are `server_options`, `game/server_session`, the server entry point and `match_ports`. Partial configuration and listener errors now release previously configured extensions. Registration follows `ServerExtension.cpp`'s ordered map with replacement by name.
- `apps/server/GameData.h` and `.cpp` map to `game/server_data` and `game/match_judge`. Compared composed rules, tiles, script embedding, the original-file hash, game ID and module checks, replay role, checkpoint order and stopping at the first result. The judge now retains executed commands as in the default `SimConfig`.
- `apps/netbot/main.cpp` maps to the bot entry point and `game/netbot`. Compared queue/create/join/spectate priority, host readiness, slot changes, events, repeat matches, status and exit codes. `NetClient::simConfig` retains recording. The bot now uses the shared `match_run.update_bot` so registered controllers see executed commands and receive the delivery tick from the peer sink. Standalone output is flushed for piped consumers.

Three initial interpreter scenarios failed before the patch. The final `Server parity` filter passed 4/4 fixed and 4/4 float. The peer case returns early in float mode, where lockstep is unavailable. Existing fixed filters passed 4/4 netbot, 3/3 server data and 2/2 server session. Staged `fledge check` passed both entry points. The first server check lacked the builder-generated `standalone_build` module, then passed with a temporary test prefix.

Keep these C++ files outside Ready. The server termination handler only covers macOS and Linux, script projects require compatible compiled bindings, and the bot draws system randomness instead of using the native MT stream. This pass used in-memory connections and mock listeners, without native builds, external sockets, credentials or runtime signal tests. Next run the paired loopback harness in the authorized integration environment.

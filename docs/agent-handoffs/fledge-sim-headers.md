# Simulation commands and shared host contracts

Implementation 9c5aaaff9d.

Compared against `8f6f1f1359` on `codex/nemi-dec29-port`.

- `engine/sim/Command.h` and the live boundary in `Simulation.cpp` ignore tick, sequence and the wire-only argument flag (mask 0x02) for live command identity. The old Fledge comparison checked every bit. `game/command.fdg` now owns that predicate, the server seat constructor, controller defaults and names. The peer's exact comparison remains strict. `game/live_command.fdg` owns the edit ID, `game/replay.fdg` and `game/match_letters.fdg` encode commands, and `match_bytes.fdg` implements bounded little-endian reads including exhaustion on failure.
- `engine/sim/HostSystems.h` shares grid bodies, queued hits and setup flags through `game/host_systems.fdg` and `game/shared_match.fdg`. The latter retains hit order. Actor shots use the common hostility test. The actor event offset now wraps at 16 bits and preserves zero. `game/actor_play.out_of` rejects structures and `people_places.pushed` already implements the cylinder push with the positive X fallback, followed by wall clipping.
- `engine/sim/NativeState.h` has no other payload. `game/native.fdg` walks entries in registration order. Each legacy entry has scalar fields and an array namespace by module ID, including empty arrays. `native_fields` handles saves and hashes, `match_run` handles rollback.
- Keep these three headers for existing C++ callers. `SystemRegistration.h` stays out of Ready. The headless grid has direct calls and the actor host has callbacks in `game/system_registration.fdg` and `game/actor_run.fdg`, but generic typed service lookup and optional access declarations still need coverage. The input carry callback in `LocalInputHistory.h` is tracked with the bot host separately.

Filtered `fledge test --interpret` on `tests/fledge/modules/sim_headers_test.fdg` passed 3/3 fixed and 3/3 with `--feature float`. The fixed `native moment` filter on `native_moment_test.fdg` passed 3/3. No native build or full gate here. Next run the landing checks and verify the remaining generic registration consumers before retiring any header.

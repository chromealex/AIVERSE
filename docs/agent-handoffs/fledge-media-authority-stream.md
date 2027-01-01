# Streamed world integrity in the actor server

Base `4d0a988ed0`. Implementation `0a99492ffc`. Last reading before integration was 31.3% switched and 58.1% written.

## Scope

Compared `engine/net/authority/Session.cpp`, `engine/world/WorldAssets.cpp`, `apps/actor/server.cpp` and `tests/actor/tests.cpp::streamedPersistenceContent`. This replaces the [portable server](fledge-media-authority-cli.md) refusal for valid streamed worlds.

- `engine/fledge/game/actor.fdg` and `actor_land.fdg` bind the existing `wall_loads.identity` to the canonical rules and map for region-owned streamed worlds. The verifier uses the same content reader as the active collision stream. `wall_loads.first_wrong` checks every declared asset in name order, including files outside the current interest area. The existing per-read size and SHA-256 checks remain active.
- `actor_persistence.fdg` verifies before creating or reopening the journal, including before background recovery. Only a verified identity may reach the keeper. A different self-consistent manifest cannot reopen an older world.
- `actor_authority.fdg` prevents attach, input, checkpoint and publication while content is pending. The preflight calls the registered readiness gates at restored positions without advancing a tick. Subsequent steps check the existing integrity flag, capacity and navigation errors and chunk failure count. A terminal failure closes peers and prevents a new journal commit. There is no full manifest scan in the tick loop.
- `actor_world_cli.fdg` waits for that preflight before announcing readiness. `actor_server.fdg` uses this path with the standard reader supplied by `apps/actor/fledge/server.fdg`. Listener creation still follows successful startup.

## Evidence

Ran the existing native actor server on loopback against the two-chunk fixture with seed 1 and a 60 Hz simulation. Its checkpoint contained `aiverse.actor.portable.stream.v1:93b8ce48a0cb851f010434841f54c5d53d8e56b8eed1a09e6a84100a39432e3d`. The first tick yielded 17639093423438001785. Changing only the unpinned far file prevented resume. Updating the far digest also prevented resume. Restoring both originals and requesting background recovery yielded 10434653981775898414 at tick 2.

The fixed-mode Fledge test checks those native sums and identity via `server.open_with_reader` and the standard disk reader. It also checks missing unpinned content, a failed background attempt, a changed asset between verification and collision, peer and checkpoint rejection before readiness, and malformed collision data with a valid digest. The earlier unconditional refusal test now exercises an incomplete manifest.

The pinned compiler passed `actor_stream_world_test.fdg` 2/2 and `actor_world_cli_test.fdg` 3/3 in both numeric modes. Manifest, path and whitespace checks passed.

No new generation or standalone application build was run. The Fledge tests use module entry points, the real journal and local in-process connections. Managed parent monitoring and shutdown signals remain native. No Ready entry for the entire server.

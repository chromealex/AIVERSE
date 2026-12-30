# Joining an authority match as a commander

Implementation `4bef40afae`, reviewed against `71f550ddb2`. Last reading before integration was 31.3% switched and 57.8% written.

## Scope

Compared `engine/net/authority/Commander.h`, `Commander.cpp`, `Wire.h` and the commander paths in `Session.cpp` with the [existing server and client](fledge-sim-actor-commander.md). In `engine/fledge/game/actor_commander.fdg`, the server can now produce an ordered stream of complete match packets without owning a connection, stage a copy of a command and distinguish absent confirmations from equal and differing ones. The sender consumes each packet directly to avoid storing a second complete match. The client can open from rules and map through the shared content ID. It accepts consecutive frames through tick 4294967295 and back to 0, and still rejects a gap. The previous long addition lost frames after wrap.

`actor_wire.fdg` owns the nine-byte protocol 6 header and all eleven message IDs. `actor_authority.fdg` uses that header, the same staging function and unsigned elapsed ticks for releasing a silent seat. The ordered connection, world ownership, snapshots, rollback and simulation continue to use existing modules. Only Commander and Wire are marked ready in `docs/fledge/media.md`. The client in `apps/client/ClientCommander.cpp` and persistent world paths in Session still need migration.

## Evidence

A temporary ARM64 C++ probe used the original authority implementation and existing headless reference libraries. The initial link omitted CommandFeed, so the probe compiled the reference `Commander.cpp` directly with the same headers. The short two-scout map in `tests/fledge/modules/actor_feed_test.fdg` used seed 9, 20 Hz, delay 2, slot 2 and snapshot rate 10. The first version used submit for an order on tick 5, so input delay pushed its execution to 7 despite a frame recorded for 5. Corrected both probes to inject the assigned order on tick 5 as Server::step does. The client then matched the server at tick 20.

| Fixed mode result | C++ and Fledge |
| --- | ---: |
| 34-byte match header, FNV-1a 64 | 13788243661516897387 |
| 2920-byte state packet, FNV-1a 64 | 9977451839580731316 |
| 233-byte command stream, FNV-1a 64 | 8953896389851703115 |
| Match checksum after twenty ticks | 2448521299498187584 |

Pinned interpreter runs on the build volume passed `actor_feed_test.fdg` 3/3 and `actor_commander_test.fdg` 4/4 in each numeric mode. Fixed mode exercises late join, combat, a forced resynchronization, disconnection and timeout. Float runs the refusal checks and feed data tests and skips the deterministic client. Tests also cover all three confirmation outcomes, 60 retained checksums and unwatched input disposal. The manifest parses and whitespace checks passed. No live network, full suite or integration run was performed here.

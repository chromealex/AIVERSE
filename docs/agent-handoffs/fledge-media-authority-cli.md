# Portable worlds in the actor server executable

Base `0f3971b0c0`. Implementation `8f150678cc`. Last reading before integration was 31.3% switched and 58.1% written.

## Scope

Compared `apps/actor/server.cpp`, `engine/net/authority/Session.cpp`, `engine/world/ActorPersistentSession.h` and `engine/world/UnifiedWalSession.h`. The real entry point `apps/actor/fledge/server.fdg` opens the world before binding either listener, emits progress and waits for the final checkpoint before reporting the last tick.

`engine/fledge/game/actor_server.fdg` parses the world directory and ID, seed, asynchronous writes, background recovery, checkpoint interval, revision retention, minimum tick, standby timeout and handoff tick. `game/actor_world_cli.fdg` reuses the keeper and journal. Standby probes the directory lock for pacing only. The session acquires the lifetime lock. Missing or old manifests cannot create a standby world. While a write is pending, keep one unspent tick in the real-time accumulator. Checkpoint once if the configured interval and handoff coincide.

The ordinary arena path does no additional disk I/O. Persistent streamed levels fail before listener binding and before creating a world directory. They still need a verified asset manifest, matching identity and collision and navigation admission. Managed parent monitoring and signal handling remain native. No Ready entry for the whole application or Session.

## Comparison

The initial executable check used both local listeners in loopback mode on a two-player, 60 Hz world. Both hosts reached tick 5 with checksum 13479163579334028604. The first attempt showed different post-recovery sums. The earlier [journal comparison](fledge-media-authority-journal.md) traced this to region identity. The Fledge archive callbacks captured the initial region object while the keeper swapped in the recovered ledger. Native recovery also materializes the actors before the player seats. The standalone restore now rebuilds that ordering, refreshes the player roster and reads the current ledger for each archive operation. Embedded matches retain their existing handle allocation.

The repaired standalone server, built via `tools/fledge/build_battle.py --app actor-server`, and the existing native executable both used the fixture in `tests/fledge/modules/actor_world_cli_test.fdg`. The table shows matching full fixed-mode checksums, including the recovered identity section.

| Local loopback run | Tick | Checksum |
| --- | ---: | ---: |
| Create, checkpoint interval 3 | 5 | 13479163579334028604 |
| Resume from minimum 5, asynchronous background load, handoff | 7 | 6432109030889048727 |
| Resume as standby | 8 | 4761193653350938922 |
| Fresh asynchronous world, checkpoint interval 10 | 20 | 4589946310758713491 |

Both refused an older world, a passed handoff tick and a zero standby timeout with the same code and error. The native tick 8 journal then opened in Fledge and handed off at 9. Native code resumed that checkpoint and reached 10. The regression in `actor_persistence_test.fdg` now also checks the full native post-restore checksum 13839891477142224148 for the earlier input fixture.

For wall time, alternated the executables on three fresh worlds each using `--ticks 20 --world-async --world-checkpoint-ticks 10 --loopback`. Warm totals including launch and disk flush were 1.411, 1.500 and 1.581 seconds native and 1.162, 1.089 and 0.943 seconds Fledge. Medians were 1.500 and 1.089 seconds respectively. The first cold five-tick run took 16.549 seconds for Fledge and 0.932 seconds for C++ during severe build-volume stalls. This comparison does not isolate simulation speed. No external traffic or full-suite run.

Pinned Fledge passed the world CLI tests 3/3 and authority persistence 2/2 in both numeric modes. Fixed-mode region archive tests passed 2/2 and the existing server options and admission tests passed 4/4. The initial checker rejected a no-op callback and missing success return, both fixed before the executable run. Manifest, path and whitespace checks passed. Next, implement the streaming integrity gate and managed worker lifecycle.

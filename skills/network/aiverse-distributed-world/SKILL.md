---
name: aiverse-distributed-world
description: Keep one world on several server processes with a single owner per entity, moving regions and recovery after a crash. Use when one server cannot hold all players, or the words are sharding, server meshing, region handoff, seamless world.
---

# One world on several servers

Reference: `docs/distributed-world.md`. Code: `engine/net/shard/WorldShard.h`.

1. First ask whether one server is really too small. `docs/large-worlds.md` and the city server carry many players in one process.
2. Write `WorldShardRules`: components with `io`, `position`, `populate`, `apply`, `step`. Mark as visible only what neighbours must read.
3. In `step` change only `owned()`. Read others through `near()` and `seen()`. Anything done to another entity is `emit`.
4. `halo` is the longest look or reach of a step. Larger means more copies between servers.
5. Compare with one server from the first day: run the same rules with 1 and with 4 servers in a `ShardCluster` and compare `whole()`. A difference means the step reads something it must not.
6. Test a stop at every write (`MemoryJournal::stopAt`) with your own rules, not only with the trial crowd.
7. A server with a `fault()` is finished: drop it and open the journal again. Never delete a journal to get going; the world would lose its people.
8. `world_shard_trial` shows the engine itself on this machine.

Tests: `world_shard`, `world_shard_processes`, `world_shard_mcp`, `world_servers_demo`.

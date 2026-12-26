# distributed-world-sim

Owner: agents. Branch: `5.2.0`. Tested commit: `4f1377c85`.

**Done.** Regions of one world on several servers in lockstep, entities that move with all their components, effects across borders, regions that change servers, a journal and recovery after a crash. The owner of an entity follows from its position and one region map on every server, so there is one at every tick. Uses the ECS, Archive codecs, cells and the WAL of the region world.

**Files.** `engine/net/shard/WorldShard.h`, `engine/net/shard/ShardJournal.h`; document `docs/distributed-world.md`, skill `aiverse-distributed-world`, page `demos/world-servers`.

**Checked.** Tests `world_shard*` and the operations over MCP: `docs/evidence/distributed-world-sim-520-r2.json`, `docs/evidence/neural-materials-520-studio.json`. Run on Linux x64 with gcc, three processes over UDP, the page in Chrome. The page ran cold, warm and as a phone, frames looked at.

**Not checked.** Metal, phones, Windows, arm64. All servers wait for the slowest link and exchange a message per pair and tick. Not measured between machines.

**Limits.** The world waits while a server is down; the number of servers is fixed; built-in game modules do not run on it yet.

**Next.** Mac check through the coordinator, then the item goes out with 5.2.0.

# One world on several servers

Several server processes keep one world together. The world is cut into regions; every entity belongs to the server that owns the region
it stands in. When it crosses a border it moves over with all its components. At every tick each entity has exactly one owner, and the
whole world is bit for bit the one that a single server would compute.

Code: `engine/net/shard/WorldShard.h` (a server), `ShardJournal.h` (what it keeps on disk), `ShardTrial.h` (a trial with a crowd). Library:
`aiverse_world_shard`. Skill: `skills/network/aiverse-distributed-world/SKILL.md`. Demo: `demos/world-servers`.

## How it works

The servers go tick by tick together. Before tick T each server sends every other one a message for T:

- the entities that crossed into its regions, whole;
- copies of the visible components of entities within `halo` metres of its regions;
- effects on entities anywhere, and orders of players;
- regions that change their server from the next tick on;
- counts and, every `checksumEvery` ticks, a checksum of its part.

A server computes T when it has the messages of all others. Who owns an entity is not negotiated: it follows from the position and the region
map, which are the same on all servers. The counts must add up to the first world plus births minus removals, otherwise the server stops
with a fault instead of going on with a wrong world.

## After a crash

Everything that arrives and every order is in the journal before a server confirms it or sends anything that depends on it. A server that
starts again reads its snapshot, repeats the ticks since then from the journal and sends the same messages again. The others kept what was
not confirmed, send that again and drop what they already have. Nothing is lost, nothing happens twice, no other server has to go back.

While one server is away the whole world waits. That is the price for never having two versions of it.

`openFileJournal(folder)` keeps `world.N.snapshot` (published by rename) and `world.N.wal` (frames of the region WAL, flushed to disk). A record
cut off by a crash is dropped, a damaged one is refused. Only one process can hold the folder, and a server whose journal was taken by
another one can neither send nor confirm, so a server that only looked dead cannot continue beside its replacement. On another machine: put
the folder on storage that both can reach and that honours the file lock, or write your own `ShardJournal` with a lease.

## Rules of a game

```cpp
net::shard::WorldShardRules rules;
rules.name = "my game"; rules.version = 3;               // servers with other rules refuse each other
rules.cellSize = 32; rules.halo = 8_fx;                  // metres
rules.components.add<Body>("body", true);                // true: neighbours may read it
rules.components.add<Purse>("purse");                    // io(Archive&, T&) like for a save
rules.position = [](const World& w, Entity e) { return w.tryGetConst<Body>(e)->at; };
rules.populate = ...;                                    // the first world, the same on every server
rules.apply = ...;                                       // an effect or an order reaches its target
rules.step = [](net::shard::ShardTick& t) {
    for (const auto& [id, e] : t.owned()) {              // only these may change
        t.near(at, 5_fx, others);                        // everybody near, also on another server, as at the start of the tick
        t.emit(id, other, kHit, value);                  // arrives next tick
    }
};
auto journal = net::shard::openFileJournal(folder);
auto server = net::shard::WorldShard::open(rules, index, servers, net::shard::RegionMap::split(servers, 8), *journal, &why);
// every frame: receive(bytes of others), update(nowMs, goalTick), poll(packet) and send packet.bytes to server packet.to
```

- A step reads others through `seen()` and `near()`, never through `world()`: there it would find them only if they live on this server.
- Components refer to entities by number (`ShardId`), not by `Entity`.
- What one entity does to another is an effect. It takes one tick, also inside one server.
- State of the whole world is an entity too, for example a clock or a treasury.
- `spawn(parent)` gives the new entity a number that does not depend on the server.
- A result that depends on the order of a loop over all entities must not exist; `near()` is sorted by number.

`tools/shard/world_shard_node.cpp` is a complete server process over UDP.

## Moving regions

`moveRegion(cell, server)` on any server hands a region over at the next tick. With `balanceEvery` the servers count people per region and
move one region at a time from the busiest server to a neighbour with less to do. All compute the same move from the same counts, nobody
is in charge. To take a server out of service, move all its regions away; it keeps running without regions.

## Check

`world_shard_trial` (agent operation, in Studio under Lockstep) runs a crowd on several servers with lost packets and crashes and compares
it with one server at every tick. CTest: `world_shard` (2, 3, 4 and 9 servers; a stop at every single write of a journal, before and after its
bytes are safe; files cut at every fifth byte), `world_shard_processes` (three processes over UDP, killed seven times), `world_shard_mcp`,
`world_servers_demo`.

## Limits

- The number of servers is fixed when the world is created, at most 64. Every server talks to every other one each tick.
- The slowest link sets the pace: a tick cannot be shorter than the way between two servers. Meant for servers in one data centre.
- Regions are columns of `cellSize` metres. An entity larger than the halo is not supported.
- Links between servers must be private or encrypted (`SecureUdp`); the packets carry a checksum, not a signature.
- Built-in game modules (strategy, RPG) keep their own world state and do not run on it yet; a game writes its step for `ShardTick`.
- One message of a server for a tick is at most 16 MB in the journal of files.

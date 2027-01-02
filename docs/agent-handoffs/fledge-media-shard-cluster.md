# In-process shard cluster

Base 262cc96a61, integrated with an identical tree at 2f20dc0e2a.
Implementation 77302d11fb. Shared progress.py on the base reported
31.4% switched and 59.1% written.

game/shard_trial.fdg now runs the rest of ShardTrial.cpp and ShardTrial.h.
The generic cluster owns one memory journal per node. The same WorldShard
and packet code handles single-server and distributed worlds. The simulation
delivers messages ordered by arrival time and sequence, before reviving
nodes. It draws duplicates, drops and delays from the original PCG stream.
Restart uses the node's journal, including stops before or after a write.
The trial checks the last per-tick audit against one server immediately,
then checks ownership, final audit and coins including pending transfers.
Both native files are marked Ready. No production caller was switched.

## Checks

Fledge 7e23e18aa9, arm64 Darwin. shard_cluster_test passed 4/4 per mode.
It reproduces the original lossy run, bounds a complete packet blackout,
rejects unavailable, unsynchronized and duplicate owners and delivers an
order across a restart of all four nodes with 64-byte fragments. During
test development a duplicate fixture first added an ID without its ECS
entry. The final test uses the same real server in two slots.

Ran python3 -B tests/tools/fledge_shard_cluster.py BUILD with a matching
native CMake build for each numeric mode. The driver compiles the original
ShardTrial.cpp and WorldShard.cpp and compares against Fledge Release.
The initial probe referenced an unqualified stop function. Corrected to
pairs.stop before measurements. Each mode matched 12/12 runs of 70 ticks,
60 people on three servers and the single-server control. Compared ticks,
checksum, entity count, arrivals, ghost copies, resends, region transfers,
bytes and stops. A 20% loss and 20% repeat rate with up to 100 ms delay
gave 98 resends and three stops in both modes. The third scenario gathers
the crowd with balancing every five ticks and moves three regions.

Median ms for a whole trial, three samples following one warmup.

| Network | C++ fixed | Fledge fixed | C++ float | Fledge float |
| --- | ---: | ---: | ---: | ---: |
| Clean, no stops | 17.419 | 13.599 | 17.028 | 13.229 |
| Loss and restart | 19.858 | 15.419 | 19.354 | 15.238 |
| Gather and balance | 21.781 | 16.716 | 21.635 | 16.506 |

This measures the simulated network and in-memory recovery only. No live
sockets or filesystem durability were exercised here. Next switch the
agent operation and web demo callers with their own end-to-end checks.

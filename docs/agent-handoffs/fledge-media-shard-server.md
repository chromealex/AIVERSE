# WorldShard server and recovery

Implementation e92a533005.

Base aaa5c95a8c, following the codec and ECS rules stages. WorldShard.cpp
and WorldShard.h remain in native builds. game/world_shard.fdg now binds
the existing region grid and journals to the ECS rules. A shard owns its
local pools and gives the step a separate world with the visible subset.
Ownership changes at the tick barrier. The server persists inputs and
closed ticks before sending acknowledgements. Restart uses the original
snapshot, order and input layouts. Use retire for deferred removal and
nearby to reuse the tick's neighbour index buffer.

## Checks

- tests/fledge/modules/world_shard_test.fdg, 31/31 including dependencies
  per mode, fixed and float. One server vs four over 12 ticks with one
  order, a region transfer, 64 byte fragments, dropped first exchange,
  reverse delivery, duplicate packets and two node restarts. Compared
  per-tick audits retained by each node and final entity count and checksum.
- Injected failure before and after each snapshot and close write over
  nine ticks, and before and after the input batch for a two-server exchange.
  No packets after failed commit. Reopened and recovered on retransmission.
- A local arm64 clang++ -O3 driver compiled WorldShard.cpp with ShardJournal
  and linked the existing engine and Fledge libraries. Same two one-byte
  X components, positions 0 and 3, advancing by one modulo four, snapshot
  every two ticks, audit every tick. Identical initial native archive bytes
  and checksum 11794367372804785643 at tick 2000. One server, five elapsed
  samples after warmup, median native 3.64 ms and Fledge Release 2.32 ms.
  This small fixture excludes the separate crowd workload.
- The first expected archive in the test was missing its last four zero
  bytes after copying truncated console output. Compared full output files
  directly and corrected the fixture before the final two runs.

Next compare the native crowd cluster, including its network simulator,
before replacing any executables. No native callers removed. No real
multi-process network or platform other than macOS arm64 in this stage.

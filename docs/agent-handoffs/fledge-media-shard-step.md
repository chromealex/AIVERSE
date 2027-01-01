# ECS rules and the step of a distributed world

Implementation e8c25b1eec.

Baseline aaa5c95a8c. game/world_shard.fdg keeps separate owned and
readable worlds. The rules bind registered ECS pools to typed callbacks.
The existing world_regions grid determines iteration order in both numeric
modes. Newly born and removed entities stay deferred during a step.

Ran the two WorldShard tests in tests/fledge/modules/world_shard_test.fdg
in fixed and float. Compared all three child IDs with ShardTick::spawn
in an arm64 C++20 Release driver at tick 37 with parents 7, 7 and 9.
Checked visible and owned handle separation, distance including equality,
per-source sequence, removal and the halo fault. No throughput claim for
this stage until the complete server drives the callbacks.

Next assemble tick messages into ECS state and compare a running cluster
and recovery with the native server. Native callers still own the server.

# Voxel stream selection and growth probes

Base 2a448690f9. Implementation 813ef87fc5.
Shared progress.py reading was 31.4% switched and 59.5% written.

## Scope

Compared VoxelHost::stream and tick in games/voxel-sandbox/native/VoxelGame.cpp
and the growth loop of engine/toolkit/voxelticks/VoxelTicks.h. A radius
of 5 over 12 layers loads 972 chunks. Previously stream eviction and
random growth each sorted the resident keys every tick.

game/voxel_world.fdg now holds derived references in the same x,y,z order
and an optional settled stream selection. All membership changes go
through insert and unload, which invalidate both even on replacement.
Block edits keep the referenced chunks live. Save and hash still use
independent ordered lists. Restoring a world starts with empty caches.
game/voxel_stream.fdg skips unchanged centres only after a pass with no
missing columns and no evictions. Both radii, bounds and every floored XZ
chunk coordinate must still match. Partial batches use the usual order.
game/voxel_turns.fdg reads block and metadata together, using the current
chunk for growth and the normal map lookup on crossing any chunk face.
The shared voxel_ticks solver and RNG sequence are unchanged.

## Checks

Combined voxel_resident_test, voxel_turns_test, voxel_stream_test and
voxel_match_test passed 364/364 per mode. Includes stored native queue,
world and tick checksums, save and continuation, negative coordinates,
partial batches, duplicate centres, replacement and unloading. The new
growth test checks ordered edits and RNG against the ordinary lookup,
with an opaque layer above the growing blocks. An initial test fixture
used an unsupported statement closure and passed after extraction to
a named function.

Fixed JIT, voxel_sandbox rules and first map, seed 1. In a temporary
module, voxel_match.open with 20 Hz, delay 2, ways -1, offline, recording
off, followed by five consecutive batches of 60 match_run.step calls.
Elapsed monotonic nanoseconds divided by 60000 give integer microseconds
per tick. Setup and the checksum after each batch were outside the timer.

| Tick | Before | After | Checksum in both runs |
| --- | ---: | ---: | --- |
| 60 | 283 | 84 | 86059d752198981a |
| 120 | 274 | 57 | 3e214a5744f46cd3 |
| 180 | 286 | 60 | e84e52bd9a7302cf |
| 240 | 284 | 55 | c7e7282c9ab86f32 |
| 300 | 265 | 75 | 868a6c9499422486 |

These are single local JIT runs. No new Release binary or generated
library was built. Next compare native and standalone Release on the
same template with --seed 1 --max-seconds 3 and the same worker count.

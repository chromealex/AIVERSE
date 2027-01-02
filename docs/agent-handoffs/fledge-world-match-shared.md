# Match host and standalone integration

Base f90c9f23ca. Compiler 7e23e18aa9. Implementation through 13afb18097.
The progress script reports 31.4% switched, 58.4% written, 673757 old
lines left and 408622 left to write. This batch removes 22 net lines
from the old hosts. Generated C churn is excluded.

- [Events](fledge-world-event-names.md) 073f8e1f59 and 9d9e1841d7.
  The native host owns stable name pointers after the first lookup.
- [Outcome](fledge-world-outcome.md) e253483a12 and 87a42e4024.
  The encoder consumes one row per seat after a single pass over units.
  The prototype calling Fledge for liveResult was slower and was dropped.
- [Match transfer](fledge-world-match-transfer.md) 9d9e1841d7 avoids
  growing a second array of match data at every native callback.
- [Desync](fledge-media-desync-shared.md) d79802de74, 2643cf3a77 and
  13afb18097. An indirect link to networking remains through VoxelSession.
  Keep both targets linked until separating voxel registration and transport.

## Checks

Regenerated nemi_fdg and nemi_game_fdg. Linked the three affected native
translation units with the release libraries and the rebuilt media and
game objects. Both numeric modes passed script_data and the comparison
of old and new native hosts in tests/tools/fledge_headless_desync.py.
The new test records with rollback checks and compares detailed reports
with state at tick 20 plus output and exit codes for four cases.
module_tests.py passed match_transfer, script_event_names, outcome
and shared_result. The desync module results are in the media handoff.

Standalone Release deterministic CTest 23/23. Lua Lab interop with the
native host passed 300 ticks, 32 commands, 15 checkpoints, checksum
3ac654c16350d629. Native and standalone detailed diagnosis agreed.
One warmup and eleven rotated runs on Lua Lab (seed 1, 120 s, workers 0)
gave median simulation times of 602 ms original C++ 257968fad3, 111 ms
previous standalone kit and 112 ms rebuilt standalone. All checksums
were 5f5331f70130c008. The mixed host remains slower than original C++
as recorded in the transfer handoff. The standalone result is specific
to this project and numeric mode.

Float CTest 13/13. The first detailed comparison failed because the
native and standalone build IDs differ. Test fix 811d2dd2f6 checks the
required rejection before recording the same commands on the second host.
Detailed reports and diff output matched in both modes. Float interop
passed 300 ticks, 32 commands and 15 checkpoints, fc0cf89918f7b4b5.
Both native links warned about alignment of the common data section.
No whole-engine build was repeated for this stage.

Next address the dependency on project-specific factories and the linked
voxel transport. Do not remove the remaining host while these paths rely
on it. Measure the complete standalone program against original C++.

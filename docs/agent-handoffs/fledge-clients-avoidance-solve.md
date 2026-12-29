# Pack ORCA solver inputs directly

Implementation bba99ccc33.

Base `6ddec8658b`. The last integration measurement with
`python3 tools/fledge/progress.py` was 31.3% switched and 56.0% written.

Compared the CPU solve calls of `d5df4972c4^:engine/game/Avoidance.cpp`
with `engine/fledge/game/avoidance.fdg` and the input layout at
`engine/fledge/crowd_rules.fdg:141`. In `game/outside.fdg` the old
adapter built a temporary array of six values per neighbour, then appended
its contents one at a time. Now it allocates the exact array length once
per solve and writes each field directly in the same order. No change
to `crowd_keep_clear` callers, arithmetic, asynchronous jobs or GPU code.

The first version retained both input arrays across solves. The integration
agent measured 211,792 KiB of summed increases in peak RSS during movement
over 5,000 ticks with the seed 2 bot probe, up from 172,800 KiB after the
separation change. That comparison did not support keeping the extra state.
The final version keeps both inputs local.

Pinned `fledge check` passed on `tests/fledge/modules/avoidance_scratch_test.fdg`.
`fledge test --interpret --filter "avoidance scratch"` passed 6/6 in
fixed and 6/6 in float. The additional test compares the velocity against
the former packing loop with 0, 3, 1, 2 and 0 neighbours. Roster and
pipelined tests still pass. No native build, GPU run or long soak here.

Final packed array variant recorded 183792 KiB of peak RSS increases
inside movement in the 5000-tick run. Other runs ranged from 172800
to 211792 with changes to concurrent systems. No isolated memory gain
claimed. Last sampled checksum 17db6ebe80f94a7e at tick 5000.

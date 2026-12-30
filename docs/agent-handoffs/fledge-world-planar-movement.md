# Planar movement and crowded ORCA rows

Implementation 80ad2bf1f8. Baseline 7f566a86db. The overall reading at the start was 31.3% switched and 58.3% written.

The integration profile on ARM64 measured movement at 121 ms in Fledge and 108 ms in the original C++ for Skirmish, seed 1, one worker, 120 seconds, 2400 ticks and 81 commands. The template uses default sync RVO with separation, eight neighbours and a 1.5 second horizon.

## Source comparison

Checked engine/game/Units.cpp, MechCrowd.cpp and Avoidance.cpp at 257968fad3. The dense separation gather can share the weight loop because the same mobile rows are read in the same order with no intervening simulation writes. The bucket is still determined by prev_pos, while the actual overlap uses the current position. Off-map units still receive weights. Every dense-list link is overwritten at insertion, including the last member's -1. Sphere movement exits before the planar branch.

The scalar planar check keeps the native distinction between leaving a blocked cell on a waypoint and testing a separation push across an edge. A same-cell push always passes the old expression. Idle allies still skip the velocity obstacle without taking a neighbour slot, and only request a yield when (tick + mover index) % 5 == 0. The independent static sweep uses the same direction regardless of that cadence.

The shared crowd_rules solver keeps projected lines in a lane-local buffer. A smaller or empty conflict solves only the active prefix. It preserves the half-sum of antiparallel points, exact intersection operation order, direction normalization and restoration of the previous feasible velocity. The packed caller retains the original nearest_velocity interface. No orders, pathfinding, CMake or generated source changes in this commit.

## Checks

Used compiler 7e23e18aa9 with 14 locked packages in separate staging on the designated build volume. Ran movement_planar_test, movement_hot_test, avoidance_scratch_test and separation_scratch_test together, 18/18 fixed and 18/18 float. The new 28-unit fixture checks tick 1, 10 and 50 against pre-change sums, plus all 50 ticks after rewind in both simple and RVO modes. Other tests cover blocked edges, reuse of crowded cell links after a resize and infeasible ORCA projections followed by shorter rows. The initial expectation of zero velocity for two opposite constraints was wrong. The prior solver selected (0, 3) on the farthest tie, confirmed in a separate probe against 7f566a86db.

A temporary side-by-side probe ran 1024 mixed ORCA rows of 0 through 16 neighbours against crowd_rules from 7f566a86db. Both components matched bitwise in fixed and float. For timing it used 512 of those rows and 16 solves per row, alternating which implementation ran first. Median of five fixed fledge test process runs was 20.85 ms before and 15.40 ms after, timed with time.monotonic around the solves alone. All five pairs improved. The scratch probe used an explicit diagnostic to print timings. These are isolated solver numbers. The 28-unit full movement probe in test mode was noisier, around 150–170 ms per 1500 steps. An experimental row-bound shortcut was slower and discarded.

The integration owner is running the full ARM64 Release Skirmish comparison separately. Use that result for the overall movement cost. The isolated timings do not establish end-to-end parity.

# Capsule motion directly on the Box3D package

Implementation 905e9ae3e4.

Base 6d5948df1b, compiler 7e23e18aa9. Starting progress 31.4% switched and 58.7% written.

The motor in capsule_walk now has a Fledge query host in rigid_walker.
Use one motor per simultaneous call on a live rigid_scene. Call step,
oriented or sweep before advancing the scene. The caller still applies
pushes and moves proxies. Only the scene owner steps the world. The query
host retains no geometry across calls. It accepts scene handles and skips
the supplied proxy and sensors. No new gameplay or replication authority.

The first version used world_collide_mover and world_cast_mover for
each probe. Reuse an expanded Box3D overlap query inside one tick,
keeping traversal order. Narrow tests use package shape routines. Fall
back to full traversal for crowded or long probes, ambiguous casts and
recorded queries. The speed gap still precludes switching native callers.

## Verification

The native fixture in tests/fledge/rigid_walker.cpp links against
NEMI::physics. Also relinked with Character.cpp from cea40fa11a^.
Both returned the same nine checksums as the Fledge module in both modes.
120 ticks each, bitwise state, ground and all push fields, 101 pushes
in the dynamic case. The Fledge tests also compare 1024 cached probes to
full traversal with mixed shapes and masks, reject invalid orientations
and check short packets. Four focused tests passed per mode.

macOS arm64 Release, contraction off, one warmup, seven rotated trials,
100 repeats of each trajectory per run. Median ns per tick including the
same checksum workload, excluding scene construction.

| Mode | Original C++ | First Fledge | Cached Fledge |
| --- | ---: | ---: | ---: |
| wall | 2490 | 11435 | 7414 |
| step | 1375 | 7612 | 3473 |
| push | 2569 | 13110 | 8129 |
| moving floor | 3262 | 14497 | 9467 |
| sensor | 1592 | 8231 | 3194 |
| sweep | 631 | 1712 | 1252 |
| characters | 2819 | 13270 | 8820 |
| category mask | 308 | 4098 | 1095 |
| oriented | 694 | 4336 | 1830 |

Existing native x86_64 Debug physics_runtime and physics_scene passed.
Place failed its tick and dynamic obstacle prediction limits. Relinked
the place tests and simulation sources for arm64 Release. 26/27 passed,
including the tick limit. In prediction_near_dynamic_obstacles, the
two extra groups averaged 0.0357 m versus a strict 0.035 m threshold.
Repeated with original C++ Character.cpp and reproduced 23188 reconciles,
16.29 percent above 1 cm, mean 0.0357 m and max 86.232 m. Neither Place
build uses the new query host. Did not change thresholds. Investigate
the extreme reconciliation separately before moving Place. No client,
network switch or cross-platform determinism claim.

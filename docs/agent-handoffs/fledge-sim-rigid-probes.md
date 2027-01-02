# Character queries against Fledge Box3D

Base 9b9271a802. Registration 1723456d52. Implementation 8c68d1eba1.
Integrated progress.py reading 31.4% switched and 58.9% written.
Compiler 7e23e18aa9, locked packages, macOS arm64.

## What changed

`engine/fledge/rigid_walker.fdg` keeps query scratch for one concurrent
motor. Every public motion call resets the nearby list, distance validity
and category test. World recording and locked scenes retain the package
query path. No new world owner, persistent geometry or native ABI.

* Cache accepted leaf metadata and transforms in overlap traversal order.
  In small worlds reject an empty mask only when every live shape fails
  Box3D's own two-way category test. Motion type alone cannot tell this.
* A hull contact and a support probe use the same zero-radius core distance
  for identical local segment endpoints. Cache eight results by shape
  index, verify the full index and endpoint bits including signed zero, and
  apply the requested radius independently. Misses call the same package
  GJK with a cold simplex. Release the reference to hull points immediately.
* For casts against convex shapes, transform only the two capsule endpoints
  and translation. Reuse an existing separating normal to reject a cast
  only if the first iteration of Box3D's `distances.shape_cast` cannot
  advance to a hit. Keep actual hits in the package routines. Ambiguous
  and out-of-region casts still traverse the tree. Recheck the rejection
  predicate and hull contact adapter against the package on a pin change.

## Verification

`tests/fledge/modules/rigid_walker_test.fdg` passed 7/7 separately in
fixed and float, in the JIT and interpreter. Added 1,452 fraction checks
against full traversal, including tilted hulls, skin changes, near tangency,
first contact and deep overlap. Compared contact bits on the same probes.
Replacing a floor at the same transform invalidates the prior support.
Adding and removing a kinematic proxy in a previously empty dynamic
category changes contact immediately. The existing mixed-shape and mask
tests and all original checksums are unchanged.

Used `tests/fledge/rigid_walker.cpp` linked to the original Character.cpp
from cea40fa11a^ (the executable from the preceding walker stage). Used
the same standalone driver around the test's `_trial(mode,100)` for the
old and new Fledge versions. All nine C++ trajectory checksums matched
in every run, with 101 pushes in the dynamic case. The first unrotated
timing had a large transient spike in three cases. The table uses one
warmup and seven rotated runs, median ns per tick over 100 repetitions
of 120 ticks per mode. It includes state and push hashing, excluding scene
creation. Single unit means the complete emitted C compiled with clang
-O3 -ffp-contract=off -fwrapv as a separate experiment.

| Case | C++ | Release before | Release after | Float after | Single unit before | Single unit after |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Wall | 2498 | 7609 | 3792 | 3788 | 6474 | 3157 |
| Step | 1398 | 3569 | 2222 | 2257 | 3036 | 1853 |
| Push | 2595 | 8416 | 4119 | 4134 | 7545 | 3426 |
| Moving floor | 3276 | 9700 | 5665 | 5670 | 8326 | 4753 |
| Sensor | 1615 | 3271 | 2029 | 1989 | 2795 | 1662 |
| Sweep | 637 | 1270 | 1123 | 1101 | 1129 | 938 |
| Characters | 2829 | 9032 | 5032 | 5070 | 7785 | 4220 |
| Category mask | 310 | 1139 | 198 | 196 | 996 | 177 |
| Oriented | 694 | 1894 | 1379 | 1349 | 1625 | 1170 |

## Remaining switch constraint

Keep native callers. Eight workloads still trail the original C++.
Next profile the package's per-query simplex and backup construction
in `distances.shape_distance` and the 512-entry traversal stacks in
`trees.query_tree_view` and `trees.box_cast_tree_view`. Any scratch must
remain isolated for recursive queries. No compiler or package edits here.
No full build, Place, multiplayer or merged-tree gate was run in this stage.

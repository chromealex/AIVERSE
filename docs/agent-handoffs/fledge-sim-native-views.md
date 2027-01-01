# Native module view callbacks

Implementation ce088bb2d8.

Compared engine/game/Native.cpp sceneBodies, viewSnapshot,
inspectComponents and inspectWriteback at 0b5fc79f45. The typed scene
producer requires a matching nonzero seat. Legacy callbacks need a
matching store row. Iteration follows the loaded entries and hook masks.
Snapshots use the existing bounded JSON check and detach from their
producer. An edit sees a fresh copy of the input, and only the first
accepting producer can return an updated object.

Gather Lab now uses the shared snapshot and component dispatch. Its
spectator result still excludes local observations. No callback changes
the simulated match. The general scene and writeback APIs have test
producers only. The client renderer and editor still use native callers.

The pinned JIT passed native_views_test.fdg 4/4 and gather_views_test.fdg
1/1 in each of fixed and float. The latter runs Gather Lab with community
behavior both enabled and disabled and compares the match checksum
before and after observation. No compiled native client comparison here.
Next adapt the remaining project producers when their callers move.

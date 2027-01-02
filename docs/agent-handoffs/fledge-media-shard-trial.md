# Crowd rules on WorldShard

Base bd7a3aecb6, implementation 16c4e51b53. Last shared progress.py reading
was 31.4% switched and 58.9% written. This stage uses game/world_shard.fdg
from the integration branch, including nearby and retire following 95d1ebda2c.
Tests staged that file alongside the sources on the implementation branch.

game/shard_trial.fdg covers crowdRules in engine/net/shard/ShardTrial.cpp.
Walker and Purse belong to the typed ECS. Only the walker is visible in
the immutable neighbour view. Owned IDs and the visible list are ordered,
so a single cursor skips ghosts. The tick reuses the shard query buffer.
The order target comes from the live world and motion from the visible
snapshot. Coin effects, birth, the departure countdown and the final handoff
of a purse use the shard's existing scheduling and ownership operations.

## Verification

* Fledge 7e23e18aa9 ran shard_trial_test 3/3 in each numeric mode. It checks
  truncated and extended components, privacy, overlap ties, delivery on
  departure, a frozen view, and an odd purse split on birth.
* Ran python3 -B tests/tools/fledge_shard_trial.py BUILD once per numeric
  mode against compatible arm64 CMake builds containing both static libraries.
  The probe compiles ShardTrial.cpp and WorldShard.cpp and runs the original
  cluster for a tick with a call order. In each mode 12/12 Fledge Release
  steps matched entity and effect counts, total coins including in-flight
  gifts and the digest of ordered IDs, serialized walkers, purses and effects.

Median step time in milliseconds after one warmup, three samples each.
This excludes setup, serialization and transport.

| People | Goals | C++ fixed | Fledge fixed | C++ float | Fledge float |
| --- | --- | ---: | ---: | ---: | ---: |
| 200 | spread | 0.051 | 0.109 | 0.040 | 0.098 |
| 200 | gather | 0.049 | 0.103 | 0.037 | 0.090 |
| 3013 | spread | 0.785 | 0.897 | 0.832 | 0.855 |

Reusing nearby and scanning the visible IDs reduced the 3013-person Fledge
medians from 1.088 and 1.039 ms. Dense steps still cost more than native.
A temporary experiment merging short neighbour runs by insertion had no
consistent benefit and was left out. No production switch or Ready claim.
Next port the cluster clock, loss, reordering and restart protocol, then
compare the multi-server and single-server audit histories and timing.

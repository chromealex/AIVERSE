# Direct Fledge registration in a shared actor match

Base 4eb5f94be3, registered f098c584a2, implementation faf4cda2b1.
Before this change the mixed native executable accepted a bench registration
from rules.json or map.json. The standalone executable refused both with
"actor: fledgeRules are not supported", even though the same shared map
without a registration ran on both hosts.

For the actor CLI only, require both a world and a grid before installing
compiled handlers. Mirror Script.cpp hostRules selection without modifying
the actor documents. Use the existing headless binding factory. Keep the
pure arena, actor server, standard override and conflicting registration
checks. AUTO verifies types, size, spawns and colliders on the declared
maps that use direct registrations. No new script interpreter or native ABI.

## Verification on Mac arm64

- headless_actor, actor_server, headless_lab module tests passed. The new
  test resets the saved accumulator and checks the next callback refills it.
  Duplicate registrations, a mixed Lua list and pure actor maps were refused.
- fledge_headless_auto_lab.py passed deterministic and float AUTO selection
  from both documents, including invalidation when a grid or actor input
  is removed. Float execution was not measured.
- fledge_headless_actors.py --direct compared the 4eb5f94be3 mixed host
  and rebuilt standalone Release. Saves at tick 20 matched byte for byte
  including mode 1 and a nonzero accumulator. Each host loaded the other
  save and matched uninterrupted tick 100. Actor content hashes include
  registration location. Rules and map respectively ended at
  6901823898680694119 and 6484247367360297649. Median simulation time
  across seven alternating pairs was 182 to 11 ms for each location.
- The same tool with --shared passed four FPS templates, racing and
  shared_triggerlab including byte equality and cross-load. All 108
  deterministic checksum rows matched the original reference.

Progress 31.4% switched, 59.8% written. This restores a missing standalone
mode. Native actor scheduling and arbitrary module factories remain.
Next consolidate the native actor verification and save loop with Fledge.

# Building agent navigation for headless simulation

Base 457746a3cc. Registration 7c68e0f2b5, implementation 84c7862a6b.
Last integrated progress.py reading was 31.4% switched and 58.7% written.

## Scope

`progress.py --left` reported 346 lines for `engine/buildings/BuildingAgentNavigation.h`.
Larger building headers include world, collider and renderer owners which cannot yet be
switched as standalone units. Only this agent header is marked ready.

- `engine/fledge/game/building_agents.fdg` adapts the ordered queries from
  `house_walker` and `house_rider` to the host. A room step keeps the complete edge and
  room identities required by BuildingWorldRuntime::agentLiftAccess. The movement
  owner reports actual progress. The adapter checks the resulting Transform and
  forwards sill bounds, passenger identity and a current exit lease. It never writes
  actor positions. The motor reuses scalar scratch and releases references to each
  transient plan and unsent command after the step.
- `game/building_agent_systems.fdg` registers the two v1 components, matching system
  access and callback declarations, packed entity order and rotating budgets.
  Use a single agents instance for both installers. Register before locomotion
  and finish_setup. Give each installer a resolver that returns none once the
  building owner has expired. Typed functions require the motor and exit lease
  at construction. The host retains its existing ownership of navigation,
  queueing, collision, lift trips and passenger attachment.
- No consumer was switched. The concrete building world runtime, circulation
  scene, renderer and authored navigation provider still have native consumers.

## Checks

Built the walker and rider portions of `tests/fledge/house_people.cpp` unchanged
with clang++ -O3 and the matching fixed and float engine libraries. Ran the same
seeded sequence in a small standalone Fledge release driver. At 3,000 actors the
native and Fledge digests match the original committed expectations.

| Scenario | Turns per actor | Fixed | Float |
| --- | ---: | --- | --- |
| Generated rooms | 60 | ce459292b1a7382d | ce459292b1a7382d |
| Authored lifts | 80 | f3d3e87ad3fd9aee | 7173ffb3ad8cd601 |

The tests use 100 actors for routine runs. The first run applied the fixed digest
to float riders and failed. Independent C++ runs confirmed the difference at both
sizes. Float checks now select the exact float digest. Both files passed 2/2 each
in each mode using the `building agents` filter.

- `tests/fledge/modules/building_agents_test.fdg` hashes every host query, path
  and resulting route. The generated-room digest is dc485bf6aa19ef60. Riders
  give 184eacee6a9d5b83 fixed and 6e72486c44f43641 float.
- `tests/fledge/modules/building_agent_systems_test.fdg` compares the C++ Archive
  fixtures (193 bytes d42f1dc1d2024754 and 242 bytes 78bc0d2cad1990ec, FNV
  including the native test's final 255). All truncated inputs fail. Tests also
  exercise ordering, callback access, budgets, safe cancellation, removal and
  actual match moment rollback after component edits and entity destruction.

Median microseconds over five warmed runs of the full 100-person traces on
macOS arm64, including query logging and state hashing:

| Mode | C++ rooms | Fledge rooms | C++ lifts | Fledge lifts |
| --- | ---: | ---: | ---: | ---: |
| Fixed | 8075 | 7911 | 1900 | 1837 |
| Float | 8129 | 7872 | 2445 | 1900 |

The original fixed lift run took 2199 us. Reusing the motor scratch and drawing
from one PCG stream per test actor avoided temporary objects. A diagnostic run
retaining all host calls but hashing just phases after each tick gave 221 vs
201 us for fixed rooms and 544 vs 632 us for lifts (Fledge vs C++). The full
trace includes substantial hashing, so remeasure inside the world owner before
switching production callers. No full engine, MCP, Studio or merged-tree gate
was run here.

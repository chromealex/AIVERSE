# Shared actor grid columns

Registration 377630d2ae, implementation 3b231315ab. Follows e9d50de718.
The ordinary game profile of the same two characters on triggerlab attributed
53 of 71 system milliseconds to actor. The character adapter rebuilt three
arrays by repeated appends, including 62 padding bytes per body each pass.
Allocate the exact lengths once per invocation and write by native stride.
match_people.ending only consults players, teams, rules, clock and state.
Pass empty columns for that operation. No snapshot cache or new authority.

## Mac arm64 deterministic Release

- shared_triggerlab, shared_actor, shared_damage, shared_cars, shared_snapshot
  and headless_actor passed. Fixed-offset tests cover live and moving units,
  buildings, team, bounds, recycled entity generations and all padding.
- Rebuilt standalone. Cross-loaded four FPS templates, racing and shared
  triggerlab. Timeline, bad files, both direct registrations and 108/108
  original checksum rows passed. Direct bench registered on either document
  measured 178 ms mixed and 7 ms standalone for 100 ticks.
- Seven alternating triples then fifteen more. The table shows median
  simulation milliseconds in the second series. Original C++ at 257968fad3,
  previous standalone with the shared clock, then this change. Seed 7.
  Verify runs save at second one and check twenty continuation ticks there.
  Compared every checksum and every produced save byte.

| Workload | Original | Previous | Current |
| --- | ---: | ---: | ---: |
| Shared triggerlab 600 ticks | 59 | 68 | 39 |
| Shared with verify and save | 75 | 87 | 57 |
| FPS arena 3600 ticks | 32 | 21 | 21 |
| FPS with verify and save | 41 | 29 | 30 |

Shared end-to-end times were 76.598 / 79.453 / 50.353 and
92.200 / 98.604 / 68.043 ms. Pure FPS verify increased 1 ms relative to
the prior standalone, still faster than the original. The mixed host cost
on shared maps remains open. Float and other architectures were not timed.

Progress 31.4% switched and 59.8% written. Next remove the remaining
native-only dependencies for offline matches, retaining native extensions.

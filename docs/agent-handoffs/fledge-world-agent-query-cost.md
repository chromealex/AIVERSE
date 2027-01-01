# Building navigation query cost

Base 785ea6cf85. Registration 973ec9e973. Implementation 30174d49ab.
Last integrated progress.py reading was 31.4% switched and 58.7% written.

## Scope

- `engine/fledge/game/building_agents.fdg` checks the terminal phase before
  requesting the read-only transform. It still checks ownership, actual position,
  world readiness and scene activity before taking any step. The installed motor
  computes both sets of arrival tolerances once. Movement targets are concrete.
  Missing endpoints remain possible for path requests. Faults select one literal
  without allocating the complete message list. Each new path request still gets
  its own empty array.
- `tests/fledge/modules/building_agents_test.fdg` retains full route and rider
  checks. The new `queries(n)` runs the same 60 steps per person, recording every
  host query and one phase byte per step. It omits the repeated hashing of
  corridors and route state after each step. The fixture shares one motor
  and one host as in the ECS setup. It resets the world and PCG stream for each
  actor, uses the same fixed bounds as C++ with prepared rejection thresholds,
  and builds the exact eighth-unit coordinates directly in simulation steps.
  This accounts for most of the improvement in the diagnostic test.

## Verification

Extracted the original walkers and riders from `tests/fledge/house_people.cpp`
and built with clang++ -O3 and matching fixed and float engine libraries. The
float binary used for the previous handoff was x86_64. This corrects the
architecture attribution there. All timings below use arm64 for both sides.

| Trace | 100 people | 3,000 people |
| --- | --- | --- |
| Rooms, either mode | dc485bf6aa19ef60 | ce459292b1a7382d |
| Riders, fixed | 184eacee6a9d5b83 | f3d3e87ad3fd9aee |
| Riders, float | 6e72486c44f43641 | 7173ffb3ad8cd601 |
| Queries and phases, either mode | da60dc9431b6575d | a19a23f26b30413b |

All digests matched C++ exactly. For the last row, substitute just
`add(f.h, route.phase);` for the post-step path and field hash in the C++
walkers loop. The other three rows use the full unmodified stream. Filter
`building agents` passed 3/3 in building_agents_test.fdg and 2/2 in
building_agent_systems_test.fdg, separately in fixed and float.

## Release timing

Microseconds for queries and phases. Used a small driver around `queries(n)`
and the same host inputs on both sides. Each process runs 100 people to warm
up, 3,000 once and 100 five more times. Reported medians of the single large
run and of the five-run medians over twelve processes in rotating order.
For the headless layout, compiled the entire translation unit from
`fledge build --release --emit-c` with clang -arch arm64 -O3 -DNDEBUG
-ffp-contract=off -fwrapv. The previous and current Fledge columns use
the same new fixture so they isolate the production changes.

| Mode | Count | C++ | Previous single unit | Current single unit | Current Fledge CLI release |
| --- | ---: | ---: | ---: | ---: | ---: |
| Fixed | 100 | 197 | 158.5 | 157.5 | 186.5 |
| Float | 100 | 185 | 162.5 | 158.5 | 188.5 |
| Fixed | 3,000 | 6042.5 | 5550.5 | 5437 | 6220 |
| Float | 3,000 | 5629.5 | 5676 | 5540.5 | 6344 |

Including full route hashing, the five warmed 100-person medians were
7501 vs 8148 us fixed and 7048 vs 8079 us float (single unit vs C++).
Riders took 1598 vs 1897 us fixed and 1594 vs 1880 us float.

The earlier CLI release diagnostic with the old fixture took 222.5 and
221.5 us at 100. Batching the people or reconstructing constant dice inside
the point generator did not help and was dropped. The single translation
unit matches or beats native in these tests. The compiler's direct release
executable still trails native at 3,000, especially in float. This is a
navigation microbenchmark, not a full headless build. Next check the concrete
building world owner and profile the compiler's separate compilation mode
before switching callers. No full engine, Studio or merged-tree gate ran here.

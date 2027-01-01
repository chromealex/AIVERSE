# Directed links, visibility and ground geometry

Base 2632137682. Plan c4f299573c. Implementation and regression tests
c304f924f1. Last shared measurement before integration was 31.4% switched
and 59.1% written.

## Scope

* `engine/fledge/game/grid_links.fdg` retains one relaxation solver. It now
  exposes the source bound, sorted incoming incidence, outgoing membership,
  switches and ticks by link, and the three GPU tables. The public checked
  constructor copies input and rejects invalid unsigned values. The composite
  planner transfers its private list. A graph may supply size, passability
  and adjacency, so a blocked endpoint suppresses only extra edges.
* `game/grid_line_of_sight.fdg` already matched Bresenham and greedy pulling.
  A zero look-ahead now advances by one point. C++ makes no progress for
  that invalid input, so it was tested on Fledge alone.
* `game/ground_mesh.fdg` uses navigation/ground for geometry and the existing
  game/nav_mesh source contract for rooms and portals. Reverse steps consult
  the same east/north destination floor and the same 31-bit cutoff. Settings
  from ground.settings give the native tile size. A rejected build preserves
  the last mesh. The C++ floor bridge and all existing callers remain in place.

## Comparison

Compiled the original nav_links.cpp and nav_generation.cpp from tests/libraries
with Clang C++20, -O2, -ffp-contract=off, NEMI_NUMERIC_FLOAT=0 and 1, Fixed
and FixedMath and each matching prebuilt nemi_fledge library. Both modes
passed all 200 legacy links cases, courtyard (5464 floors and 44 rectangles)
and three radius checks (6276, 5464, 4653 floors).

A temporary C++ probe included GridLinks.h, GridLineOfSight.h and NavGround.h.
The fixtures and unsigned scalar mix are reproduced in
`tests/fledge/modules/nav_links_test.fdg`.

* With the five links in the fixture, mixed gpuSection words, hasOut,
  forIn indices and ticks, all edgeBetween choices, source then target
  weights and bounds over ten nodes. The cumulative hashes before and
  after enabling link 0 then disabling link 1 were 472255016, 3244106618
  and 2340084466 in both modes.
* The 648 origin-to-cell traces with staged callback rejection and the
  64 count/window combinations mixed to 1203689353.
* Two stacked planes with two boxes then without boxes produced 9 and 2
  rectangles. Mesh digests were 1333708483623397559 and 5568323485135476831
  in fixed, 7403142929444492175 and 14333294425939921228 in float.
  Cell zero returned "navmesh: invalid ground settings" and kept the latter
  mesh in each mode.

The first limit fixture triggered FDG0032 for implicit repeated references.
The corrected fixture explicitly shares a single link for the rejected
65537-element input. Fledge 7e23e18aa9 interpreter filters passed in both
modes, 5/5 for `nav links` and 4/4 for `composite planner`. Feature manifest
validation passed. No GPU dispatch or full engine build was run. Next, run
the merged module suite and retain the headers until native callers switch.

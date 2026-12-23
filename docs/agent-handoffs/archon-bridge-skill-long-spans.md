# ARCHON bridge skill: choice of schemes, long bridges, traps

Owner: world. Branch `claude/bridge-skill-city-lessons`, base `5.1.0` at 65d26da9. Requested by the owner on 2026-12-23.

`skills/world/aiverse-bridge-engineering/SKILL.md` already described the tools. It now also says how to choose a scheme
for a span, what the generator and `road_edge_set` do outside their limits, how to build bridges over 320 m, which
clearances and grades to keep, what each detail level costs and which traps to avoid. The experience comes from the
city bridges of the GENESIS SDK. No engine code and no map data changed or were added.

## Checks (Linux x64, gcc, 2026-12-23)

- Triangles, CPU time, pier places, limits and winding: measured with a throwaway program over all 16 schemes at 60, 120
  and 320 m (14 m wide, steel, stone for `arch-under`). Free height under the deck: lowest vertex against
  `clearNavigationHeight` at 120 m and three spans.
- The C++ function of the skill compiled unchanged and gave a 1000 m bridge with towers at 220 and 780 m.
- `tests/libraries/bridge_generator_tests.cpp` built by hand with the engine sources it needs: passed.
- `aiverse_building_export` command of the skill, with two spans: wrote a GLB of three detail levels.
- `python3 tools/site/build.py check`: 0 errors. `python3 tests/skills/catalog_test.py` and `audit_test.py`: passed.
- Recorded: `docs/evidence/archon-bridge-skill-long-spans.json` (strict skill audit).

## Findings in the engine, not changed

- `clearNavigationHeight` ignores the truss of `truss-deck` and the curve of `arch-under`.
- `lod1` equals `standard`, so a `lod` file has three levels.
- `bridgeSpecForRoadSpan` clamps length, width and height, and the road view stretches the result.
- `suspension` with two spans stands a pier in the middle of the main span.

Not run: Mac quick, MCP and Studio, rendered frames. The behaviour of `road_edge_set` outside the limits was read from
`engine/roads/RoadBridgeAdapter.h` and `engine/roads/RoadView.cpp`, not seen on a screen.

Next: the four findings are candidates for fixes in the generator, if the owner wants them.

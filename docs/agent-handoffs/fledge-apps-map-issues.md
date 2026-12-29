# Fledge, apps: stage 129, the checks of a map

- `apps/editor/fledge/map_issues.fdg` is `MapDoc::validate`: rivals of a single player, things and players (`map_check.fdg`), unknown resources,
  ground that is only seen against where units stand, slopes under buildings and units, seams and places of planets.
- What the rules say comes through `workspace.Game` (types, factions, the height of a level, slopes). `Game.play` begins the match at the end:
  the first ticks, ways between the players of a planet, and names that the loader never reads. It waits for the setup of a match in Fledge
  (`rules_match.fdg` of the game clients thread); the editor's program will hand it over.
- No C++ calls it: `MapDoc.cpp` keeps its own until the window moves. `headless.fdg` answers `map_validate` with it.

Compared with the C++ (outside of the tree) over about 1,050 copies of the 36 templates with changed ground, slopes, types, things, players and
planets, between random edits: the same findings in the same order. What comes from the match itself was left out of the comparison.
Own tests: 44 passed. Not run: Studio, a build of the whole, macOS, Windows.

Next step: `game.part` and `game.put` (the manifest and the rules as answers of `file_host.fdg`), then the other answers of the handoff
fledge-apps-headless.md.

## Rectangular fixtures, overflow and install rollback • 2026-12-05

Branch feature/warcraft3-world-dec05 from origin/main f723e550b. Stage commit 2ef1b00848dca7a5788f839fb7759f51457ba342.

Changed:
- tests/tools/test_warcraft3_native_world.py: binary W3E/WPM/doodad builders; rectangular 6 x 4 cell map
  through import.py and the native installer; overflow (> 64 NEREID surfaces) through plan() and the CLI;
  failed install (game.json replace) rollback. `--make-project DIR` writes the same fixture project for engine checks.
- tools/importers/warcraft3/install_scene.py: rollback now also removes the folders the install created
  (only when empty). Without the fix the new rollback test fails with a left-over `maps/` folder.
- tests/game_water_nereid_test.cpp: `MAP.json SURFACES` mode checks an importer-written map through
  game::authoredTerrainWater and the ordinary NEREID parser (the ctest run without arguments is unchanged).
- docs/warcraft3-import.md, docs/ru/warcraft3-import.md: overflow leaves the project unchanged; rollback; load check commands.

Evidence (real):
- Linux, 2ef1b0084: `python3 -m unittest discover -s tests/tools -p 'test_warcraft3_*.py'` 33 tests OK
  (docs/evidence/warcraft3-world-python-2ef1b0084.json). C++ file: syntax-only check passed, not built here.

Queued: Mac job 60-roadmap-features-w3-native (aiverse_headless + aiverse_game_water_nereid_test, Release):
python suite, ctest game_water_nereid_test, map-file water check, headless setup-only, 5 s match with --dump,
--bench-paths 20 on the imported grid.

Next: read the Mac log; on green record the native load in the manifest (native_api, headless, persistence,
platforms=macOS). Real user maps, flights, blight, exact cliffs and Studio/MCP surfaces remain open.

### Mac native load check • 2026-12-05

Mac job 60-roadmap-features-w3-native on 6639127ed26d766eff7d5eeac15939d1bd08a156 (Release, AppleClang), RESULT 0.
Sanitized log: docs/evidence/warcraft3-world-mac-native-6639127ed.log.txt.
- Python importer suite: 33 tests OK.
- ctest game_water_nereid_test: 1/1 passed.
- `aiverse_game_water_nereid_test <map> 1`: PASS map file water: 1 surface(s).
- `aiverse_headless --max-seconds 0` loaded maps/warcraft3_Rect.json; the 5 s match finished (draw, checksum edf6188c4b13b421).
- `--bench-paths 20`: map 4x6, heightfield=1, 20/20 paths found with HPA*, A* and full A*.
Limit: the fixture map has no players, so `--dump` printed no per-player objects; this check proves the engine
loads the rows, corners, water and entities, not gameplay on a real user map.
Remaining: real user maps, flights, blight, exact cliffs, Studio and MCP surfaces.

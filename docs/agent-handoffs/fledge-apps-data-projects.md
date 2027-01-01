# AUTO for external data projects
Apps, claude/project-thread-85kgdi.
Implementation 10b194856b.


Follow apps/headless/main.cpp play, loadRules and loadMap. Check game.json,
the declared rules path and every map before selecting the standalone
runner. Require local self-contained JSON, a known module and no custom
native, script or pack inputs. Keep the existing desktop, compiler,
numeric, protection and explicit override checks.

tests/tools/fledge_headless_data.py initially caught a missed switch
when a map and Makefile had identical timestamps. CMake now watches the
documents and native folder, and the standalone build checks eligibility
again. A same-time incompatible edit stops that target with instructions
to reconfigure. Normal edits to map two or creation of native/CMakeLists.txt
automatically switched the fixture to native. Negative tests also cover
invalid JSON, includes, foreign paths and native module declarations.

A real macOS arm64 AUTO build using the fixture with spaces in the project
and rules names passed all 15 headless CTests. For the second map at seed
13 the original x86_64 macOS reference and that executable wrote identical
saves and AI sidecars at second two and cross-loaded to 6cdcd8827c9a29de
at second four. This covers the manifest's maps. An arbitrary --project
override can still require a separately compiled native module.

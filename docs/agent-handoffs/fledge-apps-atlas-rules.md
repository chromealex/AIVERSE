# fledge-apps, stage 48: rules and pages of texture atlases

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-playtest-watch.md, target `6.0.0`.

`apps/editor/fledge/atlas_rules.fdg` reads "atlas" of game.json, says for every picture whether and how it goes to an atlas, finds the
sheets of frames in the documents of a game, cuts off what cannot be seen and draws the pages. `tools/atlas/AtlasBuild.cpp` keeps the
groups, the search for equal pictures, the files and the counts; the places come from package `atlas` as before.

Old and new code (Linux container, GCC, -O3): 24 000 random games with up to 30 pictures, among them wrong settings and broken files; the
settings, all files of the pack, the manifest, the numbers and the reports are the same in all. Best of 12, before and now: an atlas of
400 pictures 63 and 63 ms, most of it reading and writing PNG; sheets in a document of 166 KB 2.2 and 1.8 ms. All pictures of a pack are now
judged in one call; the price of a call for one alone (`AtlasConfig::classify`, only tests ask so) is 0.5 and 0.9 us.

Checks: `tests/fledge/atlas_rules.cpp` has the digest of the C++ before and passes, built by hand. Not run on this commit: the full
build, `nemi_tests`, `nemibuild` on a game, MSVC, macOS.

Next step: `tools/migrate`, `tools/branding/Icons.cpp`.

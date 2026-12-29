# fledge-apps, stage 47: what watches a playtest

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-mechanics.md, target `6.0.0`.

`engine/fledge/playtest_watch.fdg` decides who is stuck, idle, at a dead end or frozen (docs/playtest.md) and writes what is told about
it; `playtest_frame.fdg` draws the picture from above. `engine/playtest/Playtest.cpp` reads the simulation, packs the PNG with
stb_image_write and gives the JSON of a run.

Also in this stage: the language button in the settings of a game made by the wizard did nothing, because
`tools/wizard/kit/ui/screens/settings.rml` compared rows `{id, name}` of `game.languages()` with the name of the language. Not tried in a
running game.

Old and new code (Linux container, GCC, -O2): 1400 random matches of 1500 steps each, JSON and all pictures, none differs. Best of 300
samples, before and now: 20 objects 5.5 and 6.0 us, 500: 135 and 107 us, 5000: 1722 and 1401 us, once in a second of the game. With a
picture 4 to 8 ms for both, most of it the packing of the PNG; the difference is less than what repeated runs differ by.

Checks: `tests/fledge/playtest_watch.cpp` has the digest of the C++ before and passes, built by hand. Not run on this commit: the full
build, `playtest_test`, WebAssembly, MSVC, macOS, iOS, Android.

Next step: `engine/services`. `std/image` of Fledge writes PNG too and could replace the six copies of stb_image_write in the engine.

# fledge-apps, stage 46: mechanics from a description

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-wizard-faster.md, target `6.0.0`.

What a sentence such as "archers slow enemies by 30 % on a hit" becomes (docs/mechanic-composer.md) is now decided in Fledge:
`engine/fledge/mechanic_blocks.fdg` has the building blocks as two tables of texts, `mechanic_words.fdg` reads Russian and English,
`mechanic_plan.fdg` fills in the numbers and writes the change of the rules. The rules cross as `JsonRows`, only the changes come back.
`engine/playtest/MechanicComposer.cpp` (607 lines before) keeps the structs of the header, the JSON of parts and changes and
`applyMechanic`, which edit trees of C++.

Old and new code (Linux container, GCC, -O3): 3 seeds, 324 792 checks of readings, plans, refusals and signs, none differs. Best of 300,
before and now: reading a sentence of four mechanics 57 and 37 us with 5 types, 482 and 150 us with 85; planning them 65 and 38, 1096 and
254 us; the list of blocks 21 and 8 us (made once, then copied). Slower by the price of a call: sign of a part 0.07 and 0.12 us, its
systems 0.08 and 0.33 us; both are asked for once in a trial that lasts far longer.

Checks: `tests/fledge/mechanics.cpp` has the digest of the C++ before and passes, built by hand. Not run on this commit: the full build,
`mechanic_composer`, WebAssembly, MSVC, macOS, iOS, Android.

Next step: `engine/playtest/Playtest.cpp`.

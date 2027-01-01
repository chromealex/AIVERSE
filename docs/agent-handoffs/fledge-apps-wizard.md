# fledge-apps, stage 24: the game wizard, and what Fledge already has

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-json.md, target `6.0.0`.

- `apps/editor/fledge/wizard_{kit,plan,tutorial,meta,content}.fdg` decide everything the wizard writes: template, tutorial, levels, meta
  game, texts, look, sounds, branding, skin. `GameWizard*.cpp` keep files, copies and the check with bots; each step sends the game
  as one document and applies the answer (`fledge::wizardPart`, `fledge::wizardSkin`). `GameWizardTutorial.cpp` is gone.
- `apps/editor/fledge/game_data.fdg` is a symbolic link to the module of the engine, so both libraries share one source. On Windows
  git needs `core.symlinks`; a checkout there was NOT tried.
- The owner's rule: look first at what Fledge has. Own code replaced: small letters (`unicode`), hex, UTF-8 checks and UTF-16
  (`encoding`), convex hull (`geometry`, the same commit as in the engine). List in docs/fledge/apps.md.

Results (Linux container, GCC):
- Old C++ and Fledge on 1500 random wizard runs over all templates, 79008 lines of plans, reports and digests of every file: only
  `audio.json` differs, in 334 runs, by the bug below. 95 s before, 101 s now. After the change to `unicode`, 700 of them again: the same.
- `tests/fledge/{wizard,atlas,resource_repair}.cpp` pass, linked by hand; the digests of the last two are those of the C++.
- `fledge test` of `wizard_kit`, `atlas_mesh`, `resource_repair`: pass.

Differences: the C++ lost the sounds from the user's folder in `audio.json`; words are compared in small letters of every alphabet; a
failure to write the files of a menu stops the wizard.

NOT RUN: `nemi_tests` on this stage, Studio, WebAssembly, MSVC, macOS, iOS, Android.

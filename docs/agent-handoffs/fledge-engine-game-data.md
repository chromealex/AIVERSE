# fledge-engine — stage 48: game data and tables of texts

Owner: engine. Branch `claude/project-thread-85kgdi`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-redact.md. Before it `6.0.0` at
`d446d31a64` was merged; the one conflict was the rule "New code is Fledge", which names the guide of this branch.

`engine/fledge/game_data.fdg` reads and writes the JSON of game data (comments, numbers as text, order of members), composes rules.json from its
files, resolves `extends` and splits an edited document into its files again. The `json` of the standard library makes f64 of numbers, so it does not
fit. `engine/fledge/string_table.fdg` works on top of it: tables of texts, their checks, what is left to translate, answers put into a file, new
tables, texts in the data of a game.

- `JsonOrigin` lost `where` and `includes`; `pieces` is a text for `splitComposed` only. Nobody else read them.
- `pendingStrings` and `PendingString` are gone: `pendingBatch` takes the tables. `Catalog::json` and `issuesIn` are new, for the calls.
- Documents go to Fledge as text and come back as text. `Json` itself stays C++ until the code that holds such trees moves; about 70 programs and
  scripts compile `Json.cpp` alone. `needsExtends` stays with it, because callers ask it of every document and most have no such entry.
- One change on purpose: an include such as `C:x.json` is refused everywhere as not relative. Before only Windows did so.
- An empty lang/<tag>.json is now a new table for `extractTable`; it was an error.
- `tests/run_ecs_experiment_suite.sh` compiles and links the generated C, two programs of `tests/libraries` link `nemi_fledge`.

Results (Linux container):

- 1600000 random projects of up to six files with includes, broken texts, wrong `extends` and edits: the same documents, files, errors and split as the
  C++ (152000 of them composed). 1600000 random texts: the same answer and the same place of every error.
- 450000 random tables with answers: the same checks, batches, patched files, errors; 91000 new tables.
- rules.json of 360 kB with 3000 entries: 15 ms, 31 before. A table of texts of 40 kB: 1.1 ms, 0.3 before (it goes there and back as text).
- `fledge_game_data`, `fledge_string_table`: one digest each from the old C++, the new code on x64 and in WebAssembly.
- PASS: `fledge_game_data`, `fledge_string_table`, `i18n_text`, `fledge_locale_text`, `mechanic_composer`, `mechanic_composer_demo`; `nemi_i18n check` without errors.
- Not finished when this was written: the build of `nemi_tests`, `nemi_net_tests` and the tests of the editor. Results: next handoff of `core`.

NOT RUN: Studio and the client with it, MSVC, macOS, iOS, Android, the whole suite.

Next: fonts of a project (`FontSet`, `checkFonts`, `estimateFit`), `GameLanguage`, then the rest of `engine/markup` and `engine/pack`.

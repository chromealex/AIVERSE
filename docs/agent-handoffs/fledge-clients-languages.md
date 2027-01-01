# fledge-clients, stage 32: languages of a project, the program nemi_i18n

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `project_texts.fdg`: tables of a game or of the engine, new languages, characters that no font has, widths of texts. It asks the host for
  files by name and is called again with them.
- `language_answers.fdg`: what the operations `i18n_*` of the editor get. `i18n_tool.fdg`: the program `nemi_i18n`.
- C++ left: `engine/i18n/ProjectLocalization.cpp` reads and writes files, `tools/i18n/main.cpp` prints. `FontSet` is gone, its checks are in
  `tests/i18n/i18n_text_tests.cpp`.

Results (Linux container, x64), old program against new on the engine and on 40 games of the repository, with broken tables and new
languages among them: 776 runs of `nemi_i18n`, output, exit code and written files; 3 differ on purpose. Two are the order of texts of equal width
(now by key), one is an unknown command together with a folder that is missing (now the help). 544 questions of the editor: 2 differ, languages of the game asked
with `scope` `engine`, which no operation does. Time on the tables of the engine: fonts 46 -> 22 ms, fit 171 -> 69 ms, check 20 -> 31 ms.

NOT RUN: `i18n_fit_check` (starts a game, unchanged), macOS, Windows.

Next: the other programs in `tools`.

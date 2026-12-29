# fledge-clients, stage 53: texts of a running game

Owner: tools and demos; `engine/i18n` came from the list of free parts. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`,
target `6.0.0`.

- `engine/fledge/game_texts.fdg`: the language of the player (saved choice, system, source), the chain of languages, tables, plural forms, metadata, fonts.
  Code in Fledge uses `say`, `say_or`, `data_text` and `load` directly.
- `i18n::Localization` holds that object in a memory of its own and passes calls on; its calls belong to one thread at a time. A table with a mistake
  changes nothing.
- Gone: `Translation.{h,cpp}`, `SourceStrings.cpp`, `i18n::Catalog`. The round trip of a translation was Fledge already and had no caller in C++ but tests,
  which are `engine/fledge/string_table_tests.fdg` now. `i18n::check` takes the JSON of both tables.
- Stays C++ until their callers move: what the system says about languages, `language.txt`, the row of values `Args`.

Results (Linux container, x64), old against new: 20,000 random games, 1,245,543 answers, the same digest; four settings of the environment, the same
languages. Digest of 20,000 made-up tables equal to the recorded one of the C++. `i18n_text`, `locale_text` pass. Times are in `docs/fledge/clients.md`.

NOT RUN: `nemi_tests`, `nemi_net_tests` (syntax only), macOS, Windows, Android, web.

Next: `engine/meta` (Client, Service, Backend).

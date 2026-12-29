# Fledge, apps: stage 130, the open project answers its operations, and the editor reads the rules itself

- `apps/editor/fledge/game_host.fdg` is the part of `core/GameDocuments.cpp` about the open project: parts of the rules and of the manifest and
  putting them back with the history, types and counts, the original manifest, undo and redo, files of the game, whether something is unsaved.
  It also has what `BalanceOps.cpp` tells of the types (`game.types`, `game.armorTypes`).
- `loaded_rules.fdg` reads the rules of a game with the reader of the engine (`rules_game.fdg`, `rules_raid.fdg`; `game/actor_rules.fdg` for a
  session of actors). `workspace.facts` gives them, read again only when the game has loaded others. The functions of `workspace.Game` of stage
  129 are gone: maps and their checks ask the rules directly.
- The files of the engine that these need are links in `apps/editor/fledge`, as before; the C++ library of the editor does not reach them.

Compared with the C++ (outside of the tree): about 45,000 random calls over copies of the 36 templates, 187 operations. Answers, log, changes,
documents and files are equal but for:
- `bytes` of the history of a project, see stage 127, and lock files, which wait for `fs.lock`;
- `unknownKeys` and `loadError` in answers about the rules: `core/SchemaOps.cpp` adds them from a match that it begins. They come with the setup
  of a match in Fledge (game clients thread), as the end of `map_validate` does.

The reader of rules lacks, until that setup is in: units from `designs`, the character of a session, perks, settings of computer players by name.
Own tests: 194 passed. Not run: Studio, a build of the whole, macOS, Windows.

Not in Fledge yet of `GameDocuments.cpp`: the list of known projects, making and migrating a project, copying a file into it, builds.

Next step: the answers `material.*`, `shader.*`, `texture.*`, `ground.*`, `road.*`, `route.*`, `overlay.*`, by file of C++.

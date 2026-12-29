# fledge-clients, stages 56 and 57: readers of the rules of a match, live edits

Owner: tools and demos. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

All of it is in `engine/fledge/game` and has no bridge to C++ (the user's rule of 2026-12-29). The C++ goes when the setup of a match is Fledge.

- `rule_book.fdg`: what the readers share. A reader takes `book.Reader` and the place of its part in the document.
- `encounters_reader`, `arsenal_reader`, `direct_control_reader`, `commerce_reader`, `career_reader`, `traffic_reader`: `parseEncounters`, `parseArsenal`,
  `parseDirectControl`, `parseCommerce`, `parseCareers`, `parseTraffic` with `parseTrafficCity`, `parseTrafficPopulation`, `parseTrafficGangs`.
  Arsenal and commerce want the names of the resources too.
- `script_commands.fdg`: `parseScriptCommands` and the slots of arguments. Left in `ScriptCommands.cpp`: the Lua side and `validateScriptCommand`.
- `rules_tuning.fdg`: tuned numbers of the rules (`LiveRules.h`). `load` is given by the caller, since kinds that extend others and designs are put together
  before the rules are read. `live_edits.fdg`: edits of single things of a match.

Results (Linux container, x64), old against new, whole output of each:

- 80,000 random rules for each of the six other parts, 20,000 for encounters: 0 differ, messages about faults included.
- Tuning: 20,000 random changes over the rules of 31 games of `examples` and `demos`: 0 differ. A kept state with a field that no change can have
  made (`weapons.00.range`) is refused now.
- Each module has a test of its own; they pass. `live_edits.fdg` is checked by that test only, not against the C++ in a match.

NOT RUN: a match that uses these modules, macOS, Windows.

Next: the next part of the core in the list of free parts.

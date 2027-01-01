# Recorded openings and map triggers for Bunker Wars AI

Implementation d7842dd387.

Base `1fb7dcbe72`. Latest measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 56.0% written.

Compared the structures and defaults in `games/bunker-wars/native/bw-ai/BwAI.h`,
debuts, whoOf and triggers in `BwAIData.cpp`, and flatten and action
in `BwAIScript.cpp`. `engine/fledge/game/bw_ai_scripts.fdg` uses the
shared bw_ai_json readers and the rules' own type and ability lookups.
It receives profile complexities from the configuration owner.

The opening actions sort by unsigned tick and then original index.
Expected states retain signed ticks and file order. The trigger reader
checks six conditions and nine actions. Flattening preserves one ordered
name table for timers and values, the two uses of minSpawned in a
movement row, group switches for every matching group and the terminal
element offsets. A missing trigger block leaves all arrays empty.
Parsing an explicit empty list emits one terminal row. The row fields
follow `games/bunker-wars/fledge/script.fdg`. The engine package does
not directly import that game package.

The pinned interpreter filter `bw script` on
`tests/fledge/modules/bw_ai_scripts_test.fdg` passed 5/5 fixed and
5/5 float. Includes both map cases from
`games/bunker-wars/tests/BwAITests.inc` for refusing setMorale and
accepting a send to point 99 before the opening encounters the map.
Other cases cover tie order, skills, masks, duplicate group names, row
offsets and invalid references. The numeric checks compare with
`engine/data/Json.cpp` for integer overflow and exponent rejection.
One early run during the common reader update hit a signed conversion
diagnostic there. Both modes passed after the reader was corrected.
No C++ build or native comparison run.
Next exercise these rows through the game's staged script execution
and compare live trigger and opening decisions with the native bot.

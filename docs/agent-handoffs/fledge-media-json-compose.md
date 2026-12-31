# Composed project JSON

Base 572bd3fa9e, implementation 2814f78d6f. Last coordinated
progress.py reading was 31.4% switched and 59.2% written.

## Scope

Compared engine/data/JsonCompose.cpp and JsonCompose.h with the existing
game_data owner. The new json_compose module shares its reader queue
across actor_project (including headless replay and rule loading),
map_info and project_texts. The queue remembers only successful reads.
As in the current C++ bridge, requests visit siblings before grandchildren
and the returned files list follows depth-first inclusion order. Original
text is preserved for every position. The disk callback checks the native
32-bit string limit. Editors can obtain the source metadata on demand,
then split changed documents into named parts. An empty origin gives one
unnamed part. Ordinary loads skip origin serialization.

needs_extends inspects only direct entries of top-level collections.
Resolution returns independent nested values even for siblings inheriting
one object. Splits detach from the input. Raw game_data access does not
write a loader access log. Neither the parser nor the exports changed.

## Verification

Built tests/fledge/compare/old_sums/json_compose.cpp as C++20 with
Json.cpp, JsonCompose.cpp, Fixed.cpp and their headers from 75108add46,
before the C++ implementation began forwarding to Fledge. Checked nested
includes, unchanged original text, array insertion ownership, independent
siblings and empty origins. Compared diagnostics for missing and escaping
paths, self-inclusion, duplicate array ids and cyclic inheritance.

Fledge 7e23e18aa9 passed json_compose_test and its imports 16/16 in each
of fixed and float. A separate headless_replay, battle_project and
server_data selection passed 10/10 per mode. An early test with a direct
project_texts import passed on its own. Combining its exported font
library and the game tests in a single entry triggered FDG0019 on shared
game tables. The final regression uses a deferred reader fixture and
runs separately from the game suite. No large build or Windows run.

Both files are listed as ready. Keep the current C++ forwarding code
until native editor and tool consumers have migrated.

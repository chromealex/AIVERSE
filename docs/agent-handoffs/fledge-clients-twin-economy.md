# Player and economy queries in imported NativeLua hooks

Implementation 25302ab78e.

Base `9d688ab34a`. The last branch measurement before the stage was 31.3% switched and 57.5% written. Ready stays unchanged.

Compared `engine/game/ScriptApi.cpp` from gApiVersion through gResources and gGive/gTake, `Script.cpp` argInt/argFx, `GameCore.cpp` hostileSides and `NativeLua.cpp` hook scopes. The engine exposes game queries only in a live hook. Player and resource tables are fresh copies. Taking a resource subtracts the smaller of the request and actual stock, clamped to at least zero. Giving it runs the existing conversion and storage logic.

`engine/fledge/game/twin_api.fdg` uses the match player and economy pools. `twin_hook.fdg` passes the match seed when installing the source. `twin_tick.fdg` reads the shared API version, converts the simulation clock with num.ratio and creates per-invocation tables. Fields preserve value types and fx precision. Assignments through aliases affect the copy only. `twin_syntax.fdg` recognizes dot access, computed keys and the new game calls. No additional world state enters snapshots or checksums.

`tests/fledge/modules/twin_economy_test.fdg` passed 5/5 in fixed and 5/5 in float. The first command fixture omitted the command type, leaving the hook uncalled. It now supplies 35001. A missing statement separator in the expanded tick loop was also corrected before rerunning. The pinned compiler accepted `game/twin_hook.fdg`, including a final check after switching the version literal to api_version.TEXT.

The existing fixed suites passed 60/60 across syntax, commands, the resource API, file helpers, keys, fx, assignments, varargs, ipairs, scopes and text.

The last test's Lua source also ran in the existing C++ headless with the linked Income module, using `tests/tools/fledge_headless_income.py` check with two players on teams 3 and 4 and seed 37. The command `--lua-twin-parity --require-twins --seed 37 --twin-ticks 42` reported ok, firstDivergence -1, no differences and no errors. The test checks the original player snapshot, clock, resource delta and a debit followed by an equal credit. The native fixture starts at zero gold. The Fledge test starts at seven gold and also checks the final balance of 22. These were independent simulation checks. Cross-executable byte comparison remains untested. No application was built here.

Snapshot records support string fields, without a general Lua dictionary implementation. Use bracket keys for resource names colliding with command or state fields in file helpers. Unrestricted nested table assignment and iteration over records remain outside the importer. The next group in ScriptApi.cpp covers unit filters, selection and entity handles.

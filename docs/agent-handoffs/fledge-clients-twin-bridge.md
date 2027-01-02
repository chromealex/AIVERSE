# Imported command copies and NativeState diagnostics

Implementation 6c3d91440c.

Follows `32806700cc`. Progress before integration was 31.3% switched and
57.6% written. Neither NativeLua file is marked Ready.

## Comparison

Reviewed engine/game/NativeLua.h and NativeLua.cpp against twin_hook,
twin_syntax, twin_tick and the existing native module dispatch. The wrapper
keeps the original module's declared hooks and compiled fallbacks. The
importer uses a per-source binding for each legacy owner. It accepts tick,
command, script_command and filter_command. Filters allow on error or nil,
script commands refuse on error or nil, and writes before failure persist.
The two twin name lookups use the active game's tables. ScriptApi and
Script sandbox functions remain separate owners.

NativeLua pushCommand builds a fresh table. The Fledge evaluator now
materializes the 12 fields on first write or escape. It shares previously
read argument and unit lists with aliases inside that invocation and
never modifies the original command. Indexed assignments also work
through local aliases. Unknown local names are checked after parsing,
so the old out-of-scope alias case now exercises import validation.

Empty tables now support sparse keys and boolean values. A sequence of
mixed values is validated when written to NativeState, preserving the
old array on failure. Named fields are ignored. The diagnostic identifies
the offending one-based index. Retired hooks report all eight migration
hints and undeclared filter_command reports the required declaration.
A configured stderr writer receives each distinct hook failure once
up to the original limit of 64. Without a writer the in-memory host
retains its prior rule_scripts error sink.

## Checks

* Existing C++ headless with the first Lua body, RULES and MAP from
  twin_bridge_test, seed 37, --lua-twin-parity --require-twins --twin-ticks
  42 returned ok=false, firstDivergence=-1 and count=42. The intentional
  error produced one stderr line with the text
  `[lua:income] tick: income.twin.lua:7: s.a.bad[2]: integer expected (fx values raw: fx.rawof(x))`.
  Fledge repeats the call directly with a retained old array. It agrees
  on the count, deduplication and indexed error, omitting the location.
* Pinned Fledge check passed for twin_hook. The interpreter passed
  twin_bridge 4/4 fixed and 4/4 float. Fixed regression filters passed
  commands 3, syntax 12, identity 4, keys 5, ipairs 6 and tick 5.
* No fresh native build or full application run on the new Fledge code.

## Remaining

Carry source locations through the lexer and execution of imported hooks.
The bounded importer still rejects valid Lua including unrestricted
top-level initialization, arbitrary hook signatures and general libraries.
Dense integer list mutations remain restricted. Sparse Lua rawlen has
multiple legal borders, and arbitrary sparse array layouts have no parity
claim. The native VM memory and instruction counters differ from the
Fledge evaluator budgets. Keep both native files until projects depending
on those paths have been migrated and checked.

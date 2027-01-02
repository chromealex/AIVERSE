# NativeLua array copies and writeback

Implementation d391164ca9.

Previous clients implementation b2eae103b3. The shared progress report
before landing was 31.3% switched and 57.8% written.

## Native comparison

engine/game/NativeLua.cpp lines 59–93 return a fresh table on every
successful arraysIndex. Only arraysNewIndex publishes a change. It uses
raw length, checks every element from 1 to that length and swaps the
vector after validation.

Two temporary C++ probes linked the existing fixed and float engine
libraries. Both bound a legacy Meter with NativeModule::bind, called
makeLuaTwin and ran the real tick hook with the one-line test inputs.
In both builds the eight cases from twin_array_copy_test agreed.

* Direct assignment into a newly read copy left the first entry at 5.
  Keys 0 and 11 read back as 42 and 9 from an alias. A string at index
  2 failed on publishing y, retaining its old single element 11.
* Repairing a boolean via the alias published 5, 12, 7. The local
  named field remained 7 and length was 3. Changing index 2 to a
  string during ipairs exposed it on iteration 2.
* The five nonexistent-field cases distinguished indexing from length,
  used '?' for a dynamic key and executed the index function before
  the failure. Direct indexed assignment to a missing field also failed.
* The six twin_copies cases started with 4, 5. Writing index 0 or
  999999999 preserved both elements with zero errors. The former
  test expected errors here. A hole at 1, false or fx caused an
  indexed publication error. An explicit error stopped publication.

## Fledge

game/twin_syntax.fdg accepts indexed writes through a temporary array
in the extended importer. The strict parser retains its original limits.
game/twin_tick.fdg keeps compact dense rows and promotes the table to
the existing record representation only on a mixed or sparse mutation.
The conversion preserves aliases, fields, metatable identity and the
iteration cursor. Its work is charged to the invocation budget.

The pinned interpreter passed twin_array_copy and twin_copies (8/8
in fixed, 8/8 in float). The new match test saves and reads a live
Income overlay, checks the two published arrays, rolls back a shared
moment and repeats the checksum. Fixed regression filters passed for
ipairs (6), syntax (12), imported tick (5), commands (3), bridge (4),
keys (5), multiple (7) and base (3). No full application build here.

## Remaining

The progress.py remaining-file rules still include engine/game/Script.cpp
(1038 lines), NativeLua.cpp (352) and NativeLua.h (42). Keep these open.
The importer still limits hook signatures and file initializers. Arbitrary
sparse Lua tables can have multiple legal length borders. Only the tested
layouts and contiguous integer sequences have a comparison here.
Native VM memory limits also differ from the importer budgets. Next,
compare extra and omitted hook arguments against the Lua calling convention.

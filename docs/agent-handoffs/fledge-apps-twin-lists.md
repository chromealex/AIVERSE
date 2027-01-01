# Imported array operations and parity

Implementation 0964b083c4.

Base 9984d5c529. Last progress 31.3% switched, 56.0% written.

Compared engine/game/NativeLua.cpp arraysIndex and arraysNewIndex
and engine/livepatch/LuaTwinParity.h diff. The importer allows whole
integer arrays and nil, distinct from an empty list. Reads use Lua
one-based indexes. Immutable lists can share backing storage, while
separate reads have distinct identities. Parity includes arrays in
state checksums and reports missing or unequal rows after scalar keys.
No sparse list literals or element updates.

Interpreter tests passed 5/5 for twin_tick and 9/9 for headless_twins
in both modes. Cases include malformed replacements, nil deletion,
retained values, and a first-tick mismatch after adding two elements
without changing income. Next apply the same importer to modTwin.

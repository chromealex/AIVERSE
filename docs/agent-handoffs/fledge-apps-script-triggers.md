# Standard rule triggers and routes

Implementation 9bb561b291.

Compared ScriptStd.cpp rTriggerDefs through rTrigScriptAction, Triggers.h
and the existing gameplay scheduler. Shared initialization and ordered
area differences with the normal trigger pass. The raw exit list can
contain a destroyed handle. The scheduler checks liveness on dispatch.
Compiled scripts receive copies of flags, areas and definitions, including
an optional type and the zero-based target of a trigger action.
Wave route helpers delegate to mech_units.

Five tests passed under the interpreter in fixed and float. They check
bit 63, stale exits, handler flags across rollback and reinitialization,
one-based lookups, action order, owner changes, and dispatch exactly once.
No native build. Check the full ScriptStd constant table before Ready.

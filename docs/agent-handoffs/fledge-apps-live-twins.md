# Live legacy hooks in standalone games

Implementation b222032a17.

Compared engine/game/Native.cpp (202–242), NativeLua.cpp (115) and
tests/livepatch/lua_twin.cpp parts 2–5. Last measurement from
python3 tools/fledge/progress.py was 31.3% switched and 56.0% written.

Register lua:<id> at setup. A complete replacement keeps the original
scalar and array maps. Omitted functions revert to compiled handlers.
The initial mod is the base of the recorded history. Returning to static
restores the original tick, filter, command and script order callbacks.
Module validators guard both the switch back and compiled ticks after
command-only edits. Income checks the stock index before using it.

Unbound assignment is a frozen-environment error. Assignment to an
existing local remains valid. The importer accepts a subset of Lua.
The protocol limit is 256 KiB. Parsing still limits a program to 16 KiB,
1024 tokens and depth 32. The hook budget is 100000 operations.

Pinned interpreter, fixed and float, passed 42 checks per mode across
twin_live, twin_tick, twin_commands, twin_syntax, mod_tick, headless_twins,
headless_rules and twin_orders. After moving validation to the module,
twin_live passed 4/4 again in each mode and headless_cli passed check.
Next verify the standalone programs with real saved games. C++ remains
needed for arbitrary Lua and external project code.

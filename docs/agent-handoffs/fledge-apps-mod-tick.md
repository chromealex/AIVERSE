# Imported ticks from composed player mods

Implementation 027de372cd.

Base 7c7e1fa535. Progress 31.3% switched and 56.0% written.
Compared engine/game/Native.cpp lines 241–280, NativeLua.cpp and
tests/mods/mods_logic.cpp. The same Fledge installer replaces the
matching system after setup for parity and modTwin. Legacy income
and the Pulse fixture opt in. Typed systems skip the overlay. A
failed import logs a diagnostic and leaves the original hook active.
Runtime faults are reported without calling the original tick.

tests/fledge/modules/mod_tick_test.fdg passed 3/3 fixed and float
in the interpreter, including variable state through save and rollback,
malformed source, typed systems and runtime errors. The pulse --parity
suite passed 2/2 for all four combinations of v1/v2 and fixed/float.
Every one of 300 modded ticks matched the v2 formula. State checksums
agreed with compiled Fledge v2 and differed from v1. A broken source
kept the compiled checksum over 100 ticks. Reload and continuation
matched. No C++ binary or Lua VM was run during this stage.

The importer covers the shipped legacy tick examples only. Unsupported
Lua constructs cannot be distinguished from malformed source here.
For general project mods keep native builds until more hooks and the
rest of the source language are covered. Next check command hooks.

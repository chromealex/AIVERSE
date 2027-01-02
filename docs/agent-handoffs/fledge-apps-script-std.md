# Standard rule exports for compiled projects

Implementation e42e53daeb.

Compared all 88 registrations and 27 constants in ScriptStd.cpp.
script_players covers 14, script_waves 19, script_triggers 20,
script_actions 24 and script_build 11. script_std exposes the original
presence bits, events and flags, with typed stat and order identifiers.
Only the old C string boundaries trim embedded NUL. The wave definition
exposes static fields and cloned groups. Trigger definitions preserve
optional type fields. A missing script engine cannot dispatch a callback.

The interpreter passed 2/2 new tests and reran actions 4/4, waves 3/3
and triggers 5/5 in fixed and float. The separate player and building
handoffs cover 3/3 each in both modes. Trigger and wave snapshots are
detached from mutable ECS components. No new native binary was built.

Ready for compiled callers. This does not implement a general Lua VM.
Keep the native table for unported scripts. Next verify compiled headless
and network hosts and the standard checksum catalog.

# Native module command dispatch

Implementation 26c082d3b1.

Base `56a15b583b`. The latest pre-landing `python3 tools/fledge/progress.py` figures were 31.3% switched and 56.0% written.

Compared `NativeModules::command` and `filterCommand` in `engine/game/Native.cpp` with `engine/fledge/game/native.fdg`. The first matching nonzero command number owns the call, including an entry without a handler. The handler gets a clone to preserve the C++ const contract. Built-in commands go through the aggregate GameCore hook check, then the per-module mask in project order. Edits share the working copy created by `game_core.apply_command`. A veto stops further callbacks.

`engine/fledge/game/outside.fdg` uses that dispatcher for local entries and keeps the existing script host path for an empty list. Checked `game/script.fdg` order packing against `commandFrom` and `ModuleFilter` in `engine/game/fledge/MatchSession.cpp`. Arguments follow the units. The host returns flags, type, target, point, parameter and up to the original number of units. It does not write argument edits back. Local hooks receive the whole command, including arguments.

Pinned Fledge check of outside passed. The linked `tests/fledge/modules/native_dispatch_test.fdg` passed 3/3 with `--filter "native dispatch"` in both default and float modes. Tests include the GameCore route from a filtered built-in to a custom command, veto, missing and unmasked handlers, const isolation, the host word layout and the no-host branch. The external C++ host was checked by source only. Next, exercise imported callback registration on a project with actual command hooks.

# Validating legacy state across code swaps

Implementation ef0a5a4689.

Base `eecdf9dba8`. The latest pre-landing `python3 tools/fledge/progress.py` figures were 31.3% switched and 56.0% written.

In `engine/game/Native.cpp`, the Lua owner folds module sources, relinks hooks on install and leaves the NativeStore maps intact on return to static. Legacy serialization writes both maps. `engine/game/NativeLua.cpp` permits deleting keys. The static income tick in `examples/native/income/Income.cpp` reads amount and resource with checked access.

`game/native.fdg` now reserves the array map at registration so every moment uses the same layout. Plain saves still pass through the original exact key, scalar and empty-vector checks against a copy of the setup projection. A successful load clears stale vectors in place. Reload validators receive their declared fields and all cfg.* names. Additional twin counters and vectors remain in the restored state.

`game/match_run.fdg` folds complete recorded sources with the registered owner before world replacement. Only a successful initial mod or a validated non-static source in the incoming history opens the maps. A later static payload leaves that history intact. Final install rechecks restored fields even for an unchanged source, including initial mods relying on compiled ticks. The owner supplies source validation and the required-field check for each implementation.

Pinned Fledge check passed for match_run during implementation. The linked `tests/fledge/modules/native_legacy_load_test.fdg` passed 4/4 in default mode and 4/4 with `--feature float` using the filter `legacy load`. These match save tests use small owner callbacks, including a strict projection modeled on the Pulse installer. They cover invalid and oversized sources, plain-save refusal and cleanup, rollback, a source followed by static, setup mods, new counters, arrays and corrupt configuration. No native build ran. Next, exercise the real project owners with imported hook sources.

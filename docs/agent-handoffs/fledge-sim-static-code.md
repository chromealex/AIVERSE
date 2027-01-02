# Static code version in headless live edits

Implementation 69051aec20.

Compared with `engine/game/Native.cpp` (Stage 35), `Native.h`, `NativeHotReload.cpp` and `engine/sim/Simulation.cpp` at `342a91834f` on `codex/nemi-dec29-port`.

`game/twin_hook.fdg` registers `code:<id>` alongside `lua:<id>` for legacy entries. The linked headless build knows only the static version. It accepts a single string field `{"code":"static"}` up to 256 bytes. State adoption for the linked legacy modules uses the default no-op. No paths, libraries, hashes or desktop factories are loaded. The desktop loader and modules requiring custom migration remain outside this stage.

`game/match_run.fdg` rejects live code changes while the Lua twin is active. During save preflight it compares the requested version to the Lua overlay active at that point in the recorded stream. A setup mod may have been released and reinstalled around the code command. The receiving world's current overlay must not affect that check. Refused changes leave the command stream and checksum alone.

All three `tests/fledge/modules/static_code_test.fdg` cases failed before registration (unknown target). The final `Static code` filter passed 3/3 fixed and 3/3 float via `fledge test --interpret`, including loading over an active overlay and rejecting a forged swap before mutating the destination. No native build or full gate here. Neither NativeLua nor NativeHotReload is marked Ready. Next verify the complete save and replay stream against native headless during integration.

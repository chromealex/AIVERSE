# Lockstep diagnostics and replay inspection

Implementation dafb06524e.

Base `576ef83caa`. Before integration, progress was 31.3% switched and 57.8% written.

## Scope

- `engine/fledge/project_multiplayer.fdg` follows `ProjectMultiplayer.h`. Missing or non-string fields use the project defaults. Validate numeric mode before multiplayer mode. Only explicit deterministic simulation admits lockstep. The runtime build guard remains separate.
- `engine/fledge/game/lockstep_reports.fdg` covers `Desync.h` and `Desync.cpp`. Capture ECS sections, optional primitive values and state, identify a match, read and write reports through callbacks, find the first differing primitive and format both unique and changed sections. Reuse `desync.fdg` for DYSC versions 1 and 2 and `game/hash_sections.fdg` for the state walk. Offline replay capture submits commands as in C++. The existing replay-role tool in `game/headless_desync.fdg` still injects recorded commands and retains its CLI output.
- `engine/fledge/game/time_travel.fdg` covers `TimeTravel.h` and `TimeTravel.cpp`. Keep a private recording, seek through existing replay keyframes, step in both directions, inspect commands and recorded checksums, isolate a mismatch by stride and refine it, exchange TTRC v1 traces and check continuation after restoring snapshots or serialized saves. The restore check also reports the first divergent state when a restored match is perturbed.
- `Lockstep.h` contains only includes. The existing mode, rollback, client, recording and replay modules plus the two new project and report APIs cover them. All six entries in `docs/fledge/media.md` await caller migration. No C++ file was removed.

## Evidence

Adapted the replay diagnostics in `tests/net_tests.cpp` to the short fixture in `tests/fledge/modules/time_travel_test.fdg`. Linked a temporary C++ probe against the existing ARM64 reference using the headless link line with its entry object replaced. The linker reduced common section alignment and the probe exited successfully. Used the same 12 by 12 map, two scouts, seed 9, 20 Hz, delay 2, data hash 41, build ID `fixture`, final tick 12 and a move on tick 5. Dropping the move first diverged at 6, with last equal tick 5 and five comparisons at stride 4. Both restore paths completed three restores for interval 4 and window 2.

Fixed-mode FNV-1a 64 results from C++ agreed with the Fledge assertions.

| Bytes | Digest |
| --- | --- |
| TTRC, label `slot 1`, ticks 2 through 12 | 13443686910099401090 |
| DYSC, tick 7, values and 4220 state bytes | 3795841722132256281 |
| Formatted first difference, limit 40 | 13926811667940214164 |

The C++ probe also checked empty settings, implicit and explicit deterministic lockstep admission and unknown multiplayer mode. The test originally compared an optional checksum directly to an integer. It now unwraps the result explicitly.

Pinned Fledge check passed on all four implementation files. Staged interpreter tests passed in both default and `--feature float` modes, 14 per mode.

| Module test | Passed per mode |
| --- | --- |
| `project_multiplayer_test.fdg` | 2/2 |
| `time_travel_test.fdg` | 5/5 |
| `headless_desync_test.fdg` | 4/4 |
| `hash_sections_test.fdg` | 3/3 |

The native byte oracle covers fixed mode. CLI checks exercised the option parser and tool with file callbacks. No executable CLI rebuild, network session, full 400-tick scenario or full suite was run in this stage. Next, migrate the remaining native callers including Studio and MCP and verify their file adapters before removing headers.

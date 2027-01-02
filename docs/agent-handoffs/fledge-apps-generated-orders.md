# Generated direct commands

Plan 5d031166cb, implementation 2456814edc on e878433df6. Target 6.0.0. Progress 31.4% switched and 59.8% written.

The generated installer now handles a native command number from the rules. The same Fledge body runs compiled or as an interpreter overlay. The order.<id> word and tick counter are persisted separately. All existing projections still receive tick by default. See docs/fledge/apps.md for the two generator options. Adding an order changes the state schema. Existing tick-only output remains unchanged.

## Comparison

- Deterministic Release on macOS arm64 with compiler 7e23e18aa9. Both script_projection and script_order passed module_tests.py. All four selected CTests passed (module generator, project interpreter, interpreted commands, interpreted twins). The 14 previous Python native_module tests passed.
- The Clockwork tests checked real sim.inject commands, ignored wrong number, player or argument count, a changed interpreter callback, fresh restore and switching back to static. The negative cases include command collisions, reserved numbers and missing registration.
- Linked the original 257968fad3 GameCore host with a local Pulse fixture derived from that revision. Added order.pulse initialized to zero. On 40000, player 1 with one argument adds param + args[0]. For recording only, setup submitted 1200 commands at ticks 0 through 1199 with seq i+1, param i%7 and args [71]. Confirmed the saved total and replayed the recording on both binaries with all 60 checkpoints and final sum 4162d7b61a8eceea. Without commands the saves matched byte for byte and the sum was 6a91f815ca283a51.
- The interpreted replay contains the same 1200 commands plus a tick-zero script edit. A local Fledge test submitted the combined recording, checked the expected command total and recomputed its 60 checkpoints because the edit is part of the checksum. Verified the resulting replay in the built executable. Live save, load, three restore passes and 300-tick parity also passed.
- Seed 5, one worker, medians of 48 rotating samples including startup. In a fresh directory the original, compiled and interpreted replays took 18.28, 8.96 and 10.18 ms respectively. The second ordinary directory gave 18.85, 9.47 and 10.65 ms.

## Open performance issue

In the compiler staging directory the same comparison took 18.76, 9.52 and 22.58 ms. In an empty directory the interpreter took 10.47 ms, 10.45 with the engine fledge.toml, 22.49 with fledge.lock alongside it and 10.87 after removing the manifest from discovery. The previous tick-only interpreter showed the same startup penalty (9.70 to 21.61 ms). Removing the indirect accessor in an experiment did not solve it. Retained the original handler, the compiled default and explicit interpreter opt-in. Do not change process working directory or bypass package checks. Investigate the pinned compiler's embedded source resolution before enabling interpretation by default. No Linux or float performance claim.

Next cover named commands and filters against project factories before retiring the mixed host.

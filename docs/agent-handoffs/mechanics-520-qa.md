# Workshop checks on 5.2.0

Base 2cefd85e4e1a103b70cf98de0a98b2e75de95e66. The native Workshop retained the previous runner's Record move prompt after view.select changed to the witness. The next click checked the selection, but a round trip could restore a stale target request. Cancel the request when the current selection loses eligibility. Check both the native HUD and command boundary. Keep device, server, tool and browser evidence separate.

## Plan selection cancellation and expanded Workshop checks · e6506dce0b92274e31fb0153d3811b526a3df797

Updated docs/gameplay/mechanics-5.2.md, docs/features and this delivery record. The original HUD showed the stale hint on ticks 12 and 22. All eleven manifests passed structural checks. Next cancel invalid requests in selection cleanup and test the command boundary and live client.

## Cancel targeting when the selected command source changes · d387b7ce44e85b5f99a8229372d6f700c258fac2

apps/client/GameClientInput.cpp and ScriptCommandInput.h now reconcile targeting with the cleaned live selection. tests/libraries/mechanics520_input_tests.cpp covers owner loss, changed and empty selections, non-targeted definitions and invalid indexes. The original HUD retained Record move on ticks 12 and 22 after selecting Witness. The rebuilt arm64 Metal client cleared it on both ticks. The Float x86_64 input test passed. Both hosted client runs accepted all 19 cards with separated toggles.

New failure and next step in docs/gameplay/mechanics-5.2.md and docs/features. Rapid toggles generated three commands for two presses in two mouse and two touch runs. The standalone replay recorded seq 1, 2 and 3. Remove the duplicate HUD activation and check the actual hosted client.

# Workshop checks on 5.2.0

Base 2cefd85e4e1a103b70cf98de0a98b2e75de95e66. The native Workshop retained the previous runner's Record move prompt after view.select changed to the witness. The next click checked the selection, but a round trip could restore a stale target request. Cancel the request when the current selection loses eligibility. Check both the native HUD and command boundary. Keep device, server, tool and browser evidence separate.

## Plan selection cancellation and expanded Workshop checks · e6506dce0b92274e31fb0153d3811b526a3df797

Updated docs/gameplay/mechanics-5.2.md, docs/features and this delivery record. The original HUD showed the stale hint on ticks 12 and 22. All eleven manifests passed structural checks. Next cancel invalid requests in selection cleanup and test the command boundary and live client.

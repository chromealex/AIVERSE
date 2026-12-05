# Border outpost

Select a scout to see its portrait, then use **Possess** to enter the outpost in first person: move with WASD,
look with the mouse, crouch with Ctrl, and press Escape to return to the campaign. A scout that loses a
first-person fight is captured by the watch.

The campaign messages and the capture are the project's C++ module `encounter` (`native/EncounterRules.cpp`,
`rules.json` `"nativeModules"`, [docs/native-modules.md](../../docs/native-modules.md)). Build a host with the
project's modules (`aiversebuild --project demos/campaign-encounter ...` or Studio **Build → Project C++ modules**).

# Compiled GameCore host acceptance

## Plan for 5.2.0

Base `6693d65b73487f31e2851a8e62374f3304c92dd4`. Work in `codex/aiv520_host_acceptance`. The current actions fixture injects the module factory directly. Exercise the generated registry through the default GameCore constructor, check that the compiled route matches the reference tick by tick, and verify observable effects and rejection at the command boundary. Keep builds that do not link the Workshop usable and never report a compiled-host pass for them.

Compare the scope of each of the 19 cards with the [original plan](../gameplay/mechanics-5.2.md). Keep broader scenarios separate from this native project. Check the last in-window and first expired restore tick on the actual Workshop map. No changes to network state, the HUD, archive formats or performance tests.

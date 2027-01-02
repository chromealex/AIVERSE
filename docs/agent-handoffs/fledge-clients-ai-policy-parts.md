# AI policy component archives · 2026-12-30

Implementation c78ca8f742.

Base `c199367e22`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 55.5% written.

`engine/fledge/game/ai_policy_parts.fdg` replaces the director example's
five empty-only pools with persistent learned model, input and intent,
social query and intent. It also owns director schemas and the decision
stage for reuse by other installers. The model uses habits' action layout,
including signed weights and an unsigned view of action IDs. The game
registry handles edits and archives. Entity destruction drops each row.

Compiled and ran `tests/fledge/ai_policy_parts.cpp` against the existing
Mac engine libraries, using the native BehaviorAdaptiveEcs.h and
BehaviorSocialEcs.h components with PersistentEcsRegistry. The program
writes a registry of two entities, deletes the model, restores it, then
prints its checksum and archive in hex. The Fledge test compares all 389
bytes, clears all five pools, loads the data again and checks the restored
checksum `eb5b6ad708d3cc26`. It includes extreme signed weights, features,
a mask with the high bit set, maximal unsigned action IDs and two social
intents in insertion order. Invalid edits leave the original rows intact.

Direct filtered runs of `tests/fledge/modules/ai_policy_parts_test.fdg`
and `tests/fledge/modules/director_module_test.fdg` passed 4/4 each in
both fixed and float modes. The native reference uses fixed point.
No full build or full module suite in this stage. Next run the shared
learned policy with the waypoint installer and its own gameplay checks.

# LivePatch — continuation handoff for Stages 33–37 (written at the end of a run, context limit)

Branch feature/livepatch-dec05 tip e39fd11bc (before this file). Merged main e300f16be.

## Status
- Stage 31 (object edits, owner option A): implemented. Fix e39fd11bc: a Remove edit could not be encoded. Jobs 42 and 44 showed livepatch_object with 2 failures, which that commit fixes; the GameCore part, replay equality and save/load passed. Re-run is queued as macjobs 45-livepatch-stage31-32.sh. Stage 31 is not "ready to squash" until job 45 passes.
- Stage 32 (model and sound uploads): implemented. livepatch_asset passed on the Mac in job 44 (HEAD 3bd72cb6d); the Debug bridge client built in jobs 42 and 44. Device checks are pending.
- Handoffs: aiverse-livepatch-stage31-objects-2026-12-05.md and aiverse-livepatch-stage32-assets-2026-12-05.md.

## APIs given to MARKUP (keep them stable)
- Proposal kinds Object, Model and Sound.
- livepatch::objectPatchSchema(sim).
- pack_object.py and pack_asset.py.
- livepatch_record_project_patch, livepatch_mark_project_patch and markup_history are unchanged.

## Next: Stage 33 — live data/graph logic reload (CPU-side plan)
- Use a new Kind Logic (or reuse PresentationSettings for UI). Targets: `rules`, `graph:<id>` (Universal AI), `mechanics:<id>`, `input:<context>`, `ui:<doc>`.
- Simulation-affecting data (rules JSON, mechanics configs, AI graphs):
  - Follow the stage 31 pattern: snapshot at the barrier, re-run the owner loader on the candidate, swap at the tick boundary, record a system command so replay reproduces it.
  - Possible command: a kLiveEditCommand op "Reload" carrying the content SHA, with the content kept in a replay side table. Replay needs the bytes, so the replay format needs a content blob section.
  - Compare checksums before and after against a replay of the same stream.
  - GameModule members are "read-only after setup" (Rules live in GameCore::rules_), so a live rules swap needs an explicit GameCore method that re-parses the rules and validates that the type and resource counts are unchanged; otherwise refuse.
  - Precedents: Editor::reloadRules (apps/editor/Editor.cpp:682) and aiverselib/runtime/HotReload.h.
- Presentation-only data (InputFlow bindings, UI RML/Lua under ui/): reload through their existing owners. No simulation command is needed; the existing serialize-before/after refresh check applies.
- Gameplay Lua stays preview-only: never persisted, flagged by tools/agent_bridge/lua_policy.py.

## Stages 34–37: see docs/livepatch.md Stage 30 design
- 34: C++ module generation and carry-over automation (bridge applies the project patch → commit → build id).
- 35: desktop shared-library reload with a versioned C ABI over NativeModule registration.
- 36: Android/iOS hot relaunch plus Lua-vs-C++ parity (Galaxy A05s through MAIN and the android acceptance framework).
- 37: web wasm investigation.

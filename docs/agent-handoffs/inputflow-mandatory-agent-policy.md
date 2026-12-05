# Mandatory InputFlow consumer policy — 2026-12-05

Branch `feature/inputflow-mandatory-agent-policy`; implementation commit `69275c8b8958adda68fde67042e1d878dbe5aa24`.

Changed root AGENTS.md, common architecture contract and aiverse-input skill. All interactive engine/game/SDK/plugin/editor controls must resolve physical input via canonical InputFlow; adapters only normalize and forward. Separate owner contexts, focus/capture cancellation, rebinding, and no raw authoritative ECS input are required. Programmatic camera setters and ordinary widgets are not physical action mappings. No runtime, serialized data or public API changes. Existing bypasses are not fixed by this documentation change.

GitHub commit inspected for changed paths. Native build, skill catalog check and merged-tree Mac quick gate NOT RUN in this session. Next: integrate after required gate, propagate to active feature/SDK branches, migrate preview session input including Hospital and verify two-camera isolation. No main merge or release claim.

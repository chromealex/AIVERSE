# Studio — Building runtime modules (2026-12-05)

Branch: `feature/building-runtime-modules-dec05` (stage 2 commit `20d32210ae`).

## What changed
- `apps/studio-web/src/graphs/BuildingRuntimeModulesView.tsx`: "Runtime modules" section on the Building
  Generator Runtime page. Lists every functional module of the current functional recipe with kind, state,
  opening meter, SpatialWorld passability and native nav reachability; Open / Close / Toggle per module at a
  chosen command tick and speed (permille per fixed tick, 0 = default); timeline scrubber; event list; undo last
  command / clear script; live view of a running play session (polls `building_module_list`).
  Every action re-runs `building_module_simulate` through the typed `studio.op` bridge: the shown states are
  the native runtime's results, not a browser model. Shared `src/ui` components only, no palette changes.
- `BuildingGeneratorPanel.tsx`: "Operable sash" checkbox for windows; the Open (0–1) spawn pose field is
  shown for operable windows. `types.ts`: `StudioBuildingFeature.operable`.
- Native: `StudioTools.h` allowlists `building_module_simulate` (read-only) and `building_module_list` for the
  `building_generator` panel; `StudioSession::setBuildingModuleReader`, `StudioGameSurface::buildingModuleReader`
  and `StudioHost::tickGame` attach the play session's "building.modules" channel (cleared with the graph reader).

## Checks run (Linux container)
- `npx tsc --noEmit`: PASS. `vite build`: PASS. `npm run test:graphs`: 137 pass, 0 fail.
- `python3 -m unittest discover -s tools/studio`: 2 failures in `test_reference_pin_zoom` (StudioScene.cpp
  assertions, file not touched by this branch).
- No native Studio build, WKWebView session or Studio screenshot was run for this change.

## Limits / next
- Rehearsal re-simulates from tick 0 on every command (bounded: ticks ≤ 4000).
- Studio screenshot of the section in the native Mac Studio: not captured yet.

# ARCHON — Procedural Buildings, Blondel Interiors & 16-Scheme Bridges (PR Handoff)

- **Branch:** `feature/aiv20261127_building_gen`
- **Target release:** `3.1.0`
- **Date:** 2026-11-29

## Summary for 3.1.0 Release Notes
- **ARCHON Architectural Buildings (`engine/systems/BuildingStructure.h`, `BuildingFeatureGenerator.h`, `BuildingStructureGraph.h`, `BuildingStyle.h`, `BuildingSurfacePattern.h`):**
  - Structural exterior detailing (plinth, cornice, mullions, structural frame for RC/steel, clean quoins for stone masonry), sub-grade foundation footings (`footingDepth`) for sloped TerraWeave terrain, flush parapet facade signs (`facadeSign`), configurable window lighting (`day` / `evening-zones` / `all`), octagonal chamfered multi-storey towers (`cornerChamfers`), and unified LOD0–LOD3 / STRATA high-poly `.glb` export.
  - Enterable Blondel interiors: switchback, public-U (with rest gallery), straight, and spiral staircases with guardrails; open/concrete/steel/glass elevator shafts; exterior NYC fire escapes; caged vertical ladders; roof access and continuous flat-roof parapets.
  - New style `industrial-steel.json`, enhanced `modern.json` (`hotel-renaissance`, `commercial-mall`), `medieval-fantasy.json` (`masonry`), and enterable recipes (`police-station`, `hospital-clinic`, `tactical-hq-fire-escape`, `watchtower-spiral`).
- **ARCHON 16-Scheme Bridges (`engine/systems/BridgeGenerator.h`, `engine/buildings/BridgeWorldIntegration.h`, `engine/roads/RoadBridgeAdapter.h`, `RoadNet.{h,cpp}`, `RoadView.cpp`, `RoadOps.cpp`):**
  - 16 constructive bridge schemes × 5 material systems (steel, prestressed/precast RC, stone masonry, timber), movable drawbridges (`openFraction`), floating pontoons, unified LOD0–LOD3 / STRATA export, spline-road bridge attachment & passability blocking when raised, and NEREID pier deflection / pontoon buoyancy bindings.
- **AIVERSE Studio & MCP Integration (`apps/studio-native/`, `apps/studio-web/`, `apps/editor/core/BuildingBridgeOps.{h,cpp}`):**
  - Unified `Building Generator` panel (surfaced in `World` workspace `Ctrl+2`) with starter templates, facade sign, window lighting, structural controls, and a dedicated `Bridges` tab with live Vulkan 3D preview (`studio.bridgePreview`) and `.glb` generation (`studio.bridgeGenerate`).
  - MCP tools `building_list_styles`, `building_generate`, `bridge_generate` and `road_edge_set` `bridge` property; updated `aiverse-building-style` and new `aiverse-bridge-engineering` skills.
  - Fixed `ProjectSplash` ↔ `StudioHost::tick()` deadlock on `Scene Models 1/N` via render-thread `StudioScene::preloadSceneModels` while splash overlays the Scene viewport.
  - Enabled 1-click `Place in Scene` at map center on Empty projects (`kEmptyRules` includes neutral `"prop"` type; `studio.assetPlace` supports `center: true` and auto-registers `"prop"` for older projects without one).

## Breaking / Compatibility Notes
- None for existing maps or saved assets. New JSON fields (`facadeSign`, `windowLighting`, `roofParapet`, `footingDepth`, `pgsExterior`, `bridge` on road edges) are optional with safe defaults.

## Verification (Windows MSVC 14.51 / VS 2026 Release)
- CTest (`10/10` PASS): `library_building_gen`, `library_building_features`, `library_building_surface_patterns`, `library_building_structure_graph`, `library_building_style`, `library_bridge_generator`, `bridge_world_integration`, `library_building_runtime`, `studio_building_bridge` (including Empty-project `StudioSession` generation + 1-click center placement), `studio_mcp_registry`.
- `apps/studio-web`: `npx tsc --noEmit`, `npx vite build`, `npm run test:web` (`13/13` suites PASS).
- Repo validators: `tools/genre/check_registry.py` PASS (`0` errors), `tools/site/build.py check` PASS (`0` errors), `tools/layers/check_layers.py` confirmed `0` new layer violations in branch files.
- Visual verification: D3D11 native renders inspected (`docs/devlog/media/2026-11-29-world-archon-buildings-bridges/`).

## Remaining / Follow-Up (Post-PR)
- macOS / Metal CI & `./run-tests.sh --quick` gate.
- Interactive web demo (`demos/archon-demo/`, `--target web`) per 2026-11-22 site policy.
- Code modularization of large headers (`BuildingStructure.h`, `BuildingGeneratorPanel.tsx` bridge tab split).
- Dedicated interior furnishing sub-module & agent Scene camera control (`view_focus` / `view_screenshot` pose) in HTML5 Studio.

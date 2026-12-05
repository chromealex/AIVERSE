# Universal AI — Living World Integration, Stage 6f2

Branch: feature/universal-ai-living-world-20261205
Parent: be769b11eb66c4927427e584027b5a30d030410e
Core source: 13d90a74deea53b3be3779cb128e24e6a6e5d1c0, 4f599f412a09a50d373cc5aa224ff07c5846c51c, 9f67bdc81dcc64cdb1f5df21a1917bbb438e227d, 8f48cec915a54307431d3f1b2f2696d0cf557f23, b50b87370fc7bedd9a4641e45657081b083beb9e, 33e98e93f368b9153f42b9243213a969fa9be4ac, 9c8486d912d53ce445e6e49b543e94547752d852, c108e5184601ca98cc451b00ab1899b4ec106067.

## Delivered
Stage 6f2 source: authored spectator HUD uses an explicit bounded viewer-authorized native view snapshot, independent of the privileged Runtime Inspector. Existing view Lua/RmlUi renders projected worker labels, actual order/delivery counters, dominant current affect, entered/committed narrative speech labels, directed trust links, quest and evolution status and a six-entry timeline of confirmed owner events. No new gameplay state, network replication, or secondary simulation. Desktop client source only; build and visual acceptance deferred.
- Optional generic viewSnapshot hook defaults to null. Dispatcher resolves loaded module by explicit ID and viewer, limits detached JSON to 16 KiB, depth 8, 1024 nodes and bounded key/string lengths. Native producer owns authorization and work limits; this is not privileged editor component inspection.
- Gather Lab spectator projection requires observer seat 1, all three current live group members, depot and both authored resource nodes visible through GameCore. Reads actual order queue, progress, role, lazily recovered affect, directed contact trust, quest counters, canonical Narrative choices and current Evolution population. No private evidence or model request data.
- View Lua/RmlUi: projected per-worker labels, current dominant affect, fixed authored speech bubble, social links with directed arrows and trust-dependent opacity, toggle, side dashboard, and last six committed deposit/quest/dialogue timeline entries. Canvas vertex packing checked against existing implementation and corrected to flat x/y/rgba triples. Timeline sorted by tick, not inferred causal order within a tick. No secondary gameplay state.
- Rules activate the view script by default; planning credits unchanged at 93,964. LLM remains disabled by default.
- Source paths, public API documentation, skill, catalog and roadmap updated.

## Changed paths
- engine/game/Native.h
- engine/game/Native.cpp
- engine/view/game/GameViewScript.cpp
- examples/native/universal_ai_gather/native/CommunityPresentation.h
- examples/native/universal_ai_gather/native/GatherModule.cpp
- examples/native/universal_ai_gather/scripts/view/community.lua
- examples/native/universal_ai_gather/ui/hud/community.rml
- examples/native/universal_ai_gather/rules.json
- examples/native/universal_ai_gather/README.md
- docs/native-modules.md
- docs/scripting.md
- docs/agent-handoffs/ai-living-world-integration-stage6f2-20261205.md
- skills/ai/aiverse-behavior/SKILL.md
- libraries/catalog.json
- docs/genre-mechanics-roadmap.md
- docs/features/ai-living-world-integration.json

## Limits and acceptance
Source commits and interface readback only. No C++ compile, Lua execution, RmlUi load, native client run, screenshot, mobile/Web layout, performance measurement or catalog generator verification. No PASS or main merge. Fixed authored three-worker map and English labels; no generated text, voice, cross-settlement UI or long-term fitness chart. All-or-nothing visible cast policy suppresses HUD when a member disappears. Screen-canvas links are client-only according to existing API documentation; editor viewport support is not established. Label overlap, DPI mapping and small-window layout need real QA. No network host authentication/replication; no rendered standalone web demo. Existing native command and simulation ownership unchanged.

## Next
Authenticated network host integration, then consolidated feature/runtime/visual acceptance including native build, Lua/RmlUi, determinism, real LLM/replay, and Studio. Feature-first, acceptance deferred.

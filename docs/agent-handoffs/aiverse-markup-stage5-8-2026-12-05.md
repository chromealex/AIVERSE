# MARKUP Stages 5A, 5B, 6A, 7A, 8A — developer edits, history, repro bundle, redaction, performance frame

Branch: feature/markup-dec05 (merged main incl. squash 5447348205). Tested SHA 895b6da742.
Commits: 8385e22514 (5A edit model + history), 610c21b081 (5B on-device inspector + history UI), 325c509eeb (6A repro bundle), 31844c3710 (7A redaction), e6051f048e + 895b6da742 (8A performance frame, draws per owner).

Changed: engine/markup/{MarkupEdits,MarkupRepro,MarkupRedact,MarkupPerf}.h (new), engine/markup/{MarkupPixelPicking,MarkupOpaqueCapture}.h, engine/render/Renderer3D.cpp (replayed draw count per owner), apps/client/{MarkupDebugHost.h,main.cpp,GameClient.h,GameClient.cpp}, tests/markup/{markup_edits,markup_repro,markup_redact}.cpp (new), tests/markup/markup_opaque_native.cpp, CMakeLists.txt, docs/markup.md, docs/features/aiverse-markup.json.

Implemented:
- 5A: ObjectEditBuilder authors exact LivePatch Object payloads from the simulation's writer schema; EditHistory (outcome, carry-over live only -> project patch -> C++ built/tested -> in build, logic apply states, Lua-now vs rebuild-same-tick, parity, gameplay Lua never persisted).
- 5B: "Edit object (developer)" panel: marked ECS owner (GPU ownership, then candidates) or world spawn; local Object proposal through the existing livepatch::Session/Object adapter with a verifier bound to the UI-built envelope and bytes; same preview/accept/rollback; Edit history panel; kind-neutral status strings.
- 6A: marked point at capture (before edits); opt-in repro.avreplay (existing MatchFiles/Replay) + repro.json.
- 7A: paint-over regions on all exported images; scrub words, absolute paths and e-mails from all exported text.
- 8A: CPU render sections/draw calls of the marked frame, Metal GPU pass timeline for that serial, opaqueDraws per entity in the region report.

Evidence: Mac job 36 (M3 Ultra, Debug arm64, bridge test identity) at 895b6da742: Debug aiverse_client built; markup_session, markup_edits, markup_redact, markup_repro, markup_opaque_metal passed (5/5, RESULT 0). docs/evidence/markup/stage5-8-mac-895b6da742.{log,json}.

Not verified: interactive use of the panels in a running Debug client (edit preview/accept/rollback on a real game, repro slot playback, GPU timeline output, redaction in exported files), Android/iOS, Vulkan. Current field values pending LivePatch reader (36b); developer patches are not yet recorded in the bridge store; carry-over/logic states not yet fed from /v1/patch-state.

Next: 9A short clip (committed locally, to be pushed after this squash), integrate LivePatch 36b (reader, /v1/local-patch, /v1/patch-state) once in main, then ownership beyond opaque, Studio Game/Scene hosts, GitHub issue export.

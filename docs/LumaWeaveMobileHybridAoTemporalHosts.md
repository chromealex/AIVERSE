# LumaWeave — temporal AO for exact static presentation domains

Base: 7e5058c190885d2305bb057c7401915e5ee88d7d. Feature development continues before running acceptance, at the owner's request.

## Feature

The native primary SceneAoController now supports an opt-in temporal stage through the existing HybridAoTemporalOwner. The normalized renderLighting.hybridAo block gains temporal (default false), historyMiB (16, range 1..512), historyMegaWork (8, range 1..4096), historyFrames (16, range 1..64), historyWeight (0.85, range [0,1)). History uses a separate memory/work ceiling: three fenced 80-byte history records per low receiver. If history cannot fit, use raw AO without reducing AO resolution, dropping geometry or modifying the trace budget. Cutout/transmission and explicitly custom-certified views currently use raw AO.

The controller supplies a provisional temporal request, but the post-process resolves it ONLY from the current automatic GPU snapshot's exact staticSceneRevision (matching source namespace and certificate). If no proof is present, invalidate history and proceed with raw AO. Direct/manual PBR cannot consume a provisional request. Unchanged immutable opaque model geometry permits regional TLAS reuse and history continuity. Geometry transforms/revisions/material normal identity changes force a new scene revision. Raw mesh, skinned/morphed, substituted, unsupported normal/alpha and custom sources remain raw. Current guide/confidence checks in the existing temporal kernel still apply; history availability is not a claim that every pixel reused history.

Requested refused frames increment sequence and invalidate previous history. Map/document reconfiguration changes namespace; large camera eye/target jumps (greater than max(1, 2*radius) combined displacement) and projection-mode changes invalidate and advance a camera epoch. This is a conservative jump heuristic, not authoritative cinematic cut detection. Current view size, source backend, revision, request settings and adjacent sequence remain checked by the existing history owner. No synchronous GPU waits, extra simulation tick, or change of direct-light ownership.

Studio Lighting exposes the same normalized fields via the atomic nested patch. GameClient read-only diagnostics now include staticSceneRevision, reusedStaticRevision, temporalRequested, temporalConsumed and historyAvailable. A history available marker only indicates that a prior valid history slot was supplied, not per-pixel acceptance or visual quality.

## Changed files

HybridAoSceneHost.h, HybridAoScenePolicy.h, RenderLightingSettings.h, LumaWeaveHybridAoComposite.h, LumaWeavePostProcess.h; GameClient.h/.cpp; Studio web types and RenderLightingControls.tsx. Previous static revision handoff: LumaWeaveMobileHybridAoStaticRevision.md.

## Remaining work

No new tests run in this stage. Full feature branch needs compile/QA after implementation, including current physical HDR reference and static/moving history cases. The new temporal path is not a motion-geometry proof; independent moving objects deliberately invalidate the whole history. Complex streamed/planet/cavern and LENS secondary coverage, native RT parity, physical Vulkan/GLES, and GPU timing remain separate gates. No main merge or complete-feature claim.

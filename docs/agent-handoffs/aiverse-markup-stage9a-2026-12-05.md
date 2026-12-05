# MARKUP Stage 9A — short clip

Branch: feature/markup-dec05. Implementation 5e061c8ea2 (cherry-picked from local fa1947ea3a), merged with main (squash 2fa01052ed) in a523568bec. Tested SHA a523568bec.

Changed: engine/markup/MarkupClip.h (new), tests/markup/markup_clip.cpp (new), apps/client/MarkupDebugHost.h, CMakeLists.txt (CTest markup_clip), docs/markup.md, docs/features/aiverse-markup.json.

Implemented: opt-in clip recording (F10 outside MARKUP or "Record clip"; disabled under screenshot/exit-after-frames harnesses) keeps the last 4 s of presented frames: at most 15 fps via the existing tagged frame readback, CPU box-downscaled to <=480 px, serial and simulation tick per frame, <=150 frames and 48 MiB. Clip readbacks never overlap the MARKUP capture slot. In MARKUP the clip slider rebinds the annotation to an earlier frame; exports carry serial, tick and a clip note; scene candidates, GPU ownership, repro, performance and LivePatch/refresh stay live-frame only. Live frame texture/pixels are kept and restored; textures retire after a resource-idle barrier.

Evidence: Mac job 37 (M3 Ultra, Debug arm64, bridge test identity) at a523568bec: Debug aiverse_client built; markup_session, markup_edits, markup_redact, markup_clip, markup_repro, markup_opaque_metal passed (6/6, RESULT 0). docs/evidence/markup/stage9a-mac-a523568bec.{log,json}.

Not verified: interactive clip recording and annotation in a running Debug client, readback cost, mobile.

Next: LivePatch 36b integration (inspector current values, /v1/local-patch receipts for developer edits, /v1/patch-state feeding history carry-over/logic states and options), then ownership beyond opaque (HUD/RmlUi, transparent/SpectraFX, NEREID, post pass), Studio Game/Scene hosts with capture arbitration, GitHub issue export with preview.

# MARKUP Stage 1B/1C

Branch: feature/aiverse-markup.
Pause lifecycle code: a398ae4be2845dbb9ca7b09b424ed30b9cbf2448.
Pause fixture: 1753a1ed3abe77aa1b29797c31482a70ff0a9022.
Clipboard formatter: 5e1e68ba4f97d14565bd7d1f926efec9f103c8ae.
Clipboard fixture: 64136a2450a93e01870dea8d9681596836ae3225.
Contract documentation: da08a9634732dcdee86cdcd78ed3abe3f976b9cd.

Changed paths: engine/markup/MarkupSession.h, tests/markup/markup_session.cpp, docs/markup.md.
PauseGate enforces an acknowledged authoritative pause before accepting a frame. Tracks ownership of pause and epoch, preserves preexisting pauses, rejects uncontrolled remote sessions. Host must serialize controls, cancel asynchronous pause definitively before reset, and release owned pause on cancel or submission.
agentClipboardText validates the same frame key and emits bounded plain text with numbered region bounds, arrow direction, optional tick and full Git SHA, and developer comment. ECS/camera diagnostics explicitly absent. No clipboard write or image capture is implemented by this model; preview/redaction, OS clipboard adapters and annotated image attachment are pending.
Tests: NOT RUN. Added regression source for pause confirmation, previous pause, stale runtime, clipboard context and invalid SHA. No native build or hardware QA available. Feature manifest remains pending; no merge.
Next: connect existing StudioGameSurface pause controls and native readback, then real overlay, explicit Copy for agent and Copy image actions, native client integration, and CTest registration. Copy must not resume simulation. Use native frame context, not fabricated metadata. No external send on copy. Linux process-local clipboard fallback must be addressed or exposed as unsupported.

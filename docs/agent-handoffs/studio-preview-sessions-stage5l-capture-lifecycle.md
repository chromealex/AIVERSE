# Stage 5l — capture lifecycle reconciliation

2026-12-05; branch `feature/studio-preview-sessions`; implementation `e3e60725cf62bc0c27d0687d4310d3b70f13cb01`; parent `1abf26519434d7544b0c13edc9358260a140876a`.

## Changes
- `apps/studio-native/StudioHost.cpp`
- `apps/studio-native/StudioHost.h`
- `apps/studio-native/StudioScene.cpp`
- `docs/features/studio-preview-sessions.json`
- `docs/studio-preview-sessions.md`
- `skills/workflow/aiverse-editor-extension/SKILL.md`
- `tools/studio/test_scene_tools.py`

Native Scene checks physical capture epoch/revision before pointer samples, after shell Session replies and after AgentLink polling; legacy transform scope is also checked. Non-brush gestures are preview-only until release and are cancelled when map revision changes. The active compound brush owns its own revision increments and is exempt, but cancellation of the brush invalidates physical capture. Confirmed map replacement cancels capture before dispatch. Real transform-tool changes cancel through the host; identical toolbar snapshots and renderer assignments are idempotent. Globe and forest live-mode transitions call full capture cancellation instead of clearing only mouse flags. Shortcut exclusion and Escape account for legacy handle capture. This deliberately cancels a preview-only gesture on any map edit, even an unrelated agent edit; no automatic rebase. No public API, serialized format, SDK permission or history owner changes.

## Verification
- Actual container command `git ls-remote https://github.com/chromealex/AIVERSE.git refs/heads/feature/studio-preview-sessions`: FAIL, exit 128 (Could not resolve host: github.com).
- Evaluated 11 equivalent new static source predicates against proposed content: PASS (11/11). This is not execution of Python unittest, C++ or native Studio.
- Python source contracts, CMake, StudioSession/InputFlow, TypeScript/Vite, skill catalog, hardware touch/gamepad/Undo/WebView/GPU: NOT RUN. GitHub API committed and advanced the branch without force. No merge to main, release or SDK pin.

## Next
Run focused tests and native build as in Stage 5k on the existing external Mac tree. Verify actual repeated toolbar state, tool change, external agent edits during spline/transform/world-process drag, brush self-revision and external disarm, map change, and late release. Audit competing physical camera/device paths during legacy handle capture and key focus transfer; selection-only/lock changes may not advance map revision and must be tested separately. Record real native capture and single Undo/Redo evidence. Complete independent preview GPU/package/ownership acceptance and merged-tree Mac quick gate before squash into main.

# Stage 5k — revision-fenced transform capture

2026-12-05; branch `feature/studio-preview-sessions`; implementation `83c148eff4a9b6eb8f0e727531ba9f28538f4df8`; parent `63056de3029fd7a3c2a3031957edf02d4d3e4a46`.

## Changes
- `apps/studio-native/StudioHost.cpp`
- `apps/studio-native/StudioHost.h`
- `apps/studio-native/StudioScene.cpp`
- `apps/studio-native/tests/StudioSessionTests.cpp`
- `docs/features/studio-preview-sessions.json`
- `docs/studio-preview-sessions.md`
- `skills/workflow/aiverse-editor-extension/SKILL.md`
- `tools/studio/test_scene_tools.py`

Physical gizmo and legacy handle adapter use the same host capture scope (project/map/epoch/revision). Begin refuses to replace an active capture, update and release reject changed scope, and release consumes the scope once before invoking the renderer/compound native property transaction. All displayed transform commits carry the renderer map revision; missing/stale revision or locked/hidden target is rejected. Cancellation retires legacy and physical capture, renderer failure calls the full cancellation path, and brush disarm cancels active strokes through that path. No new history implementation, API, save format, SDK or simulation changes. Chosen policy: any authored map revision change during a transform invalidates it, including unrelated changes; it is not rebased onto new state.

Session regression source checks stale revision rejection without changing map or undo/redo depths, then valid compound transform followed by one Undo, Redo and Undo. Python source contract checks capture fencing and consumption before commit. No claim that these regressions have passed natively.

## Verification
- Actual container command `git ls-remote https://github.com/chromealex/AIVERSE.git refs/heads/feature/studio-preview-sessions`: FAIL, exit 128 (DNS resolution unavailable).
- Eight equivalent new static source predicates evaluated on proposed file content: PASS (8/8); not execution of Python unittest or native code.
- CMake, C++ StudioSession/InputFlow, Python, TypeScript/Vite, skill catalog, actual gizmo/Undo/device/WebView/GPU: NOT RUN. GitHub API committed and advanced branch with expected parent and no force. No merge to main or SDK pin.

## Next
Build on compatible external Mac tree: `cmake --build "$BUILD_ROOT/studio-preview-sessions/native" --target aiverse_studio_session_tests aiverse_studio_scene_edit_input_tests aiverse_studio_scene_shortcut_input_tests aiverse_studio_scene_navigation_input_tests aiverse_studio_preview_input_tests --parallel 4`. Reuse existing configured tree if different. Run `ctest --test-dir "$BUILD_ROOT/studio-preview-sessions/native" --output-on-failure --no-tests=error -R '^(studio_session|studio_scene_(edit_input|shortcut_input|navigation_input|input_source_contract)|studio_preview_input)$'`. In real Studio verify drag on flat/planet/collider objects, map switch, lock/hide, Undo during drag, lost focus, Escape, duplicate release, renderer failure and brush disarm. Then run native preview GPU/package/ownership checks and merged-tree Mac quick gate. If any transform fails due to renderer revision not tracking a supported document mode, correct that render-side owner before acceptance. Do not mark the feature ready from static checks.

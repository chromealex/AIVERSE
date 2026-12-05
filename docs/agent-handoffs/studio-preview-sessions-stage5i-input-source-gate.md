# Stage 5i — Scene InputFlow source regression gate

Date: 2026-12-05. Branch `feature/studio-preview-sessions`. Implementation `ecbe91abf93077458d98ecd318c5e5b9f4e3ebe2`; continuation of `1237d4d6b0dc49941cbdb7a312155f4ca066fadf`, which superseded requested `dc8e6bda`.

## Changes
- `tools/studio/test_scene_tools.py`: remove obsolete direct native-key and browser-tool assertions; require Q/W/E/R InputFlow bindings, native dispatch, physical key release/repeat, shared serialized pointer/key queue, global Duplicate deferral and native toolbar notification. Preserve the existing transform/transaction and React guards.
- `apps/studio-native/CMakeLists.txt`: register `studio_scene_input_source_contract` when Python is available; existing CTest inventory and unified runner discover it without a separate launcher.
- `docs/features/studio-preview-sessions.json`, `docs/studio-preview-sessions.md`, `skills/workflow/aiverse-editor-extension/SKILL.md`: record coverage and single-owner rules. Skill metadata is unchanged. No runtime, SDK, API, serialized format, permission, renderer or simulation changes.

## Verification
- GitHub connector read the exact pre-stage sources and evaluated 29 equivalent new source predicates: PASS (29/29). This is a static predicate check, not an execution of the Python unittest suite.
- `git ls-remote https://github.com/chromealex/AIVERSE.git refs/heads/feature/studio-preview-sessions`: FAIL, exit 128 (DNS resolution unavailable in execution environment).
- Python source suite, CMake configuration, CTest, native InputFlow regression executables, TypeScript/Vite, skill catalog check, real touch/gamepad/Undo/WebView/GPU: NOT RUN. No visual or native parity claim; no main merge, publication or SDK pin.

## Next
On the compatible existing external Mac build tree, build `aiverse_studio_scene_shortcut_input_tests`, `aiverse_studio_scene_edit_input_tests`, `aiverse_studio_scene_navigation_input_tests`, and `aiverse_studio_preview_input_tests`. Run CTest with `--no-tests=error -R '^(studio_scene_(shortcut_input|edit_input|navigation_input|input_source_contract)|studio_preview_input)$'`. Build the web bundle and native Studio, run the focused GPU/package/ownership checks and capture hardware input, cancellation and single-Undo behavior. Run the existing skill catalog check and the merged-tree Mac quick gate before squash into main. Do not mark the feature ready from source guards alone.

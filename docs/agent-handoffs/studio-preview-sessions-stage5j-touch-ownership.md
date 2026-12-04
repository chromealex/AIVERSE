# Stage 5j — exclusive Scene touch ownership

2026-12-05; branch `feature/studio-preview-sessions`; implementation `a0461306724d6162fd70d2974c6731e965ef3991`; parent `3b2c549f57dfa62ef23ac401ed412abb215c361d`.

## Changes
- `apps/studio-native/StudioHost.cpp`
- `apps/studio-native/StudioSceneNavigationInput.h`
- `apps/studio-native/tests/StudioSceneNavigationInputTests.cpp`
- `apps/studio-web/src/components/ViewportPlaceholder.tsx`
- `docs/features/studio-preview-sessions.json`
- `docs/studio-preview-sessions.md`
- `skills/workflow/aiverse-editor-extension/SKILL.md`
- `tools/studio/test_scene_tools.py`

Touch begin/move/end share the serialized composite Scene pointer/key queue. Overflow or failure clears local touch IDs and cancels native capture. Escape cancels a composite touch gesture even if its begin has not yet been dispatched. Native touch blocks physical shortcut down edges except Escape, permits pivot key-up, and blocks competing physical camera samples. Entering touch retires pad acquisition and held navigation time; pad cannot reacquire while touch owns input and must return to neutral afterward. Native wheel and composite physical camera paths reject motion during primary capture. Existing explicit programmatic camera APIs, SDK capabilities, project formats, gameplay simulation and shared InputFlow API unchanged. Added regressions for stale held pad, attempted acquisition during touch, focus edge, and physical input suppression. This deliberately gives touch priority over simultaneous physical input.

## Verification
- Actual `git ls-remote https://github.com/chromealex/AIVERSE.git refs/heads/feature/studio-preview-sessions` in the container: FAIL (exit 128; DNS resolution). No push workflow runs were returned for the preceding handoff.
- Evaluated nine equivalent new source guard predicates against the proposed exact file content: PASS (9/9). This is not a Python unittest or native test run.
- CMake, C++ regressions, Python, TypeScript/Vite, skill catalog, actual touch/pad, Undo, WebView and GPU: NOT RUN. No visual or hardware parity claim. GitHub API committed and updated the branch without force. No merge to main or SDK pin.

## Next
Use the existing external Mac build tree. Build the four native input test targets listed in Stage 5i, run the focused CTest selection, build Studio and web UI, then verify touch/pad ownership, cancel/focus transitions, authored gizmo drag/Undo and package/preview GPU regressions on real hardware. Test second-finger arrival while first begin is in flight, queue overflow and focus loss, and held gamepad after touch. The merged-tree Mac quick gate remains mandatory. Do not mark the feature ready or publish before verified acceptance.

# Stage 5m — focus and selection ownership

2026-12-05; branch `feature/studio-preview-sessions`; implementation `3e855f4c723d9b32713e730d816be59d2b26775b`; parent `ae38400666acc99af659b7dc0b30a2abc43ead1c`.

## Changes
- `apps/studio-native/StudioHost.cpp`
- `apps/studio-native/StudioHost.h`
- `apps/studio-web/src/components/ViewportPlaceholder.tsx`
- `docs/features/studio-preview-sessions.json`
- `docs/studio-preview-sessions.md`
- `skills/workflow/aiverse-editor-extension/SKILL.md`
- `tools/studio/test_scene_tools.py`

Composite physical Scene input requires the native focused sender and has one native WebView capture owner. Background/retired sender cancellation cannot clear another sender's capture. Close/navigation retires the owning WebView capture. Game focus acquisition retires Scene capture and native preview-pad acquisition; a background independent preview input batch cancels local input and returns unchanged camera without focus/picking. Scene DOM focusout clears capture on transfer within a WebView. Transform capture snapshots ordered selection and rejects changed selection, locked or hidden objects, and a renderer commit for a different primary target. Non-brush pointer captures fence selection changes; world-process selection also fences lock/hide. Legacy handle capture excludes physical pointer/navigation devices. Existing explicit programmatic APIs, Game event routing, project formats, package privileges and history owner remain unchanged.

Policy: focus loss cancels rather than commits; selection changes cancel preview-only gestures; active compound brush remains exempt from its own selection/revision changes. Native sender focus is window/WebView scoped, not DOM-element scoped: within one view DOM focusout is still necessary. Already dispatched events cannot be recalled. No claim of per-event epoch fencing in the same WebView or real platform parity.

## Verification
- Actual container command `git ls-remote https://github.com/chromealex/AIVERSE.git refs/heads/feature/studio-preview-sessions`: FAIL, exit 128 (Could not resolve host: github.com). Execution host is Linux.
- Eleven equivalent new static source predicates evaluated on proposed file content: PASS (11/11). This is not execution of Python unittest, C++ or native Studio.
- Python source contracts, CMake, StudioSession/InputFlow, TypeScript/Vite, skill catalog, real focus transfer, touch/gamepad/Undo/WebView/GPU: NOT RUN. GitHub API committed and advanced the branch without force. No merge to main, release or SDK pin.

## Next
Run focused tests and native build as in Stage 5k on the existing external Mac tree. Verify native foreground focus detection in WKWebView, WebView2 and GTK, docking/undocking, delayed old-window cancellation, same-WebView DOM focus transfer, selection/lock/hide changes during drag, legacy handle versus camera input, Game focus, and independent preview cancellation/picking. Check background batch handling in both Studio and Hospital consumers; verify pointer focus acquisition on first click. If the same-WebView delayed-edge race is observed, add a native-issued capture generation with client ordering and explicit compatibility contract. Complete real native preview GPU/package/ownership acceptance and merged-tree Mac quick gate before squash into main.

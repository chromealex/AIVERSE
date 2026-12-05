# Stage 5b — composite authored Scene input

Implementation c8552be5bb27ba8f8c7b2ce50238b3d303ad34ba; branch feature/studio-preview-sessions; native gesture gate b0fe09e133bb53cbbee95255f646fdcaa06ece3e.

Composite Scene forwards physical pointer samples through scenePointer. Native SceneEdit action context resolves primary begin/update/end, edit admission, drag slop and selection/snap modifiers. The existing native hit tests, authored tool transaction and Undo paths are retained for selection/marquee, transform Gizmo, terrain Brush, Spline, World Processes, forest placement and area/road/player pickers. DOM physical pick/handle/area RPCs removed from the active composite path; legacy programmatic methods remain. Bounded serialized queue cancels on overflow or failed request, native capture loss cancels without a release commit; macOS window resign cancels. Scene epoch, FX camera-only restriction and project/visibility cancellation retained.

Verification: inspected exact committed source; attempted git ls-remote in build container in this turn, exit 128 (Could not resolve host github.com). Native C++/TS/actual tool transaction and GPU tests NOT RUN. Still needed: migration of editor keyboard shortcuts/actions, native touchscreen and preview native pad fallback; real regression of Undo, brush cancellation and stale document scope. No main merge or release. Hospital unchanged.

# Stage 3x — React preview device adapter

Implementation b06c76037076c28090a4c76099e83babd43cff7b; branch feature/studio-preview-sessions.

React viewport forwards up to two physical touch contacts with local CSS coordinates, pointer capture and cancellation, and polls the first standard browser gamepad only for its focused document/viewport. Disconnect or controller-index changes send neutral cancellation; native InputFlow owns all mappings, gesture recognition and camera motion. Programmatic camera updates preserve queued release/cancel samples. Native browser Gamepad API availability is not certified. No project data changes.

Verification: source reviewed; git ls-remote in build container failed DNS. Native/TS/WebView/GPU tests NOT RUN. Next migrate Hospital, verify native device support and profile expansion, then main Scene. No main merge.

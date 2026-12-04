# Stage 5e — Scene shortcut ownership

Implementation 9b6dbfd2fdc9de47eb8a0ffbc9ab53fad255e27f; branch feature/studio-preview-sessions; native e362d695428d09bfeb0c0ccdf29c0a96f812dffa; composite 900005d388b19799d9a0b6790a580e6a7396e21c.

Native and HTML5 Scene physical key edges now resolve Q/W/E/R, V, Delete/Duplicate, Brush radius/disarm and Escape in InputFlow. Shared serialized pointer/key queue, native tool events, held navigation separated from one-shots. Global Duplicate defers to Scene regardless of window listener ordering; repeated Escape cannot cascade. GTK repeat detection tracks hardware keys; synthetic release/repress behavior remains unverified. Existing global Save/Undo/Redo remain explicit UI commands, not part of Scene shortcut migration.

Verification: actual git ls-remote in container failed DNS (exit 128). C++/TS/native tool transaction/GPU tests NOT RUN. Remaining: native touch adapters and preview native pad fallback; real regression and Undo/cancellation acceptance. No main merge or release.

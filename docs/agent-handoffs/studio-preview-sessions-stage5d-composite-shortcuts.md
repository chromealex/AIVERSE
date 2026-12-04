# Stage 5d — composite Scene shortcuts

Implementation 900005d388b19799d9a0b6790a580e6a7396e21c; branch feature/studio-preview-sessions.

Composite HTML5 now queues physical key edges with pointer samples. Native SceneShortcuts resolves tool changes, delete/duplicate, brush and cancel. Fly ticks remain continuous motion only. Toolbar reflects native viewport.tool events. GTK tracks held hardware keys for repeat detection. Native/TypeScript/GPU checks NOT RUN. Next audit global shortcut ownership, repeat/cancellation and real tool transactions. No main merge.

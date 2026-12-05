# Stage 3o — owner-scoped InputFlow navigation

Implementation 9c85bd57e5757baa9f2603161a5dbafae6ec4937; branch feature/studio-preview-sessions.

Added StudioPreviewInput.h, StudioHost input RPC, scoped package admission, typed web bridge, docs/feature manifest, native regression target. InputFlow action/context resolution owns Pan/Orbit/Look/Zoom/Move/Focus per preview. Raw bounded physical samples only; no MCP device injection. Programmatic camera update retained. Existing picking and profile UI not migrated. No changes to ECS, saved data or dependencies. Native compile and regression NOT RUN (remote connector only); no GPU claim. Next migrate trusted and Hospital consumers; verify actual build and dual camera focus/capture isolation.

# Studio independent preview — Stage 3b shared HTML5 viewport

Base 54e93c85, feature/studio-preview-sessions.

- Typed previewSession RPC in StudioMethod/StudioParams/StudioResult, explicit browser-demo refusal (no synthetic images).
- Reusable NativePreviewViewport mounts an owner-bound native session, requests bounded frames at a demand-driven cadence (180 ms between RPC cycles), polls by session and checks ticket/camera version before painting. Native PNG is displayed inside the panel, no shared drawable or WebGL fake. ResizeObserver enforces bridge dimensions; pointer capture orbit, wheel zoom, orthographic toggle, reset and reload. Hidden/unmounted/pagehide retires the session; an open that resolves after cleanup is closed. This is snapshot preview, not a 60 Hz live swapchain.
- Project-local Lua ExtensionsPanel supports declarative kind='preview3d', optional map, optional camera fields. Create-example script includes a widget. Lua gets only JSON widget declaration, not native owner IDs or filesystem API. Hospital package-specific authorization remains a separate integration.
- Native and TypeScript build not run, no visual acceptance. No picking, package-level SDK registration or MCP/skill exposure yet. Current component requests periodic captures while visible; latency/traffic and memory budgets need measurement. No main merge or Hospital lock change.

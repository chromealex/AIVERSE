# Studio independent preview — Stage 3e navigation and camera commands

Base 900622c6, feature/studio-preview-sessions.

- Shared HTML5 viewport supports middle/Shift-drag pan, right-drag free look preserving eye, focused WASD/QE translation with Shift speed boost, wheel zoom, orbit and F/Focus button. Keyboard captured only on the viewport, cleared on blur/visibility/unmount. Camera math uses the native yaw/pitch convention and existing camera update RPC. Native strict preview range .1..1e6 metres; ordinary Scene unchanged. Orthographic preview no longer inherits the 400m eye-distance cap.
- Frame-scoped native picking includes focus sphere from transformed rigid model bounds or existing document proxy bounds (including planet coordinates). Client focuses from this sphere using frame aspect and default 0.75 rad vertical FOV. This is a conservative framing estimate, not pixel-exact deformation/LOD bounds.
- Programmatic trusted React integration: optional controllerRef supports getCamera/setCamera(partial)/focusSelection/reload. Lua preview3d widget may change cameraRevision to explicitly apply a new camera declaration; ordinary extension widget refresh does not reset the user camera. This is not external package authorization.
- Native/TypeScript build and runtime tests not run per features-first workflow. UI still receives bounded snapshot frames, not 60 FPS. Camera movement should be profiled with actual GPU and web acceptance; package SDK auth, MCP/skills and frame transport optimization pending. No main merge or Hospital pin change.

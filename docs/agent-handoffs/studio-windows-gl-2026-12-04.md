
## OpenGL child views • 2026-12-04

Head 7ce866254fa9cf440455e09834117b11a62fa570

- apps/studio-native/win/Main.cpp
- apps/studio-native/win/StudioWindows.cmake
- docs/agent-handoffs/studio-windows-gl-initial.md
- docs/agents/feature-policy.json
- docs/devlog/systems.json
- docs/features/studio-windows-gl.json
- docs/handoff/studio-html5/windows-opengl-2026-12-04.md
- engine/gfx/gl/GLApi.h
- engine/gfx/gl/GfxGL.cpp
- engine/gfx/gl/WglWindow.h
- engine/platform/windows/PlatformWin32.cpp

The desktop game and Studio share core context creation. Studio child windows own contexts with per-thread GL entry points and present after readback. Externally managed surfaces keep host-side swaps. Windows builds with Vulkan still prefer it by default. Next compile both configurations, exercise context switching, off-frame uploads, captured frames, detach and restart on Windows. See docs/handoff/studio-html5/windows-opengl-2026-12-04.md.

Tests not run. Combined verification follows the implementation batch at the user's request.

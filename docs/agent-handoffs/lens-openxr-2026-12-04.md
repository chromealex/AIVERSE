
## OpenXR Windows GL host • 2026-12-04

Head 511f8a2aafae68899cc32896aed72cced5622670

- CMakeLists.txt
- docs/agent-handoffs/lens-openxr-initial.md
- docs/agents/feature-policy.json
- docs/camera-system.md
- docs/devlog/systems.json
- docs/features/lens-openxr.json
- engine/gfx/gl/GfxGL.cpp
- engine/gfx/gl/WglWindow.h
- engine/render/OpenXrStereo.cpp
- engine/render/OpenXrStereo.h

AIVERSE_OPENXR is optional and off. The Win32 GL host owns the XR session, spaces and colour swapchains. The callback supplies distinct resolved RGBA8 LENS targets for a single presentation epoch. Runtime composition uses the located poses at predicted display time. No depth layer, touch input or headset validation. Next build with Khronos headers and loader, exercise failed and successful frames, validate stereo layout and runtime reprojection on a headset.

Tests not run. Combined verification follows the implementation batch at the user's request.

# gpu-choice — handoff

Owner: render. Branch `claude/project-thread-rad2hk` from `origin/5.2.0`, code commit 78a5eb158.

What changed: games ask for the discrete GPU on two-GPU machines. One preference (`engine/gfx/GpuPreference.h`) for Vulkan,
Direct3D 11, Metal, WebGL2 and WebGPU; exports of the Windows .exe and offload variables for Linux OpenGL. Setting: game.json
`gpu`, `--gpu`, `AIVERSE_GPU`, editor op `gpu_preference`, Studio card. Guide: `docs/gpu-choice.md`.

Compatibility: a new optional key; without it Vulkan picks as before (discrete first), now by memory between two equal kinds.

Executed on Linux, 4 cores, no GPU:
- CTest binary `gpu_preference` (gcc; clang -fsyntax-only -Werror); `aiverse_vulkan_tests` on lavapipe with each of the three modes: 0 errors.
- `tools/mcp/test_gpu_preference_stdio.py` and `test_web_graphics_stdio.py`: PASS. studio-web: `tsc` clean, `buildGpu.test.mjs` 2 of 2.
- aiversebuild with a stub cmake: passes low-power, system and the default; refuses an unknown value.
- MinGW scene client linked: both exports in the .exe by default, no export table for low-power. Direct3D and Vulkan objects compile.
- Emscripten with -Werror: PlatformWeb.cpp and GfxWebGPU.cpp compile.
- Linux scene client under Xvfb: OpenGL and Vulkan start and exit normally.
- StudioSession.cpp: syntax check on Linux, no errors in the changed code (only the quoting of one define in the check command).

NOT RUN: any machine with two GPUs (Windows, Linux or Intel Mac), Mac compile of GfxMetal.mm and PlatformMac.mm, native Studio,
MSVC, full game client, full CTest.

Risk: on Linux with NVIDIA's driver the offload needs X.Org 1.20.7 or newer; `--gpu system` turns it off.
Next: Mac build and `gpu_preference`; a run on a two-GPU Windows laptop (the GPU engine column of Task Manager names the card).

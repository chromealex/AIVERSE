# Museum Windows x64 test build (2026-11-29)

Branch `museum/windows-build` from `origin/feature/material-showcase-20261129` (07efc9c76). A test build
for the owner's Windows 11 PC; not published (no site, no `builds` branch).

## What changed

- `apps/renderbench/main.cpp`, `Bench.h`: `--gfx gl|vulkan`; on Windows renderbench asks for Vulkan by
  default (`AppConfig::graphics`; `AIVERSE_GFX` still wins), the platform falls back to OpenGL without a
  Vulkan driver (`[gfx] ..., using OpenGL`). New log line `[renderbench] graphics backend: <device>`, and on
  Windows a fallback warning when the device is not Vulkan. Linux keeps GL unless asked (CI hosts).
  The engine's Windows Vulkan path (vulkan-1.dll loader, Win32 surface, swapchain, GLSL -> SPIR-V via
  glslang) already existed in `engine/gfx/vulkan` + `PlatformWin32.cpp`; no engine change needed. There is
  no windowed Direct3D path in `PlatformWin32` (D3D is the CPU-capture/thumbnail backend); it is untouched.
- `Bench.h`: scene `walk.font` (content path) overrides the build-tree font path (packaged scenes).
- `engine/render/ModelShaders.h`: two raw string pieces over MSVC's 16380-byte limit (C2026) split with
  `)" R"(` (same style as main's #243); the six programs are byte-identical (g++ dump compare);
  main's `tools/msvc/check_string_limits.py` reports 0 oversized pieces on this tree.
- `tools/renderbench/museum_terra.py`: run.command's inline terra/scene.json step as a script (run.command
  calls it; mode 755 kept). Options `--time-of-day`, `--font` for the package.
- `museum_rooms/range.py`, `range__vivid.py`: the generator logs the MetaHuman / mocap / weapon fallbacks.
- `tools/renderbench/museum_package.py`: assembles `AIVERSE-Museum-win64` (exe, MSVC CRT DLLs, scene,
  `Run Museum.bat`, `Video Tour.bat`, README.txt, THIRD-PARTY-NOTICES.txt from `third_party/notices.json`),
  drops unused TerraWeave prototypes, refuses third-party folders.
- `.github/workflows/museum-windows.yml`: job `scene` (ubuntu-24.04, CPU): generator, offline autoLOD,
  TerraWeave export; job `windows` (windows-2022, `windows-msvc` preset + `AIVERSE_BUILD_RENDERBENCH`,
  `AIVERSE_ENABLE_PHYSICS`, `AIVERSE_BUILD_AUTOLOD`): `aiverse_renderbench` + `aiverse_strata_cook`, waits
  for the scene artifact (REST poll), STRATA cook with the same MSVC build, package, smoke check, artifact.

## Evidence

- Run 46303029701 (b23df4ee3): failure, C2026 in ModelShaders.h.
- Run 46304769463 (71ba25e20): build OK; define check step bug (Select-String) -> fixed.
- Run 46305738465 (feb137610): build, defines (`AIVERSE_BENCH_WALK/RANGE/VIVID`, `AIVERSE_WITH_VULKAN`), cook
  (4 sources COOKED, shell 663 s), package OK; smoke step exit-code bug -> fixed.
- Run 46307861353 (bf122a6c4): success, artifact `AIVERSE-Museum-win64` 127 MB zip.
- Locally (Linux, gcc): generator + autoLOD + TerraWeave export + museum_terra + strata cook + package script.

## Not verified

- No GPU on the runners: the exe never rendered in CI (only option parsing; the exe and its DLLs load).
  Vulkan on NVIDIA, the LUMA corridor, planar mirror, walk, streaming on Windows: first real run is the owner's.
- The STRATA cook signature written by `aiverse_strata_cook` is expected to match the runtime staging
  (same preparation and flags); if not, the log shows stale sources and they are rebuilt at load.
- The branch was not merged with main (main squashed the museum separately; many add/add conflicts):
  integrator decision. When the feature branch reaches main, keep ModelShaders pieces under 16380 bytes.

## Next

Owner runs `Run Museum.bat`, sends `logs\walk.txt` (backend line, VIVID/range/STRATA messages) and screenshots.

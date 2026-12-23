# GLES background builds: web build and runtime flag list (5.1.0)

Base: 5.1.0 at 339f4f49. Follow-up of #660.

- `engine/gfx/gl/GfxGL.cpp`: `startBuild(..., background)` is unused without worker threads (web), so the web build
  stopped on `-Werror=unused-parameter`. The parameter is marked `[[maybe_unused]]`. No change of behaviour.
- `tools/flags/runtime_flags.json`, `docs/runtime-flags.md`: `AIVERSE_GL_BUILD_THREADS`, `AIVERSE_GL_PROGRAM_CACHE`,
  `AIVERSE_GL_PROGRAM_LOG` are listed.

Run: `GfxGL.cpp` compiled for Linux x64 with clang, `-Wall -Wextra -Werror`; `tools/flags/runtime_flags.py` 384 listed,
0 problems (4 problems before); `tools/layers/check_layers.py` and `tests/layers_subsystems_test.py` OK.
NOT RUN locally: Emscripten build (CI job "Web (Emscripten) + Chromium"), Mac quick, Android.

Still red in the base, not part of this change: "evidence" (gcc `-Werror=misleading-indentation` in race and vehicle
headers) and "site" (checksum of `demos/transmute/index.html`).

Next step: Mac quick on the merged tree, then squash into 5.1.0 with the owner's consent.

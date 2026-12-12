# Web shader warmup default: after-first-frame (4.1.0)

Owner: build (client loading). Branch `claude/project-thread-6b4iaz`. Roadmap `build/web-shader-warmup-default-after-first-frame`
(target 4.1.0; 4.0.0 is not affected). Follow-up of #427 and `web-shader-warmup-option-initial.md`: the user chose to revisit the
default after the 3.3.0/4.0.0 RC; on 2026-12-12 it was approved for 4.1.0.

## Change

- Default `packaging.targets.web.shaderWarmup` is now `after-first-frame`: `tools/aiversebuild/WebShaderWarmup.h`
  (`kWebShaderWarmupDefault`), CMake cache default in `platform/cmake/WebShaderWarmup.cmake`, fallback define in
  `apps/client/ClientLoading.cpp` and the member default in `apps/client/GameClient.h`. A project that wants the old loading
  (every model program linked before the first map frame) sets `"shaderWarmup": "all"`. MCP `build_start` description,
  `docs/startup-loading.md` and skill `aiverse-release-build` step 3d say so.
- Browsers with `KHR_parallel_shader_compile` (desktop Chrome, Safari) and native builds are unaffected (`needsSlicedLoadingShaderWarmup`).
- `tests/build/web-shader-warmup/settings.cpp` was referenced by the `web-shader-warmup-contract` workflow but never committed:
  `.gitignore` `build/` matched `tests/build/`. Restored, extended with the default, and `.gitignore` now has `!tests/build/`.

## Tests

See the stage entries below (filled per commit).

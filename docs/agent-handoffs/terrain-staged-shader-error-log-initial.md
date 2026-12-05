# A rejected staged terrain shader logs the reason

Base: main at 61bf38b45. Code commit 210fd24d9.

## Problem

`TerrainRenderer::prepareFrame` builds the terrain shader of the wanted tier in the staged path (`engine/view/game/GameTerrainRender.cpp`, label "terrain staged pipeline"). These shaders set `requireLinkedProgram`, so `createShader` builds them at once and returns an invalid handle on failure. `GfxGL` prints a failed build only when a bind finishes it (`programFor`), so a staged failure printed nothing.

When every tier failed, the only output was `runtime_error: TerrainRenderer: no usable staged pipeline`. Finding the GLSL error behind #325 (`'patch' : Illegal use of reserved word`) needed a temporary print and a separate web build.

A compile rejection was also retried every frame: only a `link: ` error marked the slot failed. Each retry is a blocking compile of the same source.

## Change

In the staged loop, on GLES3 (WebGL, Android):

- `link: ` errors (as before), and `vertex shader: ` / `fragment shader: ` errors that carry a driver log, mark the slot failed.
- Such a rejection prints once: `[terrain] staged tier <n> shader: <lastError()>`.
- A compile error with an empty log stays retryable. A lost context gives that (the status query fails, the log is empty), like an allocation failure.

Why a mark is safe here: on GLES3 `TERRAIN_GL_NORMAL_ATLAS` is always 0, and detail, dynamic GI and compact GI are in the slot index (`dbase`). One slot always has one source, so a mark cannot block a different source. The mark is cleared when a pipeline for the slot is committed and on shutdown, as before.

Not covered: desktop GL 3.3 and Metal staged failures still print nothing. The print is inside the GLES3 rule; a wider print would repeat every frame or change retry behavior there too.

## Tests

New test `terrain_staged_compile_rejection_with_log_is_not_rebuilt_each_frame` (`tests/tests.cpp`): a fake GLES3 device rejects staged tiers 2 and 1 and accepts tier 0. Two frames are prepared and committed.

- With a log (`fragment shader: ERROR: ...`): the rejected tiers are not built again in the second frame.
- With an empty log (`fragment shader: `): they are built again.

Windows MSVC 2022, Release, `aiverse_tests`:

- The whole suite passes: 275841 checks, 0 failed.
- The new test fails with the code of main (`dev.rejected==afterFirst` in the with-log case), and passes with this change.

## Not run

- Linux, web, Android, macOS.
- A real device that rejects a terrain shader: main has no such shader now (#325 fixes the last one).

## Next step

Mac quick gate on the merged tree.

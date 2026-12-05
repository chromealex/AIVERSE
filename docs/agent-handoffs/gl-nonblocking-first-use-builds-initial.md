# A GL pipeline bind does not wait for a program that is still building

Pull request #307.

## Problem

With deferred shader builds (`Device::setDeferredShaderBuild`, the GLES / WebGL client) a GL program is built when a pipeline using it is first bound. `programFor` started the build and asked for `GL_LINK_STATUS` at once, which waits for the driver. The programs first used in one frame were built one after another inside that frame, although the browser can build them at the same time (`KHR_parallel_shader_compile`). The loading warmup already polls `GL_COMPLETION_STATUS_KHR`; a bind did not.

## Change

`engine/gfx/gl/GfxGL.cpp`:
- `buildPending(GLShader&)`: in deferred mode with `KHR_parallel_shader_compile` it starts the build if needed and returns true while `GL_COMPLETION_STATUS_KHR` is false. It never waits.
- `programFor` returns 0 while the build is pending, so `setPipeline` skips the draws of that pipeline (the path a failed program already takes). No error is set and nothing is logged per frame.
- `warmPipelineColorStatus` uses the same helper.
- `finishBuild` logs one line, in deferred mode, for a program that took 0.25 s or longer or had a bind skipped: `[gfx] shader '<label>' ready after N s, M binds skipped` (stdout).
- `AIVERSE_BLOCKING_SHADERS` (any value) keeps the waiting bind.

Not changed: a shader created with `ShaderDesc::requireLinkedProgram` (the terrain tier selection) still links at creation and waits; devices without `KHR_parallel_shader_compile` behave as before.

## Verification

Code commits a2ca3b1df, 5e27a0f0a (log line to stdout) and 032b9ecd9 (log line only in deferred mode, also for skipped binds). The tables were measured on the first; the repeat visits and the list of skipped programs on the last.

Web Release build on Windows 11 (emsdk 6.0.13), skirmish `?map=0&spectate`. One build per base; the waiting bind is selected at run time with `AIVERSE_BLOCKING_SHADERS=1` (before) against the default (after). Runs interleaved, a new browser process per run, desktop Chrome with a new profile folder per run (cold shader cache). The phones and tablets keep their shader cache, so their numbers are repeat visits. 3 runs per point on desktop and the iPad; 6 on the iPhone 8 (its start time grows from run to run in both modes, 10 s to 19 s); 6 on the Galaxy S7 and J5, 7 on the OnePlus Nord 2 in Chrome and 4 in Firefox, where the first run of each mode filled the cache and is left out. A cell is the median. "same" = the ranges of the runs overlap or the medians differ by less than 3%.

Three bases on desktop: main at 60da8ed2f, main with #305, main with #305 and #306. Phones and tablets: main with #305 and #306 (without #306 the Galaxy J5 loses the context before the first map frame).

✅ The freeze at the first map frame is gone where the browser builds in the background. Nothing changes where it does not.

**First map frame, seconds after navigation**

| device | before | after | change |
|---|---|---|---|
| Desktop Chrome, Windows, main | 156.3 | 54.0 | -65% (2.9x faster) |
| Desktop Chrome, Windows, main + #305 | 35.8 | 14.6 | -59% (2.5x faster) |
| Desktop Chrome, Windows, main + #305 + #306 | 9.5 | 3.0 | -69% (3.2x faster) |
| iPad A16, Safari | 1.7 | 1.6 | -6% |
| iPhone 8, Safari | 12.8 | same | same |
| Galaxy S7, Chrome 101 | 16.4 | same | same |
| Galaxy J5 2017, Chrome 138 | 17.5 | same | same |
| OnePlus Nord 2, Chrome | 8.0 | same | same |
| OnePlus Nord 2, Firefox 160 | 9.4 | same | same |
| OnePlus Nord 2, native Android GLES, main | 6.0 | same | same |
| Galaxy S7, native Android GLES, main | 44.9 | same | same |

**Scene complete (the last slow program is ready), seconds after navigation**

| device | before | after | change |
|---|---|---|---|
| Desktop Chrome, Windows, main | 156.3 | 95.4 | -39% (1.6x faster) |
| Desktop Chrome, Windows, main + #305 | 35.8 | 30.6 | -15% |
| Desktop Chrome, Windows, main + #305 + #306 | 9.5 | same | same |
| iPhone 8, Safari | 12.4 | same | same |
| Galaxy S7, Chrome 101 | 15.3 | same | same |

The iPad and the Galaxy J5 (repeat visits) have no program slower than 0.25 s, so they have no row here.

**Longest frame of the run, seconds**

| device | before | after | change |
|---|---|---|---|
| Desktop Chrome, Windows, main | 153.8 | 51.5 | -67% (3.0x faster) |
| Desktop Chrome, Windows, main + #305 | 33.6 | 12.4 | -63% (2.7x faster) |
| Desktop Chrome, Windows, main + #305 + #306 | 7.2 | 1.1 | -85% (6.6x faster) |
| iPad A16, Safari | 0.5 | same | same |
| iPhone 8, Safari | 8.9 | same | same |
| Galaxy S7, Chrome 101 | 6.1 | same | same |
| Galaxy J5 2017, Chrome 138 | 10.5 | same | same |
| OnePlus Nord 2, Chrome | 3.1 | same | same |
| OnePlus Nord 2, Firefox 160 | 4.5 | same | same |

**Frame rate in the match, fps** (measured after the scene is complete)

| device | before | after | change |
|---|---|---|---|
| Desktop Chrome, Windows, main | 60.0 | same | same |
| Desktop Chrome, Windows, main + #305 | 60.0 | same | same |
| Desktop Chrome, Windows, main + #305 + #306 | 60.0 | same | same |
| iPad A16, Safari | 60.0 | same | same |
| iPhone 8, Safari | 13.5 | same | same |
| Galaxy S7, Chrome 101 | 12.8 | same | same |
| Galaxy J5 2017, Chrome 138 | 10.7 | same | same |
| OnePlus Nord 2, Chrome | 22.8 | same | same |
| OnePlus Nord 2, Firefox 160 | 35.5 | same | same |
| OnePlus Nord 2, native Android GLES, main | 59.4 | same | same |
| Galaxy S7, native Android GLES, main | 58.7 | same | same |

✅ Picture: desktop screenshots of both modes after the programs are ready show the same terrain, sun shadows, buildings, units, water and minimap (main, and main + #305 + #306).
✅ Repeat visit in desktop Chrome (the same profile folder again), main + #305 + #306: complete from the cache in both modes, first map frame 2.1-2.3 s, no program slower than 0.25 s (3 repeat visits per mode).
❌ Repeat visit, main alone: the second visit in the new mode builds one or two heavy programs again (terrain, groundfx or lit, 37-40 s), so the scene is complete after 40 s there against 2 s with the waiting bind. 4 of 4 profiles. The third and fourth visits are complete from the cache (1 profile).
✅ Repeat visit, main + #305: complete from the cache in 2 of 3 profiles; in the third groundfx was built again (3 s). The third visit is complete in all three.
✅ Web build (Emscripten, `-Werror`) and `smoke.mjs` in headless Chromium: passed in my fork CI. That Chromium skipped no bind, so the smoke test covers the build and the waiting path only.
✅ Linux x64 gcc, `-Werror`: `aiverse_client` builds in my fork CI. The tests were not run there: main does not build its tests with gcc at the moment (#308).
⚪ Firefox on desktop, desktop Safari: not run.
✅ Native Android GLES (release APK of this branch, app data cleared before every run, 3 runs per mode): no bind skipped and the same program build times in both modes on the Galaxy S7 and the OnePlus Nord 2. Not installable on the Galaxy J5 (32-bit Android).
⚪ Desktop GL, the editor and other hosts do not use deferred builds, so nothing changes there; not run.
⚪ A game other than skirmish: not run.
⚪ macOS: not run, I have no Mac.

## Next

- Repeat visit on main alone: find out why Chrome does not keep every program of a group of 40 s links that were built at the same time.
- The terrain tier selection (`requireLinkedProgram`) is the longest wait left at a level start.
- The loading warmup covers model pipelines only; the other passes start their builds at the first map frame.

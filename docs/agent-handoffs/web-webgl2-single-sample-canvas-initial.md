# Single-sample WebGL2 canvas on the web

Base: main at 7d8b7b3cdd. Branch `fix/web-webgl2-single-sample-backbuffer`, code commit
ab3678f9bfc60bd7fac5610c9de3276240955278.

## Problem

`createWebGLContext` (`engine/platform/web/PlatformWeb.cpp`) has asked for `antialias = EM_TRUE` since the initial
commit, so browsers gave the canvas a 4x MSAA backbuffer. `Renderer3D::render` draws the scene into PRISMA's own
single-sample target whenever post-processing is active (`mainPass = post_ ? post_->scenePass(...) : screenPass`),
so the multisampled canvas only received the final composite and the UI. It smoothed no 3D edge and still cost GPU
time (multisample storage and resolve every frame).

Native backbuffers are single-sample already: the Android EGL config has no `EGL_SAMPLES`, the D3D swapchain uses
`SampleDesc.Count = 1`, and the WebGPU canvas has no MSAA.

## Change

- `createWebGLContext`: `a.antialias = EM_FALSE`, with a comment that names the reason.
- Behaviour change: a project with no active post-processing now gets no MSAA on the web, the same as on native.

## Test

No automated test checks the canvas sample count.

Device measurements: skirmish `map=0&spectate`, the build's WebGL context attribute overridden at runtime by a bench
probe (MSAA on = before, MSAA off = after), ABBA x2, 40 s per run, median fps.

| Device | Before (MSAA) | After (no MSAA) | Change |
|---|---|---|---|
| Lenovo Tab M10 (PowerVR GE8320) | 19.45 fps, p50 frame 50.1 ms | 20.9 fps, p50 frame 41.8 ms | +7.5%; every no-MSAA run above every MSAA run |
| Galaxy S7 (Mali-T880 MP12) | 17.6 fps | 17.5 fps | same (CPU-bound) |
| Galaxy J5 (Mali-T830 MP1) | 13.4 fps | 13.9 fps | same (CPU-bound) |
| iPad (Apple A16 GPU), WebGL2, earlier ABBA x2 run | 55.7 fps, 20.6% frames over 20 ms | 56.6 fps, 1.0% frames over 20 ms | fewer long frames |

Screenshots with MSAA on and off on the Galaxy S7 and the Lenovo Tab M10 show the same stair-stepped 3D edges.

CI web build and Chromium smoke: GitHub Actions run 49392042770 on the fork, result pending at the time of
writing.

## Not run

- A build of this commit on the devices: the measurements override the attribute at runtime on an existing build.
- macOS and iOS native (not affected: the change is in a web-only file); the Mac quick gate.

## Next step

Wait for the CI web build and Chromium smoke; review; squash into main.

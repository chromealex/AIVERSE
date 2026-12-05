# Lit GL programs link in seconds in Chrome instead of 30 s

PR: #305. Base: main at 31d9b2211. In desktop Chrome on Windows (ANGLE D3D11) every GL program that includes the light grid code takes about 33 s in `glGetProgramiv(GL_LINK_STATUS)` on a cold shader cache. The cause is the `continue` in the outer loop of the 6x6 B-spline PCF in `gridVisibility`.

Implementation paths: engine/render/LightShaders.h.

- GLSL `gridVisibility` (`AIVERSE_GLSL_LIGHTS_AT`): `if (wy[j] <= 0.0) continue;` is removed from the outer loop; the inner condition is now `!(wy[j] <= 0.0) && wx[i] > 0.0`.
- `!(wy[j] <= 0.0)` is the exact negation of the old skip condition, also for NaN, so the same taps are skipped as before and the shader result is unchanged by construction.
- The MSL copy of the same loop (`AIVERSE_MSL_LIGHTS`) is unchanged.

Verification: measured on main at de66735f3 with PR 295, 296, 297, 300 and 303 merged locally (`LightShaders.h` is the same there). Web Release build (Emscripten, WebGL2), skirmish example, `?map=0&spectate`, desktop Chrome on Windows 11 (ANGLE D3D11, NVIDIA RTX 4080 Laptop GPU), new browser profile (empty shader cache).
- Before: the first map frame builds 24 GL programs. Five of them (lit, model x2, groundfx, terrain) include the light grid code and each took 31.8-34.5 s to link; the other 19 together 0.25 s. Total 166.1 s; first map frame after 134.8 s, the next frame another 33.3 s.
- The groundfx vertex+fragment pair alone in a blank WebGL2 page: compile 12 ms, link 33.4 s. With only the outer `continue` of this loop moved into the inner condition: link 2.6 s. Turning only the inner `continue` (narrow tap) into `else` left it at 32.1 s; a helper function for the bilinear tap left it at 32.4 s.
- After, engine build with this change, same cold run: program builds 31.8 s in total (lit 6.5, model 7.4 and 6.8, groundfx 2.8, terrain 8.1), first map frame after 25.9 s.
- Phones and tablets (one build, old or new line switched at run time, cold cache, 2 runs each): no change. iPad A16 Safari 1.8, 1.7 s against 3.7, 1.6 s to the first map frame; iPhone 8 Safari 4.5, 5.0 against 7.7, 6.2 s; Galaxy S7 Chrome 66.1, 66.5 against 66.6, 65.8 s (lit 24 s, model 12 s each, terrain 6 s with either line); Galaxy J5 2017 Chrome loses the WebGL2 context after 61 s with either line.
- Fork CI (VirtualMaestro/AIVERSE run 47198985310): the web job (Emscripten build with -Werror, platform/web/smoke.mjs in headless Chromium) and Linux x64 gcc with all non-GPU CTest entries passed.

Firefox: on Windows the same shader pairs linked alone in a blank WebGL2 page went from 33.0 s to 2.7 s (groundfx) and from 35.2 s to 6.2 s (lit). On a OnePlus Nord 2 the first map frame came after 9.4 s at 39.8 fps with the new line, and after 9.2 s at 39.9 fps on main without it (one run each). On the Galaxy S7 and J5 Firefox stays on the loading screen for 10 minutes on main without this change, so no comparison was possible there; that is a separate problem.

Not run: a real scene that has a static light grid (skirmish has none, so this code does not execute there; see the synthetic comparison below), desktop Safari, native GL/Vulkan/Metal builds, macOS.

## Picture comparison of the filter (2026-12-04)

`gridVisibility(..., 6)` from main (with the `continue`) and from this branch drew the same synthetic baked shadow cube in a blank WebGL2 page: light at the origin, floor at z=-1, rectangular blocker at z=-0.5, cube resolution 32, one record with source radius 0 (spread 1) and one with 0.3 (PCSS, spread above 1). Desktop Chrome on Windows, ANGLE D3D11, RTX 4080 Laptop GPU, 512x512, red channel read back.

- Point source: 40 418 partly shadowed pixels, 0 pixels differ between old and new.
- Area source: 53 569 partly shadowed pixels, 0 pixels differ.
- Controls: new drawn twice: 0 differ. New with one tap row removed: 125 218 and 129 834 pixels differ. The two source pictures differ from each other, so the widened branch ran.
- Build of this program: 12.9 s with the old line, 0.5 s with the new one.

Not covered: a real scene, the rest of `gridLight`, other GPUs and browsers.

## Three runs per point (2026-12-04)

One build, old or new line selected at run time, cold shader cache, median of 3 runs. First map frame, seconds: desktop Chrome on Windows 174.8 -> 31.8; Galaxy S7 Chrome 66.7 / 66.9; OnePlus Nord 2 Chrome 10.0 / 10.5; iPad A16 Safari 1.7 / 1.7; iPhone 8 Safari 5.2 / 5.7 (runs 4.6, 5.2, 6.0 against 4.5, 5.7, 5.7). The ranges of the runs overlap on every phone and tablet: no change there. Frame rate is the same on every device. The earlier two-run iPhone 8 numbers (4.5, 5.0 against 7.7, 6.2) were noise.

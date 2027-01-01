# fledge-media: the page of a browser

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-client.md.

- `engine/platform/web/fledge`: new library `nemi_web_fdg`, only for the web. HTTP requests, sockets, gRPC, keys, pointer, fingers, screen, saved files,
  clipboard, plugins, pads, vibration and voice. `Web.cpp` and `Page.cpp` are its glue. How to write in it: docs/fledge/media.md, "The page of a browser".
- The CMake target `nemi_web` links its JavaScript. `-sFETCH=1` and `-lwebsocket.js` are gone, in the scripts of the demos too.
- `engine/fledge/WebRandom.h`: the C of Fledge did not compile with Emscripten because of `arc4random`.
- `EM_JS_DEPS` in `engine/i18n/SystemLanguage.cpp`: it relied on what other files asked for.

Checks in Chromium with Emscripten 6.0.13, old code against new: `tests/web/network` 35 cases the same, also with the address checker;
`tests/web/page` 321 lines, all the same but the order of one answer of a plugin (docs/fledge/media.md).

Not run: Safari, Firefox, phones, WebGPU with a real device, side modules, a whole game built with the new library.

## Codecs, cameras and WebXR

- `web/codecs.fdg`, `web/camera.fdg`, `web/xr.fdg` in the same library. `engine/video/web/*.cpp` and `engine/xr/WebXrHost.cpp` are glue.
- `engine/platform/web/webxr.js` is gone, and with it `--pre-js` and the test `xr_webxr_pack`. `tests/web/xr/run.mjs --write` makes
  `tests/xr/fixtures/webxr_frames.json` now; its numbers did not change.
- The scripts of `tests/video/web` did not link any more because `VideoColor.cpp` was missing in them; they do now.

Checks in Chromium, old code against new: `tests/web/video` 748 lines and `tests/web/xr` 310 lines the same. The probes of `tests/video/web` passed:
45 pictures of H.264 played (43.3 dB), 60 recorded, 30 of the test camera.

Not run: a real headset or phone, HEVC, AAC (this Chromium has none), Safari, Firefox.

Next: what is left of sound and platforms; the match server waits for a compiler with Fledge PR 124.

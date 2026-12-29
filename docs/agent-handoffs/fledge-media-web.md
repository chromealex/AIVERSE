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

Next: encoder, decoder and camera of the browser, then WebXR, in the same library.

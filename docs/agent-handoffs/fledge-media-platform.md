# fledge-media — the platforms

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-xr-room.md.

- `plugin_text.fdg`: JSON of plugins as rows of parts, texts with and without the part of one platform.
- `key_codes.fdg`: one table for each system (macOS, iOS, Windows, Android, X11), the codes of browsers, the names. `LinuxKey.h` is gone.
- `game_settings.fdg`: window, graphics and GPU from game.json, when a browser gets WebGPU. `host_rules.fdg`: typed text, addresses that may be
  opened, places of content, the time of a frame, pictures, the pointer, the shape of a window, held keys and fingers, laptops with two GPUs.
- `sim_headset.fdg`: the headset that keyboard and mouse drive; its layout is in `input_presets.fdg`.
- `HostRules.h`, `HostRules.cpp` call these rules; `Platform*.cpp` and `.mm` had copies of them for each system and now share them.

Checks: one program, built with the old headers and with the new files, gives the same sums with gcc 13 and clang 18.
`tests/fledge/host.cpp` is that program with the sums of the old C++.

Times, differences and what stays C++: docs/fledge/media.md.

NOT RUN: MSVC, MinGW, macOS (`PlatformMac.mm`), iOS (`PlatformIOS.mm`), Android (`PlatformAndroid.cpp`), the web host in a browser, a headset.

Next: the server of a match, the rest of video, voice chat.

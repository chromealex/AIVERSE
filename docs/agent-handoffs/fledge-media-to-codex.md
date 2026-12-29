# fledge-media — handing the area over (2026-12-29)

Area `media`: `engine/audio`, `voice`, `video`, `net`, `grpc`, `platform` (with input), `xr`. State of every part: docs/fledge/media.md. Every stage has a
handoff `fledge-media-*.md`; the last one is fledge-media-match-client.md. All that is finished is in `claude/project-thread-85kgdi`. Nothing is half
done on another branch: `claude/project-thread-d9hega` holds the same commits.

## Rules of the owner for this port

- 6.0.0 comes out only when the whole engine is in Fledge: no joints between new Fledge and C++ that goes anyway. Write Fledge that calls Fledge, land
  it unconnected with a test of its own, and list the C++ that it replaces in docs/fledge/media.md, "Ready, waits for its callers".
- Look first at what `std/` and `packages/` of chromealex/fledge and `engine/fledge` have. No copies of algorithms that a package has.
- Parts that nobody calls are moved too, with all abilities and their GPU versions. Nothing is dropped.
- As fast as the C++ or faster. Slow places are listed with numbers at the end of docs/fledge/media.md and are mended before 6.0.0, after the move.
- A handoff with each stage, pushed with it. Reports name the percentage: `python3 tools/fledge/progress.py`, lines `all` and `written`.
- Do not make the tag 6.0.0.

## Done

Water, caves and ways (also docs/fledge/water.md, caves.md), `engine/pack`, gRPC, the sound engine, speech, neural voices, sounds of bodies, connections,
the match server, the client of a match. In C++ only as thin sides of Fledge code: windows, codecs, cameras, pads, haptics, AR and XR backends.

## Left, in this order (lines of C++)

1. `engine/net/lockstep`: `TimeTravel.*` 373, `Desync.*` 284, `ProjectMultiplayer.h` 51; `engine/net/LockstepMode.h` 33. The rules are in
   `engine/fledge/desync.fdg`. `match_run.checksum` and `digest.Hasher` give the sums of single parts; `tests/fledge/rules/rule_lab.fdg` splits them.
2. `engine/net/server/ServerExtension.*` 67; `engine/net/online` `Online.*` 649 (rules: `online.fdg`); `engine/net/city` 1255.
3. `engine/net/replica` 2673 (`EcsFields.h`, `ReplicaServer`, `ReplicaClient`, `ReplicaSchema`): on `ecs_world.fdg`, see docs/fledge-in-engine.md.
4. `engine/net/authority` 953, `shard` 1172, `physis` 1242, `buildings` 428, `voxel` 72.
5. `engine/voice` 1500: `VoiceChat`, `VoiceRelayServer`, `VoiceChatLua`, `GpuDenoise.h`. Sound comes from `sound_engine.fdg`, `sound_device.fdg`.
6. Input: `InputFile.cpp`, `EnhancedInputCore.h`, `XrInput.h`, `EnhancedInputUsers.h`, `EnhancedInputUserProfiles.h`, `EnhancedInputFileIO.h`, `InputDevices.cpp`,
   `VoiceInput.h`. `InputFlow*`, `EnhancedInputAdapter.h` and the input of MARKUP have landed.
7. `engine/video` 9994, of which 4174 are a generated binding: `ClipRecorder`, `ClipCapture.h`, `CameraCapture`, `VideoCodec`, `VideoPlayer`, `VideoSystem`,
   `VideoOverlay.h`, readers, then the sides of each system.
8. `engine/platform`: `PlatformCommon.cpp`, `PlatformAndroid.cpp`, `PlatformWeb.cpp`, `CrashCapture.cpp`, `Plugins.cpp`, `HapticsData`, `HostRules.cpp`,
   the other windows.
9. `engine/xr` 4228: `ArSession`, `OpenXrInput`, `XrPanelView.h`, `XrGrab`, `XrTeleport`, `XrWorldUi`, backends.
10. `OnlineLua`, `VoiceChatLua`, `AudioScriptSound`, `EcsRpcLua.h`: last, with the scripts. `GpuNoteRender.h`, `GpuSpeechRender.h`: with their callers.
11. `SoundDevice.c` with miniaudio joins the library `nemi_system_fdg` (`platform/cmake/Fledge.cmake`) when the first caller of the sound engine moves.

Also open: the memory that the systems of a match leave in each step (about 98 KB with 14 units; `engine/fledge/game/units.fdg` `sys_movement` 74,
`economy.fdg` `sys_garrison` 12, which makes 256 entries even without need). Measure with

    FLEDGE=... python3 tools/fledge/run.py tests/fledge/rules/match_memory.fdg RULES.json MAP.json

Pull requests 103 and 124 of chromealex/fledge are contained in 133; do not repair them apart. When 125 is in the pinned compiler, `WebRandom.h` can go.

## How to compare with the old code

- One script of random calls. Run it on the old C++ by hand, keep its lines beside the test, and let the Fledge test give the same lines:
  `tests/fledge/system/sound_test.fdg` with `sound_script.txt`, `sound_lines.txt`. The programs of the old side: `tests/fledge/compare/media/old_side`.
- System libraries: a played library with the same function names under the old and the new code, texts compared (`tests/fledge/played_*`,
  `tests/fledge/compare/media/{apple,compare}`). The browser: `tests/web/{network,page,video,xr}`.
- `python3 tools/fledge/module_tests.py NAME` runs `tests/fledge/modules` and, on Linux, `tests/fledge/system`. `FLEDGE` is the compiler.
- Whole matches: `match_client_test.fdg` and `tests/fledge/rules/rule_lab.fdg`.

## Landing

Commit files by name, no generated ones but those of a new library. Then `FLEDGE=<compiler> bash tools/fledge/land.sh`: merges, generates, checks the syntax,
pushes. Before it: `check_feature.py docs/features/fledge-media.json`, `check_ecs.py .`, `runtime_flags.py`. The compiler is Fledge daf7494932. Since
02a6e025a8 `engine/fledge/fledge.lock` has new hashes: run `fledge fetch --locked` in `engine/fledge` once after the merge.

## Traps

- What a function makes and stores into older data stays with the owner of that data. Keep scratch arrays in the owner, empty them with `pop`, or
  `delete` them. A long-lived object that C calls needs a memory of its own (docs/fledge-in-engine.md). Never `delete` an array that C gave.
- One `spawn` makes the compiler check all code that function values can reach. With a whole match in the program that takes minutes.
- Names of tests, exported functions, exported structs and enums are global over all of `engine/fledge`. Fields must not be words of C or C++.
- gcc evaluates arguments right to left, clang left to right. A value struct is laid out largest field first.
- Exceptions of C++ do not go through Fledge: catch in the callback, throw again after the call. What a call returns is valid until the next one.
- wasm32: `long` and `size_t` of C have 32 bits. Handlers are made once and bound to a JS object, all with different names.
- A client that plays catches up within a time budget (`Client.budget`). Tests set it high, else a busy computer changes the match.
- Not fitting: `http/websocket` (a thread for each connection, OpenSSL), `crypto` (libsodium), `random.below` (another sequence).
- Check macOS code without a Mac: `zig cc -target aarch64-macos` from the pip package ziglang, without Foundation. Android: NDK r27.

## NOT RUN so far

Real Windows, MSVC, phones, Safari, Firefox, headsets, pads, loudspeakers and microphones, voices of Piper and Kokoro, a real gRPC server, two computers,
C++ clients against the Fledge server, load runs, times of the new network against the C++, a build of the whole engine with the unconnected modules.

# fledge-media — codecs of Windows and Android, voice of Windows, quick calls there

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-desktop.md.

- `engine/video/windows/fledge`: library `nemi_codecs_fdg` with `codecs.fdg` and the bindings that `bind.sh` writes. `VideoCodecWindows.cpp`,
  `VideoEncoderWindows.cpp` and `SystemCodec.h` are the classes around it.
- `engine/system/fledge/speech_windows.fdg` behind `SystemSpeechWin.cpp`.
- `engine/fledge/ThreadLocals.c` and `ThreadEnd.h`: all calls into Fledge code on Windows with MinGW GCC, also in the DLLs of an MSVC build.
  `SmallMemory` of `Call.h` now keeps its block there too, as on other systems.
- XInput: one call for the four places (`windows_poll` of `pads.fdg`).
- `engine/system/fledge/codecs_android.fdg` behind the classes of `engine/video/android`.
- `tools/fledge/generate.py`: 32-bit Android has no `swapcontext`, so the generated C did not build there; now it does.

Checks: docs/fledge/media.md, "Codecs of Windows". Old and new C++ gave the same sums and the same lines under Wine. 2000 threads that call
Fledge code and end leave no memory, in one program and with the code in a DLL.

Not run: MSVC, real Windows, the real transforms (`NEMI_VIDEO_MEDIA_FOUNDATION=ON` on a PC), a voice that speaks, Narrator, a phone.

Next: the camera and TLS of Android, codecs and TLS of Apple, then the platforms Android, iOS, macOS and web.

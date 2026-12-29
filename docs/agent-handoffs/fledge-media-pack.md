# fledge-media — packs

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. `engine/pack` was taken over from the main port thread.

Stage 1: `engine/fledge/chunk_loads.fdg`, `key_lock.fdg`, `pack_folder.fdg`, exports in `exports/pack.fdg`; C++ sides `engine/pack/Chunks.cpp`, `ProtectedKey.cpp`,
`PackWriter.cpp`, `fledge/Packages.cpp`. `statusName` gives a `std::string` now, and `parsePackageVersion` is gone (only `cachedPackageDir` used it).

Two things differ on purpose:

- A linked file gets the name of the link. The C++ gave it the path of what it leads to, even with `..` in it.
- `fromHex` leaves the output alone when the text is wrong; the C++ had written a part of it.

Checks: `tests/fledge/pack_loads.cpp` has results of the old C++ (GCC and Clang agree): 150 runs of the chunk manager with played transfers, 300 keys and answers with damage,
60 trees, 60 homes of packages. `tests/fledge/pack_file.cpp` passes. Both were linked over an older library of the rest. Users of the headers pass a syntax check;
`ProtectedKey.cpp` also with the settings of a protected build, and the four files with MinGW and Emscripten.

NOT RUN: a build of the whole engine, `nemi_tests`, a protected game, a real key server, Windows, macOS, phones.

## Stage 2: web requests of Linux and Windows

`engine/system/fledge/http_curl.fdg`, `http_windows.fdg`, `http_text.fdg`; `engine/system/http/HttpNative.cpp` keeps the threads, the file of a download and the reply for
Linux, Windows and Android. `HttpCurl.cpp`, `HttpWin.cpp` and `HttpAndroid.cpp` are gone. `winhttp` is found while the program runs, so nothing links it here.

What differs on purpose:

- Linux: an answer that is too long says "response limit exceeded", a download with a bad status says "HTTP 404". Both had texts of libcurl before.
- Linux: a server that ignores the wish for the rest of a file sent it whole; the C++ kept only its end, a broken file (70000 bytes of 200000). Now the download begins anew.
- Windows: an answer that is too long keeps its header lines. A download with a bad address fails like any other instead of giving no download.

Checks: `tests/fledge/desktop_http.cpp` makes 23 requests to a server of its own; apart from the differences above old and new gave the same text on Linux, with libcurl 8 of the
system, and under Wine 9 with a MinGW build. A request takes 277 us (old 276), 300 KB 1049 us (old 1025). `android_http` gives its old sum with the Java of the computer.
CMake configures; `HttpNative.cpp` compiles with GCC and MinGW.

NOT RUN: a build of the whole engine, https with either library, real Windows, MSVC, phones, macOS.

What stays in C++ in `engine/pack`: files, random bytes of the system, the question whether a debugger is there, and strings that a protected build hides (they need the C++ compiler).

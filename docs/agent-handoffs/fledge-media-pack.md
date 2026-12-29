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

Next, stage 2: `engine/pack/http/HttpCurl.cpp` and `HttpWin.cpp` through `engine/system/fledge/native.fdg`, as `http_java.fdg` does it for Android. What stays: files,
random bytes of the system, the question whether a debugger is there, and strings that a protected build hides (they need the C++ compiler).

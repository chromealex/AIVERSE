# fledge-gfx — stage 14: programs of GLES built by threads, in Fledge

Owner: render. Branch `claude/project-thread-js72uj`, into `claude/project-thread-85kgdi`, target `6.0.0`.

`engine/gfx/gl/fledge/opengl/build_queue.fdg` (which program is next) and `build_threads.fdg` (threads with contexts of their own, files of
programs) take the place of `ProgramBuildPool.h` and `ProgramThreads.h`. They need Fledge daf7494932 (it has PR 125): `gl.begin_thread`, `gl.end_thread`, `spawn` in
a library for 32 bits, and std `fs` that compiles with Emscripten.

Fixed on the way: a file that the driver refuses left an OpenGL error behind.

Checked: `gl_build_threads_gpu` (new: a real EGL context on llvmpipe, two threads; programs built, taken from the folder, files spoiled, no
folder, a shader that does not compile, a device closed while threads build), `gl_state_cache_gpu`, and `python3 tools/fledge/module_tests.py
build_queue` (what `tests/gl_program_build_pool.cpp` checked). The sources compile for Android arm64 and armv7 (NDK r27c) and with Emscripten.

`engine/fledge/WebRandom.h` is gone: with this compiler all 59 generated C files that a page may use compile with Emscripten without it, and
`tests/web/network/build_calls.sh` with `run.mjs --calls` gives 8 cases, 0 wrong.

Not run: a phone, and a whole game linked for the web after this stage.

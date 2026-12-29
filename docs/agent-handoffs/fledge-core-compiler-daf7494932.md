# Handoff: the compiler of the port is Fledge daf7494932

2026-12-29, landed in `claude/project-thread-85kgdi` in the commit that brings this file.

## Done

- `generated/VERSION` of all libraries, and the packages in the five `fledge.toml` and `fledge.lock`: from 90dc4d3cc0 to daf7494932, the tip of the branch
  `claude/engine-next` of chromealex/fledge.
- It is main of Fledge with pull requests 80, 106, 108, 115, 116, 117, 120 and 121, and also 125 (with 88), which is not merged there yet. So it has
  `fs.real`, `fs.link`, `fs.sync` and `fs.free_space`, copies of structs in maps for other threads, and threads and `getentropy` with Emscripten.
- Shaders and libraries were made again. In the shaders only brackets differ.
- A thread builds the compiler with `git fetch origin claude/engine-next` and `cargo build --release`; the old one is refused by `generate.py`.

## Results

- `fledge check` accepts all modules of `engine/fledge`, but for `packed_rows.fdg`, which the old compiler refuses in the same way: it is only whole
  together with the kernels.
- 17 module tests and 22 tests of kernels pass, with the sums that were recorded with the old compiler.
- 26 scripts of tests of the compiler itself pass.

## Not run, open

- The whole engine with the new C: the next full build. Times against the old compiler were not measured.
- `threads.sh` and `shared_runtime.sh` of the compiler did not finish in the time that they were given.
- `engine/fledge/WebRandom.h` can go when somebody has built for the web with this compiler (graphics APIs thread).
- `packed_rows.fdg` should be checked alone too.

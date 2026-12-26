# First launch on Android: the shaders the scene already needs come first

Branch `fix/gl-build-order`, base `main` at d041688cf1. Commit 5d1363e5c6.

## Problem

On Android GLES without `KHR_parallel_shader_compile`, `ProgramBuildPool` built programs in the order of submission. The loading scene submits every shader it creates, so programs that the scene waited for stood behind programs it never drew with. In the test scene 8 of 24 programs were never used.

On PowerVR unused programs also cost time after loading: the driver compiles every new program once more on a thread of its own, 3 to 5 s for each model program, and the game runs slower meanwhile.

## Change

- `want()`: a program that a draw waits for goes to a second queue, which is served first, smallest fragment source first.
- A program that nobody wanted for 30 drawn frames is not built ahead. Its first bind puts it back. Frames of a loading screen do not count.
- The worker writes the program binary to the cache, so a program that is built but not drawn in this session is in the cache too.

Two orders were tried on the devices. Bind order was worse than smallest first.

## Evidence

First launch after installation, `skirmish`, map 0, adaptive quality off, mean of the rounds:

| Device | Metric | Before | After | Change |
|---|---|---|---|---|
| Galaxy S7 (Mali-T880 MP12), arm64, 3 rounds | last missing shader ready, s | 11.0 | 5.5 | −50 % |
| | draws skipped for a missing shader | 1895 | 411 | −78 % |
| | frame time after loading, ms | 16.7 | 16.7 | same |
| Galaxy J5 2017 (Mali-T830 MP1), armv7, 3 rounds | last missing shader ready, s | 16.6 | 13.0 | −22 % |
| | draws skipped for a missing shader | 1648 | 367 | −78 % |
| | frame time after loading, ms | 57.6 | 57.4 | same |
| Lenovo TB-X306X (PowerVR GE8320), arm64, 2 rounds | last missing shader ready, s | 19.2 | 18.9 | same |
| | draws skipped for a missing shader | 9677 | 3410 | −65 % |
| | slowest 10 s after the start, ms per frame | 24.9 | 20.3 | −18 % |
| | frame time after loading, ms | 18.6 | 18.7 | same |

First map frame and second launch: the same within the noise. No crashes in 8 first and 8 second launches with the change.

`gl_program_build_pool`: 100 of 100 runs pass on Windows x64 MSVC; passes under ThreadSanitizer on Linux x64 clang.

## Not run

The full test suite with this change, Adreno GPUs, the Mac quick gate.

## Next step

Review; squash into main. A device with an Adreno GPU is worth a run.

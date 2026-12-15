# speech-test-portable-sleep — initial handoff

Branch `fix/speech-test-portable-sleep`, base `main` at fc5d7d187c. Code commit: 91224f5b51.

## Problem

`tests/speech/speech_neural_test.cpp` (added in fe801fed0d) waits for the asynchronous synthesis result with POSIX
`nanosleep`. MinGW does not declare it, so `aiverse_speech_neural_tests` fails to build there:

```
tests/speech/speech_neural_test.cpp:300:103: error: 'nanosleep' was not declared in this scope
```

Seen in Linux CI, Windows MinGW (cross, Wine) job, on main.

## Change

- The wait loop sleeps with `std::this_thread::sleep_for(std::chrono::milliseconds(5))`, the same 5 ms interval;
  `<chrono>` and `<thread>` are included.

## Test

The build itself, then the `speech_neural` ctest.

Linux CI (MinGW cross with Wine, and gcc; `aiverse_speech_neural_tests`, ctest `speech_neural`): pending.

## Not run

- Windows MSVC, macOS, iOS, Android, web; the Mac quick gate.

## Next step

Linux CI result; review; squash into main.

# Tests: device_telemetry and voice_core run clean under AddressSanitizer

Base: main at 6f519a770c. Branch `fix/tests-clean-under-asan`, code commit 5e8bf2fbf4.

## Problem

Fork verify run with `sanitize=address` (Linux clang, https://github.com/VirtualMaestro/AIVERSE/actions/runs/49121299286) failed two tests that pass without ASan.

### device_telemetry (`aiverse_device_telemetry_test`)

`realCrashInChild` forks a child that calls `platform::installCrashCapture` and writes through a null pointer. The parent expects the child to die from SIGSEGV and leave a crash file. Under ASan:

```
==ERROR: AddressSanitizer: SEGV on unknown address 0x000000000000 ... #0 crashHere tests/services/DeviceTelemetry.cpp:235
tests/services/DeviceTelemetry.cpp:248: CHECK failed: WIFSIGNALED(status) && WTERMSIG(status) == SIGSEGV
```

Cause: ASan installs its own SIGSEGV handler at start-up (`handle_segv=1`). `installCrashCapture` (`engine/platform/CrashCapture.cpp`) saves the previous handlers and its `onSignal` writes the record, then restores and calls the previous `SA_SIGINFO` handler. That handler is ASan's, which reports and exits (with CI's `abort_on_error=1`, via abort) instead of the default action killing the child with SIGSEGV. `allow_user_segv_handler` is not the cause: it is deprecated and defaults to true in current compiler-rt (`sanitizer_flags.inc`), and the `sigaction` interceptor only blocks user handlers for `handle_segv=2`. This was read from compiler-rt source, not observed in a run.

### voice_core (`aiverse_voice_tests`)

The test replaces `operator new(std::size_t)` (counting, `malloc`) and `operator delete` (`free`). `std::stable_sort` in `NetSim::deliver` takes its buffer from `operator new(std::size_t, const std::nothrow_t&)`, which was not replaced. Under ASan that is ASan's allocator, and the buffer goes back through the replaced delete to `free`:

```
ERROR: AddressSanitizer: alloc-dealloc-mismatch (operator new vs free)
```

## Change

- `tests/services/DeviceTelemetry.cpp`: when built with ASan (`__SANITIZE_ADDRESS__` for gcc, `__has_feature(address_sanitizer)` for clang) and not on Windows/Emscripten, define `extern "C" __asan_default_options()` returning `handle_segv=0`, with `used` and default visibility (the build uses `-fvisibility=hidden` and gcc links libasan dynamically). ASan then installs no SIGSEGV handler, the crash capture's previous handler is the default action, and the child dies from SIGSEGV as without ASan. The hook is in the only source file of `aiverse_device_telemetry_test`, so no other test binary is affected. CI's `ASAN_OPTIONS` (`detect_leaks=0:abort_on_error=1:detect_stack_use_after_return=1`) does not set `handle_segv`, so it does not override the hook. The terminate case (SIGABRT) is unchanged: ASan does not handle SIGABRT by default (`handle_abort=0`).
- `tests/voice/voice_core_test.cpp`: also replace the nothrow `operator new` (forwarding to the counted `operator new`, which is what its default does, so the allocation budget counts the same allocations) and the nothrow `operator delete` (`free`). Array forms are left alone: under ASan both `new[]` and `delete[]` are ASan's; without ASan their defaults forward to the replaced scalar forms.

Engine code is unchanged.

## Verification

- Windows MSVC Release, targets `aiverse_voice_tests` and `aiverse_device_telemetry_test`: `ctest -C Release -R "^(voice_core|device_telemetry)$"` passed 2 of 2. `voice_core` printed `budget: ... 0.00 allocs/frame; ... 0.00 allocs/frame; 550 frames` and `all checks passed`; `device_telemetry` printed `device telemetry: OK`. The ASan block and the POSIX crash part are not compiled on Windows.
- The ASan guard and hook, copied into a small file, were compiled with clang 24 for `x86_64-linux-gnu`: with `-fsanitize=address` the hook is defined, without it it is not, and with `-D__SANITIZE_ADDRESS__` (the gcc path) it is defined. With `-fvisibility=hidden` the object exports `__asan_default_options` as a global default-visibility symbol.
- After the fix: fork verify run https://github.com/VirtualMaestro/AIVERSE/actions/runs/49143332041 (sanitize=address, ASan+UBSan), Linux clang and gcc: `device_telemetry` and `voice_core` pass on both.

## Not run

- macOS and the Mac quick gate.

## Next step

Review and squash into main.
